#include "test_networking_web_loopback.hpp"
#include "../../Modules/Networking/udp_socket.hpp"
#include "test_api_mutex_failure.hpp"

namespace
{
struct socket_release_count
{
    static inline thread_local uint32_t releases = 0;
    static inline thread_local const pt_recursive_mutex *selected = ft_nullptr;
    decltype(pt_recursive_mutex_after_destroy_for_test) prior = pt_recursive_mutex_after_destroy_for_test;

    socket_release_count()
    {
        releases = 0;
        selected = ft_nullptr;
        pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t
        {
            if (selected == mutex)
                ++releases;
            return (FT_ERR_SUCCESS);
        };
    }

    ~socket_release_count()
    {
        pt_recursive_mutex_after_destroy_for_test = prior;
        selected = ft_nullptr;
    }
};
}

// NET-TCP-02-U
FT_TEST(test_networking_tcp_boundary_02_uninitialised)
{
    ft_socket owner;
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_socket::send_data",
        "ft_socket::send_data", [&]() { (void)owner.send_data("x", 1U, 0, pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-02-D
FT_TEST(test_networking_tcp_boundary_02_destroyed)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_socket::send_data",
        "ft_socket::send_data", [&]() { (void)owner.send_data("x", 1U, 0, pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-07-U
FT_TEST(test_networking_tcp_boundary_07_uninitialised)
{
    ft_socket owner;
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_socket::broadcast_data",
        "ft_socket::broadcast_data", [&]() { (void)owner.broadcast_data("x", 1U, 0, pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-07-D
FT_TEST(test_networking_tcp_boundary_07_destroyed)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_socket::broadcast_data",
        "ft_socket::broadcast_data", [&]() { (void)owner.broadcast_data("x", 1U, 0, pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-08-U
FT_TEST(test_networking_tcp_boundary_08_uninitialised)
{
    ft_socket owner;
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_socket::disconnect_client",
        "ft_socket::disconnect_client", [&]() { (void)owner.disconnect_client(pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-08-D
FT_TEST(test_networking_tcp_boundary_08_destroyed)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_socket::disconnect_client",
        "ft_socket::disconnect_client", [&]() { (void)owner.disconnect_client(pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-11-U
FT_TEST(test_networking_tcp_boundary_11_uninitialised)
{
    ft_socket owner;
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_socket::is_client_connected",
        "ft_socket::is_client_connected", [&]() { (void)owner.is_client_connected(pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-11-D
FT_TEST(test_networking_tcp_boundary_11_destroyed)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_socket::is_client_connected",
        "ft_socket::is_client_connected", [&]() { (void)owner.is_client_connected(pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-TCP-15-U
FT_TEST(test_networking_tcp_boundary_15_uninitialised)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    socket_release_count trace;
    {
        ft_socket owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(owner.is_thread_safe());
        trace.selected = owner._mutex;
        FT_ASSERT(trace.selected != ft_nullptr);
    }
    FT_ASSERT_EQ(1U, trace.releases);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// NET-TCP-15-D
FT_TEST(test_networking_tcp_boundary_15_destroyed)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    socket_release_count trace;
    {
        ft_socket owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(owner.is_thread_safe());
        trace.selected = owner._mutex;
        FT_ASSERT(trace.selected != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT(trace.selected == owner._mutex);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(1U, trace.releases);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// NET-TCP-16-U
FT_TEST(test_networking_tcp_boundary_16_uninitialised)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    socket_release_count trace;
    {
        ft_socket owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(owner.is_thread_safe());
        trace.selected = owner._mutex;
        FT_ASSERT(trace.selected != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
        FT_ASSERT_EQ(1U, trace.releases);
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
        FT_ASSERT(!owner._mutex);
    }
    FT_ASSERT_EQ(1U, trace.releases);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// NET-TCP-17-U
FT_TEST(test_networking_tcp_boundary_17_uninitialised)
{
    ft_socket owner;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// NET-TCP-17-D
FT_TEST(test_networking_tcp_boundary_17_destroyed)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// NET-UDP-07-U
FT_TEST(test_networking_udp_boundary_07_uninitialised)
{
    udp_socket owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "udp_socket::enable_thread_safety",
        "udp_socket::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-UDP-07-D
FT_TEST(test_networking_udp_boundary_07_destroyed)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "udp_socket::enable_thread_safety",
        "udp_socket::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-UDP-08-U
FT_TEST(test_networking_udp_boundary_08_uninitialised)
{
    udp_socket owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "udp_socket::disable_thread_safety",
        "udp_socket::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-UDP-08-D
FT_TEST(test_networking_udp_boundary_08_destroyed)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "udp_socket::disable_thread_safety",
        "udp_socket::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-UDP-09-U
FT_TEST(test_networking_udp_boundary_09_uninitialised)
{
    udp_socket owner;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// NET-UDP-09-D
FT_TEST(test_networking_udp_boundary_09_destroyed)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
    return (1);
}

// NET-FD-01-U
FT_TEST(test_networking_fd_boundary_01_uninitialised)
{
    ft_socket_handle owner;
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_socket_handle::reset",
        "ft_socket_handle::reset", [&]() { (void)owner.reset(pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-FD-01-D
FT_TEST(test_networking_fd_boundary_01_destroyed)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_socket_handle::reset",
        "ft_socket_handle::reset", [&]() { (void)owner.reset(pair.local); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-CFG-01-U
FT_TEST(test_networking_cfg_boundary_01_uninitialised)
{
    SocketConfig config;
    ft_socket owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_socket::initialize",
        "SocketConfig::", [&]() { (void)owner.initialize(config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_UNINITIALISED && owner._socket_file_descriptor < 0); }));
    return (1);
}

// NET-CFG-01-D
FT_TEST(test_networking_cfg_boundary_01_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    ft_socket owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_socket::initialize",
        "SocketConfig::", [&]() { (void)owner.initialize(config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_DESTROYED && owner._socket_file_descriptor < 0); }));
    return (1);
}

// NET-CFG-02-U
FT_TEST(test_networking_cfg_boundary_02_uninitialised)
{
    SocketConfig config;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "udp_socket::initialize",
        "SocketConfig::", [&]() { (void)owner.initialize(config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_UNINITIALISED && owner._socket_fd < 0); }));
    return (1);
}

// NET-CFG-02-D
FT_TEST(test_networking_cfg_boundary_02_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "udp_socket::initialize",
        "SocketConfig::", [&]() { (void)owner.initialize(config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_DESTROYED && owner._socket_fd < 0); }));
    return (1);
}

// NET-CFG-03-U
FT_TEST(test_networking_cfg_boundary_03_uninitialised)
{
    SocketConfig config;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_socket::join_multicast_group",
        "SocketConfig::", [&]() { (void)owner.join_multicast_group(config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_UNINITIALISED && owner._socket_file_descriptor < 0); }));
    return (1);
}

// NET-CFG-03-D
FT_TEST(test_networking_cfg_boundary_03_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_socket::join_multicast_group",
        "SocketConfig::", [&]() { (void)owner.join_multicast_group(config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_DESTROYED && owner._socket_file_descriptor < 0); }));
    return (1);
}

// NET-CFG-04-U
FT_TEST(test_networking_cfg_boundary_04_uninitialised)
{
    SocketConfig config;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "socket_config_prepare_thread_safety",
        "SocketConfig::", [&]() { (void)socket_config_prepare_thread_safety(&config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-CFG-04-D
FT_TEST(test_networking_cfg_boundary_04_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "socket_config_prepare_thread_safety",
        "SocketConfig::", [&]() { (void)socket_config_prepare_thread_safety(&config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-CFG-05-U
FT_TEST(test_networking_cfg_boundary_05_uninitialised)
{
    SocketConfig config;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "socket_config_teardown_thread_safety",
        "SocketConfig::", [&]() { socket_config_teardown_thread_safety(&config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-CFG-05-D
FT_TEST(test_networking_cfg_boundary_05_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "socket_config_teardown_thread_safety",
        "SocketConfig::", [&]() { socket_config_teardown_thread_safety(&config); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-CFG-06-U
FT_TEST(test_networking_cfg_boundary_06_uninitialised)
{
    SocketConfig config;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "socket_config_lock",
        "SocketConfig::", [&]() { (void)socket_config_lock(&config, &acquired); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_UNINITIALISED && acquired == FT_TRUE); }));
    return (1);
}

// NET-CFG-06-D
FT_TEST(test_networking_cfg_boundary_06_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "socket_config_lock",
        "SocketConfig::", [&]() { (void)socket_config_lock(&config, &acquired); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_DESTROYED && acquired == FT_TRUE); }));
    return (1);
}

// NET-CFG-07-U
FT_TEST(test_networking_cfg_boundary_07_uninitialised)
{
    SocketConfig config;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "socket_config_unlock",
        "SocketConfig::", [&]() { socket_config_unlock(&config, FT_FALSE); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-CFG-07-D
FT_TEST(test_networking_cfg_boundary_07_destroyed)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "socket_config_unlock",
        "SocketConfig::", [&]() { socket_config_unlock(&config, FT_FALSE); },
        [&]() { return (config._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-SO01
FT_TEST(test_networking_ft_socket_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(api_mutex_failure(owner, heap, FT_FALSE));
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-SO02
FT_TEST(test_networking_ft_socket_native_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-SO03
FT_TEST(test_networking_udp_socket_wrapper_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(api_mutex_failure(owner, heap, FT_FALSE));
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-SO04
FT_TEST(test_networking_udp_socket_native_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(api_mutex_failure(owner, heap, FT_TRUE));
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
