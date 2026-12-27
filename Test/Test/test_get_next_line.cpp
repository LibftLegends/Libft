#include "test_gnl_operations.hpp"
#include "../../Modules/Template/unordered_map.hpp"
#include "../test_internal.hpp"
#include "../../Modules/GetNextLine/get_next_line.hpp"
#include "../../Modules/GetNextLine/gnl_stream.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include <string>
#ifndef LIBFT_TEST_BUILD
#endif

static int  create_temp_fd_with_content(const char *content)
{
    char        temporary_path[1024];
    int         file_descriptor;
    ft_size_t   total_written;
    ft_size_t   content_length;
    ssize_t     write_result;

    file_descriptor = test_create_temp_file_from_template(temporary_path,
            sizeof(temporary_path), "gnl_testXXXXXX");
    if (file_descriptor < 0)
        return (-1);
    unlink(temporary_path);
    content_length = ft_strlen(content);
    total_written = 0;
    while (total_written < content_length)
    {
        write_result = write(file_descriptor, content + total_written,
                static_cast<unsigned int>(content_length - total_written));
        if (write_result <= 0)
        {
            close(file_descriptor);
            return (-1);
        }
        total_written += write_result;
    }
    if (lseek(file_descriptor, 0, SEEK_SET) < 0)
    {
        close(file_descriptor);
        return (-1);
    }
    return (file_descriptor);
}

static void close_temp_fd(int file_descriptor)
{
    gnl_clear_stream(file_descriptor);
    close(file_descriptor);
    return ;
}

FT_TEST(test_get_next_line_reads_long_and_unterminated_lines)
{
    const std::string first_line(16384U, 'a');
    const std::string final_line(8193U, 'z');
    const std::string content = first_line + "\n\n" + final_line;
    const int32_t file_descriptor = create_temp_fd_with_content(content.c_str());
    FT_ASSERT(file_descriptor >= 0);
    char *line = get_next_line(file_descriptor, 31U);
    FT_ASSERT(line != ft_nullptr);
    FT_ASSERT_EQ(first_line.size() + 1U, ft_strlen_size_t(line));
    FT_ASSERT_EQ(0, ft_memcmp(line, first_line.data(), first_line.size()));
    FT_ASSERT_EQ('\n', line[first_line.size()]);
    cma_free(line);
    line = get_next_line(file_descriptor, 17U);
    FT_ASSERT(line != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp(line, "\n"));
    cma_free(line);
    line = get_next_line(file_descriptor, 23U);
    FT_ASSERT(line != ft_nullptr);
    FT_ASSERT_EQ(0, ft_strcmp(line, final_line.c_str()));
    cma_free(line);
    FT_ASSERT_EQ(ft_nullptr, get_next_line(file_descriptor, 23U));
    close_temp_fd(file_descriptor);
    return (1);
}

FT_TEST(test_read_file_lines_keeps_moved_strings_in_order)
{
    const std::string long_line(256U, 'w');
    const std::string content = long_line + "\nshort\nfinal";
    const int32_t file_descriptor = create_temp_fd_with_content(content.c_str());
    FT_ASSERT(file_descriptor >= 0);
    ft_vector<ft_string> lines;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_read_file_lines(file_descriptor, lines, 13U));
    FT_ASSERT_EQ(3U, lines.size());
    FT_ASSERT_EQ(long_line.size() + 1U, lines[0].size());
    FT_ASSERT_EQ(0, ft_memcmp(lines[0].c_str(), long_line.data(), long_line.size()));
    FT_ASSERT_EQ(0, ft_strcmp(lines[1].c_str(), "short\n"));
    FT_ASSERT_EQ(0, ft_strcmp(lines[2].c_str(), "final"));
    close_temp_fd(file_descriptor);
    return (1);
}

