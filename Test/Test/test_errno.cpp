#include "../test_internal.hpp"
#include "../../Modules/Errno/errno_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
#include <unistd.h>

FT_TEST(test_errno_invalid_argument_registered_message)
{
    const char *message = ft_strerror(FT_ERR_INVALID_ARGUMENT);

    FT_ASSERT(message != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp("Invalid argument", message));
    return (1);
}

FT_TEST(test_ft_errno_memcpy_tracks_error_state)
{
    char        source_buffer[] = "data";
    char        destination_buffer[5];
    void       *copy_result;

    copy_result = ft_memcpy(ft_nullptr, source_buffer, sizeof(source_buffer));
    FT_ASSERT(copy_result == ft_nullptr);

    copy_result = ft_memcpy(destination_buffer, source_buffer, sizeof(source_buffer));
    FT_ASSERT(copy_result == destination_buffer);
    FT_ASSERT_EQ(0, std::memcmp(destination_buffer, source_buffer, sizeof(source_buffer)));
    return (1);
}

FT_TEST(test_ft_errno_strlen_resets_after_failure)
{
    const char *valid_string;
    int         string_length;

    valid_string = "example";
    string_length = ft_strlen(ft_nullptr);
    FT_ASSERT_EQ(0, string_length);

    string_length = ft_strlen(valid_string);
    FT_ASSERT_EQ(7, string_length);
    return (1);
}

FT_TEST(test_basic_strlen_in_worker_thread)
{
    std::atomic<int> thread_string_length;
    std::thread      worker_thread;

    thread_string_length.store(0);
    worker_thread = std::thread(
        [&thread_string_length]()
        {
            thread_string_length.store(ft_strlen("worker"));
            return ;
        });
    worker_thread.join();
    FT_ASSERT_EQ(6, thread_string_length.load());
    return (1);
}

template <typename Writer>
static int32_t check_stderr_record(Writer write_record, int32_t expected_status,
    const std::string &expected)
{
    FT_ASSERT_EQ(0, std::fflush(stderr));
    FILE *capture = std::tmpfile();
    FT_ASSERT(capture != ft_nullptr);
    const int32_t saved = dup(STDERR_FILENO);
    if (saved < 0 || dup2(fileno(capture), STDERR_FILENO) < 0)
    {
        if (saved >= 0)
            (void)close(saved);
        (void)std::fclose(capture);
        return (0);
    }
    const int32_t status = write_record();
    const int32_t restored = dup2(saved, STDERR_FILENO);
    const int32_t closed = close(saved);
    std::clearerr(stderr);
    // Read before any fixture flush. The writer must flush its own record.
    char bytes[1024];
    const int32_t seek_status = std::fseek(capture, 0, SEEK_SET);
    const ft_size_t count = std::fread(bytes, 1, sizeof(bytes), capture);
    const int32_t read_error = std::ferror(capture);
    const int32_t capture_closed = std::fclose(capture);
    FT_ASSERT(restored >= 0);
    FT_ASSERT_EQ(0, closed);
    FT_ASSERT_EQ(0, seek_status);
    FT_ASSERT_EQ(0, read_error);
    FT_ASSERT_EQ(0, capture_closed);
    FT_ASSERT(count < sizeof(bytes));
    FT_ASSERT_EQ(expected_status, status);
    std::string output(bytes, count);
#if defined(_WIN32) || defined(_WIN64)
    ft_size_t index = 0;
    while ((index = output.find("\r\n", index)) != std::string::npos)
    {
        output.erase(index, 1);
        ++index;
    }
#endif
    FT_ASSERT(output == expected);
    return (1);
}

static int32_t check_perror(const char *prefix, int32_t code,
    const std::string &expected)
{
    return (check_stderr_record([prefix, code]()
    {
        return (ft_perror(prefix, code));
    }, FT_ERR_SUCCESS, expected));
}

FT_TEST(test_errno_perror_null_message)
{
    return (check_perror(ft_nullptr, FT_ERR_INVALID_ARGUMENT, "Invalid argument\n"));
}

FT_TEST(test_errno_perror_custom_message)
{
    return (check_perror("custom context", FT_ERR_IO, "custom context: I/O error\n"));
}

FT_TEST(test_errno_perror_preserves_long_prefix_and_final_newline)
{
    const std::string prefix(700U, 'p');
    return (check_perror(prefix.c_str(), FT_ERR_IO, prefix + ": I/O error\n"));
}

// ERR-O-02a
FT_TEST(test_errno_perror_success_null)
{
    return (check_perror(ft_nullptr, FT_ERR_SUCCESS, "Success\n"));
}

// ERR-O-02b
FT_TEST(test_errno_perror_success_prefix)
{
    return (check_perror("ready", FT_ERR_SUCCESS, "ready\n"));
}

// FND-03d.1
FT_TEST(test_errno_perror_empty_prefix)
{
    return (check_perror("", FT_ERR_IO, ": I/O error\n"));
}

