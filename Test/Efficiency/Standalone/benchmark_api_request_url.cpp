#include "../../../Modules/API/api_internal.hpp"
#include "../../../Modules/API/api.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include "../../../Modules/Networking/socket_handle.hpp"
#include <chrono>
#include <cstdio>
#include <string>

static char *record_host_request(const char *host, uint16_t port, const char *,
    const char *, json_group *, const char *, int32_t *, int32_t,
    const api_retry_policy *, void *context)
{
    auto *checksum = static_cast<uint64_t *>(context);
    if (ft_strcmp(host, "127.0.0.1") == 0)
        *checksum = *checksum * 31U + port;
    return (ft_nullptr);
}

static int32_t measure_host_requests()
{
    constexpr uint32_t ITERATIONS = 10000U;
    constexpr uint16_t PORTS[] = {0U, 80U, 8080U, 65535U};
    if (ft_socket_runtime_acquire() != FT_ERR_SUCCESS)
        return (1);
    uint64_t checksum = 0U;
    uint64_t expected = 0U;
    api_transport_hooks hooks{};
    hooks.request_string = record_host_request;
    hooks.user_data = &checksum;
    api_set_transport_hooks(&hooks);
    uint32_t index = 0U;
    while (index < 4U)
    {
        (void)api_request_string_host("127.0.0.1", PORTS[index], "GET", "/",
            ft_nullptr, ft_nullptr, ft_nullptr, 0);
        ++index;
    }
    checksum = 0U;
    const auto start = std::chrono::steady_clock::now();
    index = 0U;
    while (index < ITERATIONS)
    {
        const uint16_t port = PORTS[index % 4U];
        (void)api_request_string_host("127.0.0.1", port, "GET", "/",
            ft_nullptr, ft_nullptr, ft_nullptr, 0);
        expected = expected * 31U + port;
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    api_clear_transport_hooks();
    ft_socket_runtime_release();
    if (checksum != expected)
    {
        std::fprintf(stderr, "Host dispatch checksum %" FT_PRIu64 ", expected %" FT_PRIu64 "\n",
            checksum, expected);
        return (1);
    }
    std::printf("Host dispatch %.3f us/request checksum=%" FT_PRIu64 "\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS, checksum);
    return (0);
}

struct dispatch_fixture
{
    const char *path;
    ft_size_t host_length;
    uint16_t port;
    uint32_t calls;
};

static char *verify_dispatch(const char *host, uint16_t port, const char *method,
    const char *path, json_group *, const char *, int32_t *, int32_t,
    const api_retry_policy *, void *user_data)
{
    auto &fixture = *static_cast<dispatch_fixture *>(user_data);
    if (fixture.port != port || ft_strcmp(method, "GET") != 0
        || (fixture.path != ft_nullptr && fixture.path != path))
        return (ft_nullptr);
    if (fixture.path == ft_nullptr && ft_strcmp(path, "/") != 0)
        return (ft_nullptr);
    ft_size_t index = 0U;
    while (index < fixture.host_length && host[index] == 'a')
        ++index;
    if (index == fixture.host_length && host[index] == '\0')
        ++fixture.calls;
    return (ft_nullptr);
}

static int32_t measure_dispatch(ft_size_t host_length, ft_bool explicit_port)
{
    constexpr uint32_t PASSES = 12000U;
    char url[340];
    constexpr char PREFIX[] = "http://";
    constexpr char SUFFIX[] = ":8080/path";
    ft_memcpy(url, PREFIX, sizeof(PREFIX) - 1U);
    char *suffix = url + sizeof(PREFIX) - 1U + host_length;
    ft_memset(url + sizeof(PREFIX) - 1U, 'a', host_length);
    dispatch_fixture fixture = {ft_nullptr, host_length, 80U, 0U};
    if (explicit_port)
    {
        ft_memcpy(suffix, SUFFIX, sizeof(SUFFIX));
        fixture.path = suffix + sizeof(":8080") - 1U;
        fixture.port = 8080U;
    }
    else
        *suffix = '\0';

    api_transport_hooks hooks{};
    hooks.request_string_host = verify_dispatch;
    hooks.user_data = &fixture;
    api_set_transport_hooks(&hooks);
    ft_size_t before = 0U;
    ft_size_t after = 0U;
    const int32_t start_status = cma_get_stats(&before, ft_nullptr);
    const auto start = std::chrono::steady_clock::now();
    uint32_t pass = 0U;
    while (pass < PASSES)
    {
        (void)api_request_string_url(url, "GET", ft_nullptr, ft_nullptr, ft_nullptr, 0);
        ++pass;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    const int32_t end_status = cma_get_stats(&after, ft_nullptr);
    api_clear_transport_hooks();
    if (fixture.calls != PASSES || start_status != FT_ERR_SUCCESS || end_status != FT_ERR_SUCCESS)
        return (1);
    std::printf("host=%" FT_PRIu64 " ns=%.3f allocations=%" FT_PRIu64 " calls=%u\n",
        host_length, elapsed / PASSES, after - before, fixture.calls);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--host") == 0)
        return (measure_host_requests());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--dispatch") == 0)
    {
        if (measure_dispatch(1U, FT_FALSE) != 0 || measure_dispatch(24U, FT_TRUE) != 0
            || measure_dispatch(127U, FT_TRUE) != 0 || measure_dispatch(128U, FT_TRUE) != 0)
            return (1);
        return (measure_dispatch(300U, FT_TRUE));
    }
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
