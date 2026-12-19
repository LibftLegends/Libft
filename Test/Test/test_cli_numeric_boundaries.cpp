#include "test_cli_result_fixture.hpp"
#include <limits>
#include <cmath>

FT_TEST(test_cli_parse_signed_min)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    const char *arguments[] = {"tool", "--value=-9223372036854775808"};
    int64_t value = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_get_int64(&command, "value", &value));
    FT_ASSERT_EQ(FT_LLONG_MIN, value);
    return (1);
}

FT_TEST(test_cli_parse_signed_max)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    const char *arguments[] = {"tool", "--value=9223372036854775807"};
    int64_t value = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_get_int64(&command, "value", &value));
    FT_ASSERT_EQ(FT_LLONG_MAX, value);
    return (1);
}

FT_TEST(test_cli_parse_unsigned_max)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_UINT64);
    const char *arguments[] = {"tool", "--value=18446744073709551615"};
    uint64_t value = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_get_uint64(&command, "value", &value));
    FT_ASSERT_EQ(FT_ULLONG_MAX, value);
    return (1);
}

FT_TEST(test_cli_parse_negative_double)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_DOUBLE);
    const char *arguments[] = {"tool", "--value=-3.25"};
    double value = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_get_double(&command, "value", &value));
    FT_ASSERT_EQ(-3.25, value);
    return (1);
}

FT_TEST(test_cli_parse_subnormal_double)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_DOUBLE);
    const char *arguments[] = {"tool", "--value=4.9406564584124654e-324"};
    double value = 0;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_get_double(&command, "value", &value));
    FT_ASSERT(std::isfinite(value));
    FT_ASSERT(value > 0.0);
    FT_ASSERT_EQ(1.0, value / std::numeric_limits<double>::denorm_min());
    return (1);
}

static int32_t check_rejected_double(const char *token)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_DOUBLE);
    const char *original[] = {"tool", "--value=3.25"};
    const char *replacement[] = {"tool", token};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, original));
    const char *previous = option.value_string;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, replacement));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == previous);
    FT_ASSERT_EQ(3.25, option.value_double);
    return (1);
}

FT_TEST(test_cli_parse_rejects_double_nan)
{
    return (check_rejected_double("--value=nan"));
}

FT_TEST(test_cli_parse_rejects_double_positive_infinity)
{
    return (check_rejected_double("--value=inf"));
}

FT_TEST(test_cli_parse_rejects_double_negative_infinity)
{
    return (check_rejected_double("--value=-inf"));
}

FT_TEST(test_cli_parse_rejects_double_underflow)
{
    return (check_rejected_double("--value=1e-999"));
}

FT_TEST(test_cli_parse_rejects_double_overflow)
{
    return (check_rejected_double("--value=1e999"));
}

FT_TEST(test_cli_parse_rejects_double_trailing_text)
{
    return (check_rejected_double("--value=1.5x"));
}

FT_TEST(test_cli_parse_rejects_double_empty)
{
    return (check_rejected_double("--value="));
}

FT_TEST(test_cli_parse_negative_unsigned_keeps_value)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_UINT64);
    const char *original[] = {"tool", "--value=42"};
    const char *replacement[] = {"tool", "--value=-1"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, original));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, replacement));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(42U, option.value_uint64);
    return (1);
}
