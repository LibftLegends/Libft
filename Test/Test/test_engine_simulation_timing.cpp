#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

struct timing_probe
{
    uint64_t ticks;
    uint64_t value;
    uint64_t pressed;
    uint64_t released;
    uint64_t held;
};

static int32_t update_timing(void *context, const ft_simulation_tick &tick) noexcept
{
    timing_probe *probe = static_cast<timing_probe *>(context);

    if (tick.index != probe->ticks)
        return (FT_ERR_INVALID_STATE);
    probe->ticks++;
    probe->value = probe->value * 31U + tick.index + tick.config.seed;
    probe->pressed += tick.actions.pressed;
    probe->released += tick.actions.released;
    probe->held += tick.actions.held;
    return (FT_ERR_SUCCESS);
}

static int32_t initialize_clock(ft_simulation &simulation, timing_probe &probe,
    uint32_t rate)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.update = update_timing;
    return (simulation.initialize({rate, 42U, 1U}, callbacks, &probe));
}

FT_TEST(test_engine_simulation_sixty_hz_exact_boundary)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    timing_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(simulation, probe, 60U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(16666666U, 10U));
    FT_ASSERT_EQ(0U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(1U, 10U));
    FT_ASSERT_EQ(1U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(20U, snapshot.fraction);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(983333333U, 100U));
    FT_ASSERT_EQ(60U, simulation.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(0U, snapshot.fraction);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_uneven_frames_match_continuous_and_manual_runs)
{
    ft_simulation steady;
    ft_simulation uneven;
    ft_simulation manual;
    timing_probe first = {};
    timing_probe second = {};
    timing_probe third = {};
    uint64_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(steady, first, 59U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(uneven, second, 59U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(manual, third, 59U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, steady.advance(1000000000000ULL, 59000U));
    while (index < 1000U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, uneven.advance(17U, 1U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, uneven.advance(333333333U, 2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, uneven.advance(666666650U, 60U));
        index++;
    }
    index = 0U;
    while (index < 59000U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, manual.step());
        index++;
    }
    FT_ASSERT_EQ(59000U, first.ticks);
    FT_ASSERT_EQ(first.ticks, second.ticks);
    FT_ASSERT_EQ(first.ticks, third.ticks);
    FT_ASSERT_EQ(first.value, second.value);
    FT_ASSERT_EQ(first.value, third.value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manual.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, uneven.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, steady.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_budget_caps_work_without_losing_time)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    timing_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(simulation, probe, 10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(1050000000U, 0U));
    FT_ASSERT_EQ(0U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(0U, 3U));
    FT_ASSERT_EQ(3U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(7U, snapshot.pending_ticks);
    FT_ASSERT_EQ(500000000U, snapshot.fraction);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(50000000U, 100U));
    FT_ASSERT_EQ(11U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(0U, UINT64_MAX));
    FT_ASSERT_EQ(11U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_queued_edges_are_consumed_once_during_catch_up)
{
    ft_simulation simulation;
    timing_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(simulation, probe, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({1U, 1U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(1U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({2U, 2U, 1U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(999999999U, 4U));
    FT_ASSERT_EQ(4U, probe.ticks);
    FT_ASSERT_EQ(3U, probe.pressed);
    FT_ASSERT_EQ(1U, probe.released);
    FT_ASSERT_EQ(8U, probe.held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({0U, 0U, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(3U, probe.released);
    FT_ASSERT_EQ(8U, probe.held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_pause_freezes_debt_but_accepts_single_step)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    timing_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(simulation, probe, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(1250000000U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.set_paused(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({4U, 4U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(UINT64_MAX, UINT64_MAX));
    FT_ASSERT_EQ(0U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(4U, probe.pressed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(FT_TRUE, snapshot.paused);
    FT_ASSERT_EQ(1U, snapshot.pending_ticks);
    FT_ASSERT_EQ(500000000U, snapshot.fraction);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.set_paused(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(250000000U, 3U));
    FT_ASSERT_EQ(3U, probe.ticks);
    FT_ASSERT_EQ(4U, probe.pressed);
    FT_ASSERT_EQ(12U, probe.held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_maximum_elapsed_does_not_wrap_or_drop_debt)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    timing_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(simulation, probe, 1000000000U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(UINT64_MAX, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, simulation.advance(1U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(UINT64_MAX - 1U, snapshot.pending_ticks);
    FT_ASSERT_EQ(0U, snapshot.fraction);
    FT_ASSERT_EQ(1U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(0U, 1U));
    FT_ASSERT_EQ(2U, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_tick_index_limit_rejects_before_dispatch)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    timing_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_clock(simulation, probe, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    snapshot.next.index = UINT64_MAX - 1U;
    probe.ticks = snapshot.next.index;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, simulation.step());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, simulation.advance(1000000000U, 0U));
    FT_ASSERT_EQ(UINT64_MAX, simulation.completed_ticks());
    FT_ASSERT_EQ(UINT64_MAX, probe.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}
