#include "test_networking_web_loopback.hpp"

// NET-17a
FT_TEST(test_networking_http_server_repeat_initialize)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_http_server::initialize",
        "ft_http_server::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_INITIALISED); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NW-HTTP-S01
FT_TEST(test_networking_http_fresh_teardown)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NW-HTTP-S02
FT_TEST(test_networking_http_teardown_1)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(owner._server_socket._socket_file_descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-HTTP-S03
FT_TEST(test_networking_http_teardown_2)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(owner._server_socket._socket_file_descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket._socket_file_descriptor < 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-HTTP-S04
FT_TEST(test_networking_http_rebind_after_teardown)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(owner._server_socket._socket_file_descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    uint16_t port = 0;
    FT_ASSERT(web_loopback::bound(owner._server_socket._socket_file_descriptor, port));
    FT_ASSERT(port != 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket._socket_file_descriptor < 0);
    return (1);
}

// NW-HTTP-S05
FT_TEST(test_networking_http_unstarted)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.run_once());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NW-HTTP-S06
FT_TEST(test_networking_http_no_pending_client)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.run_once());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NW-WS-C01
FT_TEST(test_networking_wsc_repeat_initialize)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_websocket_client::initialize",
        "ft_websocket_client::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_INITIALISED); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NW-WS-C02
FT_TEST(test_networking_wsc_fresh_teardown)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NW-WS-C03
FT_TEST(test_networking_wsc_teardown_1)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._socket._socket_fd < 0);
    return (1);
}

// NW-WS-C04
FT_TEST(test_networking_wsc_teardown_2)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._socket._socket_fd < 0);
    return (1);
}

// NW-WS-C05
FT_TEST(test_networking_wsc_reuse_disconnected)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.send_text(message));
    FT_ASSERT(owner._socket._socket_fd < 0);
    return (1);
}

// NW-WS-C06
FT_TEST(test_networking_wsc_disconnected_write)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.send_text(message));
    FT_ASSERT(owner._socket._socket_fd < 0);
    return (1);
}

// NW-WS-C07
FT_TEST(test_networking_wsc_disconnected_read)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.receive_text(message));
    FT_ASSERT_EQ(0U, message.size());
    return (1);
}

// NW-WS-S01
FT_TEST(test_networking_wss_repeat_initialize)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_websocket_server::initialize",
        "ft_websocket_server::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_INITIALISED); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NW-WS-S02
FT_TEST(test_networking_wss_fresh_teardown)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NW-WS-S03
FT_TEST(test_networking_wss_teardown_1)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._connection_states.is_initialised());
    return (1);
}

// NW-WS-S04
FT_TEST(test_networking_wss_teardown_2)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._connection_states.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._connection_states.is_initialised());
    return (1);
}

// NW-WS-S05
FT_TEST(test_networking_wss_rebind_after_teardown)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    uint16_t port = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_port(port));
    FT_ASSERT(port != 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._server_socket == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._connection_states.is_initialised());
    return (1);
}

// NW-WS-S06
FT_TEST(test_networking_wss_unstarted)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t client = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.run_once(client, message));
    FT_ASSERT_EQ(-1, client);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NW-WS-S07
FT_TEST(test_networking_wss_no_pending_client)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t client = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.run_once(client, message));
    FT_ASSERT_EQ(-1, client);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
