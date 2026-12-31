#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

static int32_t count_tick(void *context, const ft_simulation_tick &) noexcept
{
    uint64_t *count = static_cast<uint64_t *>(context);

    (*count)++;
    return (FT_ERR_SUCCESS);
}

static int32_t start_simulation(ft_simulation &simulation, uint64_t &count)
{
    ft_simulation_callbacks callbacks = {};

    callbacks.update = count_tick;
    return (simulation.initialize({60U, 17U, 3U}, callbacks, &count));
}

FT_TEST(test_engine_simulation_destroy_fresh_and_repeated)
{
    ft_simulation simulation;
    uint64_t count = 0U;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, simulation._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(simulation, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, simulation._initialised_state);
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_engine_simulation_failed_initialization_retries_cleanly)
{
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    uint64_t count = 0U;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.initialize({60U, 0U, 0U},
        callbacks, &count));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, simulation._initialised_state);
    callbacks.update = count_tick;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.initialize({0U, 0U, 0U},
        callbacks, &count));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, simulation.initialize({1000000001U, 0U, 0U},
        callbacks, &count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.initialize({1U, 0U, 0U}, callbacks, &count));
    callbacks.update = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_restart_clears_pause_inputs_and_backlog)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    uint64_t first = 0U;
    uint64_t second = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(simulation, first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(1000000001U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.submit({1U, 2U, 4U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(simulation, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(0U, snapshot.next.index);
    FT_ASSERT_EQ(0U, snapshot.next.actions.held);
    FT_ASSERT_EQ(0U, snapshot.next.actions.pressed);
    FT_ASSERT_EQ(0U, snapshot.next.actions.released);
    FT_ASSERT_EQ(0U, snapshot.pending_ticks);
    FT_ASSERT_EQ(0U, snapshot.fraction);
    FT_ASSERT_EQ(FT_FALSE, snapshot.paused);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(2U, first);
    FT_ASSERT_EQ(1U, second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_move_into_live_destination_preserves_clock_and_actions)
{
    ft_simulation source;
    ft_simulation destination;
    ft_simulation_snapshot snapshot = {};
    uint64_t first = 0U;
    uint64_t previous = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(source, first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(destination, previous));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.advance(1000000001U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.submit({1U, 2U, 4U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.capture(snapshot));
    FT_ASSERT_EQ(2U, snapshot.next.index);
    FT_ASSERT_EQ(1U, snapshot.next.actions.held);
    FT_ASSERT_EQ(2U, snapshot.next.actions.pressed);
    FT_ASSERT_EQ(4U, snapshot.next.actions.released);
    FT_ASSERT_EQ(58U, snapshot.pending_ticks);
    FT_ASSERT_EQ(60U, snapshot.fraction);
    FT_ASSERT_EQ(FT_TRUE, snapshot.paused);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
    FT_ASSERT_EQ(3U, first);
    FT_ASSERT_EQ(0U, previous);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(source, previous));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.step());
    FT_ASSERT_EQ(1U, previous);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_move_fresh_destination_then_move_back)
{
    ft_simulation source;
    ft_simulation destination;
    uint64_t count = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(source, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.step());
    FT_ASSERT_EQ(2U, source.completed_ticks());
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_destroyed_source_propagates_and_can_restart)
{
    ft_simulation source;
    ft_simulation destination;
    uint64_t count = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(source, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(destination, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(destination, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_engine_simulation_implicit_teardown_never_calls_game)
{
    uint64_t count = 0U;

    {
        ft_simulation simulation;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(simulation, count));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(1000000000U, 0U));
    }
    FT_ASSERT_EQ(0U, count);
    return (1);
}

static void submit_fresh(ft_simulation &simulation)
{
    (void)simulation.submit({});
    return ;
}

FT_TEST(test_engine_simulation_submit_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        submit_fresh));
    return (1);
}

static void set_paused_fresh(ft_simulation &simulation)
{
    (void)simulation.set_paused(FT_TRUE);
    return ;
}

FT_TEST(test_engine_simulation_set_paused_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        set_paused_fresh));
    return (1);
}

static void advance_fresh(ft_simulation &simulation)
{
    (void)simulation.advance(0U, 0U);
    return ;
}

FT_TEST(test_engine_simulation_advance_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        advance_fresh));
    return (1);
}

