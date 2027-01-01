#include "world_inspector.hpp"

int32_t inspect_world(const ft_region_pool &pool, const ft_actor_set &actors,
    ft_world_report &report) noexcept
{
    if (!pool.slots || !pool.capacity || (!actors.actors && actors.count))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_world_report next{};
    ft_size_t index = 0;
    while (index < pool.capacity)
    {
        const ft_region_slot &slot = pool.slots[index++];
        uint32_t phase = slot.phase.load();
        if (phase == FT_REGION_RESIDENT)
        {
            next.resident++;
            if (slot.dirty)
                next.dirty++;
        }
        else if (phase != FT_REGION_EMPTY)
            next.pending++;
    }
    index = 0;
    next.actors = actors.count;
    while (index < actors.count)
    {
        const ft_world_actor &actor = actors.actors[index++];
        if (!actor.active)
            continue;
        next.active++;
        ft_size_t slot = 0;
        if (stream_find(pool, actor.region, slot) != FT_ERR_SUCCESS)
            next.detached++;
    }
    report = next;
    return (FT_ERR_SUCCESS);
}
