#include "test_parser_argument_fixture.hpp"
#include "../../Modules/API/api_http_common.hpp"
#include "../../Modules/API/api_internal.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/JSon/json.hpp"

// API-PL-02
FT_TEST(test_api_plain_header_destroyed)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_http_build_request_header(output,
        "GET", "/check", "example.test", ft_nullptr, ft_nullptr));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT(output == "GET /check HTTP/1.1\r\nHost: example.test\r\nConnection: keep-alive\r\n\r\n");
    return (1);
}

// API-PL-03
FT_TEST(test_api_plain_authorization_fresh)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_http_build_authorization_headers(output, "X-ID: a",
        api_http_authorization_scheme::BEARER, "sample"));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT(output == "X-ID: a\r\nAuthorization: Bearer sample");
    return (1);
}

// API-PL-15
FT_TEST(test_api_plain_authorization_destroyed)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_http_build_authorization_headers(output, "X-ID: a",
        api_http_authorization_scheme::BEARER, "sample"));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT(output == "X-ID: a\r\nAuthorization: Bearer sample");
    return (1);
}

// API-PL-04
FT_TEST(test_api_plain_authorization_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, api_http_build_authorization_headers(output, "X-ID: a",
        api_http_authorization_scheme::BEARER, "sample"));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT(output == "old");
    return (1);
}

// API-PL-05
FT_TEST(test_api_plain_length_destroyed)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT(api_append_content_length_header(output, 42));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT(output == "\r\nContent-Length: 42");
    return (1);
}

// API-PL-06
FT_TEST(test_api_plain_parse_uninitialised)
{
    ft_string host;
    const char prior[] = "prior";
    const char *path = prior;
    uint16_t port = 17;
    ft_bool tls = FT_FALSE;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_request_parse_url", "ft_string::assign",
        [&]() { (void)api_request_parse_url("https://example.test/a", host, path, port, tls); },
        [&]() { return (path == prior && port == 17 && !tls); }));
    return (1);
}

// API-PL-14
FT_TEST(test_api_plain_parse_destroyed)
{
    ft_string host;
    const char prior[] = "prior";
    const char *path = prior;
    uint16_t port = 17;
    ft_bool tls = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, host.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, host.destroy());
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_request_parse_url", "ft_string::assign",
        [&]() { (void)api_request_parse_url("https://example.test/a", host, path, port, tls); },
        [&]() { return (path == prior && port == 17 && !tls); }));
    return (1);
}

// API-PL-07
FT_TEST(test_api_plain_parse_invalid)
{
    ft_string host;
    const char prior[] = "prior";
    const char *path = prior;
    uint16_t port = 17;
    ft_bool tls = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, host.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, api_request_parse_url("missing-scheme", host, path, port, tls));
    FT_ASSERT(path == prior);
    FT_ASSERT_EQ(17U, port);
    FT_ASSERT(!tls);
    FT_ASSERT(host == "old");
    return (1);
}

// API-PL-08
FT_TEST(test_api_plain_parse_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_string host;
    const char prior[] = "prior";
    const char *path = prior;
    uint16_t port = 17;
    ft_bool tls = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, host.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, api_request_parse_url("https://much-longer.example.test/a", host, path, port, tls));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT(path == prior);
    FT_ASSERT_EQ(17U, port);
    FT_ASSERT(!tls);
    FT_ASSERT(host == "old");
    return (1);
}

namespace
{
struct plain_capture
{
    const char *path = "/check";
    const char *headers = "X-ID: a";
    json_group payload{};
    api_retry_policy policy;
    int32_t status = -1;
    ft_bool url = FT_FALSE;
    ft_bool success = FT_FALSE;
    uint32_t calls = 0;
    char *body = ft_nullptr;
    api_transport_hooks previous{};
    ft_bool restore = FT_FALSE;

    plain_capture()
    {
        const auto *installed = api_get_transport_hooks();
        if (installed)
        {
            restore = FT_TRUE;
            previous = *installed;
        }
    }

