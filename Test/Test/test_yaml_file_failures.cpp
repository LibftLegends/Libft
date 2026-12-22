#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include "../../Modules/YAML/yaml_file_operations.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include <cerrno>

#ifdef LIBFT_TEST_BUILD

struct yaml_io_observation
{
    test_cma_failure_controller *controller;
    ft_size_t attempts_after_read;
    ft_bool deny_buffer;
    int32_t arm_status;
    ft_size_t reads;
    ft_size_t writes;
    ft_size_t closes;
    int64_t accepted;
    int32_t close_status;
    ft_bool read_failure;
    ft_bool close_failure;
};

static thread_local yaml_io_observation g_yaml_io;

static int64_t yaml_test_read(int32_t descriptor, void *data, ft_size_t size)
{
    ++g_yaml_io.reads;
    if (g_yaml_io.read_failure && g_yaml_io.reads == 2)
    {
        errno = EIO;
        return (-1);
    }
    const int64_t result = su_read(descriptor, data, size);
    if (result > 0)
    {
        g_yaml_io.accepted += result;
        g_yaml_io.attempts_after_read = g_yaml_io.controller->allocation_attempts;
        if (g_yaml_io.deny_buffer)
        {
            g_yaml_io.arm_status = test_cma_failure_controller_fail_next(
                *g_yaml_io.controller, TEST_CMA_FAILURE_ALLOCATE);
        }
    }
    return (result);
}

static int64_t yaml_test_write(int32_t descriptor, const void *bytes, ft_size_t size)
{
    ++g_yaml_io.writes;
    if (g_yaml_io.writes == 1 && size > 2
        && cmp_write(descriptor, bytes, 2, &g_yaml_io.accepted) == FT_ERR_SUCCESS)
        return (g_yaml_io.accepted);
    errno = EIO;
    return (-1);
}

static int32_t yaml_test_close(int32_t descriptor)
{
    ++g_yaml_io.closes;
    g_yaml_io.close_status = su_close(descriptor);
    if (g_yaml_io.close_failure)
    {
        errno = EIO;
        return (-1);
    }
    return (g_yaml_io.close_status);
}

static int32_t check_yaml_reader_io(ft_bool deny_buffer, ft_bool deny_close)
{
    char path[512];
    const char input[] = "name: Ada\n";
    test_cma_failure_controller controller;

    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "yaml_read_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(0, su_close(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, input, sizeof(input) - 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const yaml_file_operations previous = g_yaml_file_operations;
    g_yaml_io = {};
    g_yaml_io.controller = &controller;
    g_yaml_io.deny_buffer = deny_buffer;
    g_yaml_io.read_failure = !deny_buffer && !deny_close;
    g_yaml_io.close_failure = deny_close;
    g_yaml_file_operations = {yaml_test_read, yaml_test_close};
    yaml_value *root = yaml_read_from_file(path);
    g_yaml_file_operations = previous;
    g_yaml_io.controller = ft_nullptr;
    const ft_bool missing = root == ft_nullptr;
    yaml_free(root);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    const std::unique_ptr<yaml_value> retry(yaml_read_from_file(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_TRUE, missing);
    FT_ASSERT_EQ(g_yaml_io.attempts_after_read + 1, controller.allocation_attempts);
    FT_ASSERT_EQ(1U, g_yaml_io.closes);
    FT_ASSERT_EQ(0, g_yaml_io.close_status);
    FT_ASSERT_EQ(10, g_yaml_io.accepted);
    if (deny_buffer)
    {
        FT_ASSERT_EQ(1U, g_yaml_io.reads);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, g_yaml_io.arm_status);
        // Appending ten bytes grows the empty string to 16 plus its terminator.
        FT_ASSERT_EQ(17U, controller.denied_size);
    }
    else
        FT_ASSERT_EQ(2U, g_yaml_io.reads);
    FT_ASSERT(retry && retry->get_type() == YAML_MAP);
    return (1);
}

static int32_t check_yaml_writer_io(ft_bool deny_close)
{
    char path[512];
    yaml_value root;
    ft_string actual;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("hello", 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actual.initialize());
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "yaml_write_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(0, su_close(descriptor));
    const yaml_file_operations previous = g_yaml_file_operations;
    g_yaml_io = {};
    g_yaml_io.close_failure = deny_close;
    g_yaml_file_operations.close = yaml_test_close;
    if (!deny_close)
        su_set_write_syscall_hook(yaml_test_write);
    const int32_t status = yaml_write_to_file(path, &root);
    if (!deny_close)
        su_reset_write_syscall_hook();
    g_yaml_file_operations = previous;
    const int32_t read_status = file_read_all(path, actual);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(1U, g_yaml_io.closes);
    FT_ASSERT_EQ(0, g_yaml_io.close_status);
    if (deny_close)
        FT_ASSERT_EQ(0, std::strcmp("hello\n", actual.c_str()));
    else
    {
        FT_ASSERT_EQ(2U, g_yaml_io.writes);
        FT_ASSERT_EQ(2, g_yaml_io.accepted);
        FT_ASSERT_EQ(0, std::strcmp("he", actual.c_str()));
    }
    return (1);
}

FT_TEST(test_yaml_file_reader_denied_buffer)
{
    FT_ASSERT_EQ(1, check_yaml_reader_io(FT_TRUE, FT_FALSE));
    return (1);
}

FT_TEST(test_yaml_file_reader_negative_read)
{
    FT_ASSERT_EQ(1, check_yaml_reader_io(FT_FALSE, FT_FALSE));
    return (1);
}

FT_TEST(test_yaml_file_reader_close_error)
{
    FT_ASSERT_EQ(1, check_yaml_reader_io(FT_FALSE, FT_TRUE));
    return (1);
}

FT_TEST(test_yaml_file_writer_close_error)
{
    FT_ASSERT_EQ(1, check_yaml_writer_io(FT_TRUE));
    return (1);
}

FT_TEST(test_yaml_file_writer_error_after_prefix)
{
    FT_ASSERT_EQ(1, check_yaml_writer_io(FT_FALSE));
    return (1);
}
#endif