// FND-03g.1
FT_TEST(test_errno_perror_embedded_newline)
{
    return (check_perror("first\nsecond", FT_ERR_IO, "first\nsecond: I/O error\n"));
}

// ERC-O02
FT_TEST(test_errno_perror_empty_success)
{
    return (check_perror("", FT_ERR_SUCCESS, "\n"));
}

template <typename Writer>
static int32_t check_read_only_stderr(Writer write_record)
{
    int32_t pipe_descriptors[2];
    FT_ASSERT_EQ(0, std::fflush(stderr));
    std::clearerr(stderr);
    FT_ASSERT_EQ(0, pipe(pipe_descriptors));
    const int32_t saved_stderr = dup(STDERR_FILENO);
    if (saved_stderr < 0)
    {
        (void)close(pipe_descriptors[0]);
        (void)close(pipe_descriptors[1]);
        FT_ASSERT(saved_stderr >= 0);
    }

    const int32_t redirect_result = dup2(pipe_descriptors[0], STDERR_FILENO);
    int32_t write_status = FT_ERR_SUCCESS;
    int32_t stream_error = 0;
    if (redirect_result >= 0)
    {
        write_status = write_record();
        stream_error = std::ferror(stderr);
    }
    const int32_t restore_result = dup2(saved_stderr, STDERR_FILENO);
    std::clearerr(stderr);
    const int32_t saved_close_result = close(saved_stderr);
    const int32_t read_close_result = close(pipe_descriptors[0]);
    const int32_t write_close_result = close(pipe_descriptors[1]);

    FT_ASSERT(redirect_result >= 0);
    FT_ASSERT(restore_result >= 0);
    FT_ASSERT_EQ(0, saved_close_result);
    FT_ASSERT_EQ(0, read_close_result);
    FT_ASSERT_EQ(0, write_close_result);
    FT_ASSERT(stream_error != 0);
    FT_ASSERT_EQ(FT_ERR_SYSTEM, write_status);
    return (1);
}

// ERR-STD-01
FT_TEST(test_errno_perror_prefix_510)
{
    const std::string prefix(510U, 'p');
    return (check_perror(prefix.c_str(), FT_ERR_IO, prefix + ": I/O error\n"));
}

// ERR-STD-02
FT_TEST(test_errno_perror_prefix_511)
{
    const std::string prefix(511U, 'p');
    return (check_perror(prefix.c_str(), FT_ERR_IO, prefix + ": I/O error\n"));
}

// ERC-O03
FT_TEST(test_errno_perror_prefix_512)
{
    const std::string prefix(512U, 'p');
    return (check_perror(prefix.c_str(), FT_ERR_IO, prefix + ": I/O error\n"));
}

// ERD-O01
FT_TEST(test_errno_stderr_null)
{
    return (check_stderr_record([]()
    {
        return (errno_write_stderr(ft_nullptr));
    }, FT_ERR_INVALID_POINTER, ""));
}

// ERD-O02
FT_TEST(test_errno_stderr_line)
{
    return (check_stderr_record([]()
    {
        return (errno_write_stderr("first line\n"));
    }, FT_ERR_SUCCESS, "first line\n"));
}

// ERC-O04
FT_TEST(test_errno_stderr_empty)
{
    return (check_stderr_record([]()
    {
        return (errno_write_stderr(""));
    }, FT_ERR_SUCCESS, ""));
}

FT_TEST(test_errno_perror_reports_write_failure_on_read_only_stderr)
{
    return (check_read_only_stderr([]()
    {
        return (ft_perror("write test", FT_ERR_IO));
    }));
}

// ERD-O03
FT_TEST(test_errno_writer_reports_read_only_stderr)
{
    return (check_read_only_stderr([]()
    {
        return (errno_write_stderr("write test"));
    }));
}

template <typename Writer>
static int32_t check_flush_failure(Writer write_record, const std::string &expected)
{
    errno_flush_probe probe = {};
    int32_t stream_error = 0;
    int32_t flush_result = EOF;
    const int32_t result = check_stderr_record([&]()
    {
        errno_flush_probe *previous = g_errno_flush_probe;
        g_errno_flush_probe = &probe;
        const int32_t status = write_record();
        g_errno_flush_probe = previous;
        stream_error = std::ferror(stderr);
        flush_result = std::fflush(stderr);
        return (status);
    }, FT_ERR_SYSTEM, expected);

    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(0, stream_error);
    FT_ASSERT_EQ(0, flush_result);
    FT_ASSERT_EQ(1U, probe.flushes);
    FT_ASSERT_EQ(expected.size(), probe.bytes_at_flush);
    FT_ASSERT_EQ(expected.size(), probe.bytes_written);
    return (1);
}

// ERC-O05
FT_TEST(test_errno_stderr_flush_failure)
{
    return (check_flush_failure([]()
    {
        return (errno_write_stderr("record"));
    }, "record"));
}

// ERC-O06
FT_TEST(test_errno_perror_flush_failure)
{
    return (check_flush_failure([]()
    {
        return (ft_perror("record", FT_ERR_IO));
    }, "record: I/O error\n"));
}
