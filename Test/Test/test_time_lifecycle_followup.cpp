#include "../test_internal.hpp"
#include "../../Modules/Time/time_fps.hpp"
#include "../../Modules/Time/time_timer.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <chrono>

static time_fps *g_time_fps_lifecycle_target = ft_nullptr;
static time_timer *g_time_timer_lifecycle_target = ft_nullptr;

static void time_fps_get_destroyed(void)
{
    (void)g_time_fps_lifecycle_target->get_frames_per_second();
    return ;
}

static void time_fps_set_uninitialised(void)
{
    (void)g_time_fps_lifecycle_target->set_frames_per_second(60);
    return ;
}

static void time_fps_sleep_destroyed(void)
{
    g_time_fps_lifecycle_target->sleep_to_next_frame();
    return ;
}

static void time_fps_enable_uninitialised(void)
{
    (void)g_time_fps_lifecycle_target->enable_thread_safety();
    return ;
}

static void time_fps_enable_destroyed(void)
{
    (void)g_time_fps_lifecycle_target->enable_thread_safety();
    return ;
}

static void time_timer_disable_inactive(void)
{
    (void)g_time_timer_lifecycle_target->disable_thread_safety();
    return ;
}

static void time_timer_is_thread_safe_inactive(void)
{
    (void)g_time_timer_lifecycle_target->is_thread_safe();
    return ;
}

static int32_t time_fps_expect_abort(time_fps &limiter,
    void (*operation)(void))
{
    int32_t abort_result;

    g_time_fps_lifecycle_target = &limiter;
    abort_result = test_expect_sigabrt_signal(operation);
    g_time_fps_lifecycle_target = ft_nullptr;
    return (abort_result);
}

static int32_t time_timer_expect_abort(time_timer &timer,
    void (*operation)(void))
{
    int32_t abort_result;

    g_time_timer_lifecycle_target = &timer;
    abort_result = test_expect_sigabrt_signal(operation);
    g_time_timer_lifecycle_target = ft_nullptr;
    return (abort_result);
}

static void time_fps_disable_inactive(void)
{
    (void)g_time_fps_lifecycle_target->disable_thread_safety();
    return ;
}

static void time_fps_query_thread_safety_inactive(void)
{
    (void)g_time_fps_lifecycle_target->is_thread_safe();
    return ;
}

FT_TEST(test_time_timer_copy_initializes_fresh_destination_from_live_source)
{
    time_timer source;
    time_timer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source._duration_ms = 480;
    source._running = FT_TRUE;
    source._start_time = std::chrono::steady_clock::time_point()
        + std::chrono::milliseconds(1234);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(source._duration_ms, destination._duration_ms);
    FT_ASSERT_EQ(source._running, destination._running);
    FT_ASSERT_EQ(source._start_time, destination._start_time);
    return (1);
}

FT_TEST(test_time_timer_copy_reinitializes_destroyed_destination_from_live_source)
{
    time_timer source;
    time_timer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source._duration_ms = 720;
    source._running = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(source._duration_ms, destination._duration_ms);
    FT_ASSERT_EQ(source._running, destination._running);
    return (1);
}