    ~plain_capture()
    {
        if (restore)
            api_set_transport_hooks(&previous);
        else
            api_clear_transport_hooks();
        if (body)
            cma_free(body);
    }
};

char *capture_plain_host(const char *host, uint16_t port, const char *method,
    const char *path, json_group *payload, const char *headers, int32_t *status,
    int32_t timeout, const api_retry_policy *policy, void *data)
{
    if (!data)
        return (ft_nullptr);
    auto &capture = *static_cast<plain_capture *>(data);
    ++capture.calls;
    if (!host || ft_strcmp(host, "example.test") || !method || ft_strcmp(method, "POST")
        || path != capture.path || payload != &capture.payload || headers != capture.headers
        || timeout != 317 || policy != &capture.policy || !status
        || (capture.url && port != 80) || (!capture.url && port != 8181))
        return (ft_nullptr);
    *status = 529;
    if (!capture.success)
        return (ft_nullptr);
    *status = 201;
    capture.body = static_cast<char *>(cma_malloc(3));
    if (capture.body)
        ft_memcpy(capture.body, "ok", 3);
    return (capture.body);
}
}

// API-PL-09
FT_TEST(test_api_plain_forward)
{
    plain_capture capture;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, capture.policy.initialize());
    api_transport_hooks hooks{};
    hooks.request_string_host = capture_plain_host;
    hooks.user_data = &capture;
    api_set_transport_hooks(&hooks);
    capture.success = FT_TRUE;
    char *result = api_request_string_host("example.test", 8181, "POST", capture.path,
        &capture.payload, capture.headers, &capture.status, 317, &capture.policy);
    FT_ASSERT_EQ(1U, capture.calls);
    FT_ASSERT(result && result == capture.body);
    FT_ASSERT_EQ(0, ft_strcmp(result, "ok"));
    FT_ASSERT_EQ(201, capture.status);
    return (1);
}

// API-PL-10
FT_TEST(test_api_plain_failure_status)
{
    plain_capture capture;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, capture.policy.initialize());
    api_transport_hooks hooks{};
    hooks.request_string_host = capture_plain_host;
    hooks.user_data = &capture;
    api_set_transport_hooks(&hooks);
    char *result = api_request_string_host("example.test", 8181, "POST", capture.path,
        &capture.payload, capture.headers, &capture.status, 317, &capture.policy);
    FT_ASSERT_EQ(1U, capture.calls);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(529, capture.status);
    return (1);
}

// API-PL-11
FT_TEST(test_api_plain_snapshot)
{
    plain_capture capture;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, capture.policy.initialize());
    api_transport_hooks hooks{};
    hooks.request_string_host = capture_plain_host;
    hooks.user_data = &capture;
    api_set_transport_hooks(&hooks);
    hooks = {};
    const auto *installed = api_get_transport_hooks();
    FT_ASSERT(installed && installed->user_data == &capture);
    FT_ASSERT(installed->request_string_host == capture_plain_host);
    char *result = api_request_string_host("example.test", 8181, "POST", capture.path,
        &capture.payload, capture.headers, &capture.status, 317, &capture.policy);
    FT_ASSERT_EQ(1U, capture.calls);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(529, capture.status);
    api_clear_transport_hooks();
    FT_ASSERT(api_get_transport_hooks() == ft_nullptr);
    return (1);
}

// API-PL-13
FT_TEST(test_api_plain_url_failure_status)
{
    plain_capture capture;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, capture.policy.initialize());
    api_transport_hooks hooks{};
    hooks.request_string_host = capture_plain_host;
    hooks.user_data = &capture;
    api_set_transport_hooks(&hooks);
    const char url[] = "http://example.test/check";
    capture.url = FT_TRUE;
    capture.path = url + sizeof("http://example.test") - 1U;
    char *result = api_request_string_url(url, "POST", &capture.payload,
        capture.headers, &capture.status, 317, &capture.policy);
    FT_ASSERT_EQ(1U, capture.calls);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(529, capture.status);
    return (1);
}
