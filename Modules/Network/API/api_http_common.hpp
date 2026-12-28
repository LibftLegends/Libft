#ifndef API_HTTP_COMMON_HPP
#define API_HTTP_COMMON_HPP

#include "../../Core/Basic/limits.hpp"
#include "../../Core/CPP_class/class_string.hpp"
#include "../../Formats/JSon/json.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include <cstddef>

enum class api_http_authorization_scheme
{
    BASIC,
    BEARER
};

void api_http_format_service_port(char (&buffer)[6], uint16_t port) noexcept;

int32_t api_http_build_authorization_headers(ft_string &output, const char *headers,
    api_http_authorization_scheme scheme, const char *credentials);
int32_t api_http_build_request_header(ft_string &output, const char *method,
    const char *path, const char *host, json_group *payload, const char *headers,
    ft_bool close_connection = FT_FALSE);

char api_http_to_lower(char character);
ft_bool api_http_is_whitespace(char character);
ft_bool api_http_line_starts_with(const char *line_start, ft_size_t line_length,
    const char *name);
constexpr ft_size_t API_HTTP_HEADER_SCAN_BATCH_SIZE = 256U;

void api_http_advance_header_scan_offset(const char *buffer, ft_size_t size,
    ft_size_t &scan_offset);
const char *api_http_find_crlf(const char *start, const char *end);
void api_http_trim_header_value(const char **value_start,
    const char **value_end);
ft_bool api_http_parse_decimal(const char *start, const char *end,
    int64_t &value);
ft_bool api_http_parse_hex(const char *start, const char *end,
    int64_t &value);
void api_http_parse_headers(const char *headers_start,
    const char *headers_end, ft_bool &connection_close,
    ft_bool &chunked_encoding, ft_bool &has_length, int64_t &content_length);

// Offsets are relative to an append-only body that may move between reads.
struct api_http_chunk_scan
{
    ft_size_t position = 0;
    ft_size_t line_search_position = 0;
    int64_t chunk_size = -1;
    ft_bool trailers = FT_FALSE;
    ft_bool complete = FT_FALSE;
    ft_bool invalid = FT_FALSE;
};

ft_bool api_http_chunked_body_complete(const char *body_start,
    ft_size_t body_size, api_http_chunk_scan &scan);
// Start decoded_size at zero and keep it with the scan across reads.
ft_bool api_http_chunked_body_complete(const char *body_start, ft_size_t body_size,
    api_http_chunk_scan &scan, ft_size_t &decoded_size);
ft_bool api_http_chunked_body_complete(const char *body_start,
    ft_size_t body_size, ft_size_t &consumed_length);
ft_bool api_http_decode_chunked(const char *body_start, ft_size_t body_size,
    ft_string &decoded_body, ft_size_t &consumed_length);
// The caller owns the returned NUL-terminated buffer and releases it with cma_free.
char *api_http_copy_chunked_body(const char *body_start, ft_size_t body_size,
    ft_size_t decoded_size);

typedef ft_bool (*api_http_send_callback)(const char *data_pointer,
    ft_size_t data_length, void *context, int32_t &error_code);

ft_bool api_http_measure_json_payload(json_group *payload,
    ft_size_t &payload_length);
ft_bool api_http_stream_json_payload(json_group *payload,
    api_http_send_callback send_callback, void *context, int32_t &error_code);
// A request header prefix can share the first buffered body write.
ft_bool api_http_stream_json_payload(json_group *payload,
    api_http_send_callback send_callback, void *context, int32_t &error_code,
    const char *prefix, ft_size_t prefix_size);

#endif
