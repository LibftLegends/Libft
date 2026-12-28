#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Core/engine.hpp"

struct core_state
{
    uint64_t updates;
    int32_t result;
};

static int32_t count_updates(ft_engine &, void *context, uint64_t tick) noexcept
{
    core_state *state = static_cast<core_state *>(context);

    if (tick != state->updates)
        return (FT_ERR_OUT_OF_RANGE);
    if (state->result == FT_ERR_SUCCESS)
        state->updates++;
    return (state->result);
}

static const ft_engine_callbacks core_callbacks = {ft_nullptr, count_updates, ft_nullptr};

static void destroyed_run(ft_engine &engine)
{
    core_state state = {};

    if (engine.initialize(core_callbacks, &state) == FT_ERR_SUCCESS
        && engine.destroy() == FT_ERR_SUCCESS)
        (void)engine.run();
    return ;
}

FT_TEST(test_engine_core_run_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(
        destroyed_run));
    return (1);
}

static void destroyed_run_bounded(ft_engine &engine)
{
    core_state state = {};

    if (engine.initialize(core_callbacks, &state) == FT_ERR_SUCCESS
        && engine.destroy() == FT_ERR_SUCCESS)
        (void)engine.run(0U);
    return ;
}

FT_TEST(test_engine_core_run_bounded_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(
        destroyed_run_bounded));
    return (1);
}

static void destroyed_request_stop(ft_engine &engine)
{
    core_state state = {};

    if (engine.initialize(core_callbacks, &state) == FT_ERR_SUCCESS
        && engine.destroy() == FT_ERR_SUCCESS)
        (void)engine.request_stop();
    return ;
}

FT_TEST(test_engine_core_request_stop_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(
        destroyed_request_stop));
    return (1);
}

static void destroyed_completed_steps(ft_engine &engine)
{
    core_state state = {};

    if (engine.initialize(core_callbacks, &state) == FT_ERR_SUCCESS
        && engine.destroy() == FT_ERR_SUCCESS)
        (void)engine.completed_steps();
    return ;
}

FT_TEST(test_engine_core_completed_steps_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(
        destroyed_completed_steps));
    return (1);
}

static void destroyed_is_stopped(ft_engine &engine)
{
    core_state state = {};

    if (engine.initialize(core_callbacks, &state) == FT_ERR_SUCCESS
        && engine.destroy() == FT_ERR_SUCCESS)
        (void)engine.is_stopped();
    return ;
}

FT_TEST(test_engine_core_is_stopped_after_destroy_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(
        destroyed_is_stopped));
    return (1);
}

static void fresh_bounded_run(ft_engine &engine)
{
    (void)engine.run(0U);
    return ;
}

FT_TEST(test_engine_core_zero_budget_still_requires_initialization)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(
        fresh_bounded_run));
    return (1);
}

static void failed_step(ft_engine &engine)
{
    ft_engine_callbacks missing = {};

    if (engine.initialize(missing, ft_nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)engine.step();
    return ;
}

FT_TEST(test_engine_core_step_after_failed_initialization_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(failed_step));
    return (1);
}

static void moved_run(ft_engine &engine)
{
    ft_engine destination;
    core_state state = {};

    if (engine.initialize(core_callbacks, &state) == FT_ERR_SUCCESS
        && destination.move(engine) == FT_ERR_SUCCESS)
        (void)engine.run(1U);
    return ;
}

FT_TEST(test_engine_core_run_on_moved_source_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(moved_run));
    return (1);
}

static void fresh_self_move(ft_engine &engine)
{
    (void)engine.move(engine);
    return ;
}

FT_TEST(test_engine_core_self_move_checks_source_before_identity)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(fresh_self_move));
    return (1);
}

FT_TEST(test_engine_core_move_into_fresh_then_reinitialize_source)
{
    ft_engine source;
    ft_engine destination;
    core_state first = {};
    core_state second = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(core_callbacks, &first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.run(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(core_callbacks, &second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
    FT_ASSERT_EQ(3U, first.updates);
    FT_ASSERT_EQ(1U, second.updates);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

FT_TEST(test_engine_core_move_into_destroyed_preserves_stop)
{
    ft_engine source;
    ft_engine destination;
    core_state state = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(core_callbacks, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(core_callbacks, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_TRUE, destination.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.run(5U));
    FT_ASSERT_EQ(1U, state.updates);
    FT_ASSERT_EQ(1U, destination.completed_steps());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_engine_core_move_preserves_failure_until_restart)
{
    ft_engine source;
    ft_engine destination;
    core_state state = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(core_callbacks, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.step());
    state.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, source.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(destination));
    FT_ASSERT_EQ(FT_ERR_IO, destination.run(0U));
    FT_ASSERT_EQ(FT_ERR_IO, destination.step());
    FT_ASSERT_EQ(1U, destination.completed_steps());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    state = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(core_callbacks, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
    FT_ASSERT_EQ(1U, state.updates);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_engine_core_destroyed_source_propagates_to_fresh_destination)
{
    ft_engine source;
    ft_engine destination;
    ft_engine_callbacks empty = {};
    core_state state = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize(empty, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(core_callbacks, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

static int32_t replace_during_step(ft_engine &engine, void *context, uint64_t) noexcept
{
    ft_engine *other = static_cast<ft_engine *>(context);

    return (engine.move(*other));
}

FT_TEST(test_engine_core_active_destination_rejects_move_without_consuming_source)
{
    ft_engine source;
    ft_engine destination;
    core_state state = {};
    ft_engine_callbacks callbacks = {};

    callbacks.update = replace_during_step;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(core_callbacks, &state));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(callbacks, &source));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, destination.step());
    FT_ASSERT_EQ(0U, destination.completed_steps());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.step());
    FT_ASSERT_EQ(1U, state.updates);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

FT_TEST(test_engine_core_destructor_detaches_borrowed_callbacks)
{
    core_state state = {};
    ft_engine_callbacks callbacks = core_callbacks;

    {
        ft_engine engine;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &state));
        callbacks.update = ft_nullptr;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    }
    FT_ASSERT_EQ(1U, state.updates);
    return (1);
}