static void step_fresh(ft_simulation &simulation)
{
    (void)simulation.step();
    return ;
}

FT_TEST(test_engine_simulation_step_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        step_fresh));
    return (1);
}

static void completed_ticks_fresh(ft_simulation &simulation)
{
    (void)simulation.completed_ticks();
    return ;
}

FT_TEST(test_engine_simulation_completed_ticks_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        completed_ticks_fresh));
    return (1);
}

static void capture_fresh(ft_simulation &simulation)
{
    ft_simulation_snapshot snapshot = {};
    (void)simulation.capture(snapshot);
    return ;
}

FT_TEST(test_engine_simulation_capture_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        capture_fresh));
    return (1);
}

static void restore_fresh(ft_simulation &simulation)
{
    (void)simulation.restore({});
    return ;
}

FT_TEST(test_engine_simulation_restore_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        restore_fresh));
    return (1);
}

static void replay_fresh(ft_simulation &simulation)
{
    ft_simulation_difference difference = {};
    (void)simulation.replay({}, difference);
    return ;
}

FT_TEST(test_engine_simulation_replay_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        replay_fresh));
    return (1);
}

static void submit_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.submit({});
    return ;
}

FT_TEST(test_engine_simulation_submit_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        submit_destroyed));
    return (1);
}

static void set_paused_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.set_paused(FT_TRUE);
    return ;
}

FT_TEST(test_engine_simulation_set_paused_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        set_paused_destroyed));
    return (1);
}

static void advance_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.advance(0U, 0U);
    return ;
}

FT_TEST(test_engine_simulation_advance_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        advance_destroyed));
    return (1);
}

static void step_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.step();
    return ;
}

FT_TEST(test_engine_simulation_step_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        step_destroyed));
    return (1);
}

static void completed_ticks_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.completed_ticks();
    return ;
}

FT_TEST(test_engine_simulation_completed_ticks_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        completed_ticks_destroyed));
    return (1);
}

static void capture_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;
    ft_simulation_snapshot snapshot = {};

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.capture(snapshot);
    return ;
}

FT_TEST(test_engine_simulation_capture_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        capture_destroyed));
    return (1);
}

static void restore_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.restore({});
    return ;
}

FT_TEST(test_engine_simulation_restore_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        restore_destroyed));
    return (1);
}

static void replay_destroyed(ft_simulation &simulation)
{
    uint64_t count = 0U;
    ft_simulation_difference difference = {};

    if (start_simulation(simulation, count) != FT_ERR_SUCCESS
        || simulation.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)simulation.replay({}, difference);
    return ;
}

FT_TEST(test_engine_simulation_replay_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        replay_destroyed));
    return (1);
}

static void initialize_twice(ft_simulation &simulation)
{
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS)
        (void)start_simulation(simulation, count);
    return ;
}

FT_TEST(test_engine_simulation_initialize_twice_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        initialize_twice));
    return (1);
}

static void move_fresh_source(ft_simulation &simulation)
{
    ft_simulation source;

    (void)simulation.move(source);
    return ;
}

FT_TEST(test_engine_simulation_move_fresh_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        move_fresh_source));
    return (1);
}

static void move_fresh_self(ft_simulation &simulation)
{
    (void)simulation.move(simulation);
    return ;
}

FT_TEST(test_engine_simulation_move_fresh_self_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        move_fresh_self));
    return (1);
}

static void step_failed_initialization(ft_simulation &simulation)
{
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.step();
    return ;
}

FT_TEST(test_engine_simulation_step_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        step_failed_initialization));
    return (1);
}

static void step_moved_source(ft_simulation &simulation)
{
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.step();
    return ;
}

FT_TEST(test_engine_simulation_step_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        step_moved_source));
    return (1);
}

static void submit_failed_initialization(ft_simulation &simulation)
{
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.submit({});
    return ;
}

FT_TEST(test_engine_simulation_submit_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        submit_failed_initialization));
    return (1);
}

static void set_paused_failed_initialization(ft_simulation &simulation)
{
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.set_paused(FT_FALSE);
    return ;
}

FT_TEST(test_engine_simulation_set_paused_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        set_paused_failed_initialization));
    return (1);
}

