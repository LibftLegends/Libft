#include "sound.hpp"
#include "../Mixer/audio_storage_internal.hpp"
#include "../../Backends/DUMB/sound_device.hpp"
#include "../../Core/Errno/errno_lifecycle.hpp"
#include <cstring>
#include <new>

static ft_audio_storage *allocate_samples(ft_size_t count) noexcept
{
    ft_audio_storage *storage = new (std::nothrow) ft_audio_storage{};

    if (!storage)
        return (nullptr);
    storage->samples = new (std::nothrow) int16_t[count];
    if (!storage->samples)
    {
        delete storage;
        return (nullptr);
    }
    storage->count = count;
    return (storage);
}

ft_sound::ft_sound() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _rate(0), _storage(nullptr)
{
    return ;
}

ft_sound::~ft_sound() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_sound::initialize(int32_t sample_rate) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_sound::initialize", "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (sample_rate <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (sample_rate > INT32_MAX / 4)
        return (FT_ERR_OUT_OF_RANGE);
    this->_rate = sample_rate;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

void ft_sound::replace(ft_audio_storage *storage) noexcept
{
    audio_release_storage(this->_storage);
    this->_storage = storage;
    return ;
}

int32_t ft_sound::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        this->replace(nullptr);
        this->_rate = 0;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_sound::move(ft_sound &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_sound::move", "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    this->replace(other._storage);
    this->_rate = other._rate;
    this->_initialised_state = other._initialised_state;
    other._storage = nullptr;
    return (other.destroy());
}

int32_t ft_sound::assign(ft_pcm_view stereo) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::assign");
    if (!stereo.samples || !stereo.count || stereo.count % 2U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (stereo.count > PTRDIFF_MAX / sizeof(int16_t))
        return (FT_ERR_OUT_OF_RANGE);
    ft_audio_storage *storage = allocate_samples(stereo.count);
    if (!storage)
        return (FT_ERR_NO_MEMORY);
    std::memcpy(storage->samples, stereo.samples, stereo.count * sizeof(int16_t));
    this->replace(storage);
    return (FT_ERR_SUCCESS);
}

static int16_t decode_sample(const uint8_t *bytes) noexcept
{
    int32_t value = bytes[0] + bytes[1] * 256;

    if (value > INT16_MAX)
        value -= 65536;
    return (static_cast<int16_t>(value));
}

namespace
{
struct sample_source
{
    const int16_t *stereo;
    const uint8_t *wav;
    ft_size_t stride;
    ft_size_t frames;
    uint32_t rate;
};

static int16_t read_sample(const sample_source &source, ft_size_t frame, uint32_t channel) noexcept
{
    if (source.stereo)
        return (source.stereo[2U * frame + channel]);
    return (decode_sample(source.wav + frame * source.stride + channel * (source.stride - 2U)));
}

// Ceiling of frames * rate / source.rate without forming the potentially huge product.
static ft_size_t output_length(const sample_source &source, uint32_t rate,
    ft_size_t limit) noexcept
{
    const ft_size_t seconds = source.frames / source.rate;
    const uint64_t remainder = source.frames % source.rate;
    const uint32_t tail = static_cast<uint32_t>((remainder * rate + source.rate - 1U)
        / source.rate);

    if (limit > PTRDIFF_MAX / 4U)
        limit = PTRDIFF_MAX / 4U;
    if (tail > limit || seconds > (limit - tail) / rate)
        return (0U);
    return (seconds * rate + tail);
}

static int16_t nearest_sample(int64_t sum, uint32_t weight) noexcept
{
    if (sum < 0)
        return (static_cast<int16_t>((sum - weight / 2U) / weight));
    return (static_cast<int16_t>((sum + weight / 2U) / weight));
}

static void interpolate(const sample_source &source, uint32_t rate,
    ft_audio_storage &output) noexcept
{
    ft_size_t index = 0U;
    ft_size_t frame = 0U;
    uint32_t phase = 0U;

    while (index < output.count)
    {
        ft_size_t next = frame;
        if (frame + 1U < source.frames)
            ++next;
        uint32_t channel = 0U;
        while (channel < 2U)
        {
            const int64_t first = read_sample(source, frame, channel);
            const int64_t second = read_sample(source, next, channel);
            output.samples[index++] = nearest_sample(first * (rate - phase) + second * phase, rate);
            ++channel;
        }
        phase += source.rate;
        if (phase >= rate)
        {
            phase -= rate;
            ++frame;
        }
    }
}

// One input frame spans rate ticks. Average only the covered part of each
// output interval, including the final partial interval.
static void average_frames(const sample_source &source, uint32_t rate,
    ft_audio_storage &output) noexcept
{
    ft_size_t index = 0U;
    ft_size_t frame = 0U;
    uint32_t available = rate;

    while (index < output.count)
    {
        int64_t left = 0;
        int64_t right = 0;
        uint32_t covered = 0U;

        while (covered < source.rate && frame < source.frames)
        {
            uint32_t weight = source.rate - covered;
            if (weight > available)
                weight = available;
            left += static_cast<int64_t>(read_sample(source, frame, 0U)) * weight;
            right += static_cast<int64_t>(read_sample(source, frame, 1U)) * weight;
            covered += weight;
            available -= weight;
            if (!available)
            {
                ++frame;
                available = rate;
            }
        }
        output.samples[index++] = nearest_sample(left, covered);
        output.samples[index++] = nearest_sample(right, covered);
    }
}

static int32_t convert_samples(const sample_source &source, uint32_t rate,
    ft_size_t limit, ft_audio_storage *&result) noexcept
{
    const ft_size_t frames = output_length(source, rate, limit);
    if (!frames)
        return (FT_ERR_OUT_OF_RANGE);
    ft_audio_storage *storage = allocate_samples(frames * 2U);
    if (!storage)
        return (FT_ERR_NO_MEMORY);
    if (source.rate < rate)
        interpolate(source, rate, *storage);
    else if (source.rate > rate)
        average_frames(source, rate, *storage);
    else
    {
        ft_size_t frame = 0U;
        while (frame < frames)
        {
            storage->samples[frame * 2U] = read_sample(source, frame, 0U);
            storage->samples[frame * 2U + 1U] = read_sample(source, frame, 1U);
            ++frame;
        }
    }
    result = storage;
    return (FT_ERR_SUCCESS);
}
}

int32_t ft_sound::assign_resampled(ft_pcm_view stereo, int32_t source_rate,
    ft_size_t max_frames) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::assign_resampled");
    if (source_rate <= 0 || !max_frames || !stereo.samples || !stereo.count || stereo.count % 2U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (stereo.count > PTRDIFF_MAX / sizeof(int16_t))
        return (FT_ERR_OUT_OF_RANGE);
    const sample_source source = {stereo.samples, nullptr, 0U, stereo.count / 2U,
        static_cast<uint32_t>(source_rate)};
    ft_audio_storage *storage = nullptr;
    const int32_t status = convert_samples(source, static_cast<uint32_t>(this->_rate),
        max_frames, storage);

    if (status == FT_ERR_SUCCESS)
        this->replace(storage);
    return (status);
}

int32_t ft_sound::load_wav(const char *path) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::load_wav");
    return (this->load_file(path, PTRDIFF_MAX / 4U, FT_FALSE));
}