FT_TEST(test_gnl_stream_reconfiguring_an_owned_file_releases_it)
{
    const int32_t file_descriptor = create_temp_fd_with_content("owned\n");
    FT_ASSERT(file_descriptor >= 0);
    FILE *file_handle = fdopen(file_descriptor, "rb");
    FT_ASSERT(file_handle != ft_nullptr);
    const int32_t next_descriptor = create_temp_fd_with_content("borrowed\n");
    FT_ASSERT(next_descriptor >= 0);

    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(file_handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_file(file_handle, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream.init_from_fd(file_descriptor));
    FT_ASSERT_EQ(0, fseek(file_handle, 0, SEEK_SET));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_fd(next_descriptor));
    FT_ASSERT_EQ(-1, lseek(file_descriptor, 0, SEEK_SET));
    char character = '\0';
    FT_ASSERT_EQ(1, stream.read(&character, 1U));
    FT_ASSERT_EQ('b', character);
    stream.reset();
    FT_ASSERT_EQ(0, lseek(next_descriptor, 0, SEEK_SET));
    close_temp_fd(next_descriptor);
    return (1);
}

static void    *failing_leftover_allocator(ft_size_t size)
{
    (void)size;
    return (ft_nullptr);
}

namespace
{
struct growth_trace
{
    ft_size_t threshold;
    ft_size_t requests[12]{};
    uintptr_t addresses[12]{};
    int32_t count = 0;
};

thread_local growth_trace growth{};
thread_local ft_size_t leftover_sizes[3]{};
thread_local int32_t leftover_calls = 0;
thread_local int32_t deny_copy = 0;

void *record_growth(void *pointer, ft_size_t size, void *data)
{
    auto *control = static_cast<test_cma_failure_controller *>(data);
    if (growth.count < 12)
    {
        growth.requests[growth.count] = size;
        growth.addresses[growth.count] = reinterpret_cast<uintptr_t>(pointer);
        ++growth.count;
    }
    if (size >= growth.threshold)
        (void)test_cma_failure_controller_fail_next(*control, TEST_CMA_FAILURE_REALLOCATE);
    return (control->hooks.reallocate(pointer, size, data));
}

void *record_copy(ft_size_t size)
{
    if (leftover_calls < 3)
        leftover_sizes[leftover_calls] = size;
    ++leftover_calls;
    if (leftover_calls == deny_copy)
        return (ft_nullptr);
    return (cma_malloc(size));
}

int32_t copy_failure(const char *text, int32_t fail_on)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare(text));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    leftover_calls = 0;
    deny_copy = fail_on;
    gnl_set_leftover_alloc_hook(record_copy);
    char *first = get_next_line(file.fd, 8);
    char *second = get_next_line(file.fd, 8);
    char *third = ft_nullptr;
    if (fail_on == 3)
        third = get_next_line(file.fd, 8);
    gnl_reset_leftover_alloc_hook();
    FT_ASSERT_EQ(fail_on, leftover_calls);
    FT_ASSERT_EQ(9U, leftover_sizes[0]);
    FT_ASSERT_EQ(8U, leftover_sizes[1]);
    FT_ASSERT(first != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(first, "line one\n"));
    cma_free(first);
    if (fail_on == 3)
    {
        FT_ASSERT_EQ(5U, leftover_sizes[2]);
        FT_ASSERT(second != ft_nullptr);
        FT_ASSERT_EQ(0, std::strcmp(second, "line two\n"));
        cma_free(second);
        FT_ASSERT(third == ft_nullptr);
    }
    else
        FT_ASSERT(second == ft_nullptr);
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}
}

int test_get_next_line_basic(void)
{
    int     file_descriptor;
    char    *line_one;
    char    *line_two;
    char    *line_three;
    int     success;

    file_descriptor = create_temp_fd_with_content("Hello\nWorld\n");
    if (file_descriptor < 0)
        return (0);
    line_one = get_next_line(file_descriptor, 2);
    line_two = get_next_line(file_descriptor, 2);
    line_three = get_next_line(file_descriptor, 2);
success = line_one && line_two && !line_three
        && ft_strcmp(line_one, "Hello\n") == 0
        && ft_strcmp(line_two, "World\n") == 0;
    if (line_one)
        cma_free(line_one);
    if (line_two)
        cma_free(line_two);
    if (line_three)
        cma_free(line_three);
    close_temp_fd(file_descriptor);
    return (success);
}

