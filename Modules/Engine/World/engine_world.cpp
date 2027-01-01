#include "world.hpp"

static int32_t world_reconcile(ft_world_runtime &world, const ft_region_window *target,
    ft_size_t transfers, ft_bool &complete) noexcept
{
    complete = FT_FALSE;
    int32_t status = stream_validate_target(world.regions, target);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = actor_sync(world.actors, world.regions, target, world.journal, FT_FALSE);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_bool settled = FT_FALSE;
    status = stream_step(world.regions, target, transfers, settled);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (target)
        status = actor_sync(world.actors, world.regions, target, world.journal, FT_TRUE);
    if (status == FT_ERR_SUCCESS)
        complete = settled;
    return (status);
}

int32_t world_step(ft_world_runtime &world, const ft_region_key &focus,
    const ft_region_key &velocity, uint32_t steps, ft_size_t transfers,
    ft_size_t jobs, ft_bool &complete) noexcept
{
    if (world.updating)
        return (FT_ERR_INVALID_OPERATION);
    complete = FT_FALSE;
    if (!world.tasks.tasks || !world.tasks.capacity || world.tasks.dispatching)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_world_clock next = world.clock;
    int32_t status = world_advance(next, steps);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_region_window target{};
    status = partition_window(world.grid, focus, velocity, target);
    if (status != FT_ERR_SUCCESS)
        return (status);
    world.updating = FT_TRUE;
    status = world_reconcile(world, &target, transfers, complete);
    if (status == FT_ERR_SUCCESS)
        status = schedule_run(world.tasks, next.ticks, jobs);
    if (status == FT_ERR_SUCCESS)
        world.clock = next;
    else
        complete = FT_FALSE;
    world.updating = FT_FALSE;
    return (status);
}

int32_t world_drain(ft_world_runtime &world, ft_size_t transfers,
    ft_bool &complete) noexcept
{
    if (world.updating)
        return (FT_ERR_INVALID_OPERATION);
    world.updating = FT_TRUE;
    int32_t status = world_reconcile(world, nullptr, transfers, complete);
    world.updating = FT_FALSE;
    return (status);
}
