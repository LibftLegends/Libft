#include "../test_internal.hpp"
#include "../../Modules/API/api_http_common.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <string>

FT_TEST(test_api_http_request_header_preserves_wire_format)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_http_build_request_header(output,
            "GET", "/", ft_nullptr, ft_nullptr, ""));
    FT_ASSERT(output == "GET / HTTP/1.1\r\nHost: \r\nConnection: keep-alive\r\n\r\n");

    char group_name[] = "data";
    json_group payload = {};
    payload.name = group_name;
    constexpr char BODY[] = "{\n  \"data\": {\n  }\n}\n";
    static_assert(sizeof(BODY) - 1U == 20U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_http_build_request_header(output,
            "POST", "/upload", "example.test", &payload, "X-Test: abc"));
    FT_ASSERT(output == "POST /upload HTTP/1.1\r\nHost: example.test\r\nX-Test: abc"
        "\r\nContent-Type: application/json\r\nContent-Length: 20"
        "\r\nConnection: keep-alive\r\n\r\n");
    return (1);
}

FT_TEST(test_api_http_request_header_exact_allocation_preserves_output_on_failure)
{
    constexpr char EXPECTED[] = "GET /long-target HTTP/1.1\r\nHost: example.test"
        "\r\nX-Test: value\r\nConnection: keep-alive\r\n\r\n";
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));

    cma_set_alloc_limit(sizeof(EXPECTED) - 1U);
    const int32_t failed = api_http_build_request_header(output,
        "GET", "/long-target", "example.test", ft_nullptr, "X-Test: value");
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed);
    FT_ASSERT(output == "previous");

    cma_set_alloc_limit(sizeof(EXPECTED));
    const int32_t succeeded = api_http_build_request_header(output,
        "GET", "/long-target", "example.test", ft_nullptr, "X-Test: value");
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, succeeded);
    FT_ASSERT(output == EXPECTED);
    return (1);
}

FT_TEST(test_api_http_request_header_accepts_target_from_output)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("/existing-target"));

    cma_set_alloc_limit(1U);
    const int32_t failed = api_http_build_request_header(output, "GET",
        output.c_str(), "example.test", ft_nullptr, ft_nullptr, FT_TRUE);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failed);
    FT_ASSERT(output == "/existing-target");

    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_http_build_request_header(output, "GET",
        output.c_str(), "example.test", ft_nullptr, ft_nullptr, FT_TRUE));
    FT_ASSERT(output == "GET /existing-target HTTP/1.1\r\nHost: example.test"
        "\r\nConnection: close\r\n\r\n");
    return (1);
}

struct api_http_request_test_output
{
    std::string bytes;
    ft_size_t writes = 0;
};

static ft_bool api_http_request_test_record(const char *bytes, ft_size_t size,
    void *context, int32_t &)
{
    auto &output = *static_cast<api_http_request_test_output *>(context);
    output.bytes.append(bytes, size);
    ++output.writes;
    return (FT_TRUE);
}

FT_TEST(test_api_http_request_header_and_json_share_first_write)
{
    char group_name[] = "data";
    json_group payload = {};
    payload.name = group_name;
    ft_string header;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, api_http_build_request_header(header,
            "POST", "/", "example.test", &payload, ft_nullptr, FT_TRUE));
    api_http_request_test_output output;
    int32_t error = FT_ERR_SUCCESS;
    FT_ASSERT(api_http_stream_json_payload(&payload, api_http_request_test_record,
            &output, error, header.c_str(), header.size()));
    FT_ASSERT_EQ(1U, output.writes);
    FT_ASSERT(output.bytes == "POST / HTTP/1.1\r\nHost: example.test"
        "\r\nContent-Type: application/json\r\nContent-Length: 20"
        "\r\nConnection: close\r\n\r\n{\n  \"data\": {\n  }\n}\n");
    return (1);
}
