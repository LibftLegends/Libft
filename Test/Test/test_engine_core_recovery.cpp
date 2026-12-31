#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Core/engine.hpp"

static int32_t stop_after_update(ft_engine &engine, void *, uint64_t) noexcept
{
    return (engine.request_stop());
}

static int32_t fail_update(ft_engine &, void *, uint64_t) noexcept
{
    return (FT_ERR_NO_MEMORY);
}

static void moved_step(ft_engine &engine)
{
    ft_engine destination;

    if (engine.initialize({nullptr, stop_after_update, nullptr}, nullptr) == FT_ERR_SUCCESS
        && destination.move(engine) == FT_ERR_SUCCESS)
        (void)engine.step();
    return ;
}

FT_TEST(test_engine_core_moved_step_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(moved_step));
    return (1);
}

static void moved_run(ft_engine &engine)
{
    ft_engine destination;

    if (engine.initialize({nullptr, stop_after_update, nullptr}, nullptr) == FT_ERR_SUCCESS
        && destination.move(engine) == FT_ERR_SUCCESS)
        (void)engine.run();
    return ;
}

FT_TEST(test_engine_core_moved_run_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(moved_run));
    return (1);
}

static void moved_stop(ft_engine &engine)
{
    ft_engine destination;

    if (engine.initialize({nullptr, stop_after_update, nullptr}, nullptr) == FT_ERR_SUCCESS
        && destination.move(engine) == FT_ERR_SUCCESS)
        (void)engine.request_stop();
    return ;
}

FT_TEST(test_engine_core_moved_stop_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(moved_stop));
    return (1);
}

static void moved_stopped(ft_engine &engine)
{
    ft_engine destination;

    if (engine.initialize({nullptr, stop_after_update, nullptr}, nullptr) == FT_ERR_SUCCESS
        && destination.move(engine) == FT_ERR_SUCCESS)
        (void)engine.is_stopped();
    return ;
}

FT_TEST(test_engine_core_moved_stopped_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(moved_stopped));
    return (1);
}

static void moved_steps(ft_engine &engine)
{
    ft_engine destination;

    if (engine.initialize({nullptr, stop_after_update, nullptr}, nullptr) == FT_ERR_SUCCESS
        && destination.move(engine) == FT_ERR_SUCCESS)
        (void)engine.completed_steps();
    return ;
}

FT_TEST(test_engine_core_moved_steps_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(moved_steps));
    return (1);
}

static void rejected_run(ft_engine &engine)
{
    if (engine.initialize({}, nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)engine.run();
    return ;
}

FT_TEST(test_engine_core_rejected_run_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(rejected_run));
    return (1);
}

static void rejected_bounded(ft_engine &engine)
{
    if (engine.initialize({}, nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)engine.run(1U);
    return ;
}

FT_TEST(test_engine_core_rejected_bounded_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(rejected_bounded));
    return (1);
}

static void rejected_stop(ft_engine &engine)
{
    if (engine.initialize({}, nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)engine.request_stop();
    return ;
}

FT_TEST(test_engine_core_rejected_stop_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(rejected_stop));
    return (1);
}

static void rejected_stopped(ft_engine &engine)
{
    if (engine.initialize({}, nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)engine.is_stopped();
    return ;
}

FT_TEST(test_engine_core_rejected_stopped_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(rejected_stopped));
    return (1);
}

static void rejected_steps(ft_engine &engine)
{
    if (engine.initialize({}, nullptr) == FT_ERR_INVALID_ARGUMENT)
        (void)engine.completed_steps();
    return ;
}

FT_TEST(test_engine_core_rejected_steps_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_engine>(rejected_steps));
    return (1);
}

FT_TEST(test_engine_core_destroy_repeated_in_all_nonlive_states)
{
    ft_engine engine;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, engine._initialised_state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, engine.initialize({}, &engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    FT_ASSERT(engine._context == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({nullptr, stop_after_update, nullptr}, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run());
    FT_ASSERT_EQ(1U, engine.completed_steps());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    FT_ASSERT(engine._callbacks.update == nullptr);
    FT_ASSERT_EQ(0U, engine._completed_steps);
    return (1);
}

FT_TEST(test_engine_core_self_move_preserves_failure_until_destroy)
{
    ft_engine engine;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({nullptr, fail_update, nullptr}, &engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.move(engine));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, engine.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.request_stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.move(engine));
    FT_ASSERT(engine._context == &engine);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, engine.run(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, engine.run());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, engine.step());
    FT_ASSERT_EQ(0U, engine.completed_steps());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.move(engine));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, engine._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({nullptr, stop_after_update, nullptr}, nullptr));
    FT_ASSERT_EQ(FT_FALSE, engine.is_stopped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(1U));
    FT_ASSERT_EQ(1U, engine.completed_steps());
    return (1);
}
