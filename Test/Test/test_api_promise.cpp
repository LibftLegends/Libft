#include "../test_internal.hpp"
#include "../../Modules/API/promise.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Networking/openssl_support.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

struct api_promise_test_response
{
    const char *body;
    char *allocated = ft_nullptr;
    ft_bool fail_publication = FT_FALSE;
};

static char *api_promise_test_transport(const char *, uint16_t, const char *,
    const char *, json_group *, const char *, int32_t *status, int32_t,
    const api_retry_policy *, void *context)
{
    auto &response = *static_cast<api_promise_test_response *>(context);
    const ft_size_t size = ft_strlen_size_t(response.body) + 1U;
    response.allocated = static_cast<char *>(cma_malloc(size));
    if (response.allocated == ft_nullptr)
        return (ft_nullptr);
    ft_memcpy(response.allocated, response.body, size);
    *status = 200;
    if (response.fail_publication)
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    return (response.allocated);
}

static void api_promise_test_install_transport(api_promise_test_response &response)
{
    api_transport_hooks hooks = {};
    hooks.request_string = api_promise_test_transport;
    hooks.request_string_tls = api_promise_test_transport;
    hooks.user_data = &response;
    api_set_transport_hooks(&hooks);
    return ;
}

template <typename PromiseType>
static int32_t api_promise_test_text_response()
{
    PromiseType promise;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.initialize());
    FT_ASSERT_EQ(FT_FALSE, promise.is_ready());
    api_promise_test_response response = {"response"};
    api_promise_test_install_transport(response);
    int32_t status = -1;
    const ft_bool succeeded = promise.request("127.0.0.1", 80, "GET", "/",
        ft_nullptr, ft_nullptr, &status);
    api_clear_transport_hooks();
    char *body = promise.get();
    const ft_bool same_buffer = body != ft_nullptr && body == response.allocated;
    cma_free(body);
    FT_ASSERT_EQ(FT_TRUE, succeeded);
    FT_ASSERT_EQ(FT_TRUE, promise.is_ready());
    FT_ASSERT_EQ(FT_TRUE, same_buffer);
    FT_ASSERT_EQ(200, status);
    return (1);
}

template <typename PromiseType>
static int32_t api_promise_test_json_response()
{
    PromiseType promise;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.initialize());
    FT_ASSERT_EQ(FT_FALSE, promise.is_ready());
    api_promise_test_response response = {"{\"data\":{\"key\":\"value\"}}"};
    api_promise_test_install_transport(response);
    int32_t status = -1;
    const ft_bool succeeded = promise.request("127.0.0.1", 80, "GET", "/",
        ft_nullptr, ft_nullptr, &status);
    api_clear_transport_hooks();
    json_group *groups = promise.get();
    json_group *group = json_find_group(groups, "data");
    json_item *item = json_find_item(group, "key");
    const ft_bool matched = item != ft_nullptr && ft_strcmp(item->value, "value") == 0;
    json_free_groups(groups);
    FT_ASSERT_EQ(FT_TRUE, succeeded);
    FT_ASSERT_EQ(FT_TRUE, promise.is_ready());
    FT_ASSERT_EQ(FT_TRUE, matched);
    FT_ASSERT_EQ(200, status);
    return (1);
}

FT_TEST(test_api_promise_publishes_text_and_json)
{
    FT_ASSERT_EQ(1, api_promise_test_text_response<api_string_promise>());
    FT_ASSERT_EQ(1, api_promise_test_json_response<api_promise>());
    return (1);
}

FT_TEST(test_api_promise_tls_provider_behavior)
{
#if NETWORKING_HAS_OPENSSL
    FT_ASSERT_EQ(1, api_promise_test_text_response<api_tls_string_promise>());
    FT_ASSERT_EQ(1, api_promise_test_json_response<api_tls_promise>());
#else
    api_tls_string_promise text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    api_tls_promise json;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json.initialize());
    FT_ASSERT_EQ(FT_FALSE, text.request("127.0.0.1", 443, "GET", "/"));
    FT_ASSERT_EQ(FT_FALSE, json.request("127.0.0.1", 443, "GET", "/"));
    FT_ASSERT_EQ(FT_FALSE, text.is_ready());
    FT_ASSERT_EQ(FT_FALSE, json.is_ready());
#endif
    return (1);
}

FT_TEST(test_api_promise_releases_unpublished_response)
{
    api_string_promise promise;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, promise.enable_thread_safety());
    const ft_bool allocator_was_thread_safe = cma_is_thread_safe_enabled();
    if (allocator_was_thread_safe)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_disable_thread_safety());
    api_promise_test_response response = {"response", ft_nullptr, FT_TRUE};
    api_promise_test_install_transport(response);
    int32_t status = -1;
    ft_size_t frees_before = 0;
    ft_size_t frees_after = 0;
    (void)cma_get_stats(ft_nullptr, &frees_before);
    const ft_bool succeeded = promise.request("127.0.0.1", 80, "GET", "/",
        ft_nullptr, ft_nullptr, &status);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    (void)cma_get_stats(ft_nullptr, &frees_after);
    api_clear_transport_hooks();
    if (allocator_was_thread_safe)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_enable_thread_safety());
    FT_ASSERT(response.allocated != ft_nullptr);
    FT_ASSERT_EQ(200, status);
    FT_ASSERT_EQ(FT_FALSE, succeeded);
    FT_ASSERT_EQ(FT_FALSE, promise.is_ready());
    FT_ASSERT(frees_after > frees_before);
    return (1);
}
