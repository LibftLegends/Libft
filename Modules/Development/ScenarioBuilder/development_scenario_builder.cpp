#include "scenario_builder.hpp"

int32_t scenario_hold(ft_scenario_builder &builder, uint32_t action,
    uint64_t first, uint64_t duration) noexcept
{
    if (!builder.actions || builder.count > builder.capacity || !duration || action >= 64
        || first >= builder.ticks || duration > builder.ticks - first)
        return (FT_ERR_INVALID_ARGUMENT);
    uint64_t end = first + duration;
    ft_size_t needed = 1;
    if (end < builder.ticks)
        needed++;
    if (needed > builder.capacity - builder.count)
        return (FT_ERR_FULL);
    ft_size_t index = 0;
    ft_bool held = FT_FALSE;
    while (index < builder.count)
    {
        const ft_scenario_action &edge = builder.actions[index++];
        if (edge.action_id == action)
        {
            if (edge.tick <= first)
                held = edge.pressed;
            else if (edge.tick < end)
                return (FT_ERR_ALREADY_EXISTS);
        }
    }
    if (held)
        return (FT_ERR_ALREADY_EXISTS);
    ft_scenario_action edges[2] = {{first,action,FT_TRUE},{end,action,FT_FALSE}};
    while (needed)
    {
        ft_scenario_action edge = edges[--needed];
        index = builder.count++;
        while (index && (builder.actions[index - 1].tick > edge.tick
            || (builder.actions[index - 1].tick == edge.tick && !edge.pressed)))
        {
            builder.actions[index] = builder.actions[index - 1];
            index--;
        }
        builder.actions[index] = edge;
    }
    return (FT_ERR_SUCCESS);
}
