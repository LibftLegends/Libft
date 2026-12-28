#include "api_http_common.hpp"
#include "api_http_internal.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/CPP_class/class_big_number.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include <charconv>
#ifdef DEBUG
#include <filesystem>
#endif
#include <cstddef>
#include <limits>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

void api_http_format_service_port(char (&buffer)[6], uint16_t port) noexcept
{
    const auto text = std::to_chars(buffer, buffer + sizeof(buffer) - 1U, port);
    *text.ptr = '\0';
    return ;
}

ft_bool api_http_apply_timeouts(api_connection_pool_handle &connection_handle,
    int32_t timeout)
{
    if (timeout <= 0 || connection_handle.socket_timeout_ms == timeout)
        return (FT_TRUE);
    const int32_t descriptor = connection_handle.socket.get_file_descriptor();
    if (descriptor < 0 || cmp_socket_set_io_timeout(descriptor, timeout) != FT_ERR_SUCCESS)
    {
        // The receive option may already have changed if the send option failed.
        connection_handle.socket_timeout_ms = 0;
        return (FT_FALSE);
    }
    connection_handle.socket_timeout_ms = timeout;
    return (FT_TRUE);
}

int32_t api_http_build_authorization_headers(ft_string &output, const char *headers,
    api_http_authorization_scheme scheme, const char *credentials)
{
    static constexpr char BASIC_PREFIX[] = "Authorization: Basic ";
    static constexpr char BEARER_PREFIX[] = "Authorization: Bearer ";
    static constexpr char SEPARATOR[] = "\r\n";
    if (!credentials)
        return (FT_ERR_INVALID_ARGUMENT);
    const char *prefix = BASIC_PREFIX;
    ft_size_t prefix_size = sizeof(BASIC_PREFIX) - 1;
    if (scheme == api_http_authorization_scheme::BEARER)
    {
        prefix = BEARER_PREFIX;
        prefix_size = sizeof(BEARER_PREFIX) - 1;
    }
    ft_size_t headers_size = 0;
    ft_size_t separator_size = 0;
    if (headers && headers[0] != '\0')
    {
        headers_size = ft_strlen_size_t(headers);
        separator_size = sizeof(SEPARATOR) - 1;
    }
    const ft_size_t credentials_size = ft_strlen_size_t(credentials);
    if (headers_size > FT_SYSTEM_SIZE_MAX - prefix_size - separator_size - 1
        || credentials_size > FT_SYSTEM_SIZE_MAX - prefix_size - separator_size - headers_size - 1)
        return (FT_ERR_OUT_OF_RANGE);
    const ft_size_t prefix_offset = headers_size + separator_size;
    const ft_size_t credentials_offset = prefix_offset + prefix_size;
    const ft_size_t total_size = credentials_offset + credentials_size;
    char *buffer = static_cast<char *>(cma_malloc(total_size + 1));
    if (!buffer)
        return (FT_ERR_NO_MEMORY);
    if (headers_size != 0)
    {
        ft_memcpy(buffer, headers, headers_size);
        ft_memcpy(buffer + headers_size, SEPARATOR, separator_size);
    }
    ft_memcpy(buffer + prefix_offset, prefix, prefix_size);
    ft_memcpy(buffer + credentials_offset, credentials, credentials_size);
    buffer[total_size] = '\0';
    const int32_t error = ft_string_take_owned_buffer(output, buffer, total_size);
    if (error != FT_ERR_SUCCESS)
        cma_free(buffer);
    return (error);
}

