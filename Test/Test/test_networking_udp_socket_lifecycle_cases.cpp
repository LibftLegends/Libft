#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Networking/udp_socket.hpp"

FT_TEST(test_networking_udp_socket_net_src_31_uninitialised_source)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    udp_socket source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_udp_socket_net_src_32_uninitialised_source)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    udp_socket source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_udp_socket_net_src_33_propagate_destroyed)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    udp_socket source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_networking_udp_socket_net_src_34_uninitialised_source)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    udp_socket source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_udp_socket_net_src_35_propagate_destroyed)
{
    udp_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    udp_socket source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_01_u_initialize)
{
    udp_socket owner;
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(config);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_01_d_initialize)
{
    udp_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(config);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_02_u_send_to)
{
    udp_socket owner;
    struct sockaddr address = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.send_to("x", 1, 0, &address, sizeof(address));
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_02_d_send_to)
{
    udp_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    struct sockaddr address = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.send_to("x", 1, 0, &address, sizeof(address));
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_03_u_receive_from)
{
    udp_socket owner;
    struct sockaddr address = {};
    socklen_t length = sizeof(address);
    char output = 7;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.receive_from(&output, 1, 0, &address, &length);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_03_d_receive_from)
{
    udp_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    struct sockaddr address = {};
    socklen_t length = sizeof(address);
    char output = 7;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.receive_from(&output, 1, 0, &address, &length);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_04_u_close_socket)
{
    udp_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.close_socket();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_04_d_close_socket)
{
    udp_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.close_socket();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_05_u_get_fd)
{
    udp_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_fd();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_05_d_get_fd)
{
    udp_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_fd();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_06_u_get_address)
{
    udp_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_address();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_udp_socket_net_udp_06_d_get_address)
{
    udp_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_address();
        return ;
    }));
    return (1);
}
