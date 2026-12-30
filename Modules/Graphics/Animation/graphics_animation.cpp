#include "animation.hpp"
#include "../../Core/Errno/errno_internal.hpp"

static int32_t measure_clip(const ft_animation_clip &clip, uint64_t &duration) noexcept
{
    if (!clip.id || !clip.frames || !clip.count || clip.loop > FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    if (clip.count > PTRDIFF_MAX / sizeof(ft_animation_frame))
        return (FT_ERR_OUT_OF_RANGE);
    uint32_t index = 0U;

    duration = 0U;
    while (index < clip.count)
    {
        const ft_animation_frame &frame = clip.frames[index];
        const ft_render_rect &source = frame.source;

        if (!frame.ticks || source.width <= 0 || source.height <= 0)
            return (FT_ERR_INVALID_ARGUMENT);
        if (source.x < 0 || source.y < 0 || source.x > INT32_MAX - source.width
            || source.y > INT32_MAX - source.height)
            return (FT_ERR_OUT_OF_RANGE);
        // Both count and frame duration are 32-bit, so the sum fits in 64 bits.
        duration += frame.ticks;
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

ft_sprite_animation::ft_sprite_animation() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _clip{}, _next{},
      _duration(0U), _next_duration(0U), _tick(0U), _frame_start(0U),
      _frame(0U), _paused(FT_FALSE)
{
    return ;
}

ft_sprite_animation::~ft_sprite_animation() noexcept
{
    (void)this->destroy();
    return ;
}

void ft_sprite_animation::start(ft_animation_clip clip, uint64_t duration) noexcept
{
    this->_clip = clip;
    this->_duration = duration;
    this->_next = {};
    this->_next_duration = 0U;
    this->_tick = 0U;
    this->_frame_start = 0U;
    this->_frame = 0U;
    this->_paused = FT_FALSE;
    return ;
}

int32_t ft_sprite_animation::initialize(ft_animation_clip clip) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_sprite_animation::initialize",
            "already initialised");
    uint64_t duration;
    const int32_t status = measure_clip(clip, duration);

    if (status != FT_ERR_SUCCESS)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (status);
    }
    this->start(clip, duration);
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_sprite_animation::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    this->start({}, 0U);
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_sprite_animation::move(ft_sprite_animation &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_sprite_animation::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->destroy();

    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    this->_clip = other._clip;
    this->_next = other._next;
    this->_duration = other._duration;
    this->_next_duration = other._next_duration;
    this->_tick = other._tick;
    this->_frame_start = other._frame_start;
    this->_frame = other._frame;
    this->_paused = other._paused;
    return (other.destroy());
}

int32_t ft_sprite_animation::play(ft_animation_clip clip) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sprite_animation::play");
    uint64_t duration;
    const int32_t status = measure_clip(clip, duration);

    if (status == FT_ERR_SUCCESS)
        this->start(clip, duration);
    return (status);
}

int32_t ft_sprite_animation::queue(ft_animation_clip clip) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sprite_animation::queue");
    if (this->_tick == this->_duration)
        return (FT_ERR_INVALID_STATE);
    if (this->_next.id)
        return (FT_ERR_ALREADY_EXISTS);
    uint64_t duration;
    const int32_t status = measure_clip(clip, duration);

    if (status == FT_ERR_SUCCESS)
    {
        this->_next = clip;
        this->_next_duration = duration;
    }
    return (status);
}

int32_t ft_sprite_animation::cancel_transition() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_sprite_animation::cancel_transition");
    this->_next = {};
    this->_next_duration = 0U;
    return (FT_ERR_SUCCESS);
}

int32_t ft_sprite_animation::set_paused(ft_bool paused) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_sprite_animation::set_paused");
    if (paused > FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_paused = paused;
    return (FT_ERR_SUCCESS);
}

void ft_sprite_animation::select_tick(uint64_t tick) noexcept
{
    if (tick < this->_frame_start)
    {
        this->_frame_start = 0U;
        this->_frame = 0U;
    }
    while (this->_frame + 1U < this->_clip.count
        && tick - this->_frame_start >= this->_clip.frames[this->_frame].ticks)
    {
        this->_frame_start += this->_clip.frames[this->_frame].ticks;
        ++this->_frame;
    }
    this->_tick = tick;
    return ;
}

int32_t ft_sprite_animation::seek(uint64_t tick) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sprite_animation::seek");
    if (tick >= this->_duration)
        return (FT_ERR_OUT_OF_RANGE);
    this->select_tick(tick);
    return (FT_ERR_SUCCESS);
}

int32_t ft_sprite_animation::advance(uint64_t ticks) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_sprite_animation::advance");
    if (this->_paused || !ticks || this->_tick == this->_duration)
        return (FT_ERR_SUCCESS);
    const uint64_t remaining = this->_duration - this->_tick;

    if (ticks < remaining)
    {
        this->select_tick(this->_tick + ticks);
        return (FT_ERR_SUCCESS);
    }
    // Subtract before adding to avoid overflow even for UINT64_MAX elapsed ticks.
    ticks -= remaining;
    if (this->_next.id)
        this->start(this->_next, this->_next_duration);
    else if (!this->_clip.loop)
    {
        this->select_tick(this->_duration);
        return (FT_ERR_SUCCESS);
    }
    if (this->_clip.loop)
        ticks %= this->_duration;
    else if (ticks > this->_duration)
        ticks = this->_duration;
    this->select_tick(ticks);
    return (FT_ERR_SUCCESS);
}

ft_animation_state ft_sprite_animation::state() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sprite_animation::state");
    return (ft_animation_state{this->_clip.id, this->_next.id, this->_tick, this->_duration,
        this->_frame, this->_clip.frames[this->_frame].source, this->_paused,
        static_cast<ft_bool>(this->_tick == this->_duration)});
}

int32_t ft_sprite_animation::draw(ft_renderer &renderer, const ft_sprite_view &atlas,
    ft_render_rect destination) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_sprite_animation::draw");
    return (render2d_sprite(renderer, atlas, this->_clip.frames[this->_frame].source, destination));
}
