#include "device.hpp"
#include "../../Backends/DUMB/sound_device.hpp"
#include "../../Core/Errno/errno_lifecycle.hpp"
#include <atomic>
#include <cstring>
#include <new>

static_assert(std::atomic<uint32_t>::is_always_lock_free);
static_assert((FT_AUDIO_QUEUE_FRAMES & (FT_AUDIO_QUEUE_FRAMES - 1U)) == 0U);

// Keep the callback address stable across device moves. Unsigned cursors wrap
// together and their distance never exceeds the power-of-two frame capacity.
struct ft_audio_stream
{
    ft_sound_device *backend;
    ft_bool owned;
    ft_bool running;
    std::atomic<uint32_t> read{0U};
    std::atomic<uint32_t> written{0U};
    int16_t samples[FT_AUDIO_QUEUE_FRAMES * 2U];
};

static void consume_audio(void *context, uint8_t *bytes, int32_t length) noexcept
{
    if (!bytes || length <= 0)
        return ;
    ft_audio_stream &stream = *static_cast<ft_audio_stream *>(context);
    const uint32_t read = stream.read.load(std::memory_order_relaxed);
    const uint32_t available = stream.written.load(std::memory_order_acquire) - read;
    const uint32_t offset = read % FT_AUDIO_QUEUE_FRAMES;
    uint32_t frames = static_cast<uint32_t>(length) / 4U;

    if (frames > available)
        frames = available;
    uint32_t first = FT_AUDIO_QUEUE_FRAMES - offset;
    if (first > frames)
        first = frames;
    std::memcpy(bytes, stream.samples + offset * 2U, first * 4U);
    std::memcpy(bytes + first * 4U, stream.samples, (frames - first) * 4U);
    std::memset(bytes + frames * 4U, 0, static_cast<uint32_t>(length) - frames * 4U);
    stream.read.store(read + frames, std::memory_order_release);
    return ;
}

ft_audio_device::ft_audio_device() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _stream(nullptr)
{
    return ;
}

ft_audio_device::~ft_audio_device() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_audio_device::initialize(int32_t rate, int32_t frames) noexcept
{
    return (this->open(nullptr, rate, frames));
}

int32_t ft_audio_device::initialize(ft_sound_device &backend, int32_t rate, int32_t frames) noexcept
{
    return (this->open(&backend, rate, frames));
}

int32_t ft_audio_device::open(ft_sound_device *backend, int32_t rate, int32_t frames) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_audio_device::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (rate <= 0 || frames <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (rate > INT32_MAX / 4 || static_cast<uint32_t>(frames) > FT_AUDIO_QUEUE_FRAMES)
        return (FT_ERR_OUT_OF_RANGE);
    ft_audio_stream *stream = new (std::nothrow) ft_audio_stream{};
    if (!stream)
        return (FT_ERR_NO_MEMORY);
    stream->owned = (backend == nullptr);
    if (!backend)
        backend = ft_create_sound_device();
    if (!backend)
    {
        delete stream;
        return (FT_ERR_NO_MEMORY);
    }
    stream->backend = backend;
    const ft_sound_spec spec = {rate, 2, frames, consume_audio, stream};
    const int32_t status = backend->open(&spec);
    if (status != FT_ERR_SUCCESS)
    {
        if (stream->owned)
            delete backend;
        delete stream;
        return (status);
    }
    this->_stream = stream;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_device::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    // close must finish all callbacks before the queue is released.
    if (this->_stream->owned)
        delete this->_stream->backend;
    else
        this->_stream->backend->close();
    delete this->_stream;
    this->_stream = nullptr;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_device::move(ft_audio_device &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_audio_device::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    (void)this->destroy();
    this->_initialised_state = other._initialised_state;
    this->_stream = other._stream;
    other._stream = nullptr;
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t ft_audio_device::queued_frames() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_device::queued_frames");
    const uint32_t written = this->_stream->written.load(std::memory_order_relaxed);
    return (written - this->_stream->read.load(std::memory_order_acquire));
}

// The producer publishes both pieces of a wrapped write together.
template <typename Writer>
static int32_t queue_frames(ft_audio_stream &stream, uint32_t queued, uint32_t frames,
    Writer write_samples) noexcept
{
    if (frames > FT_AUDIO_QUEUE_FRAMES)
        return (FT_ERR_OUT_OF_RANGE);
    if (frames > FT_AUDIO_QUEUE_FRAMES - queued)
        return (FT_ERR_FULL);
    const uint32_t written = stream.written.load(std::memory_order_relaxed);
    const uint32_t offset = written % FT_AUDIO_QUEUE_FRAMES;
    uint32_t first = FT_AUDIO_QUEUE_FRAMES - offset;

    if (first > frames)
        first = frames;
    int32_t status = write_samples(stream.samples + offset * 2U, first * 2U);
    if (status == FT_ERR_SUCCESS && frames > first)
        status = write_samples(stream.samples, (frames - first) * 2U);
    if (status == FT_ERR_SUCCESS)
        stream.written.store(written + frames, std::memory_order_release);
    return (status);
}

int32_t ft_audio_device::submit(ft_audio_mixer &mixer, uint32_t frames) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_device::submit");
    return (queue_frames(*this->_stream, this->queued_frames(), frames,
        [&mixer](int16_t *output, uint32_t count) noexcept
        {
            return (mixer.mix(output, count));
        }));
}

int32_t ft_audio_device::submit_pcm(ft_pcm_view stereo) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_device::submit_pcm");
    if (!stereo.count)
        return (FT_ERR_SUCCESS);
    if (!stereo.samples || stereo.count % 2U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (stereo.count > FT_AUDIO_QUEUE_FRAMES * 2U)
        return (FT_ERR_OUT_OF_RANGE);
    const uint32_t frames = static_cast<uint32_t>(stereo.count / 2U);
    return (queue_frames(*this->_stream, this->queued_frames(), frames,
        [&stereo](int16_t *output, uint32_t count) noexcept
        {
            std::memcpy(output, stereo.samples, count * sizeof(int16_t));
            stereo.samples += count;
            return (FT_ERR_SUCCESS);
        }));
}

int32_t ft_audio_device::start() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_device::start");
    if (this->_stream->running)
        return (FT_ERR_INVALID_STATE);
    const uint32_t read = this->_stream->read.load(std::memory_order_relaxed);
    const int32_t status = this->_stream->backend->start_stream();
    if (status != FT_ERR_SUCCESS)
    {
        this->_stream->backend->stop();
        this->_stream->read.store(read, std::memory_order_relaxed);
        return (status);
    }
    this->_stream->running = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_device::stop() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_device::stop");
    if (this->_stream->running)
        this->_stream->backend->stop();
    this->_stream->running = FT_FALSE;
    this->_stream->read.store(0U, std::memory_order_relaxed);
    this->_stream->written.store(0U, std::memory_order_relaxed);
    return (FT_ERR_SUCCESS);
}
