#include "test_parser_dom_fixture.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/Networking/openssl_support.hpp"

#if NETWORKING_HAS_OPENSSL
namespace
{
struct tls_transport_capture
{
    api_streaming_handler handler;
    api_retry_policy policy;
    const char *ca = "fixture.pem";
    const char *header = "X-ID: a";
    int32_t status = 713;
    ft_bool used = FT_TRUE;
    uint32_t calls = 0;
    ft_bool forwarded = FT_FALSE;
    api_transport_hooks previous{};
    ft_bool restore = FT_FALSE;

    tls_transport_capture()
    {
        const auto *installed = api_get_transport_hooks();
        if (installed)
        {
            previous = *installed;
            restore = FT_TRUE;
        }
        api_transport_hooks hooks{};
        hooks.user_data = this;
        hooks.request_stream_tls = [](const char *host, uint16_t port,
            const char *method, const char *path,
            const api_streaming_handler *streaming_handler,
            json_group *payload, const char *headers, int32_t timeout,
            const char *ca_certificate, ft_bool verify_peer,
            const api_retry_policy *retry_policy, void *user_data) -> ft_bool
        {
            auto &probe = *static_cast<tls_transport_capture *>(user_data);
            ++probe.calls;
            probe.forwarded = host && ft_strcmp(host, "127.0.0.1") == 0 && port == 443
                && method && !ft_strcmp(method, "GET") && path && !ft_strcmp(path, "/check")
                && !payload && headers && !ft_strcmp(headers, probe.header)
                && timeout == 731 && retry_policy == &probe.policy
                && streaming_handler == &probe.handler
                && ca_certificate == probe.ca && !verify_peer;
            return (FT_TRUE);
        };
        hooks.request_stream_tls_http2 = [](const char *host, uint16_t port,
            const char *method, const char *path,
            const api_streaming_handler *streaming_handler,
            json_group *payload, const char *headers, int32_t timeout,
            const char *ca_certificate, ft_bool verify_peer, ft_bool *used_http2,
            const api_retry_policy *retry_policy, void *user_data) -> ft_bool
        {
            auto &probe = *static_cast<tls_transport_capture *>(user_data);
            ++probe.calls;
            probe.forwarded = host && ft_strcmp(host, "127.0.0.1") == 0 && port == 443
                && method && !ft_strcmp(method, "GET") && path && !ft_strcmp(path, "/check")
                && !payload && headers && !ft_strcmp(headers, probe.header)
                && timeout == 731 && retry_policy == &probe.policy
                && streaming_handler == &probe.handler
                && ca_certificate == probe.ca && !verify_peer
                && used_http2 && !*used_http2;
            return (FT_TRUE);
        };
        hooks.request_string_tls = [](const char *host, uint16_t port,
            const char *method, const char *path, json_group *payload,
            const char *headers, int32_t *status_output, int32_t timeout,
            const api_retry_policy *retry_policy, void *user_data) -> char *
        {
            auto &probe = *static_cast<tls_transport_capture *>(user_data);
            ++probe.calls;
            probe.forwarded = host && ft_strcmp(host, "127.0.0.1") == 0 && port == 443
                && method && !ft_strcmp(method, "GET") && path && !ft_strcmp(path, "/check")
                && !payload && headers && !ft_strcmp(headers, probe.header)
                && timeout == 731 && retry_policy == &probe.policy
                && status_output != ft_nullptr;
            return (ft_nullptr);
        };
        hooks.request_string_tls_http2 = [](const char *host, uint16_t port,
            const char *method, const char *path, json_group *payload,
            const char *headers, int32_t *status_output, int32_t timeout, ft_bool *used_http2,
            const api_retry_policy *retry_policy, void *user_data) -> char *
        {
            auto &probe = *static_cast<tls_transport_capture *>(user_data);
            ++probe.calls;
            probe.forwarded = host && ft_strcmp(host, "127.0.0.1") == 0 && port == 443
                && method && !ft_strcmp(method, "GET") && path && !ft_strcmp(path, "/check")
                && !payload && headers && !ft_strcmp(headers, probe.header)
                && timeout == 731 && retry_policy == &probe.policy
                && status_output != ft_nullptr
                && used_http2 && !*used_http2;
            return (ft_nullptr);
        };
        hooks.request_https = [](const char *ip_address, uint16_t port,
            const char *method, const char *path, json_group *payload,
            const char *headers, int32_t *status_output, int32_t timeout,
            const char *ca_certificate, ft_bool verify_peer,
            const api_retry_policy *retry_policy, void *user_data) -> char *
        {
            auto &probe = *static_cast<tls_transport_capture *>(user_data);
            ++probe.calls;
            probe.forwarded = ip_address && ft_strcmp(ip_address, "127.0.0.1") == 0 && port == 443
                && method && !ft_strcmp(method, "GET") && path && !ft_strcmp(path, "/check")
                && !payload && headers && !ft_strcmp(headers, probe.header)
                && timeout == 731 && retry_policy == &probe.policy
                && status_output != ft_nullptr
                && ca_certificate == probe.ca && !verify_peer;
            return (ft_nullptr);
        };
        hooks.request_https_http2 = [](const char *ip_address, uint16_t port,
            const char *method, const char *path, json_group *payload,
            const char *headers, int32_t *status_output, int32_t timeout,
            const char *ca_certificate, ft_bool verify_peer, ft_bool *used_http2,
            const api_retry_policy *retry_policy, void *user_data) -> char *
        {
            auto &probe = *static_cast<tls_transport_capture *>(user_data);
            ++probe.calls;
            probe.forwarded = ip_address && ft_strcmp(ip_address, "127.0.0.1") == 0 && port == 443
                && method && !ft_strcmp(method, "GET") && path && !ft_strcmp(path, "/check")
                && !payload && headers && !ft_strcmp(headers, probe.header)
                && timeout == 731 && retry_policy == &probe.policy
                && status_output != ft_nullptr
                && ca_certificate == probe.ca && !verify_peer
                && used_http2 && !*used_http2;
            return (ft_nullptr);
        };
        api_set_transport_hooks(&hooks);
    }

