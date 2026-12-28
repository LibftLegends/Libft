#include "test_logger_allocation_fixture.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <new>

namespace
{
struct remote_observer
{
    int32_t creates{};
    int32_t connects{};
    int32_t closes{};
    int32_t sends{};
    int32_t descriptor = -1;
    ft_bool connect_ok{};
    ft_bool valid = FT_TRUE;
    logger_allocations *tracker{};
};
thread_local remote_observer remote;

int32_t fixture_socket(int32_t family, int32_t type, int32_t protocol)
{
    ++remote.creates;
    if (family != AF_INET || type != SOCK_STREAM || protocol != 0)
        remote.valid = FT_FALSE;
    return (remote.descriptor);
}

int32_t fixture_connect(int32_t descriptor, const sockaddr *address, ft_size_t size)
{
    ++remote.connects;
    if (descriptor != remote.descriptor || !address || size != sizeof(sockaddr_in))
        remote.valid = FT_FALSE;
    if (!remote.connect_ok)
        return (-1);
    if (!remote.tracker || remote.tracker->deny() != FT_ERR_SUCCESS)
    {
        remote.valid = FT_FALSE;
        return (-1);
    }
    return (0);
}

int32_t fixture_close(int32_t descriptor)
{
    ++remote.closes;
    if (descriptor < 0 || descriptor != remote.descriptor)
        remote.valid = FT_FALSE;
    return (0);
}

ssize_t fixture_send(int32_t, const void *, ft_size_t length, int32_t)
{
    ++remote.sends;
    return (static_cast<ssize_t>(length));
}
}

#define nw_socket fixture_socket
#define nw_connect fixture_connect
#define nw_close fixture_close
#define nw_send fixture_send
#define logger_configure_remote configure_test_remote
#define ft_log_set_remote_sink set_test_remote
#define ft_network_sink write_test_remote
int32_t write_test_remote(const char *message, void *user_data);
#include "../../Modules/Diagnostics/Logger/diagnostics_logger_network.cpp"
#undef ft_network_sink
#undef ft_log_set_remote_sink
#undef logger_configure_remote
#undef nw_send
#undef nw_close
#undef nw_connect
#undef nw_socket

namespace
{
struct remote_case
{
    logger_allocations tracker;
    s_network_sink sink;
    ft_size_t before{};

    int32_t start()
    {
        remote = {};
        ft_log_close();
        if (logger_lock_sinks() != FT_ERR_SUCCESS)
            return (0);
        before = g_sinks.size();
        (void)logger_unlock_sinks();
        sink.socket_fd = 91;
        sink.send_function = fixture_send;
        return (tracker.begin());
    }

    int32_t unchanged()
    {
        return (remote.valid && remote.sends == 0 && g_sinks.size() == before
            && tracker.control.allocation_slots == 0);
    }

    ~remote_case()
    {
        network_sink_teardown_thread_safety(&sink);
        remote.tracker = ft_nullptr;
    }
};
}

// LOG-REM-01
FT_TEST(test_logger_remote_null_host)
{
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_remote_sink(ft_nullptr, 3010, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    remote = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, configure_test_remote(ft_nullptr, 3010, FT_TRUE));
    FT_ASSERT_EQ(0, remote.creates);
    return (1);
}

// LOG-REM-02
FT_TEST(test_logger_remote_wrapper_failure)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.tracker.deny(1U));
    const auto result = configure_test_remote("127.0.0.1", 3010, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(sizeof(s_network_sink), f.tracker.control.denied_size);
    FT_ASSERT_EQ(0, remote.creates);
    FT_ASSERT_EQ(0, remote.connects);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT(f.unchanged());
    return (1);
}

// LOG-REM-03
FT_TEST(test_logger_remote_host_failure)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.tracker.deny(2U));
    const auto result = configure_test_remote("127.0.0.1", 3010, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(19U, f.tracker.control.denied_size);
    FT_ASSERT_EQ(0, remote.creates);
    FT_ASSERT_EQ(0, remote.connects);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT(f.unchanged());
    return (1);
}

// LOG-REM-04
FT_TEST(test_logger_remote_mutex_failure)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.tracker.deny(3U));
    const auto result = configure_test_remote("127.0.0.1", 3010, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(sizeof(pt_mutex), f.tracker.control.denied_size);
    FT_ASSERT_EQ(0, remote.creates);
    FT_ASSERT_EQ(0, remote.connects);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT(f.unchanged());
    return (1);
}

// LOG-REM-05
FT_TEST(test_logger_remote_native_failure)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    const auto prior = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = configure_test_remote("127.0.0.1", 3010, FT_TRUE);
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0, remote.creates);
    FT_ASSERT_EQ(0, remote.connects);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT(f.unchanged());
    return (1);
}

// LOG-REM-06
FT_TEST(test_logger_remote_socket_failure)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    const auto result = configure_test_remote("127.0.0.1", 3010, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SOCKET_CREATION_FAILED, result);
    FT_ASSERT_EQ(1, remote.creates);
    FT_ASSERT_EQ(0, remote.connects);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT(f.unchanged());
    return (1);
}

// LOG-REM-07
FT_TEST(test_logger_remote_connect_failure)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    remote.descriptor = 91;
    const auto result = configure_test_remote("127.0.0.1", 3010, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SOCKET_CONNECT_FAILED, result);
    FT_ASSERT_EQ(1, remote.creates);
    FT_ASSERT_EQ(1, remote.connects);
    FT_ASSERT_EQ(1, remote.closes);
    FT_ASSERT(f.unchanged());
    return (1);
}

// LOG-REM-08
FT_TEST(test_logger_remote_registry_failure)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    remote.descriptor = 91;
    remote.connect_ok = FT_TRUE;
    remote.tracker = &f.tracker;
    const auto result = configure_test_remote("127.0.0.1", 3010, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(sizeof(s_log_sink_registration), f.tracker.control.denied_size);
    FT_ASSERT_EQ(1, remote.creates);
    FT_ASSERT_EQ(1, remote.connects);
    FT_ASSERT_EQ(1, remote.closes);
    FT_ASSERT(f.unchanged());
    return (1);
}

// LOG-REM-09
FT_TEST(test_logger_remote_null_message)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, network_sink_prepare_thread_safety(&f.sink));
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = f.sink.mutex;
    const auto result = write_test_remote(ft_nullptr, &f.sink);
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    FT_ASSERT(!consumed);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(0, remote.sends);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT_EQ(91, f.sink.socket_fd);
    FT_ASSERT(f.sink.send_function == fixture_send);
    return (1);
}

// LOG-REM-10
FT_TEST(test_logger_remote_null_sink)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    const auto result = write_test_remote("probe", ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(0, remote.sends);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT_EQ(91, f.sink.socket_fd);
    FT_ASSERT(f.sink.send_function == fixture_send);
    return (1);
}

// LOG-REM-11
FT_TEST(test_logger_remote_blocked_write)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, network_sink_prepare_thread_safety(&f.sink));
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = f.sink.mutex;
    const auto result = write_test_remote("probe", &f.sink);
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(0, remote.sends);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT_EQ(91, f.sink.socket_fd);
    FT_ASSERT(f.sink.send_function == fixture_send);
    return (1);
}

// LOG-REM-12
FT_TEST(test_logger_remote_empty)
{
    remote_case f;
    FT_ASSERT_EQ(1, f.start());
    const auto result = write_test_remote("", &f.sink);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(0, remote.sends);
    FT_ASSERT_EQ(0, remote.closes);
    FT_ASSERT_EQ(91, f.sink.socket_fd);
    FT_ASSERT(f.sink.send_function == fixture_send);
    return (1);
}
