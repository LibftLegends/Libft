#include "../test_internal.hpp"
#include "../../Modules/CLI/cli.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include <cstdio>
#include <cstring>

FT_TEST(test_cli_validate_null_root)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_validate(ft_nullptr));
    return (1);
}

FT_TEST(test_cli_validate_missing_positionals)
{
    cli_command command = {};

    command.name = "tool";
    command.positional_capacity = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_validate(&command));
    return (1);
}

FT_TEST(test_cli_validate_missing_options)
{
    cli_command command = {};

    command.name = "tool";
    command.option_count = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_validate(&command));
    return (1);
}

FT_TEST(test_cli_validate_missing_children)
{
    cli_command command = {};

    command.name = "tool";
    command.subcommand_count = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_validate(&command));
    return (1);
}

FT_TEST(test_cli_validate_empty_root)
{
    cli_command command = {};

    command.name = "tool";
    command.name = "";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_validate(&command));
    return (1);
}

FT_TEST(test_cli_validate_empty_option)
{
    cli_command command = {};

    command.name = "tool";
    cli_option option = {};
    option.long_name = "";
    command.options = &option;
    command.option_count = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_validate(&command));
    return (1);
}

FT_TEST(test_cli_validate_empty_child)
{
    cli_command command = {};

    command.name = "tool";
    cli_command child = {};
    child.name = "";
    command.subcommands = &child;
    command.subcommand_count = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_validate(&command));
    return (1);
}

static int32_t check_cli_child_index(ft_size_t count, ft_bool duplicate,
    ft_bool deny, ft_size_t expected_attempts, int32_t expected_status)
{
    cli_command root = {};
    cli_command children[40] = {};
    char names[40][16];
    test_cma_failure_controller controller;
    ft_size_t index = 0;

    root.name = "tool";
    root.subcommands = children;
    root.subcommand_count = count;
    root.selected_subcommand = &children[2];
    while (index < count)
    {
        std::snprintf(names[index], sizeof(names[index]), "cmd%u",
            static_cast<uint32_t>(index));
        children[index].name = names[index];
        ++index;
    }
    if (duplicate)
        children[count - 1].name = children[0].name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    if (deny)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
            controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    const int32_t status = cli_validate(&root);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t remaining = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT_EQ(expected_status, status);
    FT_ASSERT_EQ(expected_attempts, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, remaining);
    if (deny)
    {
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
        FT_ASSERT(failure.size >= 128 * sizeof(const char *));
    }
    FT_ASSERT(root.selected_subcommand == &children[2]);
    return (1);
}

FT_TEST(test_cli_validate_heap_children)
{
    return (check_cli_child_index(40, FT_FALSE, FT_FALSE, 1,
        FT_ERR_SUCCESS));
}

FT_TEST(test_cli_validate_heap_fallback)
{
    return (check_cli_child_index(40, FT_FALSE, FT_TRUE, 1,
        FT_ERR_SUCCESS));
}

FT_TEST(test_cli_validate_duplicate_heap)
{
    return (check_cli_child_index(40, FT_TRUE, FT_FALSE, 1,
        FT_ERR_ALREADY_EXISTS));
}

FT_TEST(test_cli_validate_duplicate_fallback)
{
    return (check_cli_child_index(40, FT_TRUE, FT_TRUE, 1,
        FT_ERR_ALREADY_EXISTS));
}

FT_TEST(test_cli_validate_stack_limit)
{
    return (check_cli_child_index(32, FT_FALSE, FT_FALSE, 0,
        FT_ERR_SUCCESS));
}

FT_TEST(test_cli_validate_above_stack_limit)
{
    return (check_cli_child_index(33, FT_FALSE, FT_FALSE, 1,
        FT_ERR_SUCCESS));
}

FT_TEST(test_cli_validate_preserves_parse)
{
    cli_command root = {};
    cli_command child = {};
    cli_option option = {};
    const char *positionals[1] = {};
    const char *arguments[] = {"tool", "run", "--verbose", "log"};

    root.name = "tool";
    root.subcommands = &child;
    root.subcommand_count = 1;
    child.name = "run";
    child.options = &option;
    child.option_count = 1;
    child.positionals = positionals;
    child.positional_capacity = 1;
    option.long_name = "verbose";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_parse(&root, 4, arguments));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_validate(&root));
    FT_ASSERT(root.selected_subcommand == &child);
    FT_ASSERT(child.options == &option);
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(FT_TRUE, option.value_bool);
    FT_ASSERT_EQ(1U, child.positional_count);
    FT_ASSERT(positionals[0] == arguments[3]);
    return (1);
}
