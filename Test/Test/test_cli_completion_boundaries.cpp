#include "../test_internal.hpp"
#include "../../Modules/CLI/cli.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include <cstring>

static const char EXPECTED_SCRIPT[] = R"bash(#!/usr/bin/env bash
_tool_completion()
{
    local cur
    local command_path
    local index
    local word
    COMPREPLY=()
    cur="${COMP_WORDS[COMP_CWORD]}"
    command_path=""
    index=1
    while [ "$index" -lt "$COMP_CWORD" ]
    do
        word="${COMP_WORDS[$index]}"
        case "$command_path:$word" in
        esac
        case "$word" in
            -*)
                ;;
            *)
                if [ -z "$command_path" ]
                then
                    command_path="$word"
                else
                    command_path="$command_path.$word"
                fi
                ;;
        esac
        index=$((index + 1))
    done
    case "$command_path" in
        "")
            COMPREPLY=( $(compgen -W "--help -h -v --verbose --no-verbose run" -- "$cur") )
            ;;
        "run")
            COMPREPLY=( $(compgen -W "--help -h" -- "$cur") )
            ;;
    esac
}
complete -F _tool_completion tool
)bash";

static int32_t completion_fixture(const char *name, char *buffer, ft_size_t size)
{
    cli_option option = {};
    cli_command command = {};
    cli_command child = {};

    option.long_name = "verbose";
    option.short_name = 'v';
    command.name = "tool";
    command.options = &option;
    command.option_count = 1;
    command.subcommands = &child;
    command.subcommand_count = 1;
    child.name = "run";
    return (cli_generate_completion_script(&command, name, buffer, size));
}

FT_TEST(test_cli_completion_exact_script)
{
    char output[2048] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture("tool", output, sizeof(output)));
    FT_ASSERT_EQ(0, std::strcmp(EXPECTED_SCRIPT, output));
    return (1);
}

FT_TEST(test_cli_completion_null_command)
{
    char output[16] = {};

    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_generate_completion_script(
        ft_nullptr, "tool", output, sizeof(output)));
    return (1);
}

FT_TEST(test_cli_completion_null_destination)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, completion_fixture("tool", ft_nullptr, 64));
    return (1);
}

FT_TEST(test_cli_completion_capacity_zero)
{
    constexpr ft_size_t capacity = 0;
    char output[capacity + 1];

    std::memset(output, '#', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, completion_fixture("tool", output, capacity));
    FT_ASSERT_EQ('#', output[capacity]);
    return (1);
}

FT_TEST(test_cli_completion_capacity_one)
{
    constexpr ft_size_t capacity = 1;
    char output[capacity + 1];

    std::memset(output, '#', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, completion_fixture("tool", output, capacity));
    FT_ASSERT_EQ('#', output[capacity]);
    FT_ASSERT_EQ('\0', output[0]);
    return (1);
}

FT_TEST(test_cli_completion_capacity_exact)
{
    constexpr ft_size_t capacity = sizeof(EXPECTED_SCRIPT);
    char output[capacity + 1];

    std::memset(output, '#', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture("tool", output, capacity));
    FT_ASSERT_EQ('#', output[capacity]);
    FT_ASSERT_EQ(0, std::memcmp(output, EXPECTED_SCRIPT, capacity));
    return (1);
}

FT_TEST(test_cli_completion_capacity_one_short)
{
    constexpr ft_size_t capacity = sizeof(EXPECTED_SCRIPT) - 1;
    char output[capacity + 1];

    std::memset(output, '#', sizeof(output));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, completion_fixture("tool", output, capacity));
    FT_ASSERT_EQ('#', output[capacity]);
    FT_ASSERT_EQ('\0', output[capacity - 1]);
    FT_ASSERT_EQ(0, std::memcmp(output, EXPECTED_SCRIPT, capacity - 1));
    return (1);
}

