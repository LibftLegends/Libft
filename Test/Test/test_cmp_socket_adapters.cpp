#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Compatebility/compatebility_socket_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/limits.hpp"
#include <cerrno>
#include <cstring>
#ifndef _WIN32
# include <sys/time.h>
#endif

static const char g_socket_bytes[] = {'a', 0, 'b', 'c', 'd'};
#ifdef _WIN32
static constexpr int32_t g_bad_socket = WSAENOTSOCK;
#else
static constexpr int32_t g_bad_socket = EBADF;
#endif

struct socket_script
{
    int32_t returns[3]{};
    int32_t errors[3]{};
    int32_t calls = 0;
    int32_t progress = 0;
    int32_t limit = 5;
    int32_t fail_option = 0;
    int32_t milliseconds = 0;
    ft_bool valid = FT_TRUE;
    char captured[5]{};
};

static thread_local socket_script g_socket_script;

#ifdef _WIN32
static int32_t WSAAPI scripted_send(SOCKET handle, const char *data, int32_t length, int32_t flags)
#else
static ssize_t scripted_send(int32_t handle, const void *data, size_t length, int32_t flags)
#endif
{
    socket_script &script = g_socket_script;
    const int32_t index = script.calls++;
    if (index >= 3 || handle != 73 || flags != MSG_OOB
        || data != g_socket_bytes + script.progress
        || static_cast<int64_t>(length) != script.limit - script.progress)
    {
        script.valid = FT_FALSE;
        return (0);
    }
    const int32_t step = script.returns[index];
    if (step < 0)
    {
#ifdef _WIN32
        WSASetLastError(script.errors[index]);
#else
        errno = script.errors[index];
#endif
    }
    else if (step > 0 && step <= 5 - script.progress)
    {
        std::memcpy(script.captured + script.progress, data, step);
        script.progress += step;
    }
    return (step);
}

#ifdef _WIN32
static int32_t WSAAPI scripted_option(SOCKET handle, int32_t level, int32_t option,
    const char *value, int32_t length)
#else
static int32_t scripted_option(int32_t handle, int32_t level, int32_t option,
    const void *value, socklen_t length) noexcept
#endif
{
    socket_script &script = g_socket_script;
    ++script.calls;
    if (handle != 73 || level != SOL_SOCKET || value == ft_nullptr
        || script.calls > 2 || (script.calls == 1 && option != SO_RCVTIMEO)
        || (script.calls == 2 && option != SO_SNDTIMEO))
    {
        script.valid = FT_FALSE;
        return (-1);
    }
#ifdef _WIN32
    int32_t timeout = 0;
#else
    timeval timeout{};
#endif
    if (length != sizeof(timeout))
    {
        script.valid = FT_FALSE;
        return (-1);
    }
    std::memcpy(&timeout, value, sizeof(timeout));
#ifdef _WIN32
    if (timeout != script.milliseconds)
#else
    if (timeout.tv_sec != script.milliseconds / 1000
        || timeout.tv_usec != (script.milliseconds % 1000) * 1000)
#endif
        script.valid = FT_FALSE;
    if (script.calls == script.fail_option)
        return (-1);
    return (0);
}

static int32_t run_socket_send(intptr_t handle, ft_size_t length, int64_t *sent)
{
    const auto previous = g_cmp_socket_native.call_send;
    g_cmp_socket_native.call_send = scripted_send;
    const int32_t status = cmp_socket_send_all(handle, g_socket_bytes, length, MSG_OOB, sent);
    g_cmp_socket_native.call_send = previous;
    return (status);
}

static int32_t run_socket_timeout(int32_t milliseconds, int32_t failure)
{
    g_socket_script = socket_script{};
    g_socket_script.milliseconds = milliseconds;
    g_socket_script.fail_option = failure;
    const auto previous = g_cmp_socket_native.call_setsockopt;
    g_cmp_socket_native.call_setsockopt = scripted_option;
    const int32_t status = cmp_socket_set_io_timeout(73, milliseconds);
    g_cmp_socket_native.call_setsockopt = previous;
    return (status);
}

