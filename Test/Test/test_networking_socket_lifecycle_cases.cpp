#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Networking/socket_class.hpp"

FT_TEST(test_networking_socket_net_src_21_uninitialised_source)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_net_src_22_uninitialised_source)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_net_src_23_propagate_destroyed)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_net_src_24_uninitialised_source)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_net_src_25_propagate_destroyed)
{
    ft_socket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_socket source;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_01_u_send_data)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.send_data("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_01_d_send_data)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.send_data("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_03_u_send_all)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.send_all("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_03_d_send_all)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.send_all("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_04_u_receive_data)
{
    ft_socket owner;
    char output = 7;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.receive_data(&output, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_04_d_receive_data)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    char output = 7;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.receive_data(&output, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_05_u_close_socket)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.close_socket();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_05_d_close_socket)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.close_socket();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_06_u_broadcast_data)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.broadcast_data("x", 1, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_06_d_broadcast_data)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.broadcast_data("x", 1, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_09_u_disconnect_all_clients)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.disconnect_all_clients();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_09_d_disconnect_all_clients)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.disconnect_all_clients();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_10_u_get_client_count)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_client_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_10_d_get_client_count)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_client_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_12_u_get_file_descriptor)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_file_descriptor();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_12_d_get_file_descriptor)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_file_descriptor();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_13_u_get_address)
{
    ft_socket owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_address();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_13_d_get_address)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_address();
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_14_u_join_multicast_group)
{
    ft_socket owner;
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.join_multicast_group(config);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_14_d_join_multicast_group)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    SocketConfig config;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.join_multicast_group(config);
        return ;
    }));
    return (1);
}

FT_TEST(test_networking_socket_net_tcp_16_d_disable_after_destroy)
{
    ft_socket owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}