int32_t api_http_build_request_header(ft_string &output, const char *method,
    const char *path, const char *host, json_group *payload, const char *headers,
    ft_bool close_connection)
{
    constexpr char VERSION_AND_HOST[] = " HTTP/1.1\r\nHost: ";
    constexpr char SEPARATOR[] = "\r\n";
    constexpr char JSON_HEADERS[] = "\r\nContent-Type: application/json\r\nContent-Length: ";
    constexpr char CONNECTION[] = "\r\nConnection: keep-alive\r\n\r\n";
    constexpr char CLOSE_CONNECTION[] = "\r\nConnection: close\r\n\r\n";
    constexpr ft_size_t LENGTH_DIGITS = std::numeric_limits<ft_size_t>::digits10 + 1U;
    if (method == ft_nullptr || path == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (host == ft_nullptr)
        host = "";
    if (headers == ft_nullptr)
        headers = "";

    char length_buffer[LENGTH_DIGITS];
    ft_size_t length_size = 0;
    if (payload != ft_nullptr)
    {
        ft_size_t payload_size = 0;
        if (!api_http_measure_json_payload(payload, payload_size))
            return (FT_ERR_IO);
        const auto result = std::to_chars(length_buffer,
            length_buffer + sizeof(length_buffer), payload_size);
        length_size = static_cast<ft_size_t>(result.ptr - length_buffer);
    }
    const ft_size_t method_size = ft_strlen_size_t(method);
    const ft_size_t path_size = ft_strlen_size_t(path);
    const ft_size_t host_size = ft_strlen_size_t(host);
    const ft_size_t headers_size = ft_strlen_size_t(headers);
    ft_size_t connection_size = sizeof(CONNECTION) - 1U;
    if (close_connection)
        connection_size = sizeof(CLOSE_CONNECTION) - 1U;
    ft_size_t output_size = sizeof(VERSION_AND_HOST) + connection_size;
    if (headers_size != 0U)
        output_size += sizeof(SEPARATOR) - 1U;
    if (length_size != 0U)
        output_size += sizeof(JSON_HEADERS) - 1U + length_size;

    const ft_size_t field_sizes[] = {method_size, path_size, host_size, headers_size};
    ft_size_t index = 0U;
    while (index < sizeof(field_sizes) / sizeof(field_sizes[0]))
    {
        if (field_sizes[index] > FT_SYSTEM_SIZE_MAX - 1U - output_size)
            return (FT_ERR_OUT_OF_RANGE);
        output_size += field_sizes[index++];
    }
    char *buffer = static_cast<char *>(cma_malloc(output_size + 1U));
    if (buffer == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    char *cursor = buffer;
    const auto copy_span = [&](const char *data, ft_size_t length)
    {
        if (length != 0U)
        {
            ft_memcpy(cursor, data, length);
            cursor += length;
        }
        return ;
    };
    const auto copy_literal = [&](const auto &bytes)
    {
        constexpr ft_size_t LITERAL_BYTES = sizeof(bytes) - 1U;
        ft_memmove_fixed<LITERAL_BYTES>(cursor, bytes);
        cursor += LITERAL_BYTES;
        return ;
    };
    copy_span(method, method_size);
    *cursor++ = ' ';
    copy_span(path, path_size);
    copy_literal(VERSION_AND_HOST);
    copy_span(host, host_size);
    if (headers_size != 0U)
    {
        copy_literal(SEPARATOR);
        copy_span(headers, headers_size);
    }
    if (length_size != 0U)
    {
        copy_literal(JSON_HEADERS);
        copy_span(length_buffer, length_size);
    }
    if (close_connection)
        copy_literal(CLOSE_CONNECTION);
    else
        copy_literal(CONNECTION);
    *cursor = '\0';
    const int32_t error = ft_string_take_owned_buffer(output, buffer, output_size);
    if (error != FT_ERR_SUCCESS)
        cma_free(buffer);
    return (error);
}

char api_http_to_lower(char character)
{
    if (character >= 'A' && character <= 'Z')
        character = static_cast<char>(character - 'A' + 'a');
    return (character);
}

ft_bool api_http_is_whitespace(char character)
{
    if (character == ' ')
        return (FT_TRUE);
    if (character == '\t')
        return (FT_TRUE);
    if (character == '\r')
        return (FT_TRUE);
    if (character == '\n')
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool api_http_line_starts_with(const char *line_start, ft_size_t line_length,
    const char *name)
{
    ft_size_t name_length;
    ft_size_t index;

    if (!line_start || !name)
        return (FT_FALSE);
    name_length = ft_strlen(name);
    if (line_length < name_length)
        return (FT_FALSE);
    index = 0;
    while (index < name_length)
    {
        char line_character;
        char name_character;

        line_character = api_http_to_lower(line_start[index]);
        name_character = api_http_to_lower(name[index]);
        if (line_character != name_character)
            return (FT_FALSE);
        index++;
    }
    if (line_length > name_length)
    {
        if (line_start[name_length] != ':')
            return (FT_FALSE);
    }
    return (FT_TRUE);
}

void api_http_advance_header_scan_offset(const char *buffer, ft_size_t size,
    ft_size_t &scan_offset)
{
    constexpr ft_size_t SUFFIX_SIZE = 3U;
    const ft_size_t unscanned = size - scan_offset;
    // Keep enough of the suffix for a split delimiter and never skip a NUL.
    if (unscanned > SUFFIX_SIZE
        && ft_memchr(buffer + scan_offset, '\0', unscanned - SUFFIX_SIZE) == ft_nullptr)
        scan_offset = size - SUFFIX_SIZE;
    return ;
}

const char *api_http_find_crlf(const char *start, const char *end)
{
    if (start == ft_nullptr || end == ft_nullptr || start >= end)
        return (ft_nullptr);
    const char *last = end - 1;
    const char *cursor = start;
    while (cursor < last)
    {
        if (cursor[0] == '\r' && cursor[1] == '\n')
            return (cursor);
        ++cursor;
    }
    return (ft_nullptr);
}

void api_http_trim_header_value(const char **value_start,
    const char **value_end)
{
    const char *begin;
    const char *finish;

    if (!value_start || !value_end)
        return ;
    begin = *value_start;
    finish = *value_end;
    while (begin < finish && api_http_is_whitespace(*begin))
        begin++;
    while (finish > begin && api_http_is_whitespace(*(finish - 1)))
        finish--;
    *value_start = begin;
    *value_end = finish;
    return ;
}

ft_bool api_http_parse_decimal(const char *start, const char *end,
    int64_t &value)
{
    if (start == ft_nullptr || end == ft_nullptr || start >= end)
        return (FT_FALSE);
    uint64_t parsed = 0;
    const auto result = std::from_chars(start, end, parsed, 10);
    if (result.ec != std::errc{} || result.ptr != end
        || parsed > static_cast<uint64_t>(std::numeric_limits<int64_t>::max()))
        return (FT_FALSE);
    value = static_cast<int64_t>(parsed);
    return (FT_TRUE);
}

ft_bool api_http_parse_hex(const char *start, const char *end,
    int64_t &value)
{
    if (start == ft_nullptr || end == ft_nullptr || start >= end)
        return (FT_FALSE);
    if (*start == ';')
    {
        value = 0;
        return (FT_TRUE);
    }
    uint64_t parsed = 0;
    const auto result = std::from_chars(start, end, parsed, 16);
    if (result.ec != std::errc{} || (result.ptr != end && *result.ptr != ';')
        || parsed > static_cast<uint64_t>(std::numeric_limits<int64_t>::max()))
        return (FT_FALSE);
    value = static_cast<int64_t>(parsed);
    return (FT_TRUE);
}

template <ft_size_t NAME_SIZE>
static ft_bool api_http_matches_lowercase_name(const char *line_start,
    ft_size_t line_length, const char (&name)[NAME_SIZE])
{
    constexpr ft_size_t NAME_LENGTH = NAME_SIZE - 1U;
    if (line_length < NAME_LENGTH
        || (line_length > NAME_LENGTH && line_start[NAME_LENGTH] != ':'))
        return (FT_FALSE);
    ft_size_t index = 0U;
    while (index < NAME_LENGTH)
    {
        if (api_http_to_lower(line_start[index]) != name[index])
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

void api_http_parse_headers(const char *headers_start,
    const char *headers_end, ft_bool &connection_close,
    ft_bool &chunked_encoding, ft_bool &has_length, int64_t &content_length)
{
    constexpr char CONTENT_LENGTH[] = "content-length";
    constexpr char CONNECTION[] = "connection";
    constexpr char TRANSFER_ENCODING[] = "transfer-encoding";
    const char *walker;
    ft_bool first_line;

    connection_close = FT_FALSE;
    chunked_encoding = FT_FALSE;
    has_length = FT_FALSE;
    content_length = 0;
    walker = headers_start;
    first_line = FT_TRUE;
    while (walker < headers_end)
    {
        const char *line_end;
        ft_size_t line_length;

        line_end = api_http_find_crlf(walker, headers_end);
        if (!line_end)
            return ;
        line_length = static_cast<ft_size_t>(line_end - walker);
        if (first_line)
        {
            if (line_length >= 8)
            {
                const char *version_start;
                ft_bool http11;

                version_start = walker;
                http11 = FT_FALSE;
                if (api_http_to_lower(version_start[0]) == 'h' &&
                    api_http_to_lower(version_start[1]) == 't' &&
                    api_http_to_lower(version_start[2]) == 't' &&
                    api_http_to_lower(version_start[3]) == 'p' &&
                    version_start[4] == '/' &&
                    version_start[5] == '1' &&
                    version_start[6] == '.' &&
                    version_start[7] == '1')
                    http11 = FT_TRUE;
                if (!http11)
                    connection_close = FT_TRUE;
            }
            first_line = FT_FALSE;
        }
        else if (line_length > 0)
        {
            if (api_http_matches_lowercase_name(walker, line_length, CONTENT_LENGTH))
            {
                const char *value_start;
                const char *value_end;
                int64_t parsed_length;

                value_start = walker;
                value_start += sizeof(CONTENT_LENGTH);
                value_end = walker + line_length;
                api_http_trim_header_value(&value_start, &value_end);
                if (api_http_parse_decimal(value_start, value_end, parsed_length))
                {
                    has_length = FT_TRUE;
                    content_length = parsed_length;
                }
            }
            else if (api_http_matches_lowercase_name(walker, line_length, CONNECTION))
            {
                const char *value_start;
                const char *value_end;
                const char *iterator;
                ft_bool saw_close;

                value_start = walker;
                value_start += sizeof(CONNECTION);
                value_end = walker + line_length;
                api_http_trim_header_value(&value_start, &value_end);
                iterator = value_start;
                saw_close = FT_FALSE;
                while (iterator < value_end)
                {
                    char lower_character;

                    lower_character = api_http_to_lower(*iterator);
                    if (lower_character == 'c')
                    {
                        const char *check_pointer;

                        check_pointer = iterator;
                        if ((value_end - check_pointer) >= 5 &&
                            api_http_to_lower(check_pointer[0]) == 'c' &&
                            api_http_to_lower(check_pointer[1]) == 'l' &&
                            api_http_to_lower(check_pointer[2]) == 'o' &&
                            api_http_to_lower(check_pointer[3]) == 's' &&
                            api_http_to_lower(check_pointer[4]) == 'e')
                        {
                            saw_close = FT_TRUE;
                            break ;
                        }
                    }
                    iterator++;
                }
                if (saw_close)
                    connection_close = FT_TRUE;
                else if (!has_length && !chunked_encoding)
                {
                    const char *keep_pointer;

                    keep_pointer = value_start;
                    while (keep_pointer < value_end)
                    {
                        if (api_http_to_lower(*keep_pointer) == 'k')
                        {
                            if ((value_end - keep_pointer) >= 10 &&
                                api_http_to_lower(keep_pointer[0]) == 'k' &&
                                api_http_to_lower(keep_pointer[1]) == 'e' &&
                                api_http_to_lower(keep_pointer[2]) == 'e' &&
                                api_http_to_lower(keep_pointer[3]) == 'p' &&
                                keep_pointer[4] == '-' &&
                                api_http_to_lower(keep_pointer[5]) == 'a' &&
                                api_http_to_lower(keep_pointer[6]) == 'l' &&
                                api_http_to_lower(keep_pointer[7]) == 'i' &&
                                api_http_to_lower(keep_pointer[8]) == 'v' &&
                                api_http_to_lower(keep_pointer[9]) == 'e')
                            {
                                connection_close = FT_FALSE;
                                break ;
                            }
                        }
                        keep_pointer++;
                    }
                }
            }
            else if (api_http_matches_lowercase_name(walker, line_length, TRANSFER_ENCODING))
            {
                const char *value_start;
                const char *value_end;
                const char *iterator;

                value_start = walker;
                value_start += sizeof(TRANSFER_ENCODING);
                value_end = walker + line_length;
                api_http_trim_header_value(&value_start, &value_end);
                iterator = value_start;
                while (iterator < value_end)
                {
                    if (api_http_to_lower(*iterator) == 'c')
                    {
                        if ((value_end - iterator) >= 7 &&
                            api_http_to_lower(iterator[0]) == 'c' &&
                            api_http_to_lower(iterator[1]) == 'h' &&
                            api_http_to_lower(iterator[2]) == 'u' &&
                            api_http_to_lower(iterator[3]) == 'n' &&
                            api_http_to_lower(iterator[4]) == 'k' &&
                            api_http_to_lower(iterator[5]) == 'e' &&
                            api_http_to_lower(iterator[6]) == 'd')
                        {
                            chunked_encoding = FT_TRUE;
                            break ;
                        }
                    }
                    iterator++;
                }
            }
        }
        if (line_end == headers_end)
            break ;
        walker = line_end + 2;
    }
    return ;
}

template <typename ChunkConsumer>
static ft_bool api_http_walk_chunks(const char *body_start, ft_size_t body_size,
    api_http_chunk_scan &scan, ChunkConsumer consume)
{
    if (body_start == ft_nullptr || scan.invalid || scan.position > body_size
        || scan.line_search_position > body_size)
        return (FT_FALSE);
    while (!scan.complete && scan.position < body_size)
    {
        const char *cursor = body_start + scan.position;
        if (scan.chunk_size < 0 || scan.trailers)
        {
            const char *line_end = api_http_find_crlf(
                body_start + scan.line_search_position, body_start + body_size);
            if (line_end == ft_nullptr)
            {
                scan.line_search_position = body_size - 1U;
                return (FT_FALSE);
            }
            if (scan.trailers)
                scan.complete = cursor == line_end;
            else if (!api_http_parse_hex(cursor, line_end, scan.chunk_size))
            {
                scan.invalid = FT_TRUE;
                return (FT_FALSE);
            }
            else
                scan.trailers = scan.chunk_size == 0;
            scan.position = static_cast<ft_size_t>(line_end + 2 - body_start);
            scan.line_search_position = scan.position;
            continue ;
        }
        const ft_size_t available = body_size - scan.position;
        const ft_size_t chunk_size = static_cast<ft_size_t>(scan.chunk_size);
        if (available < 2U || chunk_size > available - 2U)
            return (FT_FALSE);
        if (cursor[chunk_size] != '\r' || cursor[chunk_size + 1U] != '\n')
        {
            scan.invalid = FT_TRUE;
            return (FT_FALSE);
        }
        if (!consume(cursor, chunk_size))
            return (FT_FALSE);
        scan.position += chunk_size + 2U;
        scan.line_search_position = scan.position;
        scan.chunk_size = -1;
    }
    return (scan.complete);
}

ft_bool api_http_chunked_body_complete(const char *body_start,
    ft_size_t body_size, api_http_chunk_scan &scan)
{
    return (api_http_walk_chunks(body_start, body_size, scan,
        [](const char *, ft_size_t) { return (FT_TRUE); }));
}

ft_bool api_http_chunked_body_complete(const char *body_start, ft_size_t body_size,
    api_http_chunk_scan &scan, ft_size_t &decoded_size)
{
    return (api_http_walk_chunks(body_start, body_size, scan,
        [&decoded_size](const char *, ft_size_t size)
        {
            decoded_size += size;
            return (FT_TRUE);
        }));
}

ft_bool api_http_chunked_body_complete(const char *body_start,
    ft_size_t body_size, ft_size_t &consumed_length)
{
    consumed_length = 0;
    api_http_chunk_scan scan;
    if (!api_http_chunked_body_complete(body_start, body_size, scan))
        return (FT_FALSE);
    consumed_length = scan.position;
    return (FT_TRUE);
}

ft_bool api_http_decode_chunked(const char *body_start, ft_size_t body_size,
    ft_string &decoded_body, ft_size_t &consumed_length)
{
    consumed_length = 0;
    if (decoded_body.clear() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    api_http_chunk_scan scan;
    if (!api_http_walk_chunks(body_start, body_size, scan,
            [&decoded_body](const char *chunk, ft_size_t size) -> ft_bool
            {
                return (decoded_body.append(chunk, size) == FT_ERR_SUCCESS);
            }))
        return (FT_FALSE);
    consumed_length = scan.position;
    return (FT_TRUE);
}

char *api_http_copy_chunked_body(const char *body_start, ft_size_t body_size,
    ft_size_t decoded_size)
{
    if (body_start == ft_nullptr || decoded_size >= body_size)
        return (ft_nullptr);
    char *const body = static_cast<char *>(cma_malloc(decoded_size + 1U));
    if (body == ft_nullptr)
        return (ft_nullptr);
    ft_size_t written = 0;
    api_http_chunk_scan scan;
    const ft_bool complete = api_http_walk_chunks(body_start, body_size, scan,
        [&](const char *chunk, ft_size_t size) -> ft_bool
        {
            if (size > decoded_size - written)
                return (FT_FALSE);
            ft_memcpy(body + written, chunk, size);
            written += size;
            return (FT_TRUE);
        });
    if (!complete || written != decoded_size)
    {
        cma_free(body);
        return (ft_nullptr);
    }
    body[written] = '\0';
    return (body);
}

template <typename Emit>
static ft_bool api_http_emit_json_payload(const json_group *payload, Emit emit)
{
    const auto literal = [&emit](const auto &text) -> ft_bool
    {
        return (emit(text, sizeof(text) - 1U));
    };
    const auto text = [&emit](const char *value) -> ft_bool
    {
        if (value == ft_nullptr || *value == '\0')
            return (FT_TRUE);
        return (emit(value, ft_strlen_size_t(value)));
    };
    if (payload == ft_nullptr)
        return (FT_TRUE);
    if (!literal("{\n"))
        return (FT_FALSE);
    const json_group *group = payload;
    while (group != ft_nullptr)
    {
        if (!literal("  \"") || !text(group->name) || !literal("\": {\n"))
            return (FT_FALSE);
        const json_item *item = group->items;
        while (item != ft_nullptr)
        {
            if (!literal("    \"") || !text(item->key) || !literal("\": "))
                return (FT_FALSE);
            if (item->is_big_number == FT_TRUE && item->big_number != ft_nullptr)
            {
                if (!text(item->big_number->c_str()))
                    return (FT_FALSE);
            }
            else if (!literal("\"") || !text(item->value) || !literal("\""))
                return (FT_FALSE);
            if (item->next != ft_nullptr && !literal(","))
                return (FT_FALSE);
            if (!literal("\n"))
                return (FT_FALSE);
            item = item->next;
        }
        if (!literal("  }") || (group->next != ft_nullptr && !literal(",")) || !literal("\n"))
            return (FT_FALSE);
        group = group->next;
    }
    return (literal("}\n"));
}

ft_bool api_http_measure_json_payload(json_group *payload,
    ft_size_t &payload_length)
{
    payload_length = 0;
    ft_size_t length = 0;
    if (!api_http_emit_json_payload(payload, [&length](const char *, ft_size_t size) -> ft_bool
    {
        if (size > SIZE_MAX - length)
            return (FT_FALSE);
        length += size;
        return (FT_TRUE);
    }))
        return (FT_FALSE);
    payload_length = length;
    return (FT_TRUE);
}

ft_bool api_http_stream_json_payload(json_group *payload,
    api_http_send_callback send_callback, void *context, int32_t &error_code)
{
    return (api_http_stream_json_payload(payload, send_callback, context,
        error_code, ft_nullptr, 0));
}

ft_bool api_http_stream_json_payload(json_group *payload,
    api_http_send_callback send_callback, void *context, int32_t &error_code,
    const char *prefix, ft_size_t prefix_size)
{
    error_code = FT_ERR_SUCCESS;
    if (payload == ft_nullptr && prefix_size == 0)
        return (FT_TRUE);
    if (send_callback == ft_nullptr || (prefix_size != 0 && prefix == ft_nullptr))
    {
        error_code = FT_ERR_INVALID_ARGUMENT;
        return (FT_FALSE);
    }
    if (payload == ft_nullptr)
        return (send_callback(prefix, prefix_size, context, error_code));
    char buffer[4096];
    ft_size_t used = 0;
    const auto flush = [&]() -> ft_bool
    {
        if (used == 0)
            return (FT_TRUE);
        if (!send_callback(buffer, used, context, error_code))
            return (FT_FALSE);
        used = 0;
        return (FT_TRUE);
    };
    const auto emit = [&](const char *bytes, ft_size_t size) -> ft_bool
    {
        if (size >= sizeof(buffer))
            return (flush() && send_callback(bytes, size, context, error_code));
        if (size > sizeof(buffer) - used && !flush())
            return (FT_FALSE);
        ft_memcpy(buffer + used, bytes, size);
        used += size;
        return (FT_TRUE);
    };
    if ((prefix_size != 0 && !emit(prefix, prefix_size))
        || !api_http_emit_json_payload(payload, emit))
        return (FT_FALSE);
    return (flush());
}

#ifdef DEBUG
std::FILE *api_open_debug_log(const char *path)
{
    std::error_code directory_error;

    std::filesystem::create_directories("tmp/build_logs", directory_error);
    if (directory_error)
        return (nullptr);
    return (std::fopen(path, "a"));
}
#endif
