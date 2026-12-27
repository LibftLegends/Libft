#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"
#include <cerrno>
#include <cstring>

namespace
{
thread_local int64_t wall_ms;
thread_local int32_t wall_calls;
thread_local int32_t local_calls;
thread_local ft_bool local_failure;
thread_local std::time_t observed;

static std::chrono::system_clock::time_point fixed_wall()
{
    ++wall_calls;
    return (std::chrono::system_clock::time_point(std::chrono::milliseconds(wall_ms)));
}

static ft_bool fixed_date(const std::time_t *input, std::tm *out)
{
    ++local_calls;
    observed = *input;
    if (local_failure)
        return (FT_FALSE);
    *out = std::tm{};
    out->tm_year = 124;
    out->tm_mon = 1;
    out->tm_mday = 29;
    out->tm_hour = 12;
    out->tm_min = 34;
    out->tm_sec = 56;
    return (FT_TRUE);
}

#if defined(_WIN32) || defined(_WIN64)
static errno_t read_date(std::tm *out, const std::time_t *input)
{
    if (!fixed_date(input, out))
        return (EINVAL);
    return (0);
}
#else
static std::tm *read_date(const std::time_t *input, std::tm *out) noexcept
{
    if (!fixed_date(input, out))
    {
        errno = EINVAL;
        return (ft_nullptr);
    }
    return (out);
}
#endif

struct wall_scope
{
    cmp_time_native_calls saved = g_cmp_time_native;
    int32_t saved_errno = errno;

    wall_scope()
    {
        wall_ms = 123456;
        wall_calls = 0;
        local_calls = 0;
        local_failure = FT_FALSE;
        observed = 0;
        time_set_clock_now_hook(fixed_wall);
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_time_native.call_localtime_s = read_date;
#else
        g_cmp_time_native.call_localtime_r = read_date;
#endif
    }

    ~wall_scope()
    {
        time_reset_clock_now_hook();
        g_cmp_time_native = saved;
        errno = saved_errno;
    }
};
}

// TWL-01
FT_TEST(test_time_wall_clock_seconds)
{
    wall_scope script;
    FT_ASSERT_EQ(123, time_now());
    FT_ASSERT_EQ(1, wall_calls);
    FT_ASSERT_EQ(0, local_calls);
    return (1);
}

// TWL-02
FT_TEST(test_time_wall_clock_exact_capacity)
{
    wall_scope script;
    char buffer[20];
    std::memset(buffer, '?', sizeof(buffer));
    FT_ASSERT(ft_time_format(buffer, sizeof(buffer)) == buffer);
    FT_ASSERT_EQ(1, wall_calls);
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(123, observed);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "2024-02-29 12:34:56", sizeof(buffer)));
    return (1);
}

// TWL-03
FT_TEST(test_time_wall_clock_one_byte)
{
    wall_scope script;
    char buffer[] = "xyz";
    FT_ASSERT(ft_time_format(buffer, 1) == ft_nullptr);
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(0, buffer[0]);
    FT_ASSERT_EQ(0, std::memcmp(buffer + 1, "yz", 3));
    return (1);
}

// TWL-04
FT_TEST(test_time_wall_clock_failed_seconds)
{
    wall_scope script;
    wall_ms = -1000;
    char buffer[] = "01234567890123456789";
    FT_ASSERT(ft_time_format(buffer, sizeof(buffer)) == ft_nullptr);
    FT_ASSERT_EQ(1, wall_calls);
    FT_ASSERT_EQ(0, local_calls);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "01234567890123456789", sizeof(buffer)));
    return (1);
}

// TWL-05
FT_TEST(test_time_wall_clock_failed_calendar)
{
    wall_scope script;
    local_failure = FT_TRUE;
    char buffer[] = "01234567890123456789";
    FT_ASSERT(ft_time_format(buffer, sizeof(buffer)) == ft_nullptr);
    FT_ASSERT_EQ(1, wall_calls);
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(123, observed);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "01234567890123456789", sizeof(buffer)));
    return (1);
}

// TWL-06
FT_TEST(test_time_wall_clock_preserves_calendar)
{
    wall_scope script;
    local_failure = FT_TRUE;
    t_time_info info{ft_nullptr, FT_FALSE, 12, 13, 14, 15, 6, 105, 5, 194, 1};
    time_local(123, &info);
    FT_ASSERT_EQ(1, local_calls);
    FT_ASSERT_EQ(123, observed);
    FT_ASSERT(info.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, info.thread_safe_enabled);
    FT_ASSERT_EQ(12, info.seconds);
    FT_ASSERT_EQ(13, info.minutes);
    FT_ASSERT_EQ(14, info.hours);
    FT_ASSERT_EQ(15, info.month_day);
    FT_ASSERT_EQ(6, info.month);
    FT_ASSERT_EQ(105, info.year);
    FT_ASSERT_EQ(5, info.week_day);
    FT_ASSERT_EQ(194, info.year_day);
    FT_ASSERT_EQ(1, info.is_daylight_saving);
    return (1);
}
