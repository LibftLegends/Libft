#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/Compatebility/compatebility_time_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_query_test_hooks.hpp"
#include <cerrno>
#include <limits>

namespace
{
constexpr t_time start = 86401;
constexpr int64_t first_month = (static_cast<int64_t>(std::numeric_limits<int32_t>::min()) - 70) * 12;
constexpr int64_t maximum = std::numeric_limits<int64_t>::max();
constexpr int64_t minimum = std::numeric_limits<int64_t>::min();
thread_local int32_t breakdowns;
thread_local int32_t conversions;
thread_local int32_t fail_at;
thread_local int32_t last_month;
thread_local int32_t last_year;

static ft_bool breakdown(const std::time_t *input, std::tm *out)
{
    ++breakdowns;
    if (fail_at == 0 || *input != start)
        return (FT_FALSE);
    *out = std::tm{};
    out->tm_year = 70;
    out->tm_mday = 2;
    out->tm_sec = 1;
    return (FT_TRUE);
}

#if defined(_WIN32) || defined(_WIN64)
static errno_t calendar_utc(std::tm *out, const std::time_t *input)
{
    if (!breakdown(input, out))
        return (EINVAL);
    return (0);
}
#else
static std::tm *calendar_utc(const std::time_t *input, std::tm *out) noexcept
{
    if (!breakdown(input, out))
    {
        errno = EINVAL;
        return (ft_nullptr);
    }
    return (out);
}
#endif

static std::time_t calendar_epoch(std::tm *input) noexcept
{
    ++conversions;
    last_month = input->tm_mon;
    last_year = input->tm_year;
    if (fail_at == conversions)
    {
        errno = EOVERFLOW;
        return (-1);
    }
    return (0);
}

struct calendar_scope
{
    cmp_time_native_calls saved_time = g_cmp_time_native;
    cmp_query_native_calls saved_query = g_cmp_query_native;
    int32_t saved_errno = errno;

    explicit calendar_scope(int32_t failure)
    {
        breakdowns = 0;
        conversions = 0;
        fail_at = failure;
        last_month = -1;
        last_year = -1;
#if defined(_WIN32) || defined(_WIN64)
        g_cmp_time_native.call_gmtime_s = calendar_utc;
        g_cmp_query_native.call__mkgmtime = calendar_epoch;
#else
        g_cmp_time_native.call_gmtime_r = calendar_utc;
        g_cmp_query_native.call_timegm = calendar_epoch;
#endif
    }

    ~calendar_scope()
    {
        g_cmp_time_native = saved_time;
        g_cmp_query_native = saved_query;
        errno = saved_errno;
    }
};
}

// TAR-15
FT_TEST(test_time_calendar_floor_month_breakdown_failure)
{
    calendar_scope scope(0);
    FT_ASSERT_EQ(start, time_floor_to_month(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-16
FT_TEST(test_time_calendar_ceiling_month_breakdown_failure)
{
    calendar_scope scope(0);
    FT_ASSERT_EQ(start, time_ceiling_to_month(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-17
FT_TEST(test_time_calendar_floor_quarter_breakdown_failure)
{
    calendar_scope scope(0);
    FT_ASSERT_EQ(start, time_floor_to_quarter(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-18
FT_TEST(test_time_calendar_ceiling_quarter_breakdown_failure)
{
    calendar_scope scope(0);
    FT_ASSERT_EQ(start, time_ceiling_to_quarter(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-19
FT_TEST(test_time_calendar_positive_months_breakdown_failure)
{
    calendar_scope scope(0);
    FT_ASSERT_EQ(maximum, time_add_months(start, 1));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-20
FT_TEST(test_time_calendar_negative_months_breakdown_failure)
{
    calendar_scope scope(0);
    FT_ASSERT_EQ(minimum, time_add_months(start, -1));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-21
FT_TEST(test_time_calendar_positive_months_conversion_failure)
{
    calendar_scope scope(1);
    FT_ASSERT_EQ(maximum, time_add_months(start, 1));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(1, conversions);
    FT_ASSERT_EQ(1, last_month);
    FT_ASSERT_EQ(70, last_year);
    return (1);
}

// TAR-22
FT_TEST(test_time_calendar_negative_months_conversion_failure)
{
    calendar_scope scope(1);
    FT_ASSERT_EQ(minimum, time_add_months(start, -1));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(1, conversions);
    FT_ASSERT_EQ(11, last_month);
    FT_ASSERT_EQ(69, last_year);
    return (1);
}

// TAR-23
FT_TEST(test_time_calendar_max_quarters)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(maximum, time_add_quarters(start, maximum));
    FT_ASSERT_EQ(0, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-24
FT_TEST(test_time_calendar_min_quarters)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(minimum, time_add_quarters(start, minimum));
    FT_ASSERT_EQ(0, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-25
FT_TEST(test_time_calendar_max_years)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(maximum, time_add_years(start, maximum));
    FT_ASSERT_EQ(0, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-26
FT_TEST(test_time_calendar_min_years)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(minimum, time_add_years(start, minimum));
    FT_ASSERT_EQ(0, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-27
FT_TEST(test_time_calendar_max_months)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(maximum, time_add_months(start, maximum));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-28
FT_TEST(test_time_calendar_min_months)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(minimum, time_add_months(start, minimum));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

// TAR-29
FT_TEST(test_time_calendar_floor_month_conversion_failure)
{
    calendar_scope scope(1);
    FT_ASSERT_EQ(start, time_floor_to_month(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(1, conversions);
    FT_ASSERT_EQ(0, last_month);
    FT_ASSERT_EQ(70, last_year);
    return (1);
}

// TAR-30
FT_TEST(test_time_calendar_floor_quarter_conversion_failure)
{
    calendar_scope scope(1);
    FT_ASSERT_EQ(start, time_floor_to_quarter(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(1, conversions);
    FT_ASSERT_EQ(0, last_month);
    FT_ASSERT_EQ(70, last_year);
    return (1);
}

// TAR-31
FT_TEST(test_time_calendar_ceiling_month_conversion_failure)
{
    calendar_scope scope(1);
    FT_ASSERT_EQ(start, time_ceiling_to_month(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(1, conversions);
    FT_ASSERT_EQ(0, last_month);
    FT_ASSERT_EQ(70, last_year);
    return (1);
}

// TAR-32
FT_TEST(test_time_calendar_next_month_conversion_failure)
{
    calendar_scope scope(2);
    FT_ASSERT_EQ(start, time_ceiling_to_month(start));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(2, conversions);
    FT_ASSERT_EQ(1, last_month);
    FT_ASSERT_EQ(70, last_year);
    return (1);
}

// Supplemental tm_year lower bound
FT_TEST(test_time_calendar_tm_year_underflow)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(minimum, time_add_months(start, first_month - 1));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(0, conversions);
    return (1);
}

FT_TEST(test_time_calendar_tm_year_minimum)
{
    calendar_scope scope(-1);
    FT_ASSERT_EQ(0, time_add_months(start, first_month));
    FT_ASSERT_EQ(1, breakdowns);
    FT_ASSERT_EQ(1, conversions);
    FT_ASSERT_EQ(std::numeric_limits<int32_t>::min(), last_year);
    FT_ASSERT_EQ(0, last_month);
    return (1);
}