int test_get_next_line_empty(void)
{
    int     file_descriptor;
    char    *line;

    file_descriptor = create_temp_fd_with_content("");
    if (file_descriptor < 0)
        return (0);
    line = get_next_line(file_descriptor, 4);
    if (line)
    {
        cma_free(line);
        close_temp_fd(file_descriptor);
        return (0);
    }
    close_temp_fd(file_descriptor);
    return (1);
}

int test_get_next_line_custom_buffer(void)
{
    int     file_descriptor;
    char    *line;
    int     success;

    file_descriptor = create_temp_fd_with_content("A long line without newline");
    if (file_descriptor < 0)
        return (0);
    line = get_next_line(file_descriptor, 3);
    success = line && ft_strcmp(line, "A long line without newline") == 0;
    if (line)
        cma_free(line);
    close_temp_fd(file_descriptor);
    return (success);
}

FT_TEST(test_get_next_line_zero_buffer_sets_errno)
{
    int     file_descriptor;
    char    *line;

    file_descriptor = create_temp_fd_with_content("Hello\n");
    FT_ASSERT(file_descriptor >= 0);
    line = get_next_line(file_descriptor, 0);
    FT_ASSERT(line == ft_nullptr);
    close_temp_fd(file_descriptor);
    return (1);
}

FT_TEST(test_get_next_line_closed_fd_returns_null)
{
    int     file_descriptor;
    char    *line;

    file_descriptor = create_temp_fd_with_content("data\n");
    FT_ASSERT(file_descriptor >= 0);
    close(file_descriptor);
    line = get_next_line(file_descriptor, 4);
    FT_ASSERT(line == ft_nullptr);
    gnl_clear_stream(file_descriptor);
    return (1);
}

FT_TEST(test_get_next_line_allocator_failure_sets_errno)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("data\n"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto live = ops.control.allocation_slots;
    const auto attempts = ops.control.allocation_attempts;
    ops.target = "stream";
    char *line = get_next_line(file.fd, 4);
    FT_ASSERT(line == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(attempts + 1U, ops.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(gnl_stream), ops.control.denied_size);
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.count("insert stream"));
    FT_ASSERT_EQ(live, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, file.expect("data\n"));
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

FT_TEST(test_get_next_line_leftover_allocation_failure_is_safe)
{
    int     file_descriptor;
    char    *line;

    file_descriptor = create_temp_fd_with_content("line one\nline two\n");
    FT_ASSERT(file_descriptor >= 0);
    gnl_set_leftover_alloc_hook(failing_leftover_allocator);
    line = get_next_line(file_descriptor, 8);
    gnl_reset_leftover_alloc_hook();
    FT_ASSERT(line == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file_descriptor));
    close(file_descriptor);
    return (1);
}

