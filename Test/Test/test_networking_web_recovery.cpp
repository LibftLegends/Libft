#include "test_networking_web_loopback.hpp"
#include "../../Modules/Networking/networking_test_hooks.hpp"
#include <thread>
#include <cstdio>
#include <cstring>
#include <string>

namespace
{
ft_bool web_ready(int32_t fd)
{
    return (nw_poll(&fd, 1, ft_nullptr, 0, 3000) > 0 && fd >= 0);
}

int32_t web_dial(web_loopback &link, uint16_t port)
{
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(port);
    link.local = nw_socket(AF_INET, SOCK_STREAM, 0);
    FT_ASSERT(link.local >= 0);
    FT_ASSERT_EQ(0, nw_connect(link.local, reinterpret_cast<sockaddr *>(&address), sizeof(address)));
    return (1);
}

struct request_peer : web_loopback
{
    std::string request;
    ft_bool complete = FT_FALSE;
    ft_bool replied = FT_FALSE;

    int32_t listen_only()
    {
        FT_ASSERT(open_pair());
        nw_close(local);
        local = -1;
        nw_close(peer);
        peer = -1;
        return (1);
    }

    void serve(ft_size_t body, ft_bool respond)
    {
        if (!web_ready(listener))
            return ;
        sockaddr_in address{};
        socklen_t length = sizeof(address);
        peer = nw_accept(listener, reinterpret_cast<sockaddr *>(&address), &length);
        if (peer < 0)
            return ;
        while (request.size() < 8192U && web_ready(peer))
        {
            char buffer[512];
            const auto count = nw_recv(peer, buffer, sizeof(buffer), 0);
            if (count <= 0)
                break ;
            request.append(buffer, static_cast<ft_size_t>(count));
            const auto end = request.find("\r\n\r\n");
            if (end != std::string::npos && request.size() >= end + 4U + body)
            {
                complete = FT_TRUE;
                break ;
            }
        }
        if (complete && respond)
        {
            const char reply[] = "HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nOK";
            replied = nw_send(peer, reply, sizeof(reply) - 1U, 0) == sizeof(reply) - 1U;
        }
        nw_close(peer);
        peer = -1;
    }
};
}

// NW-WS-C08
FT_TEST(test_networking_ws_peer_closes_before_response)
{
    request_peer peer;
    FT_ASSERT(peer.listen_only());
    ft_websocket_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize());
    std::thread worker([&]() { peer.serve(0U, FT_FALSE); });
    const auto result = client.connect("127.0.0.1", peer.port, "/");
    worker.join();
    FT_ASSERT(peer.complete);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT(client._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    return (1);
}

// NW-WS-S08
FT_TEST(test_networking_ws_server_recovers_closed_peer)
{
    ft_websocket_server server;
    ft_websocket_client client;
    ft_string message;
    ft_string output;
    uint16_t port = 0;
    int32_t fd = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.start("127.0.0.1", 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.get_port(port));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    {
        web_loopback early;
        FT_ASSERT(web_dial(early, port));
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, server.run_once(fd, output));
    FT_ASSERT_EQ(0U, server._connection_states.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.initialize("recovered"));
    fd = -1;
    int32_t served = FT_ERR_INVALID_STATE;
    std::thread worker([&]() {
        if (web_ready(server._server_socket->get_file_descriptor()))
            served = server.run_once(fd, output);
    });
    auto result = client.connect("127.0.0.1", port, "/");
    if (result == FT_ERR_SUCCESS)
        result = client.send_text(message);
    if (result != FT_ERR_SUCCESS)
        client.close();
    worker.join();
    if (served == FT_ERR_SUCCESS && fd >= 0)
        nw_close(fd);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, served);
    FT_ASSERT_EQ(0, std::strcmp("recovered", output.c_str()));
    return (1);
}

