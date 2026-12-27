#include "test_networking_web_loopback.hpp"
#include <cstdio>
#include <cstring>

namespace
{
struct web_no_dial
{
    static inline thread_local uint32_t attempts = 0;

    web_no_dial()
    {
        attempts = 0;
        nw_set_socket_hook([](int32_t, int32_t, int32_t) -> int32_t {
            ++attempts;
            return (-1);
        });
    }

    ~web_no_dial()
    {
        nw_set_socket_hook(ft_nullptr);
    }
};
}

// NW-STATE-WSC-01-U
FT_TEST(test_networking_ft_websocket_client_connect_uninitialised)
{
    ft_websocket_client owner;
    web_loopback link;
    FT_ASSERT(link.open_pair());
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::connect",
        "ft_websocket_client::connect", [&]() { (void)owner.connect("127.0.0.1", link.port, "/"); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && guard.attempts == 0U); }));
    return (1);
}

// NW-STATE-WSC-01-D
FT_TEST(test_networking_ft_websocket_client_connect_destroyed)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback link;
    FT_ASSERT(link.open_pair());
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_client::connect",
        "ft_websocket_client::connect", [&]() { (void)owner.connect("127.0.0.1", link.port, "/"); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && guard.attempts == 0U); }));
    return (1);
}

// NW-STATE-WSC-02-U
FT_TEST(test_networking_ft_websocket_client_send_text_uninitialised)
{
    ft_websocket_client owner;
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::send_text",
        "ft_websocket_client::send_text", [&]() { (void)owner.send_text(message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && std::strcmp(message.c_str(), "sentinel") == 0); }));
    return (1);
}

// NW-STATE-WSC-02-D
FT_TEST(test_networking_ft_websocket_client_send_text_destroyed)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_client::send_text",
        "ft_websocket_client::send_text", [&]() { (void)owner.send_text(message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && std::strcmp(message.c_str(), "sentinel") == 0); }));
    return (1);
}

// NW-STATE-WSC-03-U
FT_TEST(test_networking_ft_websocket_client_receive_text_uninitialised)
{
    ft_websocket_client owner;
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::receive_text",
        "ft_websocket_client::receive_text", [&]() { (void)owner.receive_text(message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && std::strcmp(message.c_str(), "sentinel") == 0); }));
    return (1);
}

// NW-STATE-WSC-03-D
FT_TEST(test_networking_ft_websocket_client_receive_text_destroyed)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_client::receive_text",
        "ft_websocket_client::receive_text", [&]() { (void)owner.receive_text(message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && std::strcmp(message.c_str(), "sentinel") == 0); }));
    return (1);
}

// NW-STATE-WSC-04-U
FT_TEST(test_networking_ft_websocket_client_close_uninitialised)
{
    ft_websocket_client owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::close",
        "ft_websocket_client::close", [&]() { owner.close(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSC-04-D
FT_TEST(test_networking_ft_websocket_client_close_destroyed)
{
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_client::close",
        "ft_websocket_client::close", [&]() { owner.close(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NW-STATE-WSS-01-U
FT_TEST(test_networking_ft_websocket_server_start_uninitialised)
{
    ft_websocket_server owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::start",
        "ft_websocket_server::start", [&]() { (void)owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-WSS-01-D
FT_TEST(test_networking_ft_websocket_server_start_destroyed)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::start",
        "ft_websocket_server::start", [&]() { (void)owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NW-STATE-WSS-02-U
FT_TEST(test_networking_ft_websocket_server_run_once_uninitialised)
{
    ft_websocket_server owner;
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::run_once",
        "ft_websocket_server::run_once", [&]() { (void)owner.run_once(descriptor, message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && std::strcmp(message.c_str(), "sentinel") == 0 && descriptor == link.local); }));
    return (1);
}

// NW-STATE-WSS-02-D
FT_TEST(test_networking_ft_websocket_server_run_once_destroyed)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::run_once",
        "ft_websocket_server::run_once", [&]() { (void)owner.run_once(descriptor, message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && std::strcmp(message.c_str(), "sentinel") == 0 && descriptor == link.local); }));
    return (1);
}

// NW-STATE-WSS-03-U
FT_TEST(test_networking_ft_websocket_server_send_text_uninitialised)
{
    ft_websocket_server owner;
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::send_text",
        "ft_websocket_server::send_text", [&]() { (void)owner.send_text(descriptor, message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && std::strcmp(message.c_str(), "sentinel") == 0 && descriptor == link.local); }));
    return (1);
}

// NW-STATE-WSS-03-D
FT_TEST(test_networking_ft_websocket_server_send_text_destroyed)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::send_text",
        "ft_websocket_server::send_text", [&]() { (void)owner.send_text(descriptor, message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && std::strcmp(message.c_str(), "sentinel") == 0 && descriptor == link.local); }));
    return (1);
}

