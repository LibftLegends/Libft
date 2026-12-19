#include "test_cli_result_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/CMA/CMA.hpp"

FT_TEST(test_cli_config_null_command)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cli_merge_config_text(ft_nullptr, "value=1"));
    return (1);
}

FT_TEST(test_cli_config_null_text)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_merge_config_text(&command, ft_nullptr));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_empty_text)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cli_merge_config_text(&command, ""));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_empty_key)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cli_merge_config_text(&command, "=1"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_unknown_key)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        cli_merge_config_text(&command, "missing=1"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_number_without_value)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cli_merge_config_text(&command, "value"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_late_invalid)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cli_merge_config_text(&command, "value=23\n=4"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_blank_lines)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "  \n\t \r\nvalue=29\n  \n"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(29, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_hash_comment)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "#value=1\nvalue=29"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(29, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_semicolon_comment)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, " ;value=1\nvalue=29"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(29, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_deep_path)
{
    cli_option option = {};
    cli_command leaf = single_option_command(option, CLI_OPTION_INT64);
    cli_command child = {};
    cli_command root = {};

    leaf.name = "leaf";
    child.name = "child";
    child.subcommands = &leaf;
    child.subcommand_count = 1;
    root.name = "tool";
    root.subcommands = &child;
    root.subcommand_count = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cli_merge_config_text(&root, "child.leaf.value=32"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(32, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_empty_path_segment)
{
    cli_option option = {};
    cli_command leaf = single_option_command(option, CLI_OPTION_INT64);
    cli_command child = {};
    cli_command root = {};

    leaf.name = "leaf";
    child.name = "child";
    child.subcommands = &leaf;
    child.subcommand_count = 1;
    root.name = "tool";
    root.subcommands = &child;
    root.subcommand_count = 1;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        cli_merge_config_text(&root, "child..leaf.value=32"));
    FT_ASSERT_EQ(FT_FALSE, option.present);
    FT_ASSERT_EQ(0, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_empty_option_name)
{
    cli_option option = {};
    cli_command leaf = single_option_command(option, CLI_OPTION_INT64);
    cli_command child = {};
    cli_command root = {};

    leaf.name = "leaf";
    child.name = "child";
    child.subcommands = &leaf;
    child.subcommand_count = 1;
    root.name = "tool";
    root.subcommands = &child;
    root.subcommand_count = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cli_merge_config_text(&root, "child.=\"bad\""));
    FT_ASSERT_EQ(FT_FALSE, option.present);
    FT_ASSERT_EQ(0, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_bad_double_preserves_value)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_DOUBLE);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=4.25"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cli_merge_config_text(&command, "value=3x"));
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(4.25, option.value_double);
    FT_ASSERT(option.value_string == ft_nullptr);
    FT_ASSERT(option.value_string_storage == ft_nullptr);
    return (1);
}

FT_TEST(test_cli_config_explicit_empty)
{
    cli_option options[2] = {};
    cli_command command = single_option_command(options[0], CLI_OPTION_STRING);

    command.option_count = 2;
    options[1].long_name = "number";
    options[1].type = CLI_OPTION_INT64;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value="));
    FT_ASSERT_EQ(FT_TRUE, options[0].present);
    FT_ASSERT(options[0].value_string_storage != ft_nullptr);
    FT_ASSERT(options[0].value_string == options[0].value_string_storage->c_str());
    FT_ASSERT_STR_EQ("", options[0].value_string);
    cli_reset_command(&command);
    return (1);
}

FT_TEST(test_cli_config_empty_before_record)
{
    cli_option options[2] = {};
    cli_command command = single_option_command(options[0], CLI_OPTION_STRING);

    command.option_count = 2;
    options[1].long_name = "number";
    options[1].type = CLI_OPTION_INT64;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=  \nnumber=3"));
    FT_ASSERT_EQ(FT_TRUE, options[0].present);
    FT_ASSERT(options[0].value_string_storage != ft_nullptr);
    FT_ASSERT(options[0].value_string == options[0].value_string_storage->c_str());
    FT_ASSERT_STR_EQ("", options[0].value_string);
    FT_ASSERT_EQ(3, options[1].value_int64);
    cli_reset_command(&command);
    return (1);
}

FT_TEST(test_cli_config_duplicate_value)
{
    cli_option options[2] = {};
    cli_command command = single_option_command(options[0], CLI_OPTION_STRING);

    command.option_count = 2;
    options[1].long_name = "number";
    options[1].type = CLI_OPTION_INT64;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=old\nvalue=new"));
    FT_ASSERT_EQ(FT_TRUE, options[0].present);
    FT_ASSERT(options[0].value_string_storage != ft_nullptr);
    FT_ASSERT(options[0].value_string == options[0].value_string_storage->c_str());
    FT_ASSERT_STR_EQ("new", options[0].value_string);
    cli_reset_command(&command);
    return (1);
}

FT_TEST(test_cli_config_string_without_value)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=original"));
    ft_string *owner = option.value_string_storage;
    const char *bytes = option.value_string;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cli_merge_config_text(&command, "value"));
    FT_ASSERT(owner == option.value_string_storage);
    FT_ASSERT(bytes == option.value_string);
    FT_ASSERT_STR_EQ("original", option.value_string);
    cli_reset_command(&command);
    return (1);
}

FT_TEST(test_cli_config_late_string_failure)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=original"));
    ft_string *owner = option.value_string_storage;
    const char *bytes = option.value_string;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cli_merge_config_text(&command, "value=changed\n=broken"));
    FT_ASSERT(owner == option.value_string_storage);
    FT_ASSERT(bytes == option.value_string);
    FT_ASSERT_STR_EQ("original", option.value_string);
    cli_reset_command(&command);
    return (1);
}

FT_TEST(test_cli_config_empty_preserves_storage)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_STRING);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=original"));
    ft_string *owner = option.value_string_storage;
    const char *bytes = option.value_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cli_merge_config_text(&command, ""));
    FT_ASSERT(owner == option.value_string_storage);
    FT_ASSERT(bytes == option.value_string);
    FT_ASSERT_STR_EQ("original", option.value_string);
    cli_reset_command(&command);
    return (1);
}

FT_TEST(test_cli_config_file_null_command)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_merge_config_file(ft_nullptr, "cli_settings.cfg"));
    return (1);
}

FT_TEST(test_cli_config_file_null_path)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER,
        cli_merge_config_file(&command, ft_nullptr));
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_file_missing_path)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED,
        cli_merge_config_file(&command, "tmp/cli_5b7_missing/settings.cfg"));
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_file_embedded_null)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    char path[512];
    const char content[] = "value=23\0value=99";

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "cli_config_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, content, sizeof(content) - 1));
    const int32_t status = cli_merge_config_file(&command, path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_file_late_rejection)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    char path[512];
    const char content[] = "value=23\n=bad";

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "cli_config_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, content, sizeof(content) - 1));
    const int32_t status = cli_merge_config_file(&command, path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}

FT_TEST(test_cli_config_file_read_storage_denied)
{
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    char path[512];
    const char content[] = "value=23";

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "cli_config_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, content, sizeof(content) - 1));
    cma_set_alloc_limit(1);
    const int32_t status = cli_merge_config_file(&command, path);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(19, option.value_int64);
    return (1);
}