int32_t ft_sound::load_wav_resampled(const char *path, ft_size_t max_frames) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_sound::load_wav_resampled");
    return (this->load_file(path, max_frames, FT_TRUE));
}

int32_t ft_sound::load_file(const char *path, ft_size_t max_frames, ft_bool resample) noexcept
{
    if (!path || !*path || !max_frames)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_sound_clip clip;
    int32_t status = clip.initialize();

    if (status == FT_ERR_SUCCESS)
        status = clip.load_wav(path);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_sound_spec &spec = *clip.get_spec();
    if ((!resample && spec.freq != this->_rate) || (spec.channels != 1 && spec.channels != 2)
        || !clip.get_size())
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t stride = static_cast<ft_size_t>(spec.channels) * 2U;
    const sample_source source = {nullptr, clip.get_data(), stride, clip.get_size() / stride,
        static_cast<uint32_t>(spec.freq)};
    ft_audio_storage *storage = nullptr;
    status = convert_samples(source, static_cast<uint32_t>(this->_rate), max_frames, storage);
    if (status == FT_ERR_SUCCESS)
        this->replace(storage);
    return (status);
}

int32_t ft_sound::unload() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::unload");
    this->replace(nullptr);
    return (FT_ERR_SUCCESS);
}

int32_t ft_sound::sample_rate() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::sample_rate");
    return (this->_rate);
}

ft_size_t ft_sound::frame_count() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::frame_count");
    if (!this->_storage)
        return (0U);
    return (this->_storage->count / 2U);
}

int32_t ft_sound::play(ft_audio_mixer &mixer, uint64_t id, uint32_t gain, ft_bool loop) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::play");
    if (!this->_storage)
        return (FT_ERR_INVALID_STATE);
    const ft_pcm_view view = {this->_storage->samples, this->_storage->count};
    const int32_t status = mixer.play(id, view, gain, loop);

    if (status == FT_ERR_SUCCESS)
    {
        this->_storage->references.fetch_add(1U, std::memory_order_relaxed);
        mixer.find(id)->storage = this->_storage;
    }
    return (status);
}
