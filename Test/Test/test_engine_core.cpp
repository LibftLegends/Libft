#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Core/engine.hpp"

struct engine_probe
{
    uint64_t order;
    uint64_t stop_tick;
    uint32_t stop_phase;
    uint32_t fail_phase;
};

static int32_t record_phase(ft_engine &engine, void *context,
    uint64_t tick, uint32_t phase) noexcept
{
    engine_probe *probe = static_cast<engine_probe *>(context);
    uint64_t expected = tick;

    if (phase == 3U)
        expected++;
    if (engine.completed_steps() != expected)
        return (FT_ERR_OUT_OF_RANGE);
    probe->order = probe->order * 10U + phase;
    if (phase == probe->fail_phase)
        return (FT_ERR_IO);
    if (phase == probe->stop_phase && tick == probe->stop_tick)
        return (engine.request_stop());
    return (FT_ERR_SUCCESS);
}

static int32_t poll_input(ft_engine &engine, void *context, uint64_t tick) noexcept
{
    return (record_phase(engine, context, tick, 1U));
}

static int32_t update_game(ft_engine &engine, void *context, uint64_t tick) noexcept
{
    return (record_phase(engine, context, tick, 2U));
}

static int32_t present_game(ft_engine &engine, void *context, uint64_t tick) noexcept
{
    return (record_phase(engine, context, tick, 3U));
}

static const ft_engine_callbacks callbacks = {poll_input, update_game, present_game};

