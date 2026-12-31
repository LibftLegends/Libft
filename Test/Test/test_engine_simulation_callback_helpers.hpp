#ifndef TEST_ENGINE_SIMULATION_CALLBACK_HELPERS_HPP
# define TEST_ENGINE_SIMULATION_CALLBACK_HELPERS_HPP

#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

enum simulation_attempt
{
    TRY_DISPATCH,
    TRY_INPUT,
    TRY_SNAPSHOT,
    TRY_REPLAY,
    TRY_CLEANUP,
    TRY_TRANSFER
};

struct simulation_dispatch_probe
{
    ft_simulation *active;
    ft_simulation *other;
    ft_simulation_snapshot saved;
    ft_simulation_record entry;
    simulation_attempt attempt;
    uint32_t target;
    uint32_t order;
    ft_bool *rejected;
};

static void check_guard(const simulation_dispatch_probe &probe, uint32_t phase) noexcept
{
    ft_simulation_snapshot snapshot = {};
    ft_simulation_difference difference = {};
    int32_t first = FT_ERR_INTERNAL;
    int32_t second = FT_ERR_INVALID_STATE;

    if (phase != probe.target || *probe.rejected != FT_FALSE)
        return ;
    ft_simulation &active = *probe.active;

    // Disarm nested probes so a missing guard fails without recursing forever.
    *probe.rejected = FT_TRUE;
    if (probe.attempt == TRY_DISPATCH)
    {
        first = active.step();
        second = active.advance(1000000000U, 1U);
    }
    else if (probe.attempt == TRY_INPUT)
    {
        first = active.submit({8U, 8U, 8U});
        second = active.set_paused(FT_TRUE);
    }
    else if (probe.attempt == TRY_SNAPSHOT)
    {
        first = active.capture(snapshot);
        second = active.restore(probe.saved);
    }
    else if (probe.attempt == TRY_REPLAY)
        first = active.replay(probe.entry, difference);
    else if (probe.attempt == TRY_CLEANUP)
        first = active.destroy();
    else
    {
        first = active.move(*probe.other);
        second = probe.other->move(active);
    }
    if (first != FT_ERR_INVALID_STATE || second != FT_ERR_INVALID_STATE
        || snapshot.version != 0U)
        *probe.rejected = FT_FALSE;
    return ;
}

static int32_t guard_input(void *context, const ft_simulation_tick &) noexcept
{
    simulation_dispatch_probe *probe = static_cast<simulation_dispatch_probe *>(context);

    probe->order = probe->order * 10U + 1U;
    check_guard(*probe, 1U);
    return (FT_ERR_SUCCESS);
}

static int32_t guard_update(void *context, const ft_simulation_tick &) noexcept
{
    simulation_dispatch_probe *probe = static_cast<simulation_dispatch_probe *>(context);

    probe->order = probe->order * 10U + 2U;
    check_guard(*probe, 2U);
    return (FT_ERR_SUCCESS);
}

static int32_t guard_physics(void *context, const ft_simulation_tick &) noexcept
{
    simulation_dispatch_probe *probe = static_cast<simulation_dispatch_probe *>(context);

    probe->order = probe->order * 10U + 3U;
    check_guard(*probe, 3U);
    return (FT_ERR_SUCCESS);
}

static int32_t guard_events(void *context, const ft_simulation_tick &) noexcept
{
    simulation_dispatch_probe *probe = static_cast<simulation_dispatch_probe *>(context);

    probe->order = probe->order * 10U + 4U;
    check_guard(*probe, 4U);
    return (FT_ERR_SUCCESS);
}

static int32_t guard_commit(void *context, const ft_simulation_tick &) noexcept
{
    simulation_dispatch_probe *probe = static_cast<simulation_dispatch_probe *>(context);

    probe->order = probe->order * 10U + 5U;
    check_guard(*probe, 5U);
    return (FT_ERR_SUCCESS);
}

static uint64_t guard_hash(const void *context) noexcept
{
    const simulation_dispatch_probe *probe = static_cast<const simulation_dispatch_probe *>(context);

    check_guard(*probe, 6U);
    return (probe->order);
}

static void guard_record(void *context, const ft_simulation_record &entry) noexcept
{
    simulation_dispatch_probe *probe = static_cast<simulation_dispatch_probe *>(context);

    probe->order = probe->order * 10U + 7U;
    probe->entry = entry;
    check_guard(*probe, 7U);
    return ;
}

#endif
