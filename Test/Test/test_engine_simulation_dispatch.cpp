#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

struct phase_probe
{
    uint32_t order;
    uint32_t failure;
    uint32_t records;
};

static int32_t visit_phase(void *context, uint32_t phase) noexcept
{
    phase_probe *probe = static_cast<phase_probe *>(context);

    probe->order = probe->order * 10U + phase;
    if (probe->failure == phase)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static int32_t visit_input(void *context, const ft_simulation_tick &) noexcept
{
    return (visit_phase(context, 1U));
}

static int32_t visit_update(void *context, const ft_simulation_tick &) noexcept
{
    return (visit_phase(context, 2U));
}

static int32_t visit_physics(void *context, const ft_simulation_tick &) noexcept
{
    return (visit_phase(context, 3U));
}

static int32_t visit_events(void *context, const ft_simulation_tick &) noexcept
{
    return (visit_phase(context, 4U));
}

static int32_t visit_commit(void *context, const ft_simulation_tick &) noexcept
{
    return (visit_phase(context, 5U));
}

static void visit_record(void *context, const ft_simulation_record &) noexcept
{
    phase_probe *probe = static_cast<phase_probe *>(context);

    probe->records++;
    return ;
}

static const ft_simulation_callbacks ordered_phases = {
    visit_input, visit_update, visit_physics, visit_events, visit_commit,
    ft_nullptr, visit_record
};

static int32_t check_failed_phase(uint32_t phase, uint32_t expected_order)
{
    ft_simulation simulation;
    ft_simulation replacement;
    ft_simulation_snapshot snapshot = {};
    ft_simulation_snapshot invalid = {};
    ft_simulation_difference difference = {};
    phase_probe probe = {};

    probe.failure = phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({10U, 1U, 2U},
        ordered_phases, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(FT_ERR_IO, simulation.advance(1000000000U, 10U));
    FT_ASSERT_EQ(0U, simulation.completed_ticks());
    FT_ASSERT_EQ(expected_order, probe.order);
    FT_ASSERT_EQ(0U, probe.records);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.move(simulation));
    FT_ASSERT_EQ(FT_ERR_IO, replacement.submit({}));
    FT_ASSERT_EQ(FT_ERR_IO, replacement.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_IO, replacement.advance(0U, 1U));
    FT_ASSERT_EQ(FT_ERR_IO, replacement.replay({}, difference));
    FT_ASSERT_EQ(FT_ERR_IO, replacement.capture(invalid));
    FT_ASSERT_EQ(0U, invalid.version);
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, replacement.restore(invalid));
    FT_ASSERT_EQ(FT_ERR_IO, replacement.step());
    FT_ASSERT_EQ(expected_order, probe.order);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.restore(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.step());
    FT_ASSERT_EQ(12345U, probe.order);
    FT_ASSERT_EQ(1U, probe.records);
    FT_ASSERT_EQ(1U, replacement.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.destroy());
    probe = {};
    probe.failure = phase;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({10U, 1U, 2U},
        ordered_phases, &probe));
    FT_ASSERT_EQ(FT_ERR_IO, simulation.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({20U, 2U, 3U},
        ordered_phases, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(50000000U, 1U));
    FT_ASSERT_EQ(1U, simulation.completed_ticks());
    FT_ASSERT_EQ(12345U, probe.order);
    FT_ASSERT_EQ(1U, probe.records);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_input_failure_stops_dispatch_and_survives_move)
{
    return (check_failed_phase(1U, 1U));
}

FT_TEST(test_engine_simulation_update_failure_stops_dispatch_and_survives_move)
{
    return (check_failed_phase(2U, 12U));
}

FT_TEST(test_engine_simulation_physics_failure_stops_dispatch_and_survives_move)
{
    return (check_failed_phase(3U, 123U));
}

FT_TEST(test_engine_simulation_events_failure_stops_dispatch_and_survives_move)
{
    return (check_failed_phase(4U, 1234U));
}

FT_TEST(test_engine_simulation_commit_failure_stops_dispatch_and_survives_move)
{
    return (check_failed_phase(5U, 12345U));
}

struct recursive_probe
{
    ft_simulation *active;
    ft_simulation *other;
    int32_t record_status;
};

static int32_t reenter_simulation(void *context, const ft_simulation_tick &tick) noexcept
{
    recursive_probe *probe = static_cast<recursive_probe *>(context);
    ft_simulation &active = *probe->active;
    ft_simulation_snapshot snapshot = {};
    ft_simulation_difference difference = {};

    if (active.completed_ticks() != tick.index
        || active.step() != FT_ERR_INVALID_STATE
        || active.advance(0U, 0U) != FT_ERR_INVALID_STATE
        || active.capture(snapshot) != FT_ERR_INVALID_STATE
        || active.restore(snapshot) != FT_ERR_INVALID_STATE
        || active.replay({}, difference) != FT_ERR_INVALID_STATE
        || active.submit({}) != FT_ERR_INVALID_STATE
        || active.set_paused(FT_TRUE) != FT_ERR_INVALID_STATE
        || active.destroy() != FT_ERR_INVALID_STATE
        || active.move(*probe->other) != FT_ERR_INVALID_STATE
        || probe->other->move(active) != FT_ERR_INVALID_STATE)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

static void record_reentry(void *context, const ft_simulation_record &) noexcept
{
    recursive_probe *probe = static_cast<recursive_probe *>(context);

    probe->record_status = probe->active->destroy();
    return ;
}

FT_TEST(test_engine_simulation_reentry_blocked_through_record_callback)
{
    ft_simulation active;
    ft_simulation other;
    phase_probe untouched = {};
    recursive_probe probe = {&active, &other, FT_ERR_SUCCESS};
    ft_simulation_callbacks callbacks = {};

    callbacks.update = reenter_simulation;
    callbacks.record = record_reentry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize({20U, 3U, 4U},
        ordered_phases, &untouched));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.initialize({20U, 3U, 4U}, callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.advance(100000000U, 2U));
    FT_ASSERT_EQ(2U, active.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.record_status);
    FT_ASSERT_EQ(0U, other.completed_ticks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.step());
    FT_ASSERT_EQ(12345U, untouched.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, active.destroy());
    return (1);
}
