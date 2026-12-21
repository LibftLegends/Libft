#include "test_cli_result_fixture.hpp"

FT_TEST(test_cli_lookup_const_exact)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);

    FT_ASSERT(cli_find_option_const(&command, "value") == &option);
    return (1);
}

FT_TEST(test_cli_lookup_const_absent)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);

    FT_ASSERT(cli_find_option_const(&command, "val") == ft_nullptr);
    return (1);
}

FT_TEST(test_cli_lookup_const_null_command)
{
    FT_ASSERT(cli_find_option_const(ft_nullptr, "value") == ft_nullptr);
    return (1);
}

FT_TEST(test_cli_lookup_const_null_name)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);

    FT_ASSERT(cli_find_option_const(&command, ft_nullptr) == ft_nullptr);
    return (1);
}

FT_TEST(test_cli_lookup_mutable_absent)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);

    FT_ASSERT(cli_find_option(&command, "other") == ft_nullptr);
    return (1);
}

FT_TEST(test_cli_lookup_mutable_null_command)
{
    FT_ASSERT(cli_find_option(ft_nullptr, "value") == ft_nullptr);
    return (1);
}

FT_TEST(test_cli_lookup_mutable_null_name)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);

    FT_ASSERT(cli_find_option(&command, ft_nullptr) == ft_nullptr);
    return (1);
}

template <typename Value>
static int32_t check_getter_error(int32_t (*getter)(const cli_command *,
    const char *, Value *) noexcept, const cli_command *command, const char *name,
    Value sentinel, int32_t expected)
{
    Value value = sentinel;

    FT_ASSERT_EQ(expected, getter(command, name, &value));
    FT_ASSERT_EQ(sentinel, value);
    return (1);
}

FT_TEST(test_cli_get_bool_null_output_first)
{
    const cli_command command = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_get_bool(&command, "missing", ft_nullptr));
    return (1);
}

FT_TEST(test_cli_get_bool_unknown_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_bool, &command, "other",
        static_cast<ft_bool>(7), FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_bool_wrong_type_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_STRING);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_bool, &command, "value",
        static_cast<ft_bool>(7), FT_ERR_UNSUPPORTED_TYPE));
}

FT_TEST(test_cli_get_bool_absent_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_BOOL);

    return (check_getter_error(cli_get_bool, &command, "value",
        static_cast<ft_bool>(7), FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_bool_null_command_preserves_output)
{
    return (check_getter_error(cli_get_bool, ft_nullptr, "value",
        static_cast<ft_bool>(7), FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_bool_null_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_bool, &command, ft_nullptr,
        static_cast<ft_bool>(7), FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_string_null_output_first)
{
    const cli_command command = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_get_string(&command, "missing", ft_nullptr));
    return (1);
}

FT_TEST(test_cli_get_string_unknown_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_STRING);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_string, &command, "other",
        "untouched", FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_string_wrong_type_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_string, &command, "value",
        "untouched", FT_ERR_UNSUPPORTED_TYPE));
}

FT_TEST(test_cli_get_string_absent_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_STRING);

    return (check_getter_error(cli_get_string, &command, "value",
        "untouched", FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_string_null_command_preserves_output)
{
    return (check_getter_error(cli_get_string, ft_nullptr, "value",
        "untouched", FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_string_null_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_STRING);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_string, &command, ft_nullptr,
        "untouched", FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_int64_null_output_first)
{
    const cli_command command = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_get_int64(&command, "missing", ft_nullptr));
    return (1);
}

FT_TEST(test_cli_get_int64_unknown_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_INT64);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_int64, &command, "other",
        static_cast<int64_t>(-77), FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_int64_wrong_type_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_int64, &command, "value",
        static_cast<int64_t>(-77), FT_ERR_UNSUPPORTED_TYPE));
}

FT_TEST(test_cli_get_int64_absent_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_INT64);

    return (check_getter_error(cli_get_int64, &command, "value",
        static_cast<int64_t>(-77), FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_int64_null_command_preserves_output)
{
    return (check_getter_error(cli_get_int64, ft_nullptr, "value",
        static_cast<int64_t>(-77), FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_int64_null_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_INT64);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_int64, &command, ft_nullptr,
        static_cast<int64_t>(-77), FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_uint64_null_output_first)
{
    const cli_command command = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_get_uint64(&command, "missing", ft_nullptr));
    return (1);
}

FT_TEST(test_cli_get_uint64_unknown_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_UINT64);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_uint64, &command, "other",
        static_cast<uint64_t>(77), FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_uint64_wrong_type_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_uint64, &command, "value",
        static_cast<uint64_t>(77), FT_ERR_UNSUPPORTED_TYPE));
}

FT_TEST(test_cli_get_uint64_absent_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_UINT64);

    return (check_getter_error(cli_get_uint64, &command, "value",
        static_cast<uint64_t>(77), FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_uint64_null_command_preserves_output)
{
    return (check_getter_error(cli_get_uint64, ft_nullptr, "value",
        static_cast<uint64_t>(77), FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_uint64_null_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_UINT64);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_uint64, &command, ft_nullptr,
        static_cast<uint64_t>(77), FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_double_null_output_first)
{
    const cli_command command = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_get_double(&command, "missing", ft_nullptr));
    return (1);
}

FT_TEST(test_cli_get_double_unknown_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_DOUBLE);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_double, &command, "other",
        3.25, FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_double_wrong_type_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_double, &command, "value",
        3.25, FT_ERR_UNSUPPORTED_TYPE));
}

FT_TEST(test_cli_get_double_absent_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_DOUBLE);

    return (check_getter_error(cli_get_double, &command, "value",
        3.25, FT_ERR_NOT_FOUND));
}

FT_TEST(test_cli_get_double_null_command_preserves_output)
{
    return (check_getter_error(cli_get_double, ft_nullptr, "value",
        3.25, FT_ERR_INVALID_POINTER));
}

FT_TEST(test_cli_get_double_null_name_preserves_output)
{
    cli_option option = {};
    const cli_command command = single_option_command(option, CLI_OPTION_DOUBLE);
    option.present = FT_TRUE;

    return (check_getter_error(cli_get_double, &command, ft_nullptr,
        3.25, FT_ERR_INVALID_POINTER));
}
