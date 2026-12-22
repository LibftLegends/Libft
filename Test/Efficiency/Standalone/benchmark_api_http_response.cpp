#include "../../../Modules/API/api.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>

struct plain_http_test_response
{
    int32_t status;
    ft_size_t length;
    ft_bool complete;
    char body[2];
};

static void receive_header(int32_t status, const char *, void *context)
{
    static_cast<plain_http_test_response *>(context)->status = status;
    return ;
}

static ft_bool receive_body(const char *data, ft_size_t length, ft_bool final, void *context)
{
    auto &response = *static_cast<plain_http_test_response *>(context);
    if (length > sizeof(response.body) - response.length)
        return (FT_FALSE);
    if (length > 0U)
        ft_memcpy(response.body + response.length, data, length);
    response.length += length;
    response.complete = final;
    return (FT_TRUE);
}

enum class binary_stream_expectation
{
    complete,
    truncated,
    callback_rejected
};

struct binary_stream_response
{
    ft_size_t expected_size;
    ft_size_t length;
    int32_t status;
    ft_bool complete;
    ft_bool reject;
    ft_bool rejected;
};

static void receive_binary_header(int32_t status, const char *, void *context)
{
    static_cast<binary_stream_response *>(context)->status = status;
    return ;
}

static ft_bool receive_binary_body(const char *data, ft_size_t length, ft_bool final,
    void *context)
{
    auto &response = *static_cast<binary_stream_response *>(context);
    if (response.status != 200 || response.complete
        || length > response.expected_size - response.length)
        return (FT_FALSE);
    ft_size_t index = 0U;
    while (index < length)
    {
        if (static_cast<uint8_t>(data[index]) != (response.length + index) % 251U)
            return (FT_FALSE);
        ++index;
    }
    if (response.reject)
    {
        response.rejected = FT_TRUE;
        return (FT_FALSE);
    }
    response.length += length;
    response.complete = final;
    return (FT_TRUE);
}

static int32_t measure_binary_stream(uint16_t port, ft_size_t size,
    binary_stream_expectation expectation, const char *authority)
{
    binary_stream_response response{size, 0U, -1, FT_FALSE,
        expectation == binary_stream_expectation::callback_rejected, FT_FALSE};
    api_streaming_handler handler;
    if (handler.initialize() != FT_ERR_SUCCESS)
        return (2);
    handler.set_user_data(&response);
    handler.set_headers_callback(receive_binary_header);
    handler.set_body_callback(receive_binary_body);
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (2);
    const auto start = std::chrono::steady_clock::now();
    ft_bool success;
    if (authority == ft_nullptr)
        success = api_request_stream("127.0.0.1", port, "GET", "/delay",
            &handler, ft_nullptr, ft_nullptr, 1500);
    else
        success = api_request_stream_tls("127.0.0.1", port, "GET", "/delay",
            &handler, ft_nullptr, ft_nullptr, 3000, authority);
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (response.status != 200)
        return (3);
    if (expectation == binary_stream_expectation::complete)
    {
        if (!success || response.length != size || !response.complete)
            return (3);
    }
    else if (success || response.complete
        || (response.reject ? !response.rejected : response.length != size))
        return (3);
    if (cma_get_stats(&allocations_after, ft_nullptr) != FT_ERR_SUCCESS)
        return (2);
    std::printf("binary-stream time=%.3f us allocations=%" FT_PRIu64 "\n",
        elapsed, allocations_after - allocations_before);
    return (0);
}

