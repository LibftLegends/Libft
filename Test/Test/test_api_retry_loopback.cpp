#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../test_internal.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/API/api_internal.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/Networking/socket_class.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <thread>
#include <atomic>

namespace
{
struct retry_peer
{
    ft_socket listener;
    uint16_t port = 0;
    int32_t requests = 0;
    ft_bool failed = FT_FALSE;
    std::atomic<ft_bool> stop{FT_FALSE};
    std::thread worker;

    int32_t start(int32_t dropped, const char *response)
    {
        SocketConfig config;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
        config._type = SocketType::SERVER;
        config._port = 0;
        ft_strlcpy(config._ip, "127.0.0.1", sizeof(config._ip));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, listener.initialize(config));
        const int32_t fd = listener.get_file_descriptor();
        sockaddr_in bound{};
        socklen_t size = sizeof(bound);
        FT_ASSERT_EQ(0, getsockname(fd, reinterpret_cast<sockaddr *>(&bound), &size));
        port = ntohs(bound.sin_port);
        worker = std::thread([this, fd, dropped, response]()
        {
            while (!stop.load() && requests < 5)
            {
                int32_t ready = fd;
                const int32_t result = nw_poll(&ready, 1, ft_nullptr, 0, 50);
                if (result == 0)
                    continue ;
                if (result < 0)
                {
                    failed = FT_TRUE;
                    return ;
                }
                const int32_t peer = nw_accept(fd, ft_nullptr, ft_nullptr);
                if (peer < 0)
                {
                    failed = FT_TRUE;
                    return ;
                }
                ++requests;
                char request[4096]{};
                ft_size_t used = 0;
                while (used < sizeof(request) - 1 && !ft_strstr(request, "\r\n\r\n"))
                {
                    ready = peer;
                    if (nw_poll(&ready, 1, ft_nullptr, 0, 1000) <= 0)
                        break ;
                    const auto received = nw_recv(peer, request + used, sizeof(request) - used - 1, 0);
                    if (received <= 0)
                        break ;
                    used += static_cast<ft_size_t>(received);
                }
                if (!ft_strstr(request, "\r\n\r\n") || ft_strstr(request, "GET /retry ") != request)
                    failed = FT_TRUE;
                if (requests > dropped && response)
                {
                    const ft_size_t total = ft_strlen_size_t(response);
                    ft_size_t sent = 0;
                    while (sent < total)
                    {
                        const auto written = nw_send(peer, response + sent, total - sent, 0);
                        if (written <= 0)
                        {
                            failed = FT_TRUE;
                            break ;
                        }
                        sent += static_cast<ft_size_t>(written);
                    }
                }
                (void)nw_close(peer);
            }
        });
        return (1);
    }

    void finish()
    {
        stop.store(FT_TRUE);
        if (worker.joinable())
            worker.join();
    }

    ~retry_peer()
    {
        finish();
    }
};
}

// API-RS01
FT_TEST(test_api_request_retry_succeeds_after_one_recoverable_failure)
{
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    policy.set_max_attempts(2);
    policy.set_initial_delay_ms(0);
    policy.set_max_delay_ms(0);
    policy.set_circuit_breaker_threshold(0);
    retry_peer peer;
    FT_ASSERT_EQ(1, peer.start(1, "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Length: 2\r\n\r\nok"));
    int32_t status = 712;
    char *body = api_request_string("127.0.0.1", peer.port, "GET", "/retry",
        ft_nullptr, ft_nullptr, &status, 1500, &policy);
    peer.finish();
    const ft_bool matched = body && !ft_strcmp(body, "ok");
    cma_free(body);
    FT_ASSERT(matched);
    FT_ASSERT_EQ(200, status);
    FT_ASSERT(!peer.failed);
    FT_ASSERT_EQ(2, peer.requests);
    return (1);
}

// API-RS02
FT_TEST(test_api_request_nonretryable_response_is_not_retried)
{
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    policy.set_max_attempts(3);
    policy.set_initial_delay_ms(0);
    policy.set_max_delay_ms(0);
    policy.set_circuit_breaker_threshold(0);
    retry_peer peer;
    FT_ASSERT_EQ(1, peer.start(0, "HTTP/1.1 400 Bad Request\r\nConnection: close\r\nContent-Length: 2\r\n\r\nno"));
    int32_t status = 712;
    char *body = api_request_string("127.0.0.1", peer.port, "GET", "/retry",
        ft_nullptr, ft_nullptr, &status, 1500, &policy);
    peer.finish();
    const ft_bool matched = body && !ft_strcmp(body, "no");
    cma_free(body);
    FT_ASSERT(matched);
    FT_ASSERT_EQ(400, status);
    FT_ASSERT(!peer.failed);
    FT_ASSERT_EQ(1, peer.requests);
    return (1);
}

// API-RS03
FT_TEST(test_api_request_retry_attempt_limit_is_exact)
{
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    policy.set_max_attempts(1);
    policy.set_initial_delay_ms(0);
    policy.set_max_delay_ms(0);
    policy.set_circuit_breaker_threshold(0);
    retry_peer peer;
    FT_ASSERT_EQ(1, peer.start(5, ft_nullptr));
    int32_t status = 712;
    char *body = api_request_string("127.0.0.1", peer.port, "GET", "/retry",
        ft_nullptr, ft_nullptr, &status, 1500, &policy);
    peer.finish();
    FT_ASSERT(!body);
    FT_ASSERT_EQ(712, status);
    FT_ASSERT(!peer.failed);
    FT_ASSERT_EQ(1, peer.requests);
    return (1);
}

// API-RS04
FT_TEST(test_api_stream_retry_delivers_response_callbacks_once)
{
    api_retry_policy policy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, policy.initialize());
    policy.set_max_attempts(2);
    policy.set_initial_delay_ms(0);
    policy.set_max_delay_ms(0);
    policy.set_circuit_breaker_threshold(0);
    retry_peer peer;
    FT_ASSERT_EQ(1, peer.start(1, "HTTP/1.1 200 OK\r\nConnection: close\r\nTransfer-Encoding: chunked\r\n\r\n1\r\na\r\n1\r\nb\r\n0\r\n\r\n"));
    struct delivery
    {
        int32_t headers;
        int32_t chunks;
        int32_t finals;
        int32_t status;
        char data[2];
    } seen{};
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    handler.set_user_data(&seen);
    handler.set_headers_callback([](int32_t status, const char *, void *data)
    {
        auto &record = *static_cast<delivery *>(data);
        ++record.headers;
        record.status = status;
    });
    handler.set_body_callback([](const char *bytes, ft_size_t size, ft_bool last, void *data) -> ft_bool
    {
        auto &record = *static_cast<delivery *>(data);
        if (last)
            ++record.finals;
        else if (bytes && size == 1 && record.chunks < 2 && !record.finals)
            record.data[record.chunks++] = bytes[0];
        else
            return (FT_FALSE);
        return (FT_TRUE);
    });
    const ft_bool result = api_request_stream("127.0.0.1", peer.port, "GET", "/retry",
        &handler, ft_nullptr, ft_nullptr, 1500, &policy);
    peer.finish();
    FT_ASSERT(result);
    FT_ASSERT_EQ(1, seen.headers);
    FT_ASSERT_EQ(200, seen.status);
    FT_ASSERT_EQ(2, seen.chunks);
    FT_ASSERT_EQ(0, ft_memcmp(seen.data, "ab", 2));
    FT_ASSERT_EQ(1, seen.finals);
    FT_ASSERT(!peer.failed);
    FT_ASSERT_EQ(2, peer.requests);
    return (1);
}
