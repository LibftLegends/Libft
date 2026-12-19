#include "../test_internal.hpp"
#include "../../Modules/CLI/cli.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

static constexpr char EXPECTED_HELP[] =
    "Usage: tool <command> [options]\n"
    "\nCommands:\n  - run\n"
    "\nOptions:\n  --verbose [bool]\n";

static int32_t format_fixture_help(char *output, ft_size_t capacity)
{
    cli_command root = {};
    cli_command child = {};
    cli_option option = {};

    root.name = "tool";
    root.options = &option;
    root.option_count = 1;
    root.subcommands = &child;
    root.subcommand_count = 1;
    child.name = "run";
    option.long_name = "verbose";
    return (cli_format_help(&root, "tool", output, capacity));
}

FT_TEST(test_cli_help_capacity_zero)
{
    constexpr ft_size_t CAPACITY = 0;
    char output[CAPACITY + 1];

    std::memset(output, '!', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, format_fixture_help(output, CAPACITY));
    FT_ASSERT_EQ('!', output[CAPACITY]);
    return (1);
}

FT_TEST(test_cli_help_capacity_one)
{
    constexpr ft_size_t CAPACITY = 1;
    char output[CAPACITY + 1];

    std::memset(output, '!', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, format_fixture_help(output, CAPACITY));
    FT_ASSERT_EQ('!', output[CAPACITY]);
    FT_ASSERT_EQ('\0', output[CAPACITY - 1]);
    FT_ASSERT_EQ(0, std::memcmp(EXPECTED_HELP, output, CAPACITY - 1));
    return (1);
}

FT_TEST(test_cli_help_capacity_exact)
{
    constexpr ft_size_t CAPACITY = sizeof(EXPECTED_HELP);
    char output[CAPACITY + 1];

    std::memset(output, '!', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, format_fixture_help(output, CAPACITY));
    FT_ASSERT_EQ('!', output[CAPACITY]);
    FT_ASSERT_STR_EQ(EXPECTED_HELP, output);
    return (1);
}

FT_TEST(test_cli_help_capacity_short)
{
    constexpr ft_size_t CAPACITY = sizeof(EXPECTED_HELP) - 1;
    char output[CAPACITY + 1];

    std::memset(output, '!', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, format_fixture_help(output, CAPACITY));
    FT_ASSERT_EQ('!', output[CAPACITY]);
    FT_ASSERT_EQ('\0', output[CAPACITY - 1]);
    FT_ASSERT_EQ(0, std::memcmp(EXPECTED_HELP, output, CAPACITY - 1));
    return (1);
}

FT_TEST(test_cli_help_capacity_full)
{
    constexpr ft_size_t CAPACITY = sizeof(EXPECTED_HELP) + 10;
    char output[CAPACITY + 1];

    std::memset(output, '!', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, format_fixture_help(output, CAPACITY));
    FT_ASSERT_EQ('!', output[CAPACITY]);
    FT_ASSERT_STR_EQ(EXPECTED_HELP, output);
    return (1);
}

FT_TEST(test_cli_help_null_program)
{
    cli_command root = {};
    char output[128];

    root.name = "tool";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_format_help(&root, ft_nullptr, output, sizeof(output)));
    FT_ASSERT_STR_EQ("Usage: tool [options]\n", output);
    return (1);
}

FT_TEST(test_cli_help_empty_program)
{
    cli_command root = {};
    char output[128];

    root.name = "tool";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_format_help(&root, "", output, sizeof(output)));
    FT_ASSERT_STR_EQ("Usage: tool [options]\n", output);
    return (1);
}

FT_TEST(test_cli_help_distinct_program)
{
    cli_command root = {};
    char output[128];

    root.name = "tool";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_format_help(&root, "launcher", output, sizeof(output)));
    FT_ASSERT_STR_EQ("Usage: launcher tool [options]\n", output);
    return (1);
}

FT_TEST(test_cli_help_null_command)
{
    char output[8] = "kept";

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_format_help(ft_nullptr, "tool", output, sizeof(output)));
    FT_ASSERT_STR_EQ("kept", output);
    return (1);
}

FT_TEST(test_cli_help_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, format_fixture_help(ft_nullptr, 10));
    return (1);
}

FT_TEST(test_cli_help_invalid_tree_preserves_bytes)
{
    cli_command children[2] = {};
    cli_command root = {};
    char output[] = "kept";

    root.name = "tool";
    children[0].name = "run";
    children[1].name = "run";
    root.subcommands = children;
    root.subcommand_count = 2;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, cli_format_help(&root, "tool", output, sizeof(output)));
    FT_ASSERT_EQ(0, std::memcmp(output, "kept", sizeof(output)));
    return (1);
}

FT_TEST(test_cli_help_nested_indentation)
{
    cli_command root = {};
    cli_command child = {};
    cli_command leaf = {};
    char output[256];

    root.name = "tool";
    child.name = "run";
    leaf.name = "next";
    root.subcommands = &child;
    root.subcommand_count = 1;
    child.subcommands = &leaf;
    child.subcommand_count = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_format_help(&root, "tool", output, sizeof(output)));
    FT_ASSERT_STR_EQ("Usage: tool <command> [options]\n\nCommands:\n  - run\n    - next\n", output);
    return (1);
}

FT_TEST(test_cli_help_omits_empty_metadata)
{
    cli_command root = {};
    cli_option option = {};
    char output[256];

    root.name = "tool";
    root.options = &option;
    root.option_count = 1;
    option.long_name = "verbose";
    option.help = "";
    option.env_name = "";
    option.default_value = "";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_format_help(&root, "tool", output, sizeof(output)));
    FT_ASSERT_STR_EQ("Usage: tool [options]\n\nOptions:\n  --verbose [bool]\n", output);
    return (1);
}