#if !defined(_WIN32) && INTPTR_MAX > INT32_MAX

// CSK-01
FT_TEST(test_cmp_socket_wide_handle_rejected)
{
    g_socket_script = socket_script{};
    g_socket_script.limit = 1;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, run_socket_send(static_cast<intptr_t>(FT_INT32_MAX) + 1, 1, &sent));
    FT_ASSERT_EQ(0, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(0, sent);
    return (1);
}
#endif

// CSK-02
FT_TEST(test_cmp_socket_omitted_progress_success)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, run_socket_send(73, 5, ft_nullptr));
    FT_ASSERT_EQ(1, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(0, std::memcmp(g_socket_bytes, g_socket_script.captured, 5));
    return (1);
}

// CSK-03
FT_TEST(test_cmp_socket_short_write_suffix)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = 2;
    g_socket_script.returns[1] = 3;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, run_socket_send(73, 5, &sent));
    FT_ASSERT_EQ(2, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(5, sent);
    FT_ASSERT_EQ(0, std::memcmp(g_socket_bytes, g_socket_script.captured, 5));
    return (1);
}

#ifndef _WIN32

// CSK-04
FT_TEST(test_cmp_socket_interrupted_suffix)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = 2;
    g_socket_script.returns[1] = -1;
    g_socket_script.errors[1] = EINTR;
    g_socket_script.returns[2] = 3;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, run_socket_send(73, 5, &sent));
    FT_ASSERT_EQ(3, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(5, sent);
    FT_ASSERT_EQ(0, std::memcmp(g_socket_bytes, g_socket_script.captured, 5));
    return (1);
}
#endif

// CSK-05
FT_TEST(test_cmp_socket_initial_failure)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = -1;
    g_socket_script.errors[0] = g_bad_socket;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, run_socket_send(73, 5, &sent));
    FT_ASSERT_EQ(1, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(0, sent);
    return (1);
}

// CSK-06
FT_TEST(test_cmp_socket_partial_failure)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = 2;
    g_socket_script.returns[1] = -1;
    g_socket_script.errors[1] = g_bad_socket;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, run_socket_send(73, 5, &sent));
    FT_ASSERT_EQ(2, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(2, sent);
    FT_ASSERT_EQ(0, std::memcmp(g_socket_bytes, g_socket_script.captured, 2));
    return (1);
}

// CSK-07
FT_TEST(test_cmp_socket_failure_without_errno)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = 2;
    g_socket_script.returns[1] = -1;
    g_socket_script.errors[1] = 0;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_IO, run_socket_send(73, 5, &sent));
    FT_ASSERT_EQ(2, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(2, sent);
    FT_ASSERT_EQ(0, std::memcmp(g_socket_bytes, g_socket_script.captured, 2));
    return (1);
}

// CSK-08
FT_TEST(test_cmp_socket_initial_zero)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = 0;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_IO, run_socket_send(73, 5, &sent));
    FT_ASSERT_EQ(1, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(0, sent);
    return (1);
}

// CSK-09
FT_TEST(test_cmp_socket_partial_zero)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = 2;
    g_socket_script.returns[1] = 0;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_IO, run_socket_send(73, 5, &sent));
    FT_ASSERT_EQ(2, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(2, sent);
    FT_ASSERT_EQ(0, std::memcmp(g_socket_bytes, g_socket_script.captured, 2));
    return (1);
}

// CSK-10
FT_TEST(test_cmp_socket_native_limit)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = -1;
    g_socket_script.errors[0] = g_bad_socket;
    g_socket_script.limit = FT_INT32_MAX;
    int64_t sent = 19;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, run_socket_send(73, static_cast<ft_size_t>(FT_INT32_MAX) + 1U, &sent));
    FT_ASSERT_EQ(1, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    FT_ASSERT_EQ(0, sent);
    return (1);
}