FT_TEST(test_engine_core_manual_and_bounded_runs_share_one_sequence)
{
    ft_engine engine;
    engine_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(0U));
    FT_ASSERT_EQ(0U, probe.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(123U, probe.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(2U));
    FT_ASSERT_EQ(123123123U, probe.order);
    FT_ASSERT_EQ(3U, engine.completed_steps());
    FT_ASSERT_EQ(FT_FALSE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_engine_core_headless_run_stops_on_requested_tick)
{
    ft_engine engine;
    engine_probe probe = {0U, 2U, 2U, 0U};
    ft_engine_callbacks headless = {};

    headless.update = update_game;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(headless, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run());
    FT_ASSERT_EQ(3U, engine.completed_steps());
    FT_ASSERT_EQ(FT_TRUE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run());
    FT_ASSERT_EQ(222U, probe.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_engine_core_missing_update_can_retry_and_reuse)
{
    ft_engine engine;
    engine_probe probe = {};
    ft_engine_callbacks empty = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.initialize(empty, &probe));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.request_stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(1U));
    FT_ASSERT_EQ(0U, probe.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_FALSE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(123U, probe.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_engine_core_stop_in_poll_skips_update_and_present)
{
    ft_engine engine;
    engine_probe probe = {0U, 1U, 1U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(5U));
    FT_ASSERT_EQ(1231U, probe.order);
    FT_ASSERT_EQ(1U, engine.completed_steps());
    FT_ASSERT_EQ(FT_TRUE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_engine_core_stop_in_update_presents_committed_step)
{
    ft_engine engine;
    engine_probe probe = {0U, 0U, 2U, 0U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(4U));
    FT_ASSERT_EQ(123U, probe.order);
    FT_ASSERT_EQ(1U, engine.completed_steps());
    FT_ASSERT_EQ(FT_TRUE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

static int32_t check_failure(uint32_t phase, uint64_t order, uint64_t committed)
{
    ft_engine engine;
    engine_probe probe = {0U, 0U, 0U, phase};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_IO, engine.run(3U));
    FT_ASSERT_EQ(FT_TRUE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_IO, engine.step());
    FT_ASSERT_EQ(FT_ERR_IO, engine.run());
    FT_ASSERT_EQ(committed, engine.completed_steps());
    FT_ASSERT_EQ(order, probe.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    probe.fail_phase = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(0U, engine.completed_steps());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_engine_core_poll_failure)
{
    return (check_failure(1U, 1U, 0U));
}

FT_TEST(test_engine_core_update_failure)
{
    return (check_failure(2U, 12U, 0U));
}

FT_TEST(test_engine_core_present_failure_keeps_commit)
{
    return (check_failure(3U, 123U, 1U));
}

static int32_t reenter(ft_engine &engine, void *, uint64_t) noexcept
{
    ft_engine other;

    if (engine.step() != FT_ERR_INVALID_STATE
        || engine.run(1U) != FT_ERR_INVALID_STATE
        || engine.destroy() != FT_ERR_INVALID_STATE
        || other.move(engine) != FT_ERR_INVALID_STATE)
        return (FT_ERR_IO);
    return (engine.request_stop());
}

FT_TEST(test_engine_core_recursive_dispatch_and_teardown_are_rejected)
{
    ft_engine engine;
    ft_engine_callbacks recursive = {};

    recursive.update = reenter;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(recursive, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(2U));
    FT_ASSERT_EQ(1U, engine.completed_steps());
    FT_ASSERT_EQ(FT_TRUE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

FT_TEST(test_engine_core_move_transfers_borrow_and_tick)
{
    ft_engine source;
    ft_engine destination;
    engine_probe probe = {};
    engine_probe previous = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(callbacks, &previous));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
    FT_ASSERT_EQ(2U, destination.completed_steps());
    FT_ASSERT_EQ(123123U, probe.order);
    FT_ASSERT_EQ(0U, previous.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

FT_TEST(test_engine_core_counter_cannot_wrap)
{
    ft_engine engine;
    engine_probe probe = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    engine._completed_steps = UINT64_MAX - 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, engine.run(2U));
    FT_ASSERT_EQ(UINT64_MAX, engine.completed_steps());
    FT_ASSERT_EQ(123U, probe.order);
    FT_ASSERT_EQ(FT_TRUE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_EQ(1U, engine.completed_steps());
    FT_ASSERT_EQ(123U, probe.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}

static void fresh_step(ft_engine &engine)
{
    (void)engine.step();
    return ;
}

FT_TEST(test_engine_core_step_before_initialize_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(fresh_step));
    return (1);
}

static void fresh_run(ft_engine &engine)
{
    (void)engine.run();
    return ;
}

FT_TEST(test_engine_core_run_before_initialize_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(fresh_run));
    return (1);
}

static void fresh_request_stop(ft_engine &engine)
{
    (void)engine.request_stop();
    return ;
}

FT_TEST(test_engine_core_request_stop_before_initialize_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(fresh_request_stop));
    return (1);
}

static void fresh_completed_steps(ft_engine &engine)
{
    (void)engine.completed_steps();
    return ;
}

FT_TEST(test_engine_core_completed_steps_before_initialize_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(fresh_completed_steps));
    return (1);
}

static void fresh_is_stopped(ft_engine &engine)
{
    (void)engine.is_stopped();
    return ;
}

FT_TEST(test_engine_core_is_stopped_before_initialize_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(fresh_is_stopped));
    return (1);
}

static void double_initialize(ft_engine &engine)
{
    engine_probe probe = {};

    if (engine.initialize(callbacks, &probe) == FT_ERR_SUCCESS)
        (void)engine.initialize(callbacks, &probe);
    return ;
}

FT_TEST(test_engine_core_double_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(double_initialize));
    return (1);
}

static void destroyed_step(ft_engine &engine)
{
    engine_probe probe = {};

    if (engine.initialize(callbacks, &probe) == FT_ERR_SUCCESS
        && engine.destroy() == FT_ERR_SUCCESS)
        (void)engine.step();
    return ;
}

FT_TEST(test_engine_core_step_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(destroyed_step));
    return (1);
}

static void fresh_move(ft_engine &engine)
{
    ft_engine source;

    (void)engine.move(source);
    return ;
}

FT_TEST(test_engine_core_fresh_move_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(fresh_move));
    return (1);
}