static int32_t measure_binary_response(uint16_t port, ft_size_t size, ft_bool downgrade,
    const char *method, int32_t expected_status)
{
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (2);
    int32_t status = -1;
    ft_bool used_http2 = FT_FALSE;
    const auto start = std::chrono::steady_clock::now();
    char *body;
    if (downgrade)
        body = api_request_string_http2("127.0.0.1", port, method, "/delay",
            ft_nullptr, ft_nullptr, &status, 1500, &used_http2);
    else
        body = api_request_string("127.0.0.1", port, "GET", "/delay",
            ft_nullptr, ft_nullptr, &status, 1500);
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    ft_bool matches = cma_get_stats(&allocations_after, ft_nullptr) == FT_ERR_SUCCESS
        && !used_http2 && body != ft_nullptr && status == expected_status
        && cma_alloc_size(body) > size;
    if (matches)
    {
        ft_size_t index = 0U;
        while (index < size && static_cast<uint8_t>(body[index]) == index % 251U)
            ++index;
        matches = index == size && body[index] == '\0';
    }
    cma_free(body);
    if (!matches)
        return (3);
    std::printf("binary time=%.3f us allocations=%" FT_PRIu64 "\n",
        elapsed, allocations_after - allocations_before);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count < 3 || argument_count > 5)
        return (1);
    char *end = ft_nullptr;
    const auto port = std::strtoul(arguments[1], &end, 10);
    if (end == arguments[1] || *end != '\0' || port == 0U || port > UINT16_MAX)
        return (1);
    if (argument_count >= 4)
    {
        binary_stream_expectation expectation = binary_stream_expectation::complete;
        const ft_bool truncated = ft_strcmp(arguments[2], "binary-stream-truncated") == 0;
        const ft_bool rejected = ft_strcmp(arguments[2], "binary-stream-rejected") == 0;
        if (truncated || rejected || ft_strcmp(arguments[2], "binary-stream") == 0)
        {
            if (truncated)
                expectation = binary_stream_expectation::truncated;
            else if (rejected)
                expectation = binary_stream_expectation::callback_rejected;
            const auto size = std::strtoul(arguments[3], &end, 10);
            if (end == arguments[3] || *end != '\0' || size > 1048576U)
                return (1);
            const char *authority = ft_nullptr;
            if (argument_count == 5)
                authority = arguments[4];
            return (measure_binary_stream(static_cast<uint16_t>(port), size, expectation, authority));
        }
    }
    if (argument_count == 5)
    {
        const auto status = std::strtoul(arguments[4], &end, 10);
        if (ft_strcmp(arguments[2], "bodyless-downgrade") != 0
            || end == arguments[4] || *end != '\0' || status < 200U || status > 599U)
            return (1);
        return (measure_binary_response(static_cast<uint16_t>(port), 0U, FT_TRUE,
            arguments[3], static_cast<int32_t>(status)));
    }
    const ft_bool downgrade = ft_strcmp(arguments[2], "binary-downgrade") == 0;
    if (argument_count == 4 && (downgrade || ft_strcmp(arguments[2], "binary") == 0))
    {
        const auto size = std::strtoul(arguments[3], &end, 10);
        if (end == arguments[3] || *end != '\0' || size > 65536U)
            return (1);
        return (measure_binary_response(static_cast<uint16_t>(port), size, downgrade, "GET", 200));
    }
    const ft_bool streaming = ft_strcmp(arguments[2], "streaming") == 0;
    if (!streaming && ft_strcmp(arguments[2], "buffered") != 0)
        return (1);
    api_retry_policy retry_policy;
    const api_retry_policy *policy = ft_nullptr;
    if (argument_count == 4)
    {
        if (ft_strcmp(arguments[3], "retry") != 0)
            return (1);
        retry_policy.set_max_attempts(2);
        policy = &retry_policy;
    }

    plain_http_test_response response{};
    api_streaming_handler handler;
    if (handler.initialize() != FT_ERR_SUCCESS)
        return (2);
    handler.set_user_data(&response);
    handler.set_headers_callback(receive_header);
    handler.set_body_callback(receive_body);
    ft_bool success;
    const auto start = std::chrono::steady_clock::now();
    if (streaming)
    {
        success = api_request_stream("127.0.0.1", static_cast<uint16_t>(port),
            "GET", "/delay", &handler, ft_nullptr, ft_nullptr, 1500, policy);
        success = success && response.complete && response.length == sizeof(response.body)
            && ft_memcmp(response.body, "ok", sizeof(response.body)) == 0;
    }
    else
    {
        char *body = api_request_string("127.0.0.1", static_cast<uint16_t>(port), "GET",
            "/delay", ft_nullptr, ft_nullptr, &response.status, 1500, policy);
        success = body != ft_nullptr && ft_strcmp(body, "ok") == 0;
        cma_free(body);
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (!success || response.status != 200)
        return (3);
    std::printf("%s time=%.3f us\n", arguments[2], elapsed);
    return (0);
}