FT_TEST(test_cli_completion_program_null)
{
    char output[2048] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture(ft_nullptr, output, sizeof(output)));
    FT_ASSERT(std::strstr(output, "\n_libft_completion()\n") != ft_nullptr);
    FT_ASSERT(std::strstr(output,
        "\ncomplete -F _libft_completion libft\n") != ft_nullptr);
    return (1);
}

FT_TEST(test_cli_completion_program_empty)
{
    char output[2048] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture("", output, sizeof(output)));
    FT_ASSERT(std::strstr(output, "\n_libft_completion()\n") != ft_nullptr);
    FT_ASSERT(std::strstr(output,
        "\ncomplete -F _libft_completion libft\n") != ft_nullptr);
    return (1);
}

FT_TEST(test_cli_completion_program_hyphen)
{
    char output[2048] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture("my-tool", output, sizeof(output)));
    FT_ASSERT(std::strstr(output, "\n_my_tool_completion()\n") != ft_nullptr);
    FT_ASSERT(std::strstr(output,
        "\ncomplete -F _my_tool_completion my-tool\n") != ft_nullptr);
    return (1);
}

FT_TEST(test_cli_completion_program_space)
{
    char output[2048] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture("my tool", output, sizeof(output)));
    FT_ASSERT(std::strstr(output, "\n_my_tool_completion()\n") != ft_nullptr);
    FT_ASSERT(std::strstr(output,
        "\ncomplete -F _my_tool_completion 'my tool'\n") != ft_nullptr);
    return (1);
}

FT_TEST(test_cli_completion_program_apostrophe)
{
    char output[2048] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture("a'b", output, sizeof(output)));
    FT_ASSERT(std::strstr(output, "\n_a_b_completion()\n") != ft_nullptr);
    FT_ASSERT(std::strstr(output,
        "\ncomplete -F _a_b_completion 'a'\\''b'\n") != ft_nullptr);
    return (1);
}

FT_TEST(test_cli_completion_program_leading_dash)
{
    char output[2048] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, completion_fixture("-tool", output, sizeof(output)));
    FT_ASSERT(std::strstr(output, "\n__tool_completion()\n") != ft_nullptr);
    FT_ASSERT(std::strstr(output,
        "\ncomplete -F __tool_completion -- -tool\n") != ft_nullptr);
    return (1);
}

FT_TEST(test_cli_completion_duplicate_children_leave_buffer_untouched)
{
    cli_command command = {};
    cli_command children[2] = {};
    char output[] = "untouched";

    command.name = "tool";
    command.subcommands = children;
    command.subcommand_count = 2;
    children[0].name = "run";
    children[1].name = "run";
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, cli_generate_completion_script(
        &command, "tool", output, sizeof(output)));
    FT_ASSERT_EQ(0, std::memcmp(output, "untouched", sizeof(output)));
    return (1);
}

FT_TEST(test_cli_completion_value_rules_are_path_specific)
{
    cli_command command = {};
    cli_command child = {};
    cli_option options[2] = {};
    char output[2048] = {};

    options[0].long_name = "output";
    options[0].short_name = 'o';
    options[0].type = CLI_OPTION_STRING;
    options[1].long_name = "jobs";
    options[1].short_name = 'j';
    options[1].type = CLI_OPTION_INT64;
    command.name = "tool";
    command.options = options;
    command.option_count = 1;
    child.name = "run";
    child.options = options + 1;
    child.option_count = 1;
    command.subcommands = &child;
    command.subcommand_count = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_generate_completion_script(
        &command, "tool", output, sizeof(output)));
    FT_ASSERT(std::strstr(output, R"bash(        case "$command_path:$word" in
            ":--output"|":-o") index=$((index + 2)); continue ;;
            "run:--jobs"|"run:-j") index=$((index + 2)); continue ;;
        esac
        case "$word" in
            -*)
                ;;
)bash") != ft_nullptr);
    return (1);
}
