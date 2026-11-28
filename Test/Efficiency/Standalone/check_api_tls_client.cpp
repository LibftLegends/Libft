#include "../../../Modules/API/tls_client.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <cstdio>
#include <cstdlib>

int main(int argument_count, char **arguments)
{
#if NETWORKING_HAS_OPENSSL
    if (argument_count != 4)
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
    char *body = client.request("GET", "/verify", ft_nullptr, ft_nullptr, &response_status);
    const ft_bool matched = client.is_valid() && response_status == 200
        && body != ft_nullptr && ft_strcmp(body, "OK") == 0;
    cma_free(body);
    if (client.destroy() != FT_ERR_SUCCESS)
        return (3);
    return (!matched);
#else
    (void)argument_count;
    (void)arguments;
    return (1);
#endif
}
