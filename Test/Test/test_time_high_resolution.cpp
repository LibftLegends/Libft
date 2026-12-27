#include "../test_internal.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"

#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"
#include <cerrno>

FT_TEST(test_time_high_resolution_now_requires_output)
{
    bool    result;

    result = time_high_resolution_now(ft_nullptr);
    FT_ASSERT(result == false);
    return (1);
}

FT_TEST(test_time_high_resolution_now_reports_success)
{
    t_high_resolution_time_point first_point;
    bool                         result;

    result = time_high_resolution_now(&first_point);
    FT_ASSERT(result == true);
    return (1);
}

FT_TEST(test_time_monotonic_scalar_and_point_share_the_same_clock)
{
    const int64_t before = time_monotonic();
    const t_monotonic_time_point point = time_monotonic_point_now();
    const int64_t after = time_monotonic();
    FT_ASSERT(before <= point.milliseconds && point.milliseconds <= after);
    FT_ASSERT(point.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, point.thread_safe_enabled);
    return (1);
}

FT_TEST(test_time_high_resolution_diff_seconds_tracks_elapsed_time)
{
    const t_high_resolution_time_point start{500000000};
    const t_high_resolution_time_point end{2000000000};
    const double seconds = time_high_resolution_diff_seconds(start, end);

    FT_ASSERT_EQ(1500000000, time_high_resolution_diff_ns(start, end));
    FT_ASSERT(seconds >= 1.5 && seconds <= 1.5);
    return (1);
}

namespace
{
thread_local int32_t failed_queries;

#if defined(_WIN32) || defined(_WIN64)
static BOOL WINAPI reject_counter(LARGE_INTEGER *)
{
    ++failed_queries;
    SetLastError(ERROR_INVALID_PARAMETER);
    return (FALSE);
}
#else
static int32_t reject_counter(clockid_t, struct timespec *) noexcept
{
    ++failed_queries;
    errno = EIO;
    return (-1);
}
#endif
}

// TCK-10
FT_TEST(test_time_clock_boundary_failed_counter)
{
    t_high_resolution_time_point point{739};
    const auto saved = g_cmp_time_native;
    failed_queries = 0;
#if defined(_WIN32) || defined(_WIN64)
    const DWORD previous = GetLastError();
    g_cmp_time_native.call_QueryPerformanceCounter = reject_counter;
#else
    const int32_t previous = errno;
    g_cmp_time_native.call_clock_gettime = reject_counter;
#endif
    const ft_bool result = time_high_resolution_now(&point);
    g_cmp_time_native = saved;
#if defined(_WIN32) || defined(_WIN64)
    SetLastError(previous);
#else
    errno = previous;
#endif
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT_EQ(739, point.nanoseconds);
    FT_ASSERT_EQ(1, failed_queries);
    return (1);
}

// TCK-11
FT_TEST(test_time_clock_boundary_clamp_int64_max)
{
    const t_high_resolution_time_point start{INT64_MIN};
    const t_high_resolution_time_point end{INT64_MAX};
    FT_ASSERT_EQ(INT64_MAX, time_high_resolution_diff_ns(start, end));
    return (1);
}

// TCK-12
FT_TEST(test_time_clock_boundary_clamp_int64_min)
{
    const t_high_resolution_time_point start{INT64_MAX};
    const t_high_resolution_time_point end{INT64_MIN};
    FT_ASSERT_EQ(INT64_MIN, time_high_resolution_diff_ns(start, end));
    return (1);
}

// TCK-13
FT_TEST(test_time_clock_boundary_reverse_seconds)
{
    const t_high_resolution_time_point start{2000000000};
    const t_high_resolution_time_point end{500000000};
    const double seconds = time_high_resolution_diff_seconds(start, end);
    FT_ASSERT(seconds >= -1.5 && seconds <= -1.5);
    return (1);
}
