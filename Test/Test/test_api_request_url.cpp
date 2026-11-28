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
