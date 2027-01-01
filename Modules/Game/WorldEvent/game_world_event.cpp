#include "world_event.hpp"

int32_t game_trigger(ft_world_trigger &trigger, uint64_t flags, uint64_t tick,
    ft_world_event_action action, void *context, ft_bool &fired) noexcept
{
    if (!action || (trigger.required & trigger.blocked) || trigger.exhausted > 1)
        return (FT_ERR_INVALID_ARGUMENT);
    fired = FT_FALSE;
    if (trigger.exhausted || tick < trigger.earliest || (flags & trigger.blocked)
        || (flags & trigger.required) != trigger.required)
        return (FT_ERR_SUCCESS);
    int32_t status = action(context, tick);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!trigger.interval || trigger.interval > UINT64_MAX - tick)
        trigger.exhausted = FT_TRUE;
    else
        trigger.earliest = tick + trigger.interval;
    fired = FT_TRUE;
    return (FT_ERR_SUCCESS);
}
