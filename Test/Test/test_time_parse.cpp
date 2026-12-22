#include "../test_internal.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "compatebility_system_test_hooks.hpp"

#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_time_parse_iso8601_pre_epoch)
{
    std::tm parsed_time;
    t_time parsed_timestamp;
    ft_bool parse_result;

    ft_memset(&parsed_time, 0, sizeof(parsed_time));
    parsed_timestamp = 0;
    parse_result = time_parse_iso8601("1969-12-31T23:59:59Z", &parsed_time, &parsed_timestamp);
    FT_ASSERT_EQ(FT_FALSE, parse_result);
    return (1);
}

FT_TEST(test_time_parse_iso8601_accepts_lowercase_z)
{
    std::tm parsed_time;
    t_time parsed_timestamp;
    ft_bool parse_result;

    ft_memset(&parsed_time, 0, sizeof(parsed_time));
    parsed_timestamp = 0;
    parse_result = time_parse_iso8601("2024-03-01T12:34:56z", &parsed_time, &parsed_timestamp);
    FT_ASSERT_EQ(FT_TRUE, parse_result);
    FT_ASSERT_EQ(2024 - 1900, parsed_time.tm_year);
    FT_ASSERT_EQ(2, parsed_time.tm_mon);
    FT_ASSERT_EQ(1, parsed_time.tm_mday);
    FT_ASSERT_EQ(12, parsed_time.tm_hour);
    FT_ASSERT_EQ(34, parsed_time.tm_min);
    FT_ASSERT_EQ(56, parsed_time.tm_sec);
    FT_ASSERT_EQ(static_cast<t_time>(1709296496), parsed_timestamp);
    return (1);
}

FT_TEST(test_time_parse_timestamp_requires_complete_bounded_fields)
{
    const char *invalid_inputs[] = {
        "2024-03-01T12:34:56Z extra",
        "2024-03-01T12:34:56+02:30extra",
        "2024-03-01T12:34:56+02:",
        "2024-03-01T12:34:",
        "2024-3-01T12:34:56Z"
    };
    std::tm parsed = {};
    parsed.tm_year = 55;
    parsed.tm_mon = 6;
    t_time timestamp = 42;
    ft_size_t index = 0;
    while (index < sizeof(invalid_inputs) / sizeof(invalid_inputs[0]))
    {
        FT_ASSERT_EQ(FT_FALSE, time_parse_iso8601(invalid_inputs[index], &parsed, &timestamp));
        FT_ASSERT_EQ(FT_FALSE, time_parse_rfc3339(invalid_inputs[index], &parsed, &timestamp));
        FT_ASSERT_EQ(55, parsed.tm_year);
        FT_ASSERT_EQ(6, parsed.tm_mon);
        FT_ASSERT_EQ(42, timestamp);
        ++index;
    }
    FT_ASSERT_EQ(FT_TRUE, time_parse_iso8601("2024-03-01T12:34:56+02", &parsed, &timestamp));
    FT_ASSERT_EQ(10, parsed.tm_hour);
    FT_ASSERT_EQ(FT_TRUE, time_parse_rfc3339("2024-03-01T12:34:56+02:00", &parsed, &timestamp));
    FT_ASSERT_EQ(10, parsed.tm_hour);
    return (1);
}

#ifdef LIBFT_TEST_BUILD
FT_TEST(test_time_parse_timestamp_preserves_outputs_on_utc_conversion_failure)
{
    constexpr char TIMESTAMP_TEXT[] = "2024-03-01T12:34:56Z";
    std::tm parsed = {};
    parsed.tm_year = 55;
    t_time timestamp = 42;
    cmp_gmtime_override_for_test = FT_ERR_IO;
    const ft_bool status = time_parse_rfc3339(TIMESTAMP_TEXT, &parsed, &timestamp);
    const int32_t pending_error = cmp_gmtime_override_for_test;
    cmp_gmtime_override_for_test = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pending_error);
    FT_ASSERT_EQ(FT_FALSE, status);
    FT_ASSERT_EQ(55, parsed.tm_year);
    FT_ASSERT_EQ(42, timestamp);
    FT_ASSERT_EQ(FT_TRUE, time_parse_rfc3339(TIMESTAMP_TEXT, &parsed, &timestamp));
    FT_ASSERT_EQ(1709296496, timestamp);
    return (1);
}
#endif

FT_TEST(test_time_parse_custom_returns_utc_calendar_and_timestamp)
{
    std::tm parsed = {};
    t_time timestamp = 0;
    FT_ASSERT_EQ(FT_TRUE, time_parse_custom("2024-03-01 12:34:56",
        "%Y-%m-%d %H:%M:%S", &parsed, &timestamp, FT_TRUE));
    FT_ASSERT_EQ(124, parsed.tm_year);
    FT_ASSERT_EQ(2, parsed.tm_mon);
    FT_ASSERT_EQ(1, parsed.tm_mday);
    FT_ASSERT_EQ(1709296496, timestamp);
    return (1);
}
