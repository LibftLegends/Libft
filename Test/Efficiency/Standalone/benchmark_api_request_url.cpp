#include "../../../Modules/API/api_internal.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include <chrono>
#include <cstdio>
#include <string>

int main()
{
    constexpr uint32_t ITERATIONS = 50000U;
    const std::string url = "https://" + std::string(96, 'a') + ":8443/"
        + std::string(4096, 'x');
    ft_size_t parsed_bytes = 0;
    uint32_t iteration = 0;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS)
    {
        ft_string host;
        const char *path = ft_nullptr;
        uint16_t port = 0;
        ft_bool tls = FT_FALSE;
        if (host.initialize() != FT_ERR_SUCCESS
            || api_request_parse_url(url.c_str(), host, path, port, tls) != FT_ERR_SUCCESS
            || !tls || port != 8443 || path[0] != '/' || path[4096] != 'x')
            return (1);
        parsed_bytes += host.size();
        ++iteration;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (parsed_bytes != static_cast<ft_size_t>(ITERATIONS) * 96)
        return (1);
    std::printf("URL preparation %.3f us/request\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
}
