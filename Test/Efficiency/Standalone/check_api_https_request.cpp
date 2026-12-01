#include "../../../Modules/API/api.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/Networking/openssl_support.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>

#if NETWORKING_HAS_OPENSSL
struct api_https_test_response
{
    int32_t status;
    ft_size_t length;
    ft_bool complete;
    char body[2];
};

static void receive_headers(int32_t status, const char *, void *context)
{
    static_cast<api_https_test_response *>(context)->status = status;
    return ;
}

static ft_bool receive_body(const char *data, ft_size_t length, ft_bool final, void *context)
{
    auto &response = *static_cast<api_https_test_response *>(context);
    if (length > sizeof(response.body) - response.length)
        return (FT_FALSE);
    ft_memcpy(response.body + response.length, data, length);
    response.length += length;
    response.complete = final;
    return (FT_TRUE);
}

static int32_t measure_buffered_response(uint16_t port, ft_size_t size)
{
    int32_t status = -1;
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (2);
    const auto start = std::chrono::steady_clock::now();
    char *body = api_request_https("127.0.0.1", port, "GET", "/verify", ft_nullptr,
        ft_nullptr, &status, 3000, ft_nullptr, FT_FALSE);
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    ft_bool matches = cma_get_stats(&allocations_after, ft_nullptr) == FT_ERR_SUCCESS
        && status == 200 && body != ft_nullptr;
    if (matches && size == 0U)
        matches = ft_strcmp(body, "OK") == 0;
    else if (matches && cma_alloc_size(body) > size)
    {
        ft_size_t index = 0U;
        while (index < size && static_cast<uint8_t>(body[index]) == index % 251U)
            ++index;
        matches = index == size && body[index] == '\0';
    }
    else
        matches = FT_FALSE;
    cma_free(body);
    if (!matches)
        return (3);
    std::printf("HTTPS body %" FT_PRIu64 " time=%.3f us allocations=%" FT_PRIu64 "\n",
        size, elapsed, allocations_after - allocations_before);
    return (0);
}
#endif

int main(int argument_count, char **arguments)
{
#if NETWORKING_HAS_OPENSSL
    if (argument_count != 4)
        return (1);
    char *end = ft_nullptr;
    const auto port = std::strtoul(arguments[1], &end, 10);
    if (end == arguments[1] || *end != '\0' || port == 0U || port > UINT16_MAX)
        return (1);
    const auto length = std::strtoul(arguments[2], &end, 10);
    if (end == arguments[2] || *end != '\0' || length > 65536U)
        return (1);
    if (ft_strcmp(arguments[3], "response") == 0)
        return (measure_buffered_response(static_cast<uint16_t>(port), length));
    const ft_bool streaming = ft_strcmp(arguments[3], "streaming") == 0;
    if (!streaming && ft_strcmp(arguments[3], "buffered") != 0)
        return (1);

    std::string value(length, 'p');
    char group_name[] = "data";
    char item_key[] = "field";
    json_item item = {};
    item.key = item_key;
    item.value = value.data();
    json_group payload = {};
    payload.name = group_name;
    payload.items = &item;

    api_streaming_handler handler;
    if (handler.initialize() != FT_ERR_SUCCESS)
        return (2);
    api_https_test_response response{};
    handler.set_user_data(&response);
    handler.set_headers_callback(receive_headers);
    handler.set_body_callback(receive_body);
    cma_set_alloc_limit(1024U);
    if (streaming)
    {
        const ft_bool success = api_request_stream_tls("127.0.0.1", static_cast<uint16_t>(port),
            "POST", "/upload", &handler, &payload, "X-Test: body", 3000, ft_nullptr, FT_FALSE);
        cma_set_alloc_limit(0U);
        return (!(success && response.status == 200 && response.complete
            && response.length == 2U && ft_memcmp(response.body, "ok", 2U) == 0));
    }
    char *body = api_request_https("127.0.0.1", static_cast<uint16_t>(port),
        "POST", "/upload", &payload, "X-Test: body", &response.status, 3000, ft_nullptr, FT_FALSE);
    cma_set_alloc_limit(0U);
    const ft_bool success = body && response.status == 200 && ft_strcmp(body, "ok") == 0;
    cma_free(body);
    return (!success);
#else
    (void)argument_count;
    (void)arguments;
    return (1);
#endif
}
