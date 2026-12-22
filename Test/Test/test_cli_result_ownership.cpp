#include "test_cli_result_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstring>

template <typename Scenario>
static int32_t check_cli_ownership(ft_size_t denial, Scenario scenario)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    if (denial != 0)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
            controller, TEST_CMA_FAILURE_ALLOCATE, denial));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const ft_bool passed = scenario(controller);
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t attempts = controller.allocation_attempts;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    if (denial != 0)
        FT_ASSERT_EQ(denial, attempts);
    FT_ASSERT_EQ(FT_TRUE, passed);
    return (1);
}

static ft_bool cli_matches_value(cli_command &command, const char *expected)
{
    const char *value = ft_nullptr;

    return (cli_get_string(&command, "value", &value) == FT_ERR_SUCCESS
        && value != ft_nullptr && std::strcmp(value, expected) == 0);
}

FT_TEST(test_cli_config_duplicate_string_replaces_owner)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t status = cli_merge_config_text(&command, "value=old\nvalue=new");
        const ft_bool passed = status == FT_ERR_SUCCESS && controller.allocation_slots == 2
            && option.value_string_storage != ft_nullptr && cli_matches_value(command, "new");
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_config_preserves_owner_after_wrapper)
{
    FT_ASSERT_EQ(1, check_cli_ownership(3,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t seed = cli_merge_config_text(&command, "value=old");
        ft_string *owner = option.value_string_storage;
        const char *bytes = option.value_string;
        const int32_t status = cli_merge_config_text(&command,
            "value=another ordinary string");
        const ft_bool passed = status == FT_ERR_NO_MEMORY
            && seed == FT_ERR_SUCCESS && owner != ft_nullptr
            && option.value_string_storage == owner && option.value_string == bytes
            && controller.allocation_slots == 2 && cli_matches_value(command, "old");
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_config_preserves_owner_after_buffer)
{
    FT_ASSERT_EQ(1, check_cli_ownership(4,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t seed = cli_merge_config_text(&command, "value=old");
        ft_string *owner = option.value_string_storage;
        const char *bytes = option.value_string;
        const int32_t status = cli_merge_config_text(&command,
            "value=another ordinary string");
        const ft_bool passed = status == FT_ERR_NO_MEMORY
            && seed == FT_ERR_SUCCESS && owner != ft_nullptr
            && option.value_string_storage == owner && option.value_string == bytes
            && controller.allocation_slots == 2 && cli_matches_value(command, "old");
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_config_preserves_owner_after_late_syntax)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t seed = cli_merge_config_text(&command, "value=old");
        ft_string *owner = option.value_string_storage;
        const char *bytes = option.value_string;
        const int32_t status = cli_merge_config_text(&command,
            "value=another ordinary string\n=bad");
        const ft_bool passed = status == FT_ERR_INVALID_ARGUMENT
            && seed == FT_ERR_SUCCESS && owner != ft_nullptr
            && option.value_string_storage == owner && option.value_string == bytes
            && controller.allocation_slots == 2 && cli_matches_value(command, "old");
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_config_temporary_text_failure)
{
    FT_ASSERT_EQ(1, check_cli_ownership(1,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_INT64);
        option.present = FT_TRUE;
        option.value_int64 = 18;
        const int32_t status = cli_merge_config_text(&command, "value=123456789012345678");
        const ft_bool passed = status == FT_ERR_NO_MEMORY && controller.allocation_slots == 0
            && option.present && option.value_int64 == 18;
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_parse_success_releases_config_owner)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t seed = cli_merge_config_text(&command, "value=old");
        const char *argv[] = {"tool", "--value", "new"};
        const int32_t status = cli_parse(&command, 3, argv);
        const ft_bool passed = status == FT_ERR_SUCCESS && seed == FT_ERR_SUCCESS
            && controller.allocation_slots == 0 && option.value_string_storage == ft_nullptr
            && option.value_string == argv[2] && cli_matches_value(command, "new");
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_parse_failure_keeps_config_owner)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t seed = cli_merge_config_text(&command, "value=old");
        ft_string *owner = option.value_string_storage;
        const char *bytes = option.value_string;
        const char *argv[] = {"tool", "--value", "new", "--unknown"};
        const int32_t status = cli_parse(&command, 4, argv);
        const ft_bool passed = status == FT_ERR_NOT_FOUND
            && seed == FT_ERR_SUCCESS && owner != ft_nullptr
            && option.value_string_storage == owner && option.value_string == bytes
            && controller.allocation_slots == 2 && cli_matches_value(command, "old");
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_reset_root_owned_value)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t seed = cli_merge_config_text(&command, "value=old");
        const ft_size_t before = controller.allocation_slots;
        cli_reset_command(&command);
        const ft_bool passed = seed == FT_ERR_SUCCESS && before == 2
            && controller.allocation_slots == 0 && command.options == &option
            && command.option_count == 1 && option.value_string_storage == ft_nullptr
            && !option.present && option.value_string == ft_nullptr;
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_reset_both_branches)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option options[2] = {};
        cli_command children[2] = {};
        cli_command command = {};
        children[0] = single_option_command(options[0], CLI_OPTION_STRING);
        children[1] = single_option_command(options[1], CLI_OPTION_STRING);
        children[0].name = "left";
        children[1].name = "right";
        command.name = "tool";
        command.subcommands = children;
        command.subcommand_count = 2;
        command.selected_subcommand = children;
        const int32_t status = cli_merge_config_text(&command,
            "left.value=abc\nright.value=def");
        const ft_size_t before = controller.allocation_slots;
        cli_reset_command(&command);
        const ft_bool passed = status == FT_ERR_SUCCESS && before == 4
            && controller.allocation_slots == 0 && command.selected_subcommand == ft_nullptr
            && command.subcommands == children && !options[0].present && !options[1].present
            && !options[0].value_string_storage && !options[1].value_string_storage;
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_reset_twice_and_reuse)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t seed = cli_merge_config_text(&command, "value=old");
        cli_reset_command(&command);
        cli_reset_command(&command);
        const ft_bool passed = seed == FT_ERR_SUCCESS && controller.allocation_slots == 0
            && cli_merge_config_text(&command, "value=new") == FT_ERR_SUCCESS
            && cli_matches_value(command, "new") && controller.allocation_slots == 2;
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_reset_preserves_borrowed_argument)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        char bytes[] = "borrowed";
        const char *argv[] = {"tool", "--value", bytes};
        const int32_t status = cli_parse(&command, 3, argv);
        const ft_bool borrowed = option.value_string == bytes;
        cli_reset_command(&command);
        const ft_bool passed = status == FT_ERR_SUCCESS && borrowed
            && controller.allocation_slots == 0 && !option.value_string
            && std::strcmp(bytes, "borrowed") == 0;
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_parse_large_tree_success)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option options[9] = {};
        cli_command command = {};
        const char *names[] = {"a", "b", "c", "d", "e", "f", "g", "i", "j"};
        const char *values[9] = {"previous"};
        const char *argv[] = {"tool", "--j", "1", "2", "3", "4", "5", "6", "7", "8", "9"};

        command.name = "tool";
        command.options = options;
        command.option_count = 9;
        command.positionals = values;
        command.positional_count = 1;
        command.positional_capacity = 9;
        ft_size_t index = 0;
        while (index < 9)
        {
            options[index].long_name = names[index];
            ++index;
        }
        const int32_t status = cli_parse(&command, 11, argv);
        return (status == FT_ERR_SUCCESS && options[8].present && options[8].value_bool
            && command.positional_count == 9 && values[0] == argv[2] && values[8] == argv[10]
            && controller.allocation_slots == 0);
    }));
    return (1);
}

