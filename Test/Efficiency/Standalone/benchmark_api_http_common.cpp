#include "../../../Modules/API/api_http_common.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include <chrono>
#include <cstdio>
#include <string>

static int32_t measure_line_search()
{
    constexpr uint32_t ITERATIONS = 20000U;
    std::string header(8192U, 'x');
    header += "\r\n";
    const char *const begin = header.data();
    const char *const end = begin + header.size();
    const auto start = std::chrono::steady_clock::now();
    uint32_t iteration = 0U;
    while (iteration < ITERATIONS)
    {
        if (api_http_find_crlf(begin, end) != end - 2)
            return (1);
        ++iteration;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("api_http_find_crlf us/op=%.3f\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
}

static int32_t measure_chunk_decode()
{
    constexpr uint32_t ITERATIONS = 40U;
    constexpr uint32_t CHUNKS = 16U;
    constexpr uint32_t CHUNK_SIZE = 4096U;
    const std::string payload(CHUNK_SIZE, 'x');
    std::string encoded;
    uint32_t index = 0U;
    while (index < CHUNKS)
    {
        encoded += "1000\r\n";
        encoded += payload;
        encoded += "\r\n";
        ++index;
    }
    encoded += "0\r\n\r\n";
    ft_string decoded;
    if (decoded.initialize() != FT_ERR_SUCCESS)
        return (1);
    const auto start = std::chrono::steady_clock::now();
    uint32_t iteration = 0U;
    while (iteration < ITERATIONS)
    {
        ft_size_t consumed = 0U;
        if (!api_http_decode_chunked(encoded.data(), encoded.size(), decoded, consumed)
            || consumed != encoded.size() || decoded.size() != CHUNKS * CHUNK_SIZE)
            return (1);
        ++iteration;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("api_http_decode_chunked us/op=%.3f\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
}

struct api_http_benchmark_sink
{
    ft_string output;
    uint32_t calls;
};

static ft_bool append_payload(const char *data, ft_size_t length, void *context, int32_t &error_code)
{
    auto &sink = *static_cast<api_http_benchmark_sink *>(context);
    ++sink.calls;
    error_code = sink.output.append(data, length);
    return (error_code == FT_ERR_SUCCESS);
}

static int32_t measure_json_stream()
{
    constexpr uint32_t ITEM_COUNT = 128U;
    constexpr uint32_t ITERATIONS = 2000U;
    char group_name[] = "request";
    char key[] = "field";
    char value[] = "payload-value-0123456789-abcdefghijklmnopqrstuvwxyz";
    json_item items[ITEM_COUNT]{};
    uint32_t index = 0;
    while (index < ITEM_COUNT)
    {
        items[index].key = key;
        items[index].value = value;
        if (index + 1U < ITEM_COUNT)
            items[index].next = &items[index + 1U];
        ++index;
    }
    json_group payload{};
    payload.name = group_name;
    payload.items = items;
    api_http_benchmark_sink sink{};
    if (sink.output.initialize() != FT_ERR_SUCCESS)
        return (1);
    ft_size_t measured = 0;
    int32_t error_code = FT_ERR_SUCCESS;
    const auto start = std::chrono::steady_clock::now();
    index = 0U;
    while (index < ITERATIONS)
    {
        if (sink.output.clear() != FT_ERR_SUCCESS || !api_http_measure_json_payload(&payload, measured)
            || !api_http_stream_json_payload(&payload, append_payload, &sink, error_code)
            || sink.output.size() != measured)
            return (1);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("api_http_json_stream us/op=%.3f calls/op=%u\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS,
        sink.calls / ITERATIONS);
    return (0);
}

static int32_t measure_headers(const char *fixture, const std::string &header,
    ft_bool close_expected, ft_bool chunked_expected, ft_bool length_expected, int64_t bytes_expected)
{
    constexpr uint32_t PASSES = 50000U;
    const char *begin = header.data();
    const char *end = begin + header.size();
    uint32_t pass = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (pass < PASSES)
    {
        ft_bool close = FT_FALSE;
        ft_bool chunked = FT_FALSE;
        ft_bool has_length = FT_FALSE;
        int64_t length = 0;
        api_http_parse_headers(begin, end, close, chunked, has_length, length);
        if (close != close_expected || chunked != chunked_expected
            || has_length != length_expected || length != bytes_expected)
            return (1);
        ++pass;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("%s ns=%.3f\n", fixture, elapsed / PASSES);
    return (0);
}

static int32_t measure_header_fixtures()
{
    if (measure_headers("minimal", "HTTP/1.1 200 OK\r\nContent-Length: 72\r\n\r\n",
            FT_FALSE, FT_FALSE, FT_TRUE, 72) != 0)
        return (1);
    if (measure_headers("typical",
            "HTTP/1.0 200 OK\r\nDate: Mon, 23 Nov 2026 12:34:56 GMT\r\n"
            "Server: test\r\nContent-Type: application/json\r\n"
            "cOnNeCtIoN:\tKeEp-AlIvE\r\nCoNtEnT-LeNgTh: 1024\r\n"
            "Cache-Control: max-age=0\r\n\r\n",
            FT_FALSE, FT_FALSE, FT_TRUE, 1024) != 0)
        return (1);
    if (measure_headers("chunked",
            "HTTP/1.1 200 OK\r\nContent-Length-Extra: 1\r\n"
            "cOnNeCtIoN: cLoSe\r\nTrAnSfEr-EnCoDiNg: ChUnKeD\r\n\r\n",
            FT_TRUE, FT_TRUE, FT_FALSE, 0) != 0)
        return (1);
    std::string many = "HTTP/1.1 200 OK\r\n";
    uint32_t line = 0U;
    while (line < 32U)
    {
        many += "Content-Length-extra: ignored\r\n";
        many += "Transmission-Mode: buffered\r\n";
        ++line;
    }
    many += "Content-Length: 2048\r\n\r\n";
    return (measure_headers("many-headers", many, FT_FALSE, FT_FALSE, FT_TRUE, 2048));
}

static int32_t measure_line(const char *fixture, const std::string &buffer,
    const char *expected, uint32_t iterations)
{
    const char *const begin = buffer.data();
    const char *const end = begin + buffer.size();
    const auto start = std::chrono::steady_clock::now();
    uint32_t index = 0U;
    while (index < iterations)
    {
        if (api_http_find_crlf(begin, end) != expected)
            return (1);
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("%s ns=%.3f\n", fixture, elapsed / iterations);
    return (0);
}

static int32_t measure_line_fixtures()
{
    constexpr uint32_t SHORT_PASSES = 500000U;
    constexpr uint32_t LONG_PASSES = 10000U;
    const std::string short_line = "HTTP/1.1 200 OK\r\n";
    std::string bulk_short = short_line;
    bulk_short.resize(8192U, 'x');
    std::string medium_line(48U, 'x');
    medium_line += "\r\n";
    medium_line.resize(2048U, 'x');
    std::string wide_line(8192U, 'x');
    wide_line += "\r\n";
    wide_line[341U] = '\r';
    if (measure_line("short", short_line, short_line.data() + short_line.size() - 2U,
            SHORT_PASSES) != 0
        || measure_line("short-in-buffer", bulk_short, bulk_short.data() + short_line.size() - 2U,
            SHORT_PASSES) != 0
        || measure_line("medium-in-buffer", medium_line, medium_line.data() + 48U,
            SHORT_PASSES / 2U) != 0
        || measure_line("wide-with-stray", wide_line, wide_line.data() + 8192U,
            LONG_PASSES) != 0)
        return (1);
    wide_line.resize(8192U);
    wide_line[8191U] = '\r';
    if (measure_line("wide-unfinished", wide_line, ft_nullptr, LONG_PASSES) != 0)
        return (1);
    uint32_t index = 0U;
    while (index < 8192U)
    {
        wide_line[index] = '\r';
        index += 4U;
    }
    wide_line += "\r\n";
    return (measure_line("dense-stray", wide_line, wide_line.data() + 8192U, LONG_PASSES));
}

template <ft_bool Resume>
static int32_t measure_header_boundary(const char *fixture, std::string headers,
    ft_size_t stride, uint32_t passes, ft_size_t expected)
{
    const auto start = std::chrono::steady_clock::now();
    uint32_t pass = 0U;
    ft_size_t checksum = 0U;
    while (pass < passes)
    {
        ft_size_t offset = 0U;
        ft_size_t size = stride < headers.size() ? stride : headers.size();
        while (true)
        {
            char *data = headers.data();
            const char tail = data[size];
            if (size < headers.size())
                data[size] = '\0';
            const char *end = ft_strstr(data + offset, "\r\n\r\n");
            if constexpr (Resume)
            {
                if (end == ft_nullptr && size - offset >= API_HTTP_HEADER_SCAN_BATCH_SIZE)
                    api_http_advance_header_scan_offset(data, size, offset);
            }
            if (size < headers.size())
                data[size] = tail;
            if (end != ft_nullptr)
            {
                const auto match = static_cast<ft_size_t>(end - data);
                if (match != expected || size < expected + 4U)
                    return (1);
                checksum += match + 1U;
                break ;
            }
            if (size == headers.size())
                return (1);
            const ft_size_t remainder = headers.size() - size;
            size += stride < remainder ? stride : remainder;
        }
        ++pass;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("%s %s ns=%.3f checksum=%" FT_PRIu64 "\n",
        fixture, Resume ? "resume" : "restart", elapsed / passes, checksum);
    return (0);
}

static int32_t compare_header_boundary(const char *fixture, const std::string &headers,
    ft_size_t stride, uint32_t passes)
{
    const ft_size_t expected = headers.size() - 4U;
    if (measure_header_boundary<FT_FALSE>(fixture, headers, stride, passes, expected) != 0)
        return (1);
    return (measure_header_boundary<FT_TRUE>(fixture, headers, stride, passes, expected));
}

static int32_t measure_header_boundaries()
{
    const std::string typical =
        "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nServer: validator\r\n"
        "Date: Thu, 01 Jan 1970 00:00:00 GMT\r\nContent-Length: 72\r\n"
        "Cache-Control: max-age=60\r\nConnection: keep-alive\r\n\r\n";
    std::string wide = "HTTP/1.1 200 OK\r\n";
    for (uint32_t field = 0U; field < 64U; ++field)
        wide += "X-Metadata: " + std::string(128U, 'a') + "\r\n";
    wide += "\r\n";
    if (compare_header_boundary("typical-read", typical, typical.size(), 150000U) != 0
        || compare_header_boundary("typical-split", typical, 64U, 100000U) != 0
        || compare_header_boundary("wide-read", wide, wide.size(), 40000U) != 0)
        return (1);
    return (compare_header_boundary("wide-split", wide, 256U, 10000U));
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--lines") == 0)
        return (measure_line_fixtures());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--headers") == 0)
        return (measure_header_fixtures());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--header-boundary") == 0)
        return (measure_header_boundaries());
    if (argument_count != 1)
        return (1);
    if (measure_line_search() != 0 || measure_chunk_decode() != 0 || measure_json_stream() != 0)
        return (1);
    return (0);
}
