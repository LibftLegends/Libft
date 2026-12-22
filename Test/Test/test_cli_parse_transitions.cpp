#include "test_cli_result_fixture.hpp"
#include <cstdlib>
#include <string>

FT_TEST(test_cli_parse_null_command)
{
    const char *arguments[] = {"tool"};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_parse(ft_nullptr, 1, arguments));
    return (1);
}

FT_TEST(test_cli_parse_empty_defaults)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);

    option.default_value = "fallback";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 0, ft_nullptr));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_STR_EQ("fallback", option.value_string);
    return (1);
}

FT_TEST(test_cli_parse_null_argv_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_parse(&command, 1, ft_nullptr));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_null_token_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", ft_nullptr};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_null_long_value_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "--value", ft_nullptr};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 3, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_null_short_value_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "-v", ft_nullptr};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 3, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_missing_short_value_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "-v"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_unknown_short_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "-x"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_single_dash_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "-"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_unknown_negation_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "--no-other"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_nonbool_negation_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=123", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "--no-value"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_late_unknown_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "--value=new", "--absent"};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, cli_parse(&command, 3, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_late_missing_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=old", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "--value=new", "--value"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 3, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_invalid_boolean_preserves_prior)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    const char *positionals[1] = {};
    const char *original[] = {"tool", "--value=true", "kept"};

    command.positionals = positionals;
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *prior = option.value_string;
    const char *arguments[] = {"tool", "--value=maybe"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT(option.value_string == prior);
    FT_ASSERT_EQ(1U, command.positional_count);
    FT_ASSERT(positionals[0] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_empty_string)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *arguments[] = {"tool", "--value="};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_STR_EQ("", option.value_string);
    return (1);
}

FT_TEST(test_cli_parse_repeated_long)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *arguments[] = {"tool", "--value=first", "--value=last"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_STR_EQ("last", option.value_string);
    return (1);
}

FT_TEST(test_cli_parse_repeated_short)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);
    const char *arguments[] = {"tool", "-v", "first", "-v", "last"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 5, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_STR_EQ("last", option.value_string);
    return (1);
}

FT_TEST(test_cli_parse_explicit_false)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    const char *arguments[] = {"tool", "--value=false"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(FT_FALSE, option.value_bool);
    return (1);
}

FT_TEST(test_cli_parse_short_help)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_BOOL);
    const char *arguments[] = {"tool", "-h"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_TRUE, command.help_requested);
    FT_ASSERT_EQ(FT_FALSE, option.present);
    return (1);
}

FT_TEST(test_cli_parse_rejects_short_cluster)
{
    cli_option options[2] = {};
    cli_command command = single_option_command(options[0], CLI_OPTION_BOOL);
    options[1].long_name = "extra";
    options[1].short_name = 'x';
    command.option_count = 2;
    const char *arguments[] = {"tool", "-vx"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_FALSE, options[0].present);
    FT_ASSERT_EQ(FT_FALSE, options[1].present);
    return (1);
}

FT_TEST(test_cli_parse_positional_exact_capacity)
{
    cli_command command = {};
    const char *values[2] = {};
    const char *original[] = {"tool", "first", "second"};

    command.name = "tool";
    command.positionals = values;
    command.positional_capacity = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    FT_ASSERT_EQ(2U, command.positional_count);
    FT_ASSERT(values[0] == original[1]);
    FT_ASSERT(values[1] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_positional_overflow)
{
    cli_command command = {};
    const char *values[2] = {};
    const char *original[] = {"tool", "first", "second"};

    command.name = "tool";
    command.positionals = values;
    command.positional_capacity = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *arguments[] = {"tool", "new", "other", "excess"};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cli_parse(&command, 4, arguments));
    FT_ASSERT_EQ(2U, command.positional_count);
    FT_ASSERT(values[0] == original[1]);
    FT_ASSERT(values[1] == original[2]);
    return (1);
}

FT_TEST(test_cli_parse_child_help)
{
    cli_option option = {};
    cli_command children[2] = {};
    cli_command command = {};

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0] = single_option_command(option, CLI_OPTION_INT64);
    children[0].name = "first";
    children[1].name = "second";
    const char *arguments[] = {"tool", "first", "--help"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, arguments));
    FT_ASSERT_EQ(FT_FALSE, command.help_requested);
    FT_ASSERT_EQ(FT_TRUE, children[0].help_requested);
    FT_ASSERT(command.selected_subcommand == &children[0]);
    return (1);
}

FT_TEST(test_cli_parse_missing_child_required)
{
    cli_option option = {};
    cli_command children[2] = {};
    cli_command command = {};

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0] = single_option_command(option, CLI_OPTION_INT64);
    children[0].name = "first";
    children[1].name = "second";
    option.required = FT_TRUE;
    const char *arguments[] = {"tool", "first"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, arguments));
    return (1);
}