FT_TEST(test_cli_parse_large_tree_option_denial)
{
    FT_ASSERT_EQ(1, check_cli_ownership(1,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option options[9] = {};
        cli_command command = {};
        const char *names[] = {"a", "b", "c", "d", "e", "f", "g", "i", "j"};
        const char *values[9] = {"previous"};
        const char *argv[] = {"tool", "--j", "1", "2", "3", "4", "5", "6", "7", "8", "9"};

        command.name = "tool";
        command.options = options;
        command.option_count = 9;
        command.positionals = values;
        command.positional_count = 1;
        command.positional_capacity = 9;
        ft_size_t index = 0;
        while (index < 9)
        {
            options[index].long_name = names[index];
            ++index;
        }
        const int32_t status = cli_parse(&command, 11, argv);
        return (status == FT_ERR_NO_MEMORY && !options[8].present
            && command.positional_count == 1 && std::strcmp(values[0], "previous") == 0
            && controller.allocation_slots == 0);
    }));
    return (1);
}

FT_TEST(test_cli_parse_large_tree_positional_denial)
{
    FT_ASSERT_EQ(1, check_cli_ownership(2,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option options[9] = {};
        cli_command command = {};
        const char *names[] = {"a", "b", "c", "d", "e", "f", "g", "i", "j"};
        const char *values[9] = {"previous"};
        const char *argv[] = {"tool", "--j", "1", "2", "3", "4", "5", "6", "7", "8", "9"};

        command.name = "tool";
        command.options = options;
        command.option_count = 9;
        command.positionals = values;
        command.positional_count = 1;
        command.positional_capacity = 9;
        ft_size_t index = 0;
        while (index < 9)
        {
            options[index].long_name = names[index];
            ++index;
        }
        const int32_t status = cli_parse(&command, 11, argv);
        return (status == FT_ERR_NO_MEMORY && !options[8].present
            && command.positional_count == 1 && std::strcmp(values[0], "previous") == 0
            && controller.allocation_slots == 0);
    }));
    return (1);
}

FT_TEST(test_cli_config_many_lines_success)
{
    FT_ASSERT_EQ(1, check_cli_ownership(0,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t status = cli_merge_config_text(&command,
            "value=a\nvalue=b\nvalue=c\nvalue=d\nvalue=e\n"
            "value=f\nvalue=g\nvalue=h\nvalue=i");
        const ft_bool passed = status == FT_ERR_SUCCESS && cli_matches_value(command, "i")
            && controller.allocation_slots == 2;
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}

FT_TEST(test_cli_config_many_lines_denial)
{
    FT_ASSERT_EQ(1, check_cli_ownership(1,
        [](const test_cma_failure_controller &controller) -> ft_bool
    {
        cli_option option = {};
        cli_command command = single_option_command(option, CLI_OPTION_STRING);
        const int32_t status = cli_merge_config_text(&command,
            "value=a\nvalue=b\nvalue=c\nvalue=d\nvalue=e\n"
            "value=f\nvalue=g\nvalue=h\nvalue=i");
        const ft_bool passed = status == FT_ERR_NO_MEMORY && !option.present
            && controller.allocation_slots == 0;
        cli_reset_command(&command);
        return (passed);
    }));
    return (1);
}