    ~tls_transport_capture()
    {
        if (restore)
            api_set_transport_hooks(&previous);
        else
            api_clear_transport_hooks();
    }
};
}

// API-TLS-W02
FT_TEST(test_api_wrapper_request_string_tls_reject_method)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_string_tls("127.0.0.1", 443, ft_nullptr, "/check",
        ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W03
FT_TEST(test_api_wrapper_request_string_tls_reject_path)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_string_tls("127.0.0.1", 443, "GET", ft_nullptr,
        ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W04a
FT_TEST(test_api_wrapper_request_string_tls_http2_reject_host)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_string_tls_http2(ft_nullptr, 443, "GET", "/check",
        ft_nullptr, probe.header, &probe.status, 731, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W04b
FT_TEST(test_api_wrapper_request_string_tls_http2_reject_method)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_string_tls_http2("127.0.0.1", 443, ft_nullptr, "/check",
        ft_nullptr, probe.header, &probe.status, 731, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W04c
FT_TEST(test_api_wrapper_request_string_tls_http2_reject_path)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_string_tls_http2("127.0.0.1", 443, "GET", ft_nullptr,
        ft_nullptr, probe.header, &probe.status, 731, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W05a
FT_TEST(test_api_wrapper_request_json_tls_reject_host)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_json_tls(ft_nullptr, 443, "GET", "/check",
        ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W05b
FT_TEST(test_api_wrapper_request_json_tls_reject_method)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_json_tls("127.0.0.1", 443, ft_nullptr, "/check",
        ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W05c
FT_TEST(test_api_wrapper_request_json_tls_reject_path)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_json_tls("127.0.0.1", 443, "GET", ft_nullptr,
        ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W06a
FT_TEST(test_api_wrapper_request_json_tls_http2_reject_host)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_json_tls_http2(ft_nullptr, 443, "GET", "/check",
        ft_nullptr, probe.header, &probe.status, 731, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W06b
FT_TEST(test_api_wrapper_request_json_tls_http2_reject_method)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_json_tls_http2("127.0.0.1", 443, ft_nullptr, "/check",
        ft_nullptr, probe.header, &probe.status, 731, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W06c
FT_TEST(test_api_wrapper_request_json_tls_http2_reject_path)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_json_tls_http2("127.0.0.1", 443, "GET", ft_nullptr,
        ft_nullptr, probe.header, &probe.status, 731, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(713, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W07a
FT_TEST(test_api_wrapper_request_stream_tls_reject_streaming_handler)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls("127.0.0.1", 443, "GET", "/check",
        ft_nullptr, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.policy));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W07b
FT_TEST(test_api_wrapper_request_stream_tls_reject_host)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls(ft_nullptr, 443, "GET", "/check",
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.policy));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W07c
FT_TEST(test_api_wrapper_request_stream_tls_reject_method)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls("127.0.0.1", 443, ft_nullptr, "/check",
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.policy));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W07d
FT_TEST(test_api_wrapper_request_stream_tls_reject_path)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls("127.0.0.1", 443, "GET", ft_nullptr,
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.policy));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W08a
FT_TEST(test_api_wrapper_request_stream_tls_http2_reject_streaming_handler)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls_http2("127.0.0.1", 443, "GET", "/check",
        ft_nullptr, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.used, &probe.policy));
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W08b
FT_TEST(test_api_wrapper_request_stream_tls_http2_reject_host)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls_http2(ft_nullptr, 443, "GET", "/check",
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.used, &probe.policy));
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W08c
FT_TEST(test_api_wrapper_request_stream_tls_http2_reject_method)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls_http2("127.0.0.1", 443, ft_nullptr, "/check",
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.used, &probe.policy));
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W08d
FT_TEST(test_api_wrapper_request_stream_tls_http2_reject_path)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_FALSE, api_request_stream_tls_http2("127.0.0.1", 443, "GET", ft_nullptr,
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.used, &probe.policy));
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// API-TLS-W13a
FT_TEST(test_api_wrapper_request_string_tls_bearer_passthrough)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_string_tls_bearer("127.0.0.1", 443, "GET", "/check",
        ft_nullptr, ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.forwarded);
    return (1);
}

// API-TLS-W14a
FT_TEST(test_api_wrapper_request_string_tls_bearer_allocation_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT(api_request_string_tls_bearer("127.0.0.1", 443, "GET", "/check",
        "sample", ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(sizeof("X-ID: a\r\nAuthorization: Bearer sample"), heap.control.denied_size);
    return (1);
}

// API-TLS-W13b
FT_TEST(test_api_wrapper_request_string_tls_basic_passthrough)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_string_tls_basic("127.0.0.1", 443, "GET", "/check",
        ft_nullptr, ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.forwarded);
    return (1);
}

// API-TLS-W14b
FT_TEST(test_api_wrapper_request_string_tls_basic_allocation_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT(api_request_string_tls_basic("127.0.0.1", 443, "GET", "/check",
        "sample", ft_nullptr, probe.header, &probe.status, 731, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(sizeof("X-ID: a\r\nAuthorization: Basic sample"), heap.control.denied_size);
    return (1);
}

// API-TLS-W15a
FT_TEST(test_api_wrapper_request_stream_tls_forwarding)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_TRUE, api_request_stream_tls("127.0.0.1", 443, "GET", "/check",
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.policy));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.forwarded);
    return (1);
}

// API-TLS-W15b
FT_TEST(test_api_wrapper_request_stream_tls_http2_forwarding)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT_EQ(FT_TRUE, api_request_stream_tls_http2("127.0.0.1", 443, "GET", "/check",
        &probe.handler, ft_nullptr, probe.header, 731, probe.ca, FT_FALSE, &probe.used, &probe.policy));
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.forwarded);
    return (1);
}

// API-TLS-W16
FT_TEST(test_api_wrapper_request_https_http2_null_body)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_https_http2("127.0.0.1", 443, "GET", "/check",
        ft_nullptr, probe.header, &probe.status, 731, probe.ca, FT_FALSE, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.forwarded);
    return (1);
}

// API-TLS-W17a
FT_TEST(test_api_wrapper_request_https_forwarding)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_https("127.0.0.1", 443, "GET", "/check",
        ft_nullptr, probe.header, &probe.status, 731, probe.ca, FT_FALSE, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.forwarded);
    return (1);
}

// API-TLS-W17b
FT_TEST(test_api_wrapper_request_https_http2_forwarding)
{
    tls_transport_capture probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.handler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.policy.initialize());
    FT_ASSERT(api_request_https_http2("127.0.0.1", 443, "GET", "/check",
        ft_nullptr, probe.header, &probe.status, 731, probe.ca, FT_FALSE, &probe.used, &probe.policy) == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, probe.used);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.forwarded);
    return (1);
}

#endif