FT_TEST(test_cli_parse_unselected_required)
{
    cli_option option = {};
    cli_command children[2] = {};
    cli_command command = {};

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0] = single_option_command(option, CLI_OPTION_INT64);
    children[0].name = "first";
    children[1].name = "second";
    option.required = FT_TRUE;
    const char *arguments[] = {"tool", "second"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT_EQ(FT_FALSE, option.present);
    return (1);
}

FT_TEST(test_cli_parse_grandchild_default)
{
    cli_option option = {};
    cli_command children[2] = {};
    cli_command command = {};

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0] = single_option_command(option, CLI_OPTION_INT64);
    children[0].name = "first";
    children[1].name = "second";
    cli_command grandchild = children[0];
    grandchild.name = "leaf";
    children[0].options = ft_nullptr;
    children[0].option_count = 0;
    children[0].subcommands = &grandchild;
    children[0].subcommand_count = 1;
    option.default_value = "37";
    const char *arguments[] = {"tool", "first", "leaf"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, arguments));
    FT_ASSERT_EQ(37, option.value_int64);
    FT_ASSERT(children[0].selected_subcommand == &grandchild);
    return (1);
}

FT_TEST(test_cli_parse_reset_sibling)
{
    cli_option option = {};
    cli_command children[2] = {};
    cli_command command = {};

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0] = single_option_command(option, CLI_OPTION_INT64);
    children[0].name = "first";
    children[1].name = "second";
    const char *values[1] = {};
    children[0].positionals = values;
    children[0].positional_capacity = 1;
    const char *original[] = {"tool", "first", "--value=123", "--help", "old"};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 5, original));
    const char *arguments[] = {"tool", "second"};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 2, arguments));
    FT_ASSERT(command.selected_subcommand == &children[1]);
    FT_ASSERT_EQ(FT_FALSE, children[0].help_requested);
    FT_ASSERT_EQ(0U, children[0].positional_count);
    FT_ASSERT(children[0].positionals == values);
    FT_ASSERT_EQ(FT_FALSE, option.present);
    return (1);
}

FT_TEST(test_cli_parse_child_invalid_default)
{
    cli_option option = {};
    cli_command children[2] = {};
    cli_command command = {};

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0] = single_option_command(option, CLI_OPTION_INT64);
    children[0].name = "first";
    children[1].name = "second";
    const char *original[] = {"tool", "second", "--help"};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    option.default_value = "bad";
    const char *arguments[] = {"tool", "first"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 2, arguments));
    FT_ASSERT(command.selected_subcommand == &children[1]);
    FT_ASSERT_EQ(FT_TRUE, children[1].help_requested);
    FT_ASSERT_EQ(FT_FALSE, option.present);
    return (1);
}

FT_TEST(test_cli_parse_child_invalid_argument)
{
    cli_option option = {};
    cli_command children[2] = {};
    cli_command command = {};

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0] = single_option_command(option, CLI_OPTION_INT64);
    children[0].name = "first";
    children[1].name = "second";
    const char *original[] = {"tool", "second", "--help"};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&command, 3, original));
    const char *arguments[] = {"tool", "first", "--value=bad"};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_parse(&command, 3, arguments));
    FT_ASSERT(command.selected_subcommand == &children[1]);
    FT_ASSERT_EQ(FT_TRUE, children[1].help_requested);
    FT_ASSERT_EQ(FT_FALSE, option.present);
    return (1);
}

static int32_t set_cli_fixture_environment(const char *value)
{
#ifdef _WIN32
    if (value == ft_nullptr)
        return (_putenv_s("LIBFT_CLI_PRECEDENCE_TEST", ""));
    return (_putenv_s("LIBFT_CLI_PRECEDENCE_TEST", value));
#else
    if (value == ft_nullptr)
        return (unsetenv("LIBFT_CLI_PRECEDENCE_TEST"));
    return (setenv("LIBFT_CLI_PRECEDENCE_TEST", value, 1));
#endif
}

static int32_t check_cli_precedence(const char *environment, ft_size_t count,
    int64_t expected)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    const char *arguments[] = {"tool", "--value=41"};
    const char *previous = std::getenv("LIBFT_CLI_PRECEDENCE_TEST");
    std::string saved;

    if (previous != ft_nullptr)
        saved = previous;
    option.env_name = "LIBFT_CLI_PRECEDENCE_TEST";
    option.default_value = "17";
    FT_ASSERT_EQ(0, set_cli_fixture_environment(environment));
    const int32_t status = cli_parse(&command, count, arguments);
    const char *restore = ft_nullptr;
    if (previous != ft_nullptr)
        restore = saved.c_str();
    FT_ASSERT_EQ(0, set_cli_fixture_environment(restore));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(expected, option.value_int64);
    return (1);
}

FT_TEST(test_cli_environment_over_default)
{
    return (check_cli_precedence("23", 1, 23));
}

FT_TEST(test_cli_explicit_over_environment)
{
    return (check_cli_precedence("23", 2, 41));
}

FT_TEST(test_cli_missing_environment_uses_default)
{
    return (check_cli_precedence(ft_nullptr, 1, 17));
}
