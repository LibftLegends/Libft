#include "../../../Modules/API/api_http_common.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include <chrono>
#include <cstdio>
#include <string>

int main()
{
    constexpr uint32_t ITERATIONS = 20000U;
    const std::string path = "/" + std::string(4096, 'p');
    const std::string headers = "X-Test: " + std::string(1024, 'h');
    const std::string expected = "GET " + path + " HTTP/1.1\r\nHost: example.test\r\n"
        + headers + "\r\nConnection: keep-alive\r\n\r\n";
    uint32_t iteration = 0;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS)
    {
        ft_string request;
        if (api_http_build_request_header(request, "GET", path.c_str(), "example.test",
                ft_nullptr, headers.c_str()) != FT_ERR_SUCCESS
            || request.size() != expected.size())
            return (1);
        if (iteration == 0 && !(request == expected.c_str()))
            return (1);
        ++iteration;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("HTTP/1.1 header preparation %.3f us/request\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
}
