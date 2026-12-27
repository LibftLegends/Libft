#include "../test_internal.hpp"
#include "../../Modules/Time/time_fps.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static time_fps g_time_fps_abort_value;
static time_fps g_time_fps_abort_source;

static void time_fps_initialize_twice(void)
{
    (void)g_time_fps_abort_value.initialize();
    return ;
}

static void time_fps_get_frames_uninitialised(void)
{
    (void)g_time_fps_abort_source.get_frames_per_second();
    return ;
}

static void time_fps_set_frames_destroyed(void)
{
    (void)g_time_fps_abort_value.set_frames_per_second(30);
    return ;
}

static void time_fps_sleep_uninitialised(void)
{
    g_time_fps_abort_source.sleep_to_next_frame();
    return ;
}

static void time_fps_initialize_copy_from_uninitialised(void)
{
    (void)g_time_fps_abort_value.initialize(g_time_fps_abort_source);
    return ;
}

static void time_fps_initialize_move_from_uninitialised(void)
{
    (void)g_time_fps_abort_value.initialize(static_cast<time_fps &&>(g_time_fps_abort_source));
    return ;
}

static void time_fps_move_from_uninitialised(void)
{
    (void)g_time_fps_abort_value.move(g_time_fps_abort_source);
    return ;
}

static void time_fps_copy_initialise_uninitialised_self(void)
{
    (void)g_time_fps_abort_source.initialize(g_time_fps_abort_source);
    return ;
}

static void time_fps_move_initialise_uninitialised_self(void)
{
    (void)g_time_fps_abort_source.initialize(static_cast<time_fps &&>(g_time_fps_abort_source));
    return ;
}

static void time_fps_move_uninitialised_self(void)
{
    (void)g_time_fps_abort_source.move(g_time_fps_abort_source);
    return ;
}

FT_TEST(test_time_fps_set_rejects_low_frame_rate)
{
    time_fps limiter;
    int set_result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.set_frames_per_second(30));
    set_result = limiter.set_frames_per_second(10);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, set_result);
    FT_ASSERT_EQ(static_cast<int64_t>(0), limiter.get_frames_per_second());
    return (1);
}

FT_TEST(test_time_fps_set_accepts_valid_frame_rate)
{
    time_fps limiter;
    int64_t fps_before;
    int set_result;
    int64_t fps_after;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.set_frames_per_second(30));
    fps_before = limiter.get_frames_per_second();
    FT_ASSERT_EQ(static_cast<int64_t>(30), fps_before);
    set_result = limiter.set_frames_per_second(48);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, set_result);

    fps_after = limiter.get_frames_per_second();
    FT_ASSERT_EQ(static_cast<int64_t>(48), fps_after);
    return (1);
}

FT_TEST(test_time_fps_destroy_is_idempotent_and_allows_reinitialization)
{
    time_fps limiter;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    // FLC-14
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.set_frames_per_second(50));
    const auto original_time = limiter._last_frame_time;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize(limiter));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, limiter._initialised_state);
    FT_ASSERT_EQ(50, limiter.get_frames_per_second());
    FT_ASSERT(limiter._frame_duration_ms >= 20.0 && limiter._frame_duration_ms <= 20.0);
    FT_ASSERT(limiter._last_frame_time == original_time);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.move(limiter));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, limiter._initialised_state);
    FT_ASSERT_EQ(50, limiter.get_frames_per_second());
    FT_ASSERT(limiter._frame_duration_ms >= 20.0 && limiter._frame_duration_ms <= 20.0);
    FT_ASSERT(limiter._last_frame_time == original_time);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, limiter.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    FT_ASSERT_EQ(ft_nullptr, limiter._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limiter.destroy());
    return (1);
}

FT_TEST(test_time_fps_move_replaces_initialized_destination)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_frames_per_second(60));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_frames_per_second(30));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, destination.is_thread_safe());
    FT_ASSERT_EQ(static_cast<int64_t>(60), destination.get_frames_per_second());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_initialize_copy_replaces_initialized_destination)
{
    time_fps source;
    time_fps destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_frames_per_second(60));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.set_frames_per_second(30));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(static_cast<int64_t>(60), destination.get_frames_per_second());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    return (1);
}

FT_TEST(test_time_fps_initialize_twice_aborts)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.initialize());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_initialize_twice));
    return (1);
}

FT_TEST(test_time_fps_get_frames_uninitialised_aborts)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, g_time_fps_abort_source._initialised_state);
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_get_frames_uninitialised));
    return (1);
}

FT_TEST(test_time_fps_set_frames_destroyed_aborts)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.destroy());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_set_frames_destroyed));
    return (1);
}

FT_TEST(test_time_fps_sleep_uninitialised_aborts)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, g_time_fps_abort_source._initialised_state);
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_sleep_uninitialised));
    return (1);
}

FT_TEST(test_time_fps_initialize_copy_from_uninitialised_aborts)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_source.destroy());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_initialize_copy_from_uninitialised));
    return (1);
}

FT_TEST(test_time_fps_initialize_move_from_uninitialised_aborts)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_source.destroy());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_initialize_move_from_uninitialised));
    return (1);
}

FT_TEST(test_time_fps_move_from_uninitialised_aborts)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_time_fps_abort_source.destroy());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_move_from_uninitialised));
    return (1);
}

FT_TEST(test_time_fps_copy_initialise_uninitialised_self_aborts)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, g_time_fps_abort_source._initialised_state);
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_copy_initialise_uninitialised_self));
    return (1);
}

FT_TEST(test_time_fps_move_initialise_uninitialised_self_aborts)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, g_time_fps_abort_source._initialised_state);
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_move_initialise_uninitialised_self));
    return (1);
}

FT_TEST(test_time_fps_move_uninitialised_self_aborts)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, g_time_fps_abort_source._initialised_state);
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(time_fps_move_uninitialised_self));
    return (1);
}
