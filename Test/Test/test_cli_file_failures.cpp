#include "test_cli_result_fixture.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstdio>

#ifdef LIBFT_TEST_BUILD
struct cli_file_observation
{
    ft_bool short_read;
    ft_bool fail_close;
    ft_size_t requested;
    ft_size_t received;
    ft_size_t reads;
    ft_size_t closes;
    int32_t close_status;
};

static thread_local cli_file_observation g_cli_file;

static ft_size_t cli_file_read(char *buffer, ft_size_t count, FILE *stream)
{
    ++g_cli_file.reads;
    g_cli_file.requested = count;
    if (count && g_cli_file.short_read)
        --count;
    g_cli_file.received = std::fread(buffer, 1, count, stream);
    return (g_cli_file.received);
}

static int32_t cli_file_close(FILE *stream)
{
    ++g_cli_file.closes;
    g_cli_file.close_status = ft_fclose(stream);
    if (g_cli_file.fail_close)
        return (FT_ERR_IO);
    return (g_cli_file.close_status);
}

static int32_t check_cli_file_failure(ft_bool short_read, ft_bool fail_close,
    ft_bool fail_buffer)
{
    test_cma_failure_controller controller;
    cli_option option = {};
    cli_command command = single_option_command(option, CLI_OPTION_INT64);
    const char contents[] = "value=42";
    char path[512];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cli_merge_config_text(&command, "value=19"));
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "cli_error_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, contents, sizeof(contents) - 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    if (fail_buffer)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
            controller, TEST_CMA_FAILURE_ALLOCATE));
    }
    const auto previous_read = file_read_all_read_for_test;
    const auto previous_close = file_read_all_close_for_test;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cli_file = {};
    g_cli_file.short_read = short_read;
    g_cli_file.fail_close = fail_close;
    g_cma_malloc_failure_for_test = {};
    file_read_all_read_for_test = cli_file_read;
    file_read_all_close_for_test = cli_file_close;
    const int32_t status = cli_merge_config_file(&command, path);
    file_read_all_read_for_test = previous_read;
    file_read_all_close_for_test = previous_close;
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(1U, g_cli_file.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_cli_file.close_status);
    FT_ASSERT_EQ(FT_TRUE, option.present);
    FT_ASSERT_EQ(19, option.value_int64);
    if (fail_buffer)
    {
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
        FT_ASSERT_EQ(sizeof(contents), failure.size);
        FT_ASSERT_EQ(0U, g_cli_file.reads);
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_IO, status);
        FT_ASSERT_EQ(1U, g_cli_file.reads);
        FT_ASSERT_EQ(sizeof(contents) - 1, g_cli_file.requested);
        FT_ASSERT_EQ(sizeof(contents) - 1 - short_read, g_cli_file.received);
    }
    return (1);
}

FT_TEST(test_cli_config_file_short_read)
{
    FT_ASSERT_EQ(1, check_cli_file_failure(FT_TRUE, FT_FALSE, FT_FALSE));
    return (1);
}

FT_TEST(test_cli_config_file_close_failure)
{
    FT_ASSERT_EQ(1, check_cli_file_failure(FT_FALSE, FT_TRUE, FT_FALSE));
    return (1);
}

FT_TEST(test_cli_config_file_exact_buffer_denial)
{
    FT_ASSERT_EQ(1, check_cli_file_failure(FT_FALSE, FT_FALSE, FT_TRUE));
    return (1);
}

FT_TEST(test_cli_config_file_allocation_error_precedes_close)
{
    FT_ASSERT_EQ(1, check_cli_file_failure(FT_FALSE, FT_TRUE, FT_TRUE));
    return (1);
}
#endif