// CSK-11
FT_TEST(test_cmp_socket_omitted_progress_failure)
{
    g_socket_script = socket_script{};
    g_socket_script.returns[0] = -1;
    g_socket_script.errors[0] = g_bad_socket;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, run_socket_send(73, 5, ft_nullptr));
    FT_ASSERT_EQ(1, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    return (1);
}

// CSK-12
FT_TEST(test_cmp_socket_negative_timeout)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, run_socket_timeout(-1, 0));
    FT_ASSERT_EQ(0, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    return (1);
}

// CSK-13
FT_TEST(test_cmp_socket_timeout_units)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, run_socket_timeout(1234, 0));
    FT_ASSERT_EQ(2, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    return (1);
}

// CSK-14
FT_TEST(test_cmp_socket_zero_timeout)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, run_socket_timeout(0, 0));
    FT_ASSERT_EQ(2, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    return (1);
}

// CSK-15
FT_TEST(test_cmp_socket_receive_option_failure)
{
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, run_socket_timeout(1234, 1));
    FT_ASSERT_EQ(1, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    return (1);
}

// CSK-16
FT_TEST(test_cmp_socket_send_option_failure)
{
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, run_socket_timeout(1234, 2));
    FT_ASSERT_EQ(2, g_socket_script.calls);
    FT_ASSERT_EQ(FT_TRUE, g_socket_script.valid);
    return (1);
}

#ifdef _WIN32

// CSK-17
FT_TEST(test_cmp_socket_null_descriptor_list)
{
    fd_set set{};
    set.fd_count = 1;
    set.fd_array[0] = 33;
    cmp_winsock_build_unique_fd_set(set, ft_nullptr, 3);
    FT_ASSERT_EQ(0U, set.fd_count);
    return (1);
}

// CSK-18
FT_TEST(test_cmp_socket_empty_descriptor_list)
{
    fd_set set{};
    set.fd_count = 1;
    set.fd_array[0] = 33;
    const int32_t values[] = {-1, 21, -2, 0, 3, -1};
    cmp_winsock_build_unique_fd_set(set, values, 0);
    FT_ASSERT_EQ(0U, set.fd_count);
    return (1);
}

// CSK-19
FT_TEST(test_cmp_socket_sparse_descriptor_list)
{
    fd_set set{};
    set.fd_count = 1;
    set.fd_array[0] = 33;
    const int32_t values[] = {-1, 21, -2, 0, 3, -1};
    cmp_winsock_build_unique_fd_set(set, values, 6);
    FT_ASSERT_EQ(3U, set.fd_count);
    FT_ASSERT_EQ(21U, set.fd_array[0]);
    FT_ASSERT_EQ(0U, set.fd_array[1]);
    FT_ASSERT_EQ(3U, set.fd_array[2]);
    return (1);
}

// CSK-20
FT_TEST(test_cmp_socket_descriptor_capacity)
{
    struct guarded_set
    {
        SOCKET before;
        fd_set set;
        SOCKET after;
    };
    guarded_set output{71, {}, 87};
    int32_t values[FD_SETSIZE + 3];
    int32_t index = 0;
    while (index < FD_SETSIZE + 3)
    {
        values[index] = index + 10;
        ++index;
    }
    cmp_winsock_build_unique_fd_set(output.set, values, FD_SETSIZE + 3);
    FT_ASSERT_EQ(71U, output.before);
    FT_ASSERT_EQ(87U, output.after);
    FT_ASSERT_EQ(FD_SETSIZE, output.set.fd_count);
    index = 0;
    while (index < FD_SETSIZE)
    {
        FT_ASSERT_EQ(static_cast<SOCKET>(values[index]), output.set.fd_array[index]);
        ++index;
    }
    return (1);
}
#endif
