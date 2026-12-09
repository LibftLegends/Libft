#include "../test_internal.hpp"
#include "../../Modules/API/api_request_async_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <condition_variable>
#include <mutex>

struct api_async_submit_test_state
{
    std::mutex mutex;
    std::condition_variable condition;
    json_group *payload;
    ft_bool released = FT_FALSE;
    ft_bool complete = FT_FALSE;
    ft_bool matched = FT_FALSE;
};

static void api_async_submit_test_callback(char *, int32_t, void *)
{
    return ;
}

static void api_async_submit_test_worker(api_async_request *request)
{
    auto &state = *static_cast<api_async_submit_test_state *>(request->user_data);
    std::unique_lock<std::mutex> lock(state.mutex);
    state.condition.wait(lock, [&state]() { return (state.released != FT_FALSE); });
    const char *text = reinterpret_cast<const char *>(request) + sizeof(*request);
    state.matched = request->host == text
        && request->method == text + sizeof("localhost")
        && request->path == request->method + sizeof("POST")
        && request->headers == request->path + sizeof("/upload")
        && ft_strcmp(request->host, "localhost") == 0
        && ft_strcmp(request->method, "POST") == 0
        && ft_strcmp(request->path, "/upload") == 0
        && ft_strcmp(request->headers, "") == 0
        && request->port == 8443 && request->timeout == 500
        && request->payload == state.payload
        && request->callback == api_async_submit_test_callback;
    cma_free(request);
    state.complete = FT_TRUE;
    state.condition.notify_one();
    return ;
}

FT_TEST(test_api_async_submit_snapshots_text_in_one_allocation)
{
    char host[] = "localhost";
    char method[] = "POST";
    char path[] = "/upload";
    char headers[] = "";
    constexpr ft_size_t REQUEST_SIZE = sizeof(api_async_request)
        + sizeof(host) + sizeof(method) + sizeof(path) + sizeof(headers);
    json_group payload = {};
    api_async_submit_test_state state;
    state.payload = &payload;

    cma_set_alloc_limit(REQUEST_SIZE - 1U);
    const ft_bool rejected = api_async_submit(api_async_submit_test_worker, host,
        8443, method, path, api_async_submit_test_callback, &state, &payload, headers, 500);
    cma_set_alloc_limit(0);
    ft_bool submitted = FT_FALSE;
    if (!rejected)
    {
        cma_set_alloc_limit(REQUEST_SIZE);
        submitted = api_async_submit(api_async_submit_test_worker, host,
            8443, method, path, api_async_submit_test_callback, &state, &payload, headers, 500);
        cma_set_alloc_limit(0);
    }
    if (rejected || submitted)
    {
        std::unique_lock<std::mutex> lock(state.mutex);
        host[0] = 'x';
        method[0] = 'x';
        path[0] = 'x';
        headers[0] = 'x';
        state.released = FT_TRUE;
        state.condition.notify_one();
        state.condition.wait(lock, [&state]() { return (state.complete != FT_FALSE); });
    }
    FT_ASSERT_EQ(FT_FALSE, rejected);
    FT_ASSERT_EQ(FT_TRUE, submitted);
    FT_ASSERT_EQ(FT_TRUE, state.matched);
    return (1);
}
