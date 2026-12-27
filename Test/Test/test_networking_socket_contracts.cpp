#include "test_networking_web_loopback.hpp"
#include "../../Modules/Networking/udp_socket.hpp"
#include <cstring>


// NET-S01
FT_TEST(test_networking_socket_contract_config_self)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner._port = 881U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(881U, owner._port);
    return (1);
}

// NET-S02
FT_TEST(test_networking_socket_contract_config_dead_source)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner._port = 881U;
    SocketConfig target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S03
FT_TEST(test_networking_socket_contract_config_rvalue)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner._port = 881U;
    SocketConfig target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(881U, target._port);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S04
FT_TEST(test_networking_socket_contract_config_move)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner._port = 881U;
    SocketConfig target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(881U, target._port);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S05
FT_TEST(test_networking_socket_contract_config_fresh)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-S06
FT_TEST(test_networking_socket_contract_config_twice)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner._port = 881U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S07
FT_TEST(test_networking_socket_contract_tcp_copy)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    ft_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, std::memcmp(&owner._address, &target._address, sizeof(owner._address)));
    FT_ASSERT(target._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, owner.get_file_descriptor());
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(original, port));
    return (1);
}

// NET-S08
FT_TEST(test_networking_socket_contract_tcp_self_copy)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(original, owner._socket_file_descriptor);
    return (1);
}

// NET-S09
FT_TEST(test_networking_socket_contract_tcp_dead_source)
{
    ft_socket owner;
    ft_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket_file_descriptor < 0);
    return (1);
}

// NET-S10
FT_TEST(test_networking_socket_contract_tcp_rvalue)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    ft_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._socket_file_descriptor);
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(original, port));
    return (1);
}

// NET-S11
FT_TEST(test_networking_socket_contract_tcp_self_move)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(original, owner._socket_file_descriptor);
    return (1);
}

// NET-S12
FT_TEST(test_networking_socket_contract_tcp_replace)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    ft_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(config));
    const int32_t old = target._socket_file_descriptor;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._socket_file_descriptor < 0);
    FT_ASSERT_EQ(original, target._socket_file_descriptor);
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(original, port));
    FT_ASSERT(!web_loopback::bound(old, port));
    return (1);
}

// NET-S13
FT_TEST(test_networking_socket_contract_tcp_close)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    FT_ASSERT(owner.close_socket());
    FT_ASSERT(owner._socket_file_descriptor < 0);
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    return (1);
}

// NET-S14
FT_TEST(test_networking_socket_contract_tcp_twice)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    FT_ASSERT(owner.close_socket());
    FT_ASSERT(owner.close_socket());
    FT_ASSERT(owner._socket_file_descriptor < 0);
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    return (1);
}

// NET-S15
FT_TEST(test_networking_socket_contract_tcp_enable)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(original, owner._socket_file_descriptor);
    return (1);
}

// NET-S16
FT_TEST(test_networking_socket_contract_tcp_disable)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_TCP;
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_file_descriptor;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(original, owner._socket_file_descriptor);
    return (1);
}

// NET-S26
FT_TEST(test_networking_socket_contract_udp_config_twice)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_ALREADY_INITIALISED, owner.initialize(config));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(original, owner._socket_fd);
    return (1);
}

// NET-S27
FT_TEST(test_networking_socket_contract_udp_self_copy)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(original, owner._socket_fd);
    return (1);
}

// NET-S28
FT_TEST(test_networking_socket_contract_udp_dead_source)
{
    udp_socket owner;
    udp_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._socket_fd < 0);
    return (1);
}

// NET-S29
FT_TEST(test_networking_socket_contract_udp_copy_empty)
{
    udp_socket owner;
    udp_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._socket_fd < 0);
    return (1);
}

// NET-S30
FT_TEST(test_networking_socket_contract_udp_rvalue)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    udp_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket_fd);
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(original, port));
    return (1);
}

// NET-S31
FT_TEST(test_networking_socket_contract_udp_self_move)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(original, owner._socket_fd);
    return (1);
}

// NET-S32
FT_TEST(test_networking_socket_contract_udp_replace)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    udp_socket target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(config));
    const int32_t old = target._socket_fd;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._socket_fd < 0);
    FT_ASSERT_EQ(original, target._socket_fd);
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(original, port));
    FT_ASSERT(!web_loopback::bound(old, port));
    return (1);
}

// NET-S33
FT_TEST(test_networking_socket_contract_udp_destroy)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(owner._socket_fd < 0);
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    FT_ASSERT(!owner._connected);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S34
FT_TEST(test_networking_socket_contract_udp_destroy_twice)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(owner._socket_fd < 0);
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    FT_ASSERT(!owner._connected);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S35
FT_TEST(test_networking_socket_contract_udp_close)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT(owner.close_socket());
    FT_ASSERT(owner._socket_fd < 0);
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    FT_ASSERT(!owner._connected);
    return (1);
}

