#include "test_config_writer_fixture.hpp"

static int32_t config_test_stage_error(const char *suffix, int32_t fail_on,
    int32_t close_error, ft_bool sync_file, ft_bool sync_directory)
{
    config_test_file file;
    config_writer_input input;
    char section[] = "s";
    char key[] = "name";
    char value[] = "new";
    FT_ASSERT(file.create("old", suffix));
    FT_ASSERT(input.set(section, key, value));
    config_stage stage;
    stage.fail_on = fail_on;
    stage.close_error = close_error;
    if (sync_file)
        cmp_test_set_file_sync_failure(FT_ERR_IO);
    if (sync_directory)
        cmp_test_set_directory_sync_failure(FT_ERR_IO);
    const int32_t result = config_write_file(input.data, file.path);
    cmp_test_clear_sync_failures();
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT(stage.cleaned());
    FT_ASSERT(stage.size > 2U && stage.size < sizeof(stage.payload));
    if (fail_on || sync_file)
        FT_ASSERT_EQ(FT_ERR_IO, stage.prior);
    else
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stage.prior);
    if (fail_on == 2)
    {
        FT_ASSERT_EQ(2, stage.writes);
        FT_ASSERT_EQ(2, stage.prefix);
        FT_ASSERT(stage.offset_ok);
        FT_ASSERT_EQ(stage.size - 2U, stage.remainder);
    }
    else if (fail_on == 1)
    {
        FT_ASSERT_EQ(1, stage.writes);
        FT_ASSERT_EQ(0, stage.prefix);
    }
    else
        FT_ASSERT_EQ(stage.size, static_cast<ft_size_t>(stage.prefix));
    if (sync_directory)
    {
        FT_ASSERT(config_file_matches(file.path, stage.payload));
        config_data *parsed = config_reload_file(file.path);
        FT_ASSERT(parsed && parsed->entry_count == 1U);
        FT_ASSERT(config_test_row(parsed, 0U, "s", "name", "new"));
        config_data_free(parsed);
    }
    else
        FT_ASSERT(config_file_matches(file.path, "old"));
    return (1);
}

// CFG-O-01
FT_TEST(test_config_stage_ini_sync)
{
    return (config_test_stage_error(".ini", 0, FT_ERR_SUCCESS, FT_TRUE, FT_FALSE));
}

// CFP-W16
FT_TEST(test_config_stage_json_sync)
{
    return (config_test_stage_error(".json", 0, FT_ERR_SUCCESS, FT_TRUE, FT_FALSE));
}

// CFP-W17
FT_TEST(test_config_stage_ini_directory_sync)
{
    return (config_test_stage_error(".ini", 0, FT_ERR_SUCCESS, FT_FALSE, FT_TRUE));
}

// CFP-W18
FT_TEST(test_config_stage_json_directory_sync)
{
    return (config_test_stage_error(".json", 0, FT_ERR_SUCCESS, FT_FALSE, FT_TRUE));
}

// CFP-W20
FT_TEST(test_config_stage_ini_first_write)
{
    return (config_test_stage_error(".ini", 1, FT_ERR_SUCCESS, FT_FALSE, FT_FALSE));
}

// CFP-W21
FT_TEST(test_config_stage_ini_short_prefix)
{
    return (config_test_stage_error(".ini", 2, FT_ERR_SUCCESS, FT_FALSE, FT_FALSE));
}

// CFP-W22
FT_TEST(test_config_stage_ini_close)
{
    return (config_test_stage_error(".ini", 0, FT_ERR_IO, FT_FALSE, FT_FALSE));
}

// CFP-W23
FT_TEST(test_config_stage_ini_first_error_wins)
{
    return (config_test_stage_error(".ini", 1, FT_ERR_INVALID_STATE, FT_FALSE, FT_FALSE));
}

// CFP-I02
FT_TEST(test_config_stage_json_first_write)
{
    return (config_test_stage_error(".json", 1, FT_ERR_SUCCESS, FT_FALSE, FT_FALSE));
}

// CFP-I03
FT_TEST(test_config_stage_json_close)
{
    return (config_test_stage_error(".json", 0, FT_ERR_IO, FT_FALSE, FT_FALSE));
}

// CFP-I01
FT_TEST(test_config_write_empty_json_bytes)
{
    config_test_file file;
    config_writer_input input;
    FT_ASSERT(file.create("old", ".json"));
    FT_ASSERT(input.data);
    config_stage stage;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_write_file(input.data, file.path));
    FT_ASSERT(stage.cleaned());
    FT_ASSERT(config_file_matches(file.path, "{\n}\n"));
    return (1);
}

// CFP-W19
FT_TEST(test_config_replacement_directory_target)
{
    config_test_file file;
    config_writer_input input;
    char sentinel[600];
    char key[] = "key";
    char value[] = "new";

    FT_ASSERT(file.create(""));
    FT_ASSERT_EQ(0, std::remove(file.path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_create_directory(file.path, 0700));
    std::snprintf(sentinel, sizeof(sentinel), "%s/marker", file.path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(sentinel, "kept", 4U));
    FT_ASSERT(input.set(ft_nullptr, key, value));
    config_stage stage;
    const int32_t result = config_write_file(input.data, file.path);
    const ft_bool preserved = config_file_matches(sentinel, "kept");
    FT_ASSERT_EQ(0, std::remove(sentinel));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_remove_directory(file.path));
    FT_ASSERT(result != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stage.prior);
    FT_ASSERT_EQ(8, stage.prefix);
    FT_ASSERT(stage.cleaned());
    FT_ASSERT(preserved);
    return (1);
}
