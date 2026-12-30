#include "music.hpp"
#include "../../Core/Errno/errno_lifecycle.hpp"
#include <new>

ft_music_stream::ft_music_stream() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _source{}, _buffer(nullptr),
      _capacity(0U), _position(0U), _loop_start(0U), _loop_end(0U),
      _gain(FT_MIXER_UNITY), _playing(FT_FALSE)
{
    return ;
}

ft_music_stream::~ft_music_stream() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_music_stream::initialize(ft_music_source source, ft_size_t block_frames) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_music_stream::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (!source.read || !source.frames || !block_frames)
        return (FT_ERR_INVALID_ARGUMENT);
    if (block_frames > PTRDIFF_MAX / (2U * sizeof(int16_t)))
        return (FT_ERR_OUT_OF_RANGE);
    this->_buffer = new (std::nothrow) int16_t[block_frames * 2U];
    if (!this->_buffer)
        return (FT_ERR_NO_MEMORY);
    this->_capacity = block_frames;
    this->_source = source;
    this->_position = 0U;
    this->_loop_start = 0U;
    this->_loop_end = 0U;
    this->_gain = FT_MIXER_UNITY;
    this->_playing = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        delete[] this->_buffer;
        this->_buffer = nullptr;
        this->_source = {};
        this->_capacity = 0U;
        this->_playing = FT_FALSE;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::move(ft_music_stream &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_music_stream::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    (void)this->destroy();
    this->_initialised_state = other._initialised_state;
    this->_source = other._source;
    this->_buffer = other._buffer;
    this->_capacity = other._capacity;
    this->_position = other._position;
    this->_loop_start = other._loop_start;
    this->_loop_end = other._loop_end;
    this->_gain = other._gain;
    this->_playing = other._playing;
    other._buffer = nullptr;
    return (other.destroy());
}

int32_t ft_music_stream::play() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::play");
    if (this->_position == this->_source.frames)
        this->_position = 0U;
    this->_playing = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::pause() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::pause");
    this->_playing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::stop() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::stop");
    this->_position = 0U;
    this->_playing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::seek(uint64_t frame) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::seek");
    if (frame > this->_source.frames)
        return (FT_ERR_OUT_OF_RANGE);
    this->_position = frame;
    if (frame == this->_source.frames)
        this->_playing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::set_loop(uint64_t first, uint64_t end) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::set_loop");
    if (first >= end)
        return (FT_ERR_INVALID_ARGUMENT);
    if (end > this->_source.frames)
        return (FT_ERR_OUT_OF_RANGE);
    this->_loop_start = first;
    this->_loop_end = end;
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::clear_loop() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::clear_loop");
    this->_loop_start = 0U;
    this->_loop_end = 0U;
    return (FT_ERR_SUCCESS);
}

int32_t ft_music_stream::set_gain(uint32_t gain) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::set_gain");
    if (gain > FT_MIXER_UNITY)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_gain = gain;
    return (FT_ERR_SUCCESS);
}

uint64_t ft_music_stream::position() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::position");
    return (this->_position);
}

ft_bool ft_music_stream::is_playing() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::is_playing");
    return (this->_playing);
}

static int16_t add_sample(int16_t base, int16_t sample, int32_t gain) noexcept
{
    constexpr int32_t SCALE = FT_MIXER_UNITY;
    const int32_t sum = base + sample * gain / SCALE;

    if (sum > INT16_MAX)
        return (INT16_MAX);
    if (sum < INT16_MIN)
        return (INT16_MIN);
    return (static_cast<int16_t>(sum));
}

int32_t ft_music_stream::mix(int16_t *samples, ft_size_t count) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_music_stream::mix");
    if (!count)
        return (FT_ERR_SUCCESS);
    if (!samples || count % 2U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count / 2U > this->_capacity)
        return (FT_ERR_OUT_OF_RANGE);
    if (!this->_playing)
        return (FT_ERR_SUCCESS);
    // Finish all reads before publishing any samples or advancing the cursor.
    uint64_t next = this->_position;
    ft_size_t filled = 0U;

    while (filled < count && next < this->_source.frames)
    {
        uint64_t end = this->_source.frames;
        if (next < this->_loop_end)
            end = this->_loop_end;
        ft_size_t frames = (count - filled) / 2U;
        if (frames > end - next)
            frames = end - next;
        const int32_t status = this->_source.read(this->_source.context, next,
            this->_buffer + filled, frames);
        if (status != FT_ERR_SUCCESS)
            return (status);
        filled += frames * 2U;
        next += frames;
        if (next == this->_loop_end)
            next = this->_loop_start;
    }
    ft_size_t index = 0U;
    while (index < filled)
    {
        samples[index] = add_sample(samples[index], this->_buffer[index],
            static_cast<int32_t>(this->_gain));
        ++index;
    }
    this->_position = next;
    if (next == this->_source.frames)
        this->_playing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}
