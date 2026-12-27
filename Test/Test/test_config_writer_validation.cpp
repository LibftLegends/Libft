#include "test_config_writer_fixture.hpp"

// CFP-W01
FT_TEST(test_config_write_null_owner)
{
    config_test_file file;
    FT_ASSERT(file.create("old"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, config_write_file(ft_nullptr, file.path));
    FT_ASSERT(config_file_matches(file.path, "old"));
    return (1);
}

// CFP-W02
FT_TEST(test_config_write_null_path)
{
    config_writer_input input;
    config_probe probe;
    char key[] = "x";
    char value[] = "1";
    FT_ASSERT(input.set(ft_nullptr, key, value));
    pt_mutex_fail_lock_for_test = input.data->mutex;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, config_write_file(input.data, ft_nullptr));
    FT_ASSERT(pt_mutex_fail_lock_for_test == input.data->mutex);
    pt_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT(config_test_row(input.data, 0U, ft_nullptr, "x", "1"));
    return (1);
}

// CFP-W03
FT_TEST(test_config_write_bad_entries)
{
    config_test_file file;
    config_writer_input input;
    FT_ASSERT(file.create("old"));
    FT_ASSERT(input.data);
    input.data->entry_count = 1U;
    const int32_t status = config_write_file(input.data, file.path);
    input.data->entry_count = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    FT_ASSERT(config_file_matches(file.path, "old"));
    return (1);
}

// CFP-W04
FT_TEST(test_config_write_lock_error_retry)
{
    config_test_file file;
    config_writer_input input;
    config_probe probe;
    char key[] = "x";
    char value[] = "1";
    FT_ASSERT(file.create("old"));
    FT_ASSERT(input.set(ft_nullptr, key, value));
    pt_mutex_fail_lock_for_test = input.data->mutex;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, config_write_file(input.data, file.path));
    FT_ASSERT_EQ(ft_nullptr, pt_mutex_fail_lock_for_test);
    FT_ASSERT(config_file_matches(file.path, "old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_write_file(input.data, file.path));
    FT_ASSERT(config_file_matches(file.path, "x=1\n"));
    return (1);
}

// CFP-W05
FT_TEST(test_config_write_empty_path)
{
    config_writer_input input;
    char key[] = "x";
    char value[] = "1";
    FT_ASSERT(input.set(ft_nullptr, key, value));
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, config_write_file(input.data, ""));
    return (1);
}

// CFP-W06
FT_TEST(test_config_write_missing_parent)
{
    config_test_file file;
    config_writer_input input;
    char key[] = "x";
    char value[] = "1";
    char path[600];
    FT_ASSERT(file.create("old"));
    FT_ASSERT_EQ(0, std::remove(file.path));
    FT_ASSERT_EQ(0, file_exists(file.path));
    std::snprintf(path, sizeof(path), "%s/child.ini", file.path);
    FT_ASSERT(input.set(ft_nullptr, key, value));
    FT_ASSERT(config_write_file(input.data, path) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(0, file_exists(file.path));
    FT_ASSERT_EQ(0, file_exists(path));
    return (1);
}

static int32_t config_test_invalid_writer(char *section, char *key, char *value,
    const char *suffix)
{
    config_test_file file;
    config_writer_input input;
    FT_ASSERT(file.create("old", suffix));
    FT_ASSERT(input.set(section, key, value));
    config_stage stage;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, config_write_file(input.data, file.path));
    FT_ASSERT_EQ(0, stage.writes);
    FT_ASSERT(config_file_matches(file.path, "old"));
    return (1);
}

// CFP-W07
FT_TEST(test_config_reject_closing_bracket)
{
    char section[] = "a]";
    char key[] = "x";
    char value[] = "1";
    return (config_test_invalid_writer(section, key, value, ".ini"));
}

// CFP-W08
FT_TEST(test_config_reject_equals_key)
{
    char key[] = "x=y";
    char value[] = "1";
    return (config_test_invalid_writer(ft_nullptr, key, value, ".ini"));
}

// CFP-W09
FT_TEST(test_config_reject_semicolon_key)
{
    char key[] = ";x";
    char value[] = "1";
    return (config_test_invalid_writer(ft_nullptr, key, value, ".ini"));
}

// CFP-W10
FT_TEST(test_config_reject_hash_key)
{
    char key[] = "#x";
    char value[] = "1";
    return (config_test_invalid_writer(ft_nullptr, key, value, ".ini"));
}

// CFP-W11
FT_TEST(test_config_reject_leading_space)
{
    char key[] = "x";
    char value[] = " 1";
    return (config_test_invalid_writer(ft_nullptr, key, value, ".ini"));
}

// CFP-W12
FT_TEST(test_config_reject_trailing_space)
{
    char key[] = "x";
    char value[] = "1 ";
    return (config_test_invalid_writer(ft_nullptr, key, value, ".ini"));
}

// CFP-W13
FT_TEST(test_config_reject_carriage_return)
{
    char key[] = "x";
    char value[] = "a\rb";
    return (config_test_invalid_writer(ft_nullptr, key, value, ".ini"));
}

// CFP-W14
FT_TEST(test_config_reject_empty_value)
{
    char key[] = "x";
    char value[] = "";
    return (config_test_invalid_writer(ft_nullptr, key, value, ".ini"));
}

// CFP-W15
FT_TEST(test_config_reject_json_null_key)
{
    char value[] = "1";
    return (config_test_invalid_writer(ft_nullptr, ft_nullptr, value, ".json"));
}

// CFG-01
FT_TEST(test_config_reject_json_null_value)
{
    char key[] = "x";
    return (config_test_invalid_writer(ft_nullptr, key, ft_nullptr, ".json"));
}
