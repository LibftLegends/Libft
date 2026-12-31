#include "animation_controller.hpp"
int32_t animation_controller_step(ft_sprite_animation &player,
    const ft_animation_transition *rules, ft_size_t count,
    uint32_t signal, ft_animation_event &event) noexcept
{
    const ft_animation_state before = player.state();
    if (!rules && count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(*rules))
        return (FT_ERR_OUT_OF_RANGE);
    if (before.next_id)
        return (FT_ERR_INVALID_STATE);
    const ft_animation_transition *match = nullptr;
    ft_size_t index = 0U;
    while (index < count)
    {
        const ft_animation_transition &rule = rules[index++];
        if (!rule.from)
            return (FT_ERR_INVALID_ARGUMENT);
        if (rule.from == before.clip_id && rule.signal == signal && (signal || before.finished))
        {
            if (match)
                return (FT_ERR_ALREADY_EXISTS);
            match = &rule;
        }
    }
    ft_animation_event next = {};
    if (!before.paused)
    {
        int32_t status;
        if (match)
        {
            status = player.play(match->target);
            next.event = match->event;
            next.entered = FT_TRUE;
        }
        else
            status = player.advance(1U);
        if (status)
            return (status);
    }
    const ft_animation_state after = player.state();
    next.clip_id = after.clip_id;
    next.frame = after.frame;
    next.finished = after.finished && !before.finished;
    if (after.frame != before.frame || after.tick < before.tick
        || (!after.paused && !after.finished && after.duration == 1U))
        next.entered = FT_TRUE;
    event = next;
    return (FT_ERR_SUCCESS);
}