// NET-S36
FT_TEST(test_networking_socket_contract_udp_twice)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT(owner.close_socket());
    FT_ASSERT(owner.close_socket());
    FT_ASSERT(owner._socket_fd < 0);
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    FT_ASSERT(!owner._connected);
    return (1);
}

// NET-S37
FT_TEST(test_networking_socket_contract_udp_enable)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(original, owner._socket_fd);
    return (1);
}

// NET-S38
FT_TEST(test_networking_socket_contract_udp_disable)
{
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    config._protocol = IPPROTO_UDP;
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(config));
    const int32_t original = owner._socket_fd;
    FT_ASSERT(original >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(original, owner._socket_fd);
    return (1);
}

// NET-S17
FT_TEST(test_networking_socket_contract_handle_invalid_duplicate)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, owner.initialize_duplicate(-1));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S18
FT_TEST(test_networking_socket_contract_handle_self_copy)
{
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const int32_t original = pair.local;
    FT_ASSERT(owner.reset(original));
    pair.local = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(original, owner.get());
    FT_ASSERT(owner.is_valid());
    return (1);
}

// NET-S19
FT_TEST(test_networking_socket_contract_handle_dead_source)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_socket_handle target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    return (1);
}

// NET-S20
FT_TEST(test_networking_socket_contract_handle_empty_source)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket_handle target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(!target.is_valid());
    return (1);
}

// NET-S21
FT_TEST(test_networking_socket_contract_handle_rvalue)
{
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const int32_t original = pair.local;
    FT_ASSERT(owner.reset(original));
    pair.local = -1;
    ft_socket_handle target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(original, target.get());
    FT_ASSERT(target.is_valid());
    return (1);
}

// NET-S22
FT_TEST(test_networking_socket_contract_handle_twice)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-S23
FT_TEST(test_networking_socket_contract_handle_replace)
{
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const int32_t original = pair.local;
    FT_ASSERT(owner.reset(original));
    pair.local = -1;
    const int32_t replacement = pair.peer;
    FT_ASSERT(owner.reset(replacement));
    pair.peer = -1;
    FT_ASSERT_EQ(replacement, owner.get());
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    FT_ASSERT(web_loopback::bound(replacement, port));
    return (1);
}

// NET-S24
FT_TEST(test_networking_socket_contract_handle_refused_close)
{
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const int32_t original = pair.local;
    FT_ASSERT(owner.reset(original));
    pair.local = -1;
    const auto prior = nw_refuse_close_once_for_test;
    nw_refuse_close_once_for_test = original;
    const ft_bool reset = owner.reset(pair.peer);
    const auto remaining = nw_refuse_close_once_for_test;
    nw_refuse_close_once_for_test = prior;
    if (reset)
        pair.peer = -1;
    FT_ASSERT(!reset);
    FT_ASSERT_EQ(-1, remaining);
    FT_ASSERT_EQ(original, owner.get());
    FT_ASSERT(owner.is_valid());
    const int32_t replacement = pair.peer;
    FT_ASSERT(owner.reset(replacement));
    pair.peer = -1;
    FT_ASSERT_EQ(replacement, owner.get());
    uint16_t port = 0;
    FT_ASSERT(!web_loopback::bound(original, port));
    FT_ASSERT(web_loopback::bound(replacement, port));
    return (1);
}

// NET-S25
FT_TEST(test_networking_socket_contract_handle_close)
{
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const int32_t original = pair.local;
    FT_ASSERT(owner.reset(original));
    pair.local = -1;
    FT_ASSERT(owner.close());
    FT_ASSERT(!owner.is_valid());
    FT_ASSERT_EQ(-1, owner.get());
    FT_ASSERT(original >= 0);
    return (1);
}

// NET-S39
FT_TEST(test_networking_socket_contract_live_socketconfig_39)
{
    SocketConfig owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "SocketConfig::initialize",
        [&]() { (void)owner.initialize(); }, "initialize called on initialised instance"));
    return (1);
}

// NET-S40
FT_TEST(test_networking_socket_contract_live_ft_socket_40)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
    config._port = 0U;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "ft_socket::initialize",
        [&]() { (void)owner.initialize(config); }, "initialize called on initialised instance"));
    return (1);
}

// NET-S41
FT_TEST(test_networking_socket_contract_live_ft_socket_handle_41)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "ft_socket_handle::initialize",
        [&]() { (void)owner.initialize(); }, "initialize called on initialised instance"));
    return (1);
}

// NET-S42
FT_TEST(test_networking_socket_contract_live_ft_socket_handle_42)
{
    ft_socket_handle owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    web_loopback pair;
    FT_ASSERT(pair.open_pair());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "ft_socket_handle::initialize_duplicate",
        [&]() { (void)owner.initialize_duplicate(pair.local); }, "already initialised"));
    return (1);
}

// NET-S43
FT_TEST(test_networking_socket_contract_live_udp_socket_43)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "udp_socket::initialize",
        [&]() { (void)owner.initialize(); }, "initialize called on initialised instance"));
    return (1);
}
