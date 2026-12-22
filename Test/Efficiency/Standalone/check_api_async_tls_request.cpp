#include "../../../Modules/API/api.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/Networking/openssl_support.hpp"
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <string>
#include <thread>

#if NETWORKING_HAS_OPENSSL
struct api_async_tls_test_response
{
    std::atomic<ft_bool> complete{FT_FALSE};
    ft_bool matched = FT_FALSE;
};

static void receive_response(char *body, int32_t status, void *context)
{
    auto &response = *static_cast<api_async_tls_test_response *>(context);
    response.matched = body && status == 200 && std::string(body) == "ok";
    cma_free(body);
    response.complete.store(FT_TRUE, std::memory_order_release);
    return ;
}
#endif

int main(int argument_count, char **arguments)
{
#if NETWORKING_HAS_OPENSSL
    if (argument_count != 3)
        return (1);
    char *port_end = ft_nullptr;
    const auto port_value = std::strtoul(arguments[1], &port_end, 10);
    if (port_end == arguments[1] || *port_end != '\0'
        || port_value == 0 || port_value > UINT16_MAX)
        return (1);
    char *length_end = ft_nullptr;
    const auto length = std::strtoul(arguments[2], &length_end, 10);
    if (length_end == arguments[2] || *length_end != '\0' || length > 65536U)
        return (1);
    const uint16_t port = static_cast<uint16_t>(port_value);
    std::string value(length, 'p');
    char group_name[] = "data";
    char item_key[] = "field";
    json_item item = {};
    item.key = item_key;
    item.value = value.data();
    json_group payload = {};
    payload.name = group_name;
    payload.items = &item;

    api_async_tls_test_response response;
    cma_set_alloc_limit(1024U);
    if (!api_request_string_tls_async("127.0.0.1", port, "POST", "/upload",
            receive_response, &response, &payload, "X-Test: body", 3000))
    {
        cma_set_alloc_limit(0);
        return (2);
    }
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (!response.complete.load(std::memory_order_acquire)
        && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    if (!response.complete.load(std::memory_order_acquire))
        std::_Exit(3);
    cma_set_alloc_limit(0);
    return (!response.matched);
#else
    (void)argument_count;
    (void)arguments;
    return (1);
#endif
}
