#include "spawn.hpp"

int32_t game_despawn(ft_spawn_site &site, uint64_t tick) noexcept
{
    if (!site.live || site.live > site.capacity)
        return (FT_ERR_INVALID_STATE);
    if (site.delay > UINT64_MAX - tick)
        return (FT_ERR_OUT_OF_RANGE);
    if (site.live == site.capacity)
        site.ready = tick + site.delay;
    site.live--;
    return (FT_ERR_SUCCESS);
}

int32_t game_spawn(ft_spawn_site &site, uint64_t tick, ft_spawn_action action,
    void *context) noexcept
{
    if (!action || !site.capacity || site.live > site.capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    if (site.live == site.capacity)
        return (FT_ERR_FULL);
    if (tick < site.ready)
        return (FT_ERR_INVALID_OPERATION);
    if (site.live + 1U < site.capacity && site.delay > UINT64_MAX - tick)
        return (FT_ERR_OUT_OF_RANGE);
    int32_t status = action(context);
    if (status != FT_ERR_SUCCESS)
        return (status);
    site.live++;
    if (site.live < site.capacity)
        site.ready = tick + site.delay;
    return (FT_ERR_SUCCESS);
}