static void advance_failed_initialization(ft_simulation &simulation)
{
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.advance(0U, 1U);
    return ;
}

FT_TEST(test_engine_simulation_advance_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        advance_failed_initialization));
    return (1);
}

static void completed_ticks_failed_initialization(ft_simulation &simulation)
{
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.completed_ticks();
    return ;
}

FT_TEST(test_engine_simulation_completed_ticks_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        completed_ticks_failed_initialization));
    return (1);
}

static void capture_failed_initialization(ft_simulation &simulation)
{
    ft_simulation_snapshot output = {};
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.capture(output);
    return ;
}

FT_TEST(test_engine_simulation_capture_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        capture_failed_initialization));
    return (1);
}

static void restore_failed_initialization(ft_simulation &simulation)
{
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.restore({});
    return ;
}

FT_TEST(test_engine_simulation_restore_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        restore_failed_initialization));
    return (1);
}

static void replay_failed_initialization(ft_simulation &simulation)
{
    ft_simulation_difference difference = {};
    if (simulation.initialize({}, {}, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)simulation.replay({}, difference);
    return ;
}

FT_TEST(test_engine_simulation_replay_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        replay_failed_initialization));
    return (1);
}

static void submit_moved_source(ft_simulation &simulation)
{
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.submit({});
    return ;
}

FT_TEST(test_engine_simulation_submit_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        submit_moved_source));
    return (1);
}

static void set_paused_moved_source(ft_simulation &simulation)
{
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.set_paused(FT_FALSE);
    return ;
}

FT_TEST(test_engine_simulation_set_paused_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        set_paused_moved_source));
    return (1);
}

static void advance_moved_source(ft_simulation &simulation)
{
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.advance(0U, 1U);
    return ;
}

FT_TEST(test_engine_simulation_advance_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        advance_moved_source));
    return (1);
}

static void completed_ticks_moved_source(ft_simulation &simulation)
{
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.completed_ticks();
    return ;
}

FT_TEST(test_engine_simulation_completed_ticks_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        completed_ticks_moved_source));
    return (1);
}

static void capture_moved_source(ft_simulation &simulation)
{
    ft_simulation_snapshot output = {};
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.capture(output);
    return ;
}

FT_TEST(test_engine_simulation_capture_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        capture_moved_source));
    return (1);
}

static void restore_moved_source(ft_simulation &simulation)
{
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.restore({});
    return ;
}

FT_TEST(test_engine_simulation_restore_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        restore_moved_source));
    return (1);
}

static void replay_moved_source(ft_simulation &simulation)
{
    ft_simulation_difference difference = {};
    ft_simulation destination;
    uint64_t count = 0U;

    if (start_simulation(simulation, count) == FT_ERR_SUCCESS
        && destination.move(simulation) == FT_ERR_SUCCESS)
        (void)simulation.replay({}, difference);
    return ;
}

FT_TEST(test_engine_simulation_replay_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_simulation>(
        replay_moved_source));
    return (1);
}

FT_TEST(test_engine_simulation_restore_paused_at_last_due_tick)
{
    ft_simulation simulation;
    ft_simulation_snapshot snapshot = {};
    uint64_t count = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, start_simulation(simulation, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    snapshot.next.index = UINT64_MAX - 1U;
    snapshot.pending_ticks = 1U;
    snapshot.fraction = FT_SIMULATION_SECOND - 1U;
    snapshot.paused = FT_TRUE;
    snapshot.next.actions = {7U, 6U, 8U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.restore(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.move(simulation));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.advance(UINT64_MAX, 1U));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.step());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, simulation.step());
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simulation.capture(snapshot));
    FT_ASSERT_EQ(UINT64_MAX, snapshot.next.index);
    FT_ASSERT_EQ(0U, snapshot.pending_ticks);
    FT_ASSERT_EQ(FT_SIMULATION_SECOND - 1U, snapshot.fraction);
    FT_ASSERT_EQ(FT_TRUE, snapshot.paused);
    FT_ASSERT_EQ(7U, snapshot.next.actions.held);
    FT_ASSERT_EQ(0U, snapshot.next.actions.pressed);
    FT_ASSERT_EQ(0U, snapshot.next.actions.released);
    return (1);
}
