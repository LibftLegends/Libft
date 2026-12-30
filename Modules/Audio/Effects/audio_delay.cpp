#include "effects.hpp"
#include "../../Core/Errno/errno_lifecycle.hpp"
#include <cstring>
#include <new>

static ft_bool valid_mix(ft_delay_mix mix) noexcept
{
    return (mix.dry <= FT_MIXER_UNITY && mix.wet <= FT_MIXER_UNITY
        && mix.feedback < FT_MIXER_UNITY);
}

ft_audio_delay::ft_audio_delay() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _history(nullptr),
      _count(0U), _cursor(0U), _mix{}
{
    return ;
}

ft_audio_delay::~ft_audio_delay() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_audio_delay::initialize(ft_size_t frames, ft_delay_mix mix) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_audio_delay::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (!frames || !valid_mix(mix))
        return (FT_ERR_INVALID_ARGUMENT);
    if (frames > PTRDIFF_MAX / (2U * sizeof(int16_t)))
        return (FT_ERR_OUT_OF_RANGE);
    this->_history = new (std::nothrow) int16_t[frames * 2U]();
    if (!this->_history)
        return (FT_ERR_NO_MEMORY);
    this->_count = frames * 2U;
    this->_cursor = 0U;
    this->_mix = mix;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_delay::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        delete[] this->_history;
        this->_history = nullptr;
        this->_count = 0U;
        this->_cursor = 0U;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_delay::move(ft_audio_delay &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_audio_delay::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    (void)this->destroy();
    this->_initialised_state = other._initialised_state;
    this->_history = other._history;
    this->_count = other._count;
    this->_cursor = other._cursor;
    this->_mix = other._mix;
    other._history = nullptr;
    return (other.destroy());
}

ft_size_t ft_audio_delay::delay_frames() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_audio_delay::delay_frames");
    return (this->_count / 2U);
}

int32_t ft_audio_delay::set_mix(ft_delay_mix mix) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_delay::set_mix");
    if (!valid_mix(mix))
        return (FT_ERR_INVALID_ARGUMENT);
    this->_mix = mix;
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_delay::clear() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_delay::clear");
    std::memset(this->_history, 0, this->_count * sizeof(int16_t));
    this->_cursor = 0U;
    return (FT_ERR_SUCCESS);
}

static int16_t saturate(int32_t value) noexcept
{
    if (value > INT16_MAX)
        return (INT16_MAX);
    if (value < INT16_MIN)
        return (INT16_MIN);
    return (static_cast<int16_t>(value));
}

int32_t ft_audio_delay::process(int16_t *samples, ft_size_t count) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_delay::process");
    if (!count)
        return (FT_ERR_SUCCESS);
    if (!samples || count % 2U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(int16_t))
        return (FT_ERR_OUT_OF_RANGE);
    const int32_t dry = static_cast<int32_t>(this->_mix.dry);
    const int32_t wet = static_cast<int32_t>(this->_mix.wet);
    const int32_t feedback = static_cast<int32_t>(this->_mix.feedback);
    constexpr int32_t SCALE = FT_MIXER_UNITY;
    ft_size_t index = 0U;

    while (index < count)
    {
        const int32_t input = samples[index];
        const int32_t echo = this->_history[this->_cursor];

        // Truncate feedback toward zero so even a one-unit echo decays.
        this->_history[this->_cursor] = saturate(input + echo * feedback / SCALE);
        samples[index++] = saturate((input * dry + echo * wet) / SCALE);
        ++this->_cursor;
        if (this->_cursor == this->_count)
            this->_cursor = 0U;
    }
    return (FT_ERR_SUCCESS);
}