// NW-HTTP-S07
FT_TEST(test_networking_http_send_failure_recovery)
{
    ft_http_server server;
    uint16_t port = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.start("127.0.0.1", 0U));
    const auto listener = server._server_socket._socket_file_descriptor;
    FT_ASSERT(web_loopback::bound(listener, port));
    const char request[] = "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n";
    web_loopback first;
    FT_ASSERT(web_dial(first, port));
    FT_ASSERT_EQ(sizeof(request) - 1U, nw_send(first.local, request, sizeof(request) - 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_fail_next(NETWORKING_TEST_HTTP_SERVER_SEND));
    const auto result = server.run_once();
    const auto attempts = networking_test_failure_attempt_count(NETWORKING_TEST_HTTP_SERVER_SEND);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_end());
    FT_ASSERT_EQ(1U, attempts);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT(!server._run_once_active.load());
    web_loopback retry;
    FT_ASSERT(web_dial(retry, port));
    FT_ASSERT_EQ(sizeof(request) - 1U, nw_send(retry.local, request, sizeof(request) - 1U, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.run_once());
    std::string reply;
    while (web_ready(retry.local))
    {
        char bytes[256];
        const auto count = nw_recv(retry.local, bytes, sizeof(bytes), 0);
        if (count <= 0)
            break ;
        reply.append(bytes, static_cast<ft_size_t>(count));
    }
    FT_ASSERT(reply.find("HTTP/1.1 200 OK\r\n") == 0U);
    FT_ASSERT(reply.find("\r\n\r\nGET") != std::string::npos);
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// NW-HTTP-C02
FT_TEST(test_networking_http_get_document)
{
    ft_http_server server;
    uint16_t port = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.start("127.0.0.1", 0U));
    const auto listener = server._server_socket._socket_file_descriptor;
    FT_ASSERT(web_loopback::bound(listener, port));
    char service[8];
    std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(port));
    http_client_pool_flush();
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    int32_t served = FT_ERR_INVALID_STATE;
    std::thread worker([&]() {
        if (web_ready(listener))
            served = server.run_once();
    });
    const auto result = http_get_body("127.0.0.1", "/", output, FT_FALSE, service);
    http_client_pool_flush();
    worker.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(served == FT_ERR_SUCCESS || served == FT_ERR_INVALID_OPERATION);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "GET"));
    return (1);
}

// NW-HTTP-C03
FT_TEST(test_networking_http_post_response)
{
    ft_http_server server;
    uint16_t port = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server.start("127.0.0.1", 0U));
    const auto listener = server._server_socket._socket_file_descriptor;
    FT_ASSERT(web_loopback::bound(listener, port));
    char service[8];
    std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(port));
    http_client_pool_flush();
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    ft_string body;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, body.initialize("echo"));
    int32_t served = FT_ERR_INVALID_STATE;
    std::thread worker([&]() {
        if (web_ready(listener))
            served = server.run_once();
    });
    const auto result = http_post("127.0.0.1", "/echo", body, output, FT_FALSE, service);
    http_client_pool_flush();
    worker.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(served == FT_ERR_SUCCESS || served == FT_ERR_INVALID_OPERATION);
    const std::string reply(output.c_str(), output.size());
    FT_ASSERT(reply.find("HTTP/1.1 200 OK\r\n") == 0U);
    FT_ASSERT(reply.find("Content-Length: 4\r\n") != std::string::npos);
    FT_ASSERT(reply.find("\r\n\r\n") != std::string::npos);
    FT_ASSERT(reply.substr(reply.find("\r\n\r\n")) == "\r\n\r\necho");
    return (1);
}

// NW-HTTP-C04
FT_TEST(test_networking_http_post_binary_document)
{
    request_peer peer;
    FT_ASSERT(peer.listen_only());
    char service[8];
    std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(peer.port));
    http_client_pool_flush();
    const char body[] = {'a', '\0', 'z'};
    std::thread worker([&]() { peer.serve(sizeof(body), FT_TRUE); });
    const auto result = http_post_body("127.0.0.1", "/binary", body, sizeof(body), FT_FALSE, service);
    worker.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(peer.complete && peer.replied);
    FT_ASSERT(peer.request.find("POST /binary HTTP/1.1\r\n") == 0U);
    FT_ASSERT(peer.request.find("Content-Length: 3\r\n") != std::string::npos);
    const auto offset = peer.request.find("\r\n\r\n") + 4U;
    FT_ASSERT_EQ(offset + sizeof(body), peer.request.size());
    FT_ASSERT_EQ(0, std::memcmp(peer.request.data() + offset, body, sizeof(body)));
    return (1);
}

// NW-HTTP-C05
FT_TEST(test_networking_http_get_peer_closes)
{
    request_peer peer;
    FT_ASSERT(peer.listen_only());
    char service[8];
    std::snprintf(service, sizeof(service), "%u", static_cast<unsigned int>(peer.port));
    http_client_pool_flush();
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    std::thread worker([&]() { peer.serve(0U, FT_FALSE); });
    const auto result = http_get_body("127.0.0.1", "/", output, FT_FALSE, service);
    worker.join();
    FT_ASSERT(peer.complete);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT_EQ(0U, output.size());
    FT_ASSERT_EQ(0U, http_client_pool_get_idle_count());
    return (1);
}
#endif
