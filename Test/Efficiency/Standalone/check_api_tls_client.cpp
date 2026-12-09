#include "../../../Modules/API/tls_client.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>

int main(int argument_count, char **arguments)
{
#if NETWORKING_HAS_OPENSSL
    if (argument_count != 4 && argument_count != 5)
        return (1);
    char *port_end = nullptr;
    const auto port_value = std::strtoul(arguments[2], &port_end, 10);
    if (port_end == arguments[2] || *port_end != '\0' || port_value == 0U
        || port_value > UINT16_MAX)
        return (1);
    const uint16_t port = static_cast<uint16_t>(port_value);
    const ft_bool expect_success = ft_strcmp(arguments[3], "accept") == 0;
    if (!expect_success && ft_strcmp(arguments[3], "reject") != 0)
        return (1);
    ft_size_t binary_size = 0U;
    if (argument_count == 5)
    {
        char *size_end = ft_nullptr;
        const auto size_value = std::strtoul(arguments[4], &size_end, 10);
        if (!expect_success || size_end == arguments[4] || *size_end != '\0'
            || size_value == 0U || size_value > 65536U)
            return (1);
        binary_size = size_value;
    }
    api_tls_client client;
    const int32_t status = client.initialize(arguments[1], port, 4000);
    if (!expect_success)
    {
        if (status != FT_ERR_IO)
            std::fprintf(stderr, "Wanted TLS rejection, received status %d\n", status);
        return (status != FT_ERR_IO);
    }
    if (status != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "TLS initialization returned %d\n", status);
        return (2);
    }
    int32_t response_status = -1;
    ft_size_t before = 0U;
    ft_size_t after = 0U;
    if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
        return (3);
    const auto start = std::chrono::steady_clock::now();
    char *body = client.request("GET", "/verify", ft_nullptr, ft_nullptr, &response_status);
    const auto finish = std::chrono::steady_clock::now();
    ft_bool matched = cma_get_stats(&after, ft_nullptr) == FT_ERR_SUCCESS
        && client.is_valid() && response_status == 200 && body != ft_nullptr;
    if (matched && binary_size == 0U)
        matched = ft_strcmp(body, "OK") == 0;
    else if (matched && cma_alloc_size(body) > binary_size)
    {
        ft_size_t index = 0U;
        while (index < binary_size && static_cast<uint8_t>(body[index]) == index % 251U)
            ++index;
        matched = index == binary_size && body[index] == '\0';
    }
    else if (binary_size != 0U)
        matched = FT_FALSE;
    cma_free(body);
    if (client.destroy() != FT_ERR_SUCCESS)
        return (3);
    if (matched && binary_size != 0U)
    {
        const double elapsed = std::chrono::duration<double, std::micro>(finish - start).count();
        std::printf("TLS body %" FT_PRIu64 " time=%.3f us allocations=%" FT_PRIu64 " host=%s\n",
            binary_size, elapsed, after - before, arguments[1]);
    }
    return (!matched);
#else
    (void)argument_count;
    (void)arguments;
    return (1);
#endif
}
