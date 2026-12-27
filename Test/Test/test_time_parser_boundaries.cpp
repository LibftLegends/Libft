#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstring>

// TIME-PRF-01
FT_TEST(test_time_parser_offset_compact)
{
    int32_t offset = -93;
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset("+0530", &offset));
    FT_ASSERT_EQ(-93, offset);
    return (1);
}

// TIME-PRF-02
FT_TEST(test_time_parser_offset_hour_only)
{
    int32_t offset = -93;
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset("+05", &offset));
    FT_ASSERT_EQ(-93, offset);
    return (1);
}

// TIME-PRF-03
FT_TEST(test_time_parser_offset_minute_character)
{
    int32_t offset = -93;
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset("+05:3x", &offset));
    FT_ASSERT_EQ(-93, offset);
    return (1);
}

// TIME-PRF-04
FT_TEST(test_time_parser_offset_tail)
{
    int32_t offset = -93;
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset("+05:30tail", &offset));
    FT_ASSERT_EQ(-93, offset);
    return (1);
}

// TIME-PRF-05
FT_TEST(test_time_parser_offset_hour_range)
{
    int32_t offset = -93;
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset("+24:00", &offset));
    FT_ASSERT_EQ(-93, offset);
    return (1);
}

// TIME-PRF-06
FT_TEST(test_time_parser_offset_minute_range)
{
    int32_t offset = -93;
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset("+05:60", &offset));
    FT_ASSERT_EQ(-93, offset);
    return (1);
}

// TIME-PRF-07
FT_TEST(test_time_parser_offset_null_input)
{
    int32_t offset = -93;
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset(ft_nullptr, &offset));
    FT_ASSERT_EQ(-93, offset);
    return (1);
}

// TIME-PRF-08
FT_TEST(test_time_parser_offset_null_output)
{
    FT_ASSERT_EQ(FT_FALSE, time_parse_timezone_offset("Z", ft_nullptr));
    return (1);
}

// TIME-PRF-09
FT_TEST(test_time_parser_duration_minimum)
{
    auto duration = time_duration_ms_create(73);
    FT_ASSERT_EQ(FT_TRUE, time_parse_duration("-P106751991167DT7H12M55.808S", &duration));
    FT_ASSERT_EQ(INT64_MIN, duration.milliseconds);
    return (1);
}

// TIME-PRF-10
FT_TEST(test_time_parser_duration_positive_overflow)
{
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_duration("P106751991167DT7H12M55.808S", &duration));
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-11
FT_TEST(test_time_parser_duration_negative_overflow)
{
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_duration("-P106751991167DT7H12M55.809S", &duration));
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-12
FT_TEST(test_time_parser_duration_repeated_hour)
{
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_duration("PT1H1H", &duration));
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-13
FT_TEST(test_time_parser_duration_fractional_minute)
{
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_duration("PT1.5M", &duration));
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-14
FT_TEST(test_time_parser_duration_dangling_decimal)
{
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_duration("PT1.S", &duration));
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-15
FT_TEST(test_time_parser_duration_mixed_week)
{
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_duration("P1WT1H", &duration));
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-16
FT_TEST(test_time_parser_interval_null_input)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_interval(ft_nullptr,
        &start, &end, &duration));
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-17
FT_TEST(test_time_parser_interval_null_start)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_interval("1970-01-01T00:00:00Z/1970-01-01T01:00:00Z",
        ft_nullptr, &end, &duration));
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-18
FT_TEST(test_time_parser_interval_null_end)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_interval("1970-01-01T00:00:00Z/1970-01-01T01:00:00Z",
        &start, ft_nullptr, &duration));
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-19
FT_TEST(test_time_parser_interval_missing_separator)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_interval("1970-01-01T00:00:00Z",
        &start, &end, &duration));
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-20
FT_TEST(test_time_parser_interval_empty_start)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_interval("/1970-01-01T00:00:00Z",
        &start, &end, &duration));
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-21
FT_TEST(test_time_parser_interval_empty_end)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_interval("1970-01-01T00:00:00Z/",
        &start, &end, &duration));
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-22
FT_TEST(test_time_parser_interval_two_durations)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    FT_ASSERT_EQ(FT_FALSE, time_parse_interval("PT1H/PT2H",
        &start, &end, &duration));
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}

// TIME-PRF-23
FT_TEST(test_time_parser_format_null_buffer)
{
    FT_ASSERT(ft_time_format(ft_nullptr, 1U) == ft_nullptr);
    return (1);
}

// TIME-PRF-24
FT_TEST(test_time_parser_format_zero_capacity)
{
    char buffer[] = "unchanged";
    FT_ASSERT(ft_time_format(buffer, 0U) == ft_nullptr);
    FT_ASSERT_EQ(0, std::memcmp(buffer, "unchanged", sizeof(buffer)));
    return (1);
}

// TIME-PRF-25
FT_TEST(test_time_parser_interval_long_left_allocation)
{
    t_time start = 13;
    t_time end = 27;
    t_duration_milliseconds duration{ft_nullptr, FT_TRUE, 73};
    const char text[] = "PT0000000000000000000000000000000000000000"
        "00000000000000000000000000000000000000000000000000000000000000000002H/1970-01-01T02:00:00Z";
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    const ft_bool result = time_parse_interval(text, &start, &end, &duration);
    const auto attempts = control.allocation_attempts;
    const auto live = control.allocation_slots;
    const auto denied = control.denied_size;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_FALSE, result);
    FT_ASSERT_EQ(1U, attempts);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(112U, denied);
    FT_ASSERT_EQ(13, start);
    FT_ASSERT_EQ(27, end);
    FT_ASSERT_EQ(73, duration.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, duration.thread_safe_enabled);
    FT_ASSERT(duration.mutex == ft_nullptr);
    return (1);
}
