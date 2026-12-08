#include "../test_internal.hpp"
#include "../../Modules/Time/time_fps.hpp"
#include "../../Modules/Time/time_timer.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#ifdef LIBFT_TEST_BUILD
template <typename TimeType>
static int32_t check_time_copy_move_mutex_failure(void)
{
    TimeType source;
    TimeType copy;
    TimeType destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.enable_thread_safety());
    pt_recursive_mutex *const source_mutex = source._mutex;

    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t copy_status = copy.initialize(source);
    const int32_t move_status = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);

    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, copy_status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, move_status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, copy._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_FALSE, destination.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == source_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT(destination._mutex == source_mutex);
    FT_ASSERT_EQ(FT_FALSE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_time_fps_copy_move_failure_preserves_source_mutex)
{
    return (check_time_copy_move_mutex_failure<time_fps>());
}

FT_TEST(test_time_timer_copy_move_failure_preserves_source_mutex)
{
    return (check_time_copy_move_mutex_failure<time_timer>());
}
#endif

FT_TEST(test_time_fps_get_frames_sets_errno_success)
{
    time_fps    frames_per_second;
    int64_t     value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, frames_per_second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frames_per_second.set_frames_per_second(30));
    value = frames_per_second.get_frames_per_second();
    FT_ASSERT_EQ(static_cast<int64_t>(30), value);
    return (1);
}

FT_TEST(test_time_fps_invalid_configuration_reports_error)
{
    time_fps    frames_per_second;
    int         result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, frames_per_second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frames_per_second.set_frames_per_second(30));
    result = frames_per_second.set_frames_per_second(10);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(static_cast<int64_t>(0), frames_per_second.get_frames_per_second());
    return (1);
}

FT_TEST(test_time_fps_sleep_invalid_state_sets_errno)
{
    time_fps    frames_per_second;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, frames_per_second.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, frames_per_second.set_frames_per_second(10));
    frames_per_second.sleep_to_next_frame();
    FT_ASSERT_EQ(static_cast<int64_t>(0), frames_per_second.get_frames_per_second());
    return (1);
}

FT_TEST(test_time_timer_start_negative_sets_error)
{
    time_timer  timer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(-5);
    FT_ASSERT_EQ(static_cast<int64_t>(-1), timer.update());
    return (1);
}

FT_TEST(test_time_timer_zero_duration_finishes_immediately)
{
    time_timer  timer;
    int64_t     remaining;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    timer.start(0);
    remaining = timer.update();
    FT_ASSERT_EQ(static_cast<int64_t>(0), remaining);
    return (1);
}

FT_TEST(test_time_timer_add_time_requires_running_timer)
{
    time_timer  timer;
    int64_t     result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, timer.initialize());
    result = timer.add_time(100);
    FT_ASSERT_EQ(static_cast<int64_t>(-1), result);
    return (1);
}
