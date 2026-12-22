#include "../../../Modules/API/api_http_common.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include <chrono>
#include <cstdio>
#include <string>

static int32_t measure_wide_header()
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

static int32_t measure_request(const char *fixture, const char *method,
    const char *path, const char *host, json_group *payload, const char *headers,
    ft_bool close, const std::string &expected)
{
    constexpr uint32_t PASSES = 12000U;
    ft_string output;
    if (api_http_build_request_header(output, method, path, host, payload, headers, close)
            != FT_ERR_SUCCESS || !(output == expected.c_str()))
        return (1);
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    const auto start = std::chrono::steady_clock::now();
    uint32_t index = 0U;
    while (index < PASSES)
    {
        if (api_http_build_request_header(output, method, path, host, payload, headers, close)
            != FT_ERR_SUCCESS || output.size() != expected.size())
            return (1);
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count() / PASSES;
    if (cma_get_stats(&allocations_after, ft_nullptr) != FT_ERR_SUCCESS
        || !(output == expected.c_str()))
        return (1);
    std::printf("%s ns=%.3f allocations=%" FT_PRIu64 "\n",
        fixture, elapsed, allocations_after - allocations_before);
    return (0);
}

static int32_t measure_request_fixtures()
{
    if (measure_request("minimal", "GET", "/", ft_nullptr, ft_nullptr, ft_nullptr, FT_FALSE,
            "GET / HTTP/1.1\r\nHost: \r\nConnection: keep-alive\r\n\r\n") != 0)
        return (1);
    if (measure_request("typical", "GET", "/api/health", "example.test", ft_nullptr,
            "User-Agent: libft\r\nAccept: */*", FT_FALSE,
            "GET /api/health HTTP/1.1\r\nHost: example.test\r\nUser-Agent: libft\r\n"
            "Accept: */*\r\nConnection: keep-alive\r\n\r\n") != 0)
        return (1);
    const std::string path = "/" + std::string(4096U, 'p');
    const std::string headers = "X-Test: " + std::string(1024U, 'h');
    const std::string long_header = "GET " + path + " HTTP/1.1\r\nHost: example.test\r\n"
        + headers + "\r\nConnection: keep-alive\r\n\r\n";
    if (measure_request("wide", "GET", path.c_str(), "example.test", ft_nullptr,
            headers.c_str(), FT_FALSE, long_header) != 0)
        return (1);
    char group_name[] = "data";
    json_group payload{};
    payload.name = group_name;
    return (measure_request("json-close", "POST", "/upload", "example.test", &payload,
        "X-Test: abc", FT_TRUE,
        "POST /upload HTTP/1.1\r\nHost: example.test\r\nX-Test: abc\r\n"
        "Content-Type: application/json\r\nContent-Length: 20\r\nConnection: close\r\n\r\n"));
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 1)
        return (measure_wide_header());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--fixtures") == 0)
        return (measure_request_fixtures());
    return (1);
}