// NW-STATE-WSS-04-U
FT_TEST(test_networking_ft_websocket_server_send_text_many_uninitialised)
{
    ft_websocket_server owner;
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::send_text_many",
        "ft_websocket_server::send_text_many", [&]() { (void)owner.send_text_many(&descriptor, 1U, message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && std::strcmp(message.c_str(), "sentinel") == 0 && descriptor == link.local); }));
    return (1);
}

// NW-STATE-WSS-04-D
FT_TEST(test_networking_ft_websocket_server_send_text_many_destroyed)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    web_loopback link;
    FT_ASSERT(link.open_pair());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("sentinel"));
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::send_text_many",
        "ft_websocket_server::send_text_many", [&]() { (void)owner.send_text_many(&descriptor, 1U, message); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && std::strcmp(message.c_str(), "sentinel") == 0 && descriptor == link.local); }));
    return (1);
}

// NW-STATE-WSS-05-U
FT_TEST(test_networking_ft_websocket_server_get_port_uninitialised)
{
    ft_websocket_server owner;
    uint16_t port = 314U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::get_port",
        "ft_websocket_server::get_port", [&]() { (void)owner.get_port(port); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && port == 314U); }));
    return (1);
}

// NW-STATE-WSS-05-D
FT_TEST(test_networking_ft_websocket_server_get_port_destroyed)
{
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint16_t port = 314U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::get_port",
        "ft_websocket_server::get_port", [&]() { (void)owner.get_port(port); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && port == 314U); }));
    return (1);
}

// NW-STATE-HTTP-01-U
FT_TEST(test_networking_ft_http_server_start_uninitialised)
{
    ft_http_server owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_server::start",
        "ft_http_server::start", [&]() { (void)owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-HTTP-01-D
FT_TEST(test_networking_ft_http_server_start_destroyed)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_http_server::start",
        "ft_http_server::start", [&]() { (void)owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NW-STATE-HTTP-02-U
FT_TEST(test_networking_ft_http_server_run_once_uninitialised)
{
    ft_http_server owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_server::run_once",
        "ft_http_server::run_once", [&]() { (void)owner.run_once(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NW-STATE-HTTP-02-D
FT_TEST(test_networking_ft_http_server_run_once_destroyed)
{
    ft_http_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_http_server::run_once",
        "ft_http_server::run_once", [&]() { (void)owner.run_once(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NW-STATE-ARG-01-U
FT_TEST(test_networking_ft_websocket_client_send_text_message_uninitialised)
{
    web_loopback link;
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT(link.attach(owner));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::send_text",
        "ft_string::", [&]() { (void)owner.send_text(message); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NW-STATE-ARG-01-D
FT_TEST(test_networking_ft_websocket_client_send_text_message_destroyed)
{
    web_loopback link;
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.destroy());
    FT_ASSERT(link.attach(owner));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_client::send_text",
        "ft_string::", [&]() { (void)owner.send_text(message); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NW-STATE-ARG-02-U
FT_TEST(test_networking_ft_websocket_client_receive_text_message_output_uninitialised)
{
    web_loopback link;
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT(link.attach(owner));
    const uint8_t frame[] = {0x81U, 1U, 65U};
    FT_ASSERT_EQ(3, nw_send(link.peer, frame, sizeof(frame), 0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_client::receive_text",
        "ft_string::", [&]() { (void)owner.receive_text(message); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NW-STATE-ARG-02-D
FT_TEST(test_networking_ft_websocket_client_receive_text_message_output_destroyed)
{
    web_loopback link;
    ft_websocket_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.destroy());
    FT_ASSERT(link.attach(owner));
    const uint8_t frame[] = {0x81U, 1U, 65U};
    FT_ASSERT_EQ(3, nw_send(link.peer, frame, sizeof(frame), 0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_client::receive_text",
        "ft_string::", [&]() { (void)owner.receive_text(message); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NW-STATE-ARG-03-U
FT_TEST(test_networking_ft_websocket_server_run_once_message_output_uninitialised)
{
    web_loopback link;
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(link.open_pair());
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::run_once",
        "ft_string::", [&]() { (void)owner.run_once(descriptor, message); },
        [&]() { return (descriptor == link.local); }));
    return (1);
}

// NW-STATE-ARG-03-D
FT_TEST(test_networking_ft_websocket_server_run_once_message_output_destroyed)
{
    web_loopback link;
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(link.open_pair());
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::run_once",
        "ft_string::", [&]() { (void)owner.run_once(descriptor, message); },
        [&]() { return (descriptor == link.local); }));
    return (1);
}

// NW-STATE-ARG-04-U
FT_TEST(test_networking_ft_websocket_server_send_text_message_uninitialised)
{
    web_loopback link;
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(link.open_pair());
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::send_text",
        "ft_string::", [&]() { (void)owner.send_text(descriptor, message); },
        [&]() { return (descriptor == link.local); }));
    return (1);
}

// NW-STATE-ARG-04-D
FT_TEST(test_networking_ft_websocket_server_send_text_message_destroyed)
{
    web_loopback link;
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(link.open_pair());
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::send_text",
        "ft_string::", [&]() { (void)owner.send_text(descriptor, message); },
        [&]() { return (descriptor == link.local); }));
    return (1);
}

// NW-STATE-ARG-05-U
FT_TEST(test_networking_ft_websocket_server_send_text_many_message_uninitialised)
{
    web_loopback link;
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(link.open_pair());
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_websocket_server::send_text_many",
        "ft_string::", [&]() { (void)owner.send_text_many(&descriptor, 1U, message); },
        [&]() { return (descriptor == link.local); }));
    return (1);
}

// NW-STATE-ARG-05-D
FT_TEST(test_networking_ft_websocket_server_send_text_many_message_destroyed)
{
    web_loopback link;
    ft_websocket_server owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string message;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start("127.0.0.1", 0U, AF_INET, FT_TRUE));
    FT_ASSERT(link.open_pair());
    int32_t descriptor = link.local;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_websocket_server::send_text_many",
        "ft_string::", [&]() { (void)owner.send_text_many(&descriptor, 1U, message); },
        [&]() { return (descriptor == link.local); }));
    return (1);
}

#if NETWORKING_HAS_OPENSSL
// NW-STATE-ARG-06-U
FT_TEST(test_networking_http_get_response_uninitialised)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http_get",
        "ft_string::", [&]() { (void)http_get("127.0.0.1", "/", response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U); }));
    return (1);
}

// NW-STATE-ARG-06-D
FT_TEST(test_networking_http_get_response_destroyed)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.destroy());
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http_get",
        "ft_string::", [&]() { (void)http_get("127.0.0.1", "/", response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U); }));
    return (1);
}