FT_TEST(test_get_next_line_hash_map_allocation_failure_is_reported)
{
    cache_file files[6];
    int32_t index = 0;
    while (index < 6)
    {
        FT_ASSERT_EQ(1, files[index].prepare("alpha\nbeta\n"));
        ++index;
    }
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    index = 0;
    while (index < 5)
    {
        char *line = get_next_line(files[index].fd, 8);
        FT_ASSERT(line != ft_nullptr);
        FT_ASSERT_EQ(0, std::strcmp(line, "alpha\n"));
        cma_free(line);
        ++index;
    }
    const auto live = ops.control.allocation_slots;
    ops.target = "insert leftover";
    char *failed = get_next_line(files[5].fd, 8);
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(10U, ops.request("insert leftover", 6));
    FT_ASSERT_EQ(4U, ops.request("leftover", 6));
    const ft_size_t expected = 20U * sizeof(ft_pair<int32_t, char *>);
    FT_ASSERT_EQ(expected, ops.control.denied_size);
    FT_ASSERT_EQ(live + 1U, ops.control.allocation_slots);
    index = 0;
    while (index < 5)
    {
        FT_ASSERT_EQ(1, files[index].expect("beta\n"));
        ++index;
    }
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

FT_TEST(test_get_next_line_late_allocation_failure_releases_memory_after_cleanup)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("abcdefghijklmnopq\nabcdefghijklmnopq\n"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    const auto attempts = ops.control.reallocation_attempts;
    const auto outputs = ops.count("output");
    growth = growth_trace{17U};
    auto hooks = ops.control.hooks;
    hooks.reallocate = record_growth;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&hooks));
    char *failed = get_next_line(file.fd, 8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&ops.control.hooks));
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(16, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(2, growth.count);
    FT_ASSERT_EQ(attempts + 2U, ops.control.reallocation_attempts);
    FT_ASSERT_EQ(18U, growth.requests[0]);
    FT_ASSERT_EQ(17U, growth.requests[1]);
    FT_ASSERT(growth.addresses[1] != 0U);
    FT_ASSERT_EQ(growth.addresses[0], growth.addresses[1]);
    FT_ASSERT_EQ(17U, ops.control.denied_size);
    FT_ASSERT_EQ(outputs, ops.count("output"));
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

FT_TEST(test_get_next_line_very_late_growth_failure_releases_memory_after_cleanup)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("01234567890123456789012345678901234567890123456789\n"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    const auto attempts = ops.control.reallocation_attempts;
    const auto outputs = ops.count("output");
    growth = growth_trace{41U};
    auto hooks = ops.control.hooks;
    hooks.reallocate = record_growth;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&hooks));
    char *failed = get_next_line(file.fd, 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&ops.control.hooks));
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(40, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(5, growth.count);
    FT_ASSERT_EQ(attempts + 5U, ops.control.reallocation_attempts);
    FT_ASSERT_EQ(10U, growth.requests[0]);
    FT_ASSERT_EQ(20U, growth.requests[1]);
    FT_ASSERT_EQ(40U, growth.requests[2]);
    FT_ASSERT_EQ(80U, growth.requests[3]);
    FT_ASSERT_EQ(41U, growth.requests[4]);
    FT_ASSERT(growth.addresses[4] != 0U);
    FT_ASSERT_EQ(growth.addresses[3], growth.addresses[4]);
    FT_ASSERT_EQ(41U, ops.control.denied_size);
    FT_ASSERT_EQ(outputs, ops.count("output"));
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

FT_TEST(test_get_next_line_second_call_late_failure_releases_memory_after_cleanup)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("first line\nabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789\n"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    char *first = get_next_line(file.fd, 8);
    FT_ASSERT(first != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(first, "first line\n"));
    cma_free(first);
    FT_ASSERT_EQ(16, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(7U, ops.request("leftover"));
    FT_ASSERT_EQ(baseline + 2U, ops.control.allocation_slots);
    const auto attempts = ops.control.reallocation_attempts;
    const auto outputs = ops.count("output");
    growth = growth_trace{28U};
    auto hooks = ops.control.hooks;
    hooks.reallocate = record_growth;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&hooks));
    char *failed = get_next_line(file.fd, 8);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&ops.control.hooks));
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(40, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(5, growth.count);
    FT_ASSERT_EQ(attempts + 5U, ops.control.reallocation_attempts);
    FT_ASSERT_EQ(14U, growth.requests[0]);
    FT_ASSERT_EQ(28U, growth.requests[1]);
    FT_ASSERT_EQ(22U, growth.requests[2]);
    FT_ASSERT_EQ(44U, growth.requests[3]);
    FT_ASSERT_EQ(30U, growth.requests[4]);
    FT_ASSERT(growth.addresses[4] != 0U);
    FT_ASSERT_EQ(growth.addresses[3], growth.addresses[4]);
    FT_ASSERT_EQ(30U, ops.control.denied_size);
    FT_ASSERT_EQ(outputs, ops.count("output"));
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

FT_TEST(test_get_next_line_late_leftover_hook_failure_releases_memory_after_cleanup)
{
    return (copy_failure("line one\nline two\nline three\n", 2));
}

FT_TEST(test_get_next_line_late_leftover_failure_after_multiple_successes_is_cleaned)
{
    return (copy_failure("line one\nline two\nline three\nline four\n", 3));
}
