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

int32_t ft_sound::load_wav(const char *path) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sound::load_wav");
    if (!path || !*path)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_sound_clip clip;
    int32_t status = clip.initialize();

    if (status == FT_ERR_SUCCESS)
        status = clip.load_wav(path);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_sound_spec &spec = *clip.get_spec();
    if (spec.freq != this->_rate || (spec.channels != 1 && spec.channels != 2)
        || !clip.get_size())
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t stride = static_cast<ft_size_t>(spec.channels) * 2U;
    const ft_size_t frames = clip.get_size() / stride;
    if (frames > PTRDIFF_MAX / 4U)
        return (FT_ERR_OUT_OF_RANGE);
    ft_audio_storage *storage = allocate_samples(frames * 2U);
    if (!storage)
        return (FT_ERR_NO_MEMORY);
    const uint8_t *source = clip.get_data();
    ft_size_t index = 0U;

    while (index < storage->count)
    {
        storage->samples[index++] = decode_sample(source);
        storage->samples[index++] = decode_sample(source + stride - 2U);
        source += stride;
    }
    this->replace(storage);
    return (FT_ERR_SUCCESS);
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