// NW-STATE-ARG-07-U
FT_TEST(test_networking_http_get_body_response_uninitialised)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http_get_body",
        "ft_string::", [&]() { (void)http_get_body("127.0.0.1", "/", response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U); }));
    return (1);
}

// NW-STATE-ARG-07-D
FT_TEST(test_networking_http_get_body_response_destroyed)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.destroy());
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http_get_body",
        "ft_string::", [&]() { (void)http_get_body("127.0.0.1", "/", response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U); }));
    return (1);
}

// NW-STATE-ARG-08-U
FT_TEST(test_networking_http_post_body_uninitialised)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    ft_string body;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.initialize("sentinel"));
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http_post",
        "ft_string::", [&]() { (void)http_post("127.0.0.1", "/", body, response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U && std::strcmp(response.c_str(), "sentinel") == 0); }));
    return (1);
}

// NW-STATE-ARG-08-D
FT_TEST(test_networking_http_post_body_destroyed)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    ft_string body;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, body.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, body.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.initialize("sentinel"));
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http_post",
        "ft_string::", [&]() { (void)http_post("127.0.0.1", "/", body, response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U && std::strcmp(response.c_str(), "sentinel") == 0); }));
    return (1);
}

// NW-STATE-ARG-09-U
FT_TEST(test_networking_http_post_response_uninitialised)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    ft_string body;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, body.initialize("data"));
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http_post",
        "ft_string::", [&]() { (void)http_post("127.0.0.1", "/", body, response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U); }));
    return (1);
}

// NW-STATE-ARG-09-D
FT_TEST(test_networking_http_post_response_destroyed)
{
    web_loopback link;
    FT_ASSERT(link.open_pair());
    char service[8] = {};
    FT_ASSERT(std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(link.port)) > 0);
    ft_string response;
    ft_string body;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, body.initialize("data"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, response.destroy());
    web_no_dial guard;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http_post",
        "ft_string::", [&]() { (void)http_post("127.0.0.1", "/", body, response, FT_FALSE, service); },
        [&]() { return (guard.attempts == 0U); }));
    return (1);
}

#endif
