#include "../test_internal.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/API/api_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_api_request_url_parses_authority_and_borrows_path)
{
    ft_string host;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, host.initialize());
    const char *path = ft_nullptr;
    uint16_t port = 0;
    ft_bool tls = FT_FALSE;
    const char url[] = "https://example.test:8443/blocks:edit?id=7";

    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_request_parse_url(url, host, path, port, tls));
    FT_ASSERT(host == "example.test");
    FT_ASSERT(path == ft_strchr(url + sizeof("https://") - 1, '/'));
    FT_ASSERT_EQ(0, ft_strcmp(path, "/blocks:edit?id=7"));
    FT_ASSERT_EQ(8443, port);
    FT_ASSERT_EQ(FT_TRUE, tls);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_request_parse_url("https://example.test",
            host, path, port, tls));
    FT_ASSERT_EQ(443, port);
    FT_ASSERT_EQ(0, ft_strcmp(path, "/"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_request_parse_url("http://example.test",
            host, path, port, tls));
    FT_ASSERT_EQ(80, port);
    FT_ASSERT_EQ(FT_FALSE, tls);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, api_request_parse_url("example.test/path",
            host, path, port, tls));
    return (1);
}

static char *api_request_url_check_dispatch(const char *host, uint16_t port,
    const char *method, const char *path, json_group *, const char *,
    int32_t *status, int32_t, const api_retry_policy *, void *context)
{
    if (ft_strcmp(host, "short.test") != 0 || port != 8080
        || ft_strcmp(method, "GET") != 0 || path != context)
        return (ft_nullptr);
    *status = 200;
    constexpr char BODY[] = "OK";
    char *body = static_cast<char *>(cma_malloc(sizeof(BODY)));
    if (body != ft_nullptr)
        ft_memcpy(body, BODY, sizeof(BODY));
    return (body);
}

FT_TEST(test_api_request_url_passes_original_path_to_transport)
{
    char url[] = "http://short.test:8080/chunk?rev=7";
    api_transport_hooks hooks = {};
    hooks.request_string_host = api_request_url_check_dispatch;
    hooks.user_data = url + sizeof("http://short.test:8080") - 1;
    api_set_transport_hooks(&hooks);
    int32_t status = 0;
    char *body = api_request_string_url(url, "GET", ft_nullptr, ft_nullptr,
        &status, 1000);
    api_clear_transport_hooks();
    FT_ASSERT(body != ft_nullptr);
    const int32_t comparison = ft_strcmp(body, "OK");
    cma_free(body);
    FT_ASSERT_EQ(0, comparison);
    FT_ASSERT_EQ(200, status);
    return (1);
}

FT_TEST(test_api_request_url_does_not_allocate_for_long_path)
{
    char url[4096];
    constexpr char PREFIX[] = "http://short.test/";
    ft_memcpy(url, PREFIX, sizeof(PREFIX) - 1);
    ft_memset(url + sizeof(PREFIX) - 1, 'x', sizeof(url) - sizeof(PREFIX));
    url[sizeof(url) - 1] = '\0';
    ft_string host;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, host.initialize());
    const char *path = ft_nullptr;
    uint16_t port = 0;
    ft_bool tls = FT_TRUE;

    cma_set_alloc_limit(64);
    const int32_t status = api_request_parse_url(url, host, path, port, tls);
    cma_set_alloc_limit(0);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(host == "short.test");
    FT_ASSERT(path == url + sizeof(PREFIX) - 2);
    FT_ASSERT_EQ(sizeof(url) - sizeof(PREFIX) + 1, ft_strlen(path));
    return (1);
}

FT_TEST(test_api_request_url_dispatches_small_hosts_without_heap_storage)
{
    constexpr char PREFIX[] = "http://";
    constexpr char SUFFIX[] = ":8080/blocks";
    char local_url[sizeof(PREFIX) - 1U + 127U + sizeof(SUFFIX)];
    char long_url[sizeof(PREFIX) - 1U + 128U + sizeof(SUFFIX)];
    const auto write_url = [&](char *url, ft_size_t host_length)
    {
        ft_memcpy(url, PREFIX, sizeof(PREFIX) - 1U);
        ft_memset(url + sizeof(PREFIX) - 1U, 'a', host_length);
        ft_memcpy(url + sizeof(PREFIX) - 1U + host_length, SUFFIX, sizeof(SUFFIX));
        return ;
    };
    write_url(local_url, 127U);
    write_url(long_url, 128U);
    api_transport_hooks hooks{};
    hooks.request_string_host = [](const char *host, uint16_t port, const char *method,
        const char *path, json_group *, const char *, int32_t *status, int32_t,
        const api_retry_policy *, void *) -> char *
    {
        ft_size_t length = 0U;
        while (host[length] == 'a')
            ++length;
        if (host[length] == '\0' && port == 8080U && ft_strcmp(method, "GET") == 0
            && ft_strcmp(path, "/blocks") == 0)
            *status = static_cast<int32_t>(length);
        return (ft_nullptr);
    };
    api_set_transport_hooks(&hooks);
    int32_t local_status = 0;
    int32_t capped_long_status = 0;
    int32_t long_status = 0;
    cma_set_alloc_limit(1U);
    (void)api_request_string_url(local_url, "GET", ft_nullptr, ft_nullptr, &local_status, 0);
    (void)api_request_string_url(long_url, "GET", ft_nullptr, ft_nullptr, &capped_long_status, 0);
    cma_set_alloc_limit(0U);
    (void)api_request_string_url(long_url, "GET", ft_nullptr, ft_nullptr, &long_status, 0);
    api_clear_transport_hooks();

    FT_ASSERT_EQ(127, local_status);
    FT_ASSERT_EQ(0, capped_long_status);
    FT_ASSERT_EQ(128, long_status);
    return (1);
}

FT_TEST(test_api_request_host_dispatches_minimum_and_maximum_ports)
{
    api_transport_hooks hooks{};
    const auto buffered = [](const char *ip_address, uint16_t port, const char *,
        const char *, json_group *, const char *, int32_t *status, int32_t,
        const api_retry_policy *, void *) -> char *
    {
        if (ft_strcmp(ip_address, "127.0.0.1") == 0)
            *status = port;
        return (ft_nullptr);
    };
    const auto streaming = [](const char *ip_address, uint16_t port, const char *,
        const char *, const api_streaming_handler *, json_group *, const char *, int32_t,
        const api_retry_policy *, void *) -> ft_bool
    {
        return (ft_strcmp(ip_address, "127.0.0.1") == 0 && port == 65535U);
    };
    hooks.request_string = buffered;
    hooks.request_stream = streaming;
    api_set_transport_hooks(&hooks);
    int32_t status = -1;
    (void)api_request_string_host("127.0.0.1", 0U, "GET", "/", ft_nullptr,
        ft_nullptr, &status, 0);
    api_streaming_handler handler{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    const ft_bool stream_result = api_request_stream_host("127.0.0.1", 65535U,
        "GET", "/", &handler, ft_nullptr, ft_nullptr, 0);
    api_clear_transport_hooks();
    FT_ASSERT_EQ(0, status);
    FT_ASSERT_EQ(FT_TRUE, stream_result);
    return (1);
}
