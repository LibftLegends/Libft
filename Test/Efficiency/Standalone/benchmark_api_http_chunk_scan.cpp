#include "../../../Modules/API/api_http_common.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <string>

static int32_t measure_chunk_scan(const std::string &body, ft_bool resume)
{
    constexpr ft_size_t READ_SIZE = 256;
    constexpr uint32_t ITERATIONS = 200;
    const auto start = std::chrono::steady_clock::now();
    uint32_t iteration = 0;
    while (iteration < ITERATIONS)
    {
        api_http_chunk_scan scan;
        ft_size_t available = 0;
        ft_bool complete = FT_FALSE;
        ft_size_t consumed = 0;
        while (available < body.size() && !complete)
        {
            const ft_size_t remaining = body.size() - available;
            if (remaining < READ_SIZE)
                available += remaining;
            else
                available += READ_SIZE;
            if (resume)
            {
                complete = api_http_chunked_body_complete(body.data(), available, scan);
                consumed = scan.position;
            }
            else
                complete = api_http_chunked_body_complete(body.data(), available, consumed);
        }
        if (!complete || consumed != body.size())
            return (1);
        ++iteration;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    const double microseconds = std::chrono::duration<double, std::micro>(elapsed).count();
    std::printf("api_http_chunk_scan resume=%u us/op=%.3f\n",
        static_cast<uint32_t>(resume), microseconds / ITERATIONS);
    return (0);
}

static char *copy_through_string(const std::string &body, ft_size_t &decoded_size)
{
    ft_string decoded;
    ft_size_t consumed = 0U;
    if (decoded.initialize() != FT_ERR_SUCCESS
        || !api_http_decode_chunked(body.data(), body.size(), decoded, consumed))
        return (ft_nullptr);
    decoded_size = decoded.size();
    char *const output = static_cast<char *>(cma_malloc(decoded_size + 1U));
    if (output != ft_nullptr)
    {
        ft_memcpy(output, decoded.c_str(), decoded_size);
        output[decoded_size] = '\0';
    }
    return (output);
}

static int32_t measure_chunk_decode(uint32_t chunks, uint32_t chunk_size, ft_bool owned)
{
    constexpr uint32_t ITERATIONS = 4096U;
    constexpr ft_size_t READ_SIZE = 4096U;
    std::string body;
    uint32_t chunk = 0U;
    while (chunk < chunks)
    {
        char header[16];
        std::snprintf(header, sizeof(header), "%" PRIx32 "\r\n", chunk_size);
        body += header;
        body.append(chunk_size, static_cast<char>('a' + chunk % 26U));
        body += "\r\n";
        ++chunk;
    }
    body += "0\r\nX: ok\r\n\r\n";
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    ft_size_t frees = 0U;
    if (cma_get_stats(&allocations_before, &frees) != FT_ERR_SUCCESS)
        return (1);
    uint64_t checksum = 0U;
    uint32_t iteration = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS)
    {
        api_http_chunk_scan scan;
        ft_size_t decoded_size = 0U;
        ft_size_t available = 0U;
        ft_bool complete = FT_FALSE;
        while (available < body.size() && !complete)
        {
            const ft_size_t remaining = body.size() - available;
            if (remaining < READ_SIZE)
                available += remaining;
            else
                available += READ_SIZE;
            if (owned)
                complete = api_http_chunked_body_complete(body.data(), available, scan, decoded_size);
            else
                complete = api_http_chunked_body_complete(body.data(), available, scan);
        }
        if (!complete || scan.position != body.size())
            return (1);
        char *output;
        if (owned)
            output = api_http_copy_chunked_body(body.data(), scan.position, decoded_size);
        else
            output = copy_through_string(body, decoded_size);
        if (output == ft_nullptr)
            return (1);
        const ft_bool valid = decoded_size == static_cast<ft_size_t>(chunks) * chunk_size
            && output[decoded_size] == '\0';
        if (valid)
            checksum += static_cast<uint8_t>(output[(iteration * 251U) % decoded_size]);
        cma_free(output);
        if (!valid)
            return (1);
        ++iteration;
    }
    const double microseconds = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (cma_get_stats(&allocations_after, &frees) != FT_ERR_SUCCESS)
        return (1);
    std::printf("chunks=%" PRIu32 " bytes=%" PRIu32 " owned=%u us/op=%.3f alloc/op=%" PRIu64
        " checksum=%" PRIu64 "\n", chunks, chunks * chunk_size, static_cast<uint32_t>(owned),
        microseconds / ITERATIONS, (allocations_after - allocations_before) / ITERATIONS, checksum);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && (ft_strcmp(arguments[1], "--decode-string") == 0
        || ft_strcmp(arguments[1], "--decode-owned") == 0))
    {
        const ft_bool owned = ft_strcmp(arguments[1], "--decode-owned") == 0;
        if (measure_chunk_decode(1U, 16U, owned) != 0
            || measure_chunk_decode(8U, 256U, owned) != 0)
            return (1);
        return (measure_chunk_decode(16U, 4096U, owned));
    }
    if (argument_count != 1)
        return (1);
    constexpr uint32_t CHUNKS = 4096;
    std::string body;
    uint32_t chunk_index = 0;
    while (chunk_index < CHUNKS)
    {
        body += "10\r\nabcdefghijklmnop\r\n";
        ++chunk_index;
    }
    body += "0\r\nX: ok\r\n\r\n";
    if (measure_chunk_scan(body, FT_FALSE) != 0)
        return (1);
    return (measure_chunk_scan(body, FT_TRUE));
}