FT_TEST(test_time_timer_copy_from_destroyed_source_destroys_live_destination)
{
    time_timer source;
    time_timer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

FT_TEST(test_time_timer_move_transfers_live_source_into_fresh_destination)
{
    time_timer source;
    time_timer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source._duration_ms = 900;
    source._running = FT_TRUE;
    source._start_time = std::chrono::steady_clock::time_point()
        + std::chrono::milliseconds(2345);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(900, destination._duration_ms);
    FT_ASSERT_EQ(FT_TRUE, destination._running);
    FT_ASSERT_EQ(0, source._duration_ms);
    FT_ASSERT_EQ(FT_FALSE, source._running);
    return (1);
}

FT_TEST(test_time_timer_move_replaces_live_destination_with_live_source)
{
    time_timer source;
    time_timer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source._duration_ms = 321;
    source._running = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    destination._duration_ms = 654;
    destination._running = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(321, destination._duration_ms);
    FT_ASSERT_EQ(FT_TRUE, destination._running);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_time_timer_move_from_destroyed_source_destroys_live_destination)
{
    time_timer source;
    time_timer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

FT_TEST(test_time_timer_rvalue_initialize_transfers_live_source)
{
    time_timer source;
    time_timer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source._duration_ms = 111;
    source._running = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(
        static_cast<time_timer &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(111, destination._duration_ms);
    FT_ASSERT_EQ(FT_TRUE, destination._running);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_copy_initializes_fresh_destination_from_live_source)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_frames_per_second(60));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(60, destination.get_frames_per_second());
    return (1);
}

FT_TEST(test_time_fps_copy_reinitializes_destroyed_destination_from_live_source)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_frames_per_second(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(72, destination.get_frames_per_second());
    return (1);
}

FT_TEST(test_time_fps_copy_from_destroyed_source_destroys_fresh_destination)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_copy_from_destroyed_source_destroys_live_destination)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_frames_per_second(48));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_move_transfers_live_source_into_fresh_destination)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_frames_per_second(60));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(60, destination.get_frames_per_second());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_move_from_destroyed_source_destroys_fresh_destination)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_move_from_destroyed_source_destroys_live_destination)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_frames_per_second(30));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_rvalue_initialize_transfers_live_source)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_frames_per_second(90));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(
        static_cast<time_fps &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(90, destination.get_frames_per_second());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_disable_thread_safety_aborts_before_initialization)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, limiter._initialised_state);
    g_time_fps_lifecycle_target = &limiter;
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_disable_inactive));
    g_time_fps_lifecycle_target = ft_nullptr;
    return (1);
}

FT_TEST(test_time_fps_disable_thread_safety_aborts_after_destruction)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    g_time_fps_lifecycle_target = &limiter;
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_disable_inactive));
    g_time_fps_lifecycle_target = ft_nullptr;
    return (1);
}

FT_TEST(test_time_fps_thread_safety_query_aborts_before_initialization)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, limiter._initialised_state);
    g_time_fps_lifecycle_target = &limiter;
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_fps_query_thread_safety_inactive));
    g_time_fps_lifecycle_target = ft_nullptr;
    return (1);
}

FT_TEST(test_time_fps_thread_safety_query_aborts_after_destruction)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    g_time_fps_lifecycle_target = &limiter;
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        time_fps_query_thread_safety_inactive));
    g_time_fps_lifecycle_target = ft_nullptr;
    return (1);
}

FT_TEST(test_time_fps_get_frames_per_second_aborts_after_destruction)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    FT_ASSERT_EQ(1, time_fps_expect_abort(limiter, time_fps_get_destroyed));
    return (1);
}

FT_TEST(test_time_fps_set_frames_per_second_aborts_before_initialization)
{
    time_fps limiter;

    FT_ASSERT_EQ(1, time_fps_expect_abort(limiter,
        time_fps_set_uninitialised));
    return (1);
}

FT_TEST(test_time_fps_sleep_to_next_frame_aborts_after_destruction)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    FT_ASSERT_EQ(1, time_fps_expect_abort(limiter, time_fps_sleep_destroyed));
    return (1);
}

FT_TEST(test_time_fps_enable_thread_safety_aborts_before_initialization)
{
    time_fps limiter;

    FT_ASSERT_EQ(1, time_fps_expect_abort(limiter,
        time_fps_enable_uninitialised));
    return (1);
}

FT_TEST(test_time_fps_enable_thread_safety_aborts_after_destruction)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    FT_ASSERT_EQ(1, time_fps_expect_abort(limiter, time_fps_enable_destroyed));
    return (1);
}

FT_TEST(test_time_timer_disable_thread_safety_aborts_before_initialization)
{
    time_timer timer;

    FT_ASSERT_EQ(1, time_timer_expect_abort(timer,
        time_timer_disable_inactive));
    return (1);
}

FT_TEST(test_time_timer_disable_thread_safety_aborts_after_destruction)
{
    time_timer timer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.destroy());
    FT_ASSERT_EQ(1, time_timer_expect_abort(timer,
        time_timer_disable_inactive));
    return (1);
}

FT_TEST(test_time_timer_is_thread_safe_aborts_before_initialization)
{
    time_timer timer;

    FT_ASSERT_EQ(1, time_timer_expect_abort(timer,
        time_timer_is_thread_safe_inactive));
    return (1);
}

FT_TEST(test_time_timer_is_thread_safe_aborts_after_destruction)
{
    time_timer timer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.destroy());
    FT_ASSERT_EQ(1, time_timer_expect_abort(timer,
        time_timer_is_thread_safe_inactive));
    return (1);
}
