#include "api_http_internal.hpp"
#include "api.hpp"
#include "api_http_common.hpp"
#include "../Networking/socket_class.hpp"
#include "../Networking/ssl_wrapper.hpp"
#include "../Networking/networking.hpp"
#include "../Networking/openssl_support.hpp"
#include "../Networking/networking_ssl_compat.hpp"
#include "../../Core/CPP_class/class_string.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Diagnostics/Logger/logger.hpp"
#include "../../IO/Printf/printf.hpp"
#include "../../System/Time/time.hpp"
#include <errno.h>
#include "../../Core/Template/move.hpp"

#include "../../Core/Basic/limits.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Template/pair.hpp"
#include "../../Core/Template/vector.hpp"
#ifdef _WIN32
# include <winsock2.h>
# include <ws2tcpip.h>
#else
# include <netdb.h>
# include <arpa/inet.h>
# include <sys/socket.h>
# include <sys/time.h>
# include <unistd.h>
#endif

#if NETWORKING_HAS_OPENSSL
#include <openssl/err.h>
#include <cstdint>
#include <climits>
#include <utility>
#endif

#if NETWORKING_HAS_OPENSSL

static ft_bool api_https_prepare_request(const char *method, const char *path,
    const char *host_header, json_group *payload, const char *headers,
    ft_string &request, int32_t &error_code);

void api_request_set_ssl_error(SSL *ssl_session, int32_t operation_result)
{
    (void)ssl_session;
    (void)operation_result;
    return ;
}

static ft_bool ssl_pointer_supports_network_checks(SSL *ssl_session)
{
    uintptr_t ssl_address;
    static const uintptr_t minimum_valid_address = 0x1000;

    if (ssl_session == ft_nullptr)
        return (FT_FALSE);
    ssl_address = reinterpret_cast<uintptr_t>(ssl_session);
    if (ssl_address < minimum_valid_address)
        return (FT_FALSE);
    if ((ssl_address & (sizeof(void *) - 1)) != 0)
        return (FT_FALSE);
    return (FT_TRUE);
}

static ssize_t ssl_send_all(SSL *ssl_session, const void *data, ft_size_t size)
{
    ft_size_t total;
    const char *data_pointer;

    total = 0;
    data_pointer = static_cast<const char*>(data);
    while (total < size)
    {
        ssize_t sent;

        sent = nw_ssl_write(ssl_session, data_pointer + total, size - total);
        if (sent > 0)
        {
            total += static_cast<ft_size_t>(sent);
            continue ;
        }
        if (sent < 0)
            return (-1);
        if (FT_ERR_SUCCESS == FT_ERR_SSL_WANT_READ || FT_ERR_SUCCESS == FT_ERR_SSL_WANT_WRITE)
        {
            if (ssl_pointer_supports_network_checks(ssl_session))
            {
                if (networking_check_ssl_after_send(ssl_session) != 0)
                    return (-1);
            }
            continue ;
        }
        return (-1);
    }
    return (static_cast<ssize_t>(total));
}

static ft_bool api_https_should_retry(int32_t error_code)
{
    if (error_code == FT_ERR_SOCKET_SEND_FAILED)
        return (FT_TRUE);
    if (error_code == FT_ERR_SOCKET_RECEIVE_FAILED)
        return (FT_TRUE);
#ifdef _WIN32
    if (error_code == ((WSAECONNRESET)))
        return (FT_TRUE);
#else
    if (error_code == ((ECONNRESET)))
        return (FT_TRUE);
#endif
    if (error_code == FT_ERR_SOCKET_CONNECT_FAILED)
        return (FT_TRUE);
    return (FT_FALSE);
}

static ft_bool api_https_prepare_socket(api_connection_pool_handle &connection_handle,
    const char *host, uint16_t port, int32_t timeout,
    const char *security_identity, int32_t &error_code)
{
    ft_bool pooled_connection;

    if (connection_handle.has_socket)
        return (FT_TRUE);
    pooled_connection = api_connection_pool_acquire(connection_handle, host, port,
            api_connection_security_mode::TLS, security_identity);
    if (pooled_connection)
        return (FT_TRUE);
    SocketConfig config;
    int32_t config_error;

    config_error = config.initialize();
    if (config_error != FT_ERR_SUCCESS)
    {
        error_code = config_error;
        return (FT_FALSE);
    }
    config._type = SocketType::CLIENT;
    ft_memset(config._ip, 0, sizeof(config._ip));
    if (host)
        ft_strlcpy(config._ip, host, sizeof(config._ip));
    config._port = port;
    config._recv_timeout = timeout;
    config._send_timeout = timeout;
    int32_t initialize_error;

    (void)connection_handle.socket.destroy();
    initialize_error = connection_handle.socket.initialize(config);
    if (initialize_error != FT_ERR_SUCCESS)
    {
        if (api_is_configuration_socket_error(initialize_error))
            error_code = initialize_error;
        else
            error_code = FT_ERR_SOCKET_CONNECT_FAILED;
        return (FT_FALSE);
    }
    if (connection_handle.socket.get_file_descriptor() >= 0)
    {
        connection_handle.has_socket = FT_TRUE;
        connection_handle.socket_timeout_ms = timeout;
    }
    connection_handle.from_pool = FT_FALSE;
    connection_handle.should_store = FT_TRUE;
    connection_handle.security_mode = api_connection_security_mode::TLS;
    connection_handle.tls_session = ft_nullptr;
    connection_handle.tls_context = ft_nullptr;
    connection_handle.negotiated_http2 = FT_FALSE;
    return (FT_TRUE);
}

static ft_bool api_https_send_callback(const char *data_pointer,
    ft_size_t data_length, void *context, int32_t &error_code)
{
    SSL *ssl_session;

    if (!context)
    {
        error_code = FT_ERR_INVALID_ARGUMENT;
        return (FT_FALSE);
    }
    ssl_session = static_cast<SSL *>(context);
    if (data_length == 0)
        return (FT_TRUE);
    if (ssl_send_all(ssl_session, data_pointer, data_length) < 0)
    {
        api_request_set_ssl_error(ssl_session, -1);
        error_code = FT_ERR_SOCKET_SEND_FAILED;
        return (FT_FALSE);
    }
    return (FT_TRUE);
}

static ft_bool api_https_ensure_session(
    api_connection_pool_handle &connection_handle, int32_t timeout,
    const char *ca_certificate, ft_bool verify_peer, int32_t &error_code)
{
    ft_socket &socket_wrapper = connection_handle.socket;

    if (!api_http_apply_timeouts(connection_handle, timeout))
    {
#ifdef _WIN32
        int32_t last_error;

        last_error = WSAGetLastError();
        if (last_error != 0)
            error_code = (last_error);
        else
            error_code = FT_ERR_CONFIGURATION;
#else
        if (errno != 0)
            error_code = (errno);
        else
            error_code = FT_ERR_CONFIGURATION;
#endif
        return (FT_FALSE);
    }
    if (connection_handle.tls_session)
        return (FT_TRUE);
    if (!OPENSSL_init_ssl(0, ft_nullptr))
    {
        api_request_set_ssl_error(ft_nullptr, 0);
        error_code = FT_ERR_SUCCESS;
        return (FT_FALSE);
    }
    SSL_CTX *context;

    context = SSL_CTX_new(TLS_client_method());
    if (!context)
    {
        api_request_set_ssl_error(ft_nullptr, 0);
        error_code = FT_ERR_SUCCESS;
        return (FT_FALSE);
    }
    if (verify_peer)
    {
        if (ca_certificate && ca_certificate[0] != '\0')
        {
            if (SSL_CTX_load_verify_locations(context, ca_certificate,
                    ft_nullptr) != 1)
            {
                api_request_set_ssl_error(ft_nullptr, 0);
                error_code = FT_ERR_SUCCESS;
                SSL_CTX_free(context);
                return (FT_FALSE);
            }
        }
        else
        {
            if (SSL_CTX_set_default_verify_paths(context) != 1)
            {
                api_request_set_ssl_error(ft_nullptr, 0);
                error_code = FT_ERR_SUCCESS;
                SSL_CTX_free(context);
                return (FT_FALSE);
            }
        }
        SSL_CTX_set_verify(context, SSL_VERIFY_PEER, ft_nullptr);
    }
    else
        SSL_CTX_set_verify(context, SSL_VERIFY_NONE, ft_nullptr);
    SSL *ssl_session;

    ssl_session = SSL_new(context);
    if (!ssl_session)
    {
        api_request_set_ssl_error(ft_nullptr, 0);
        error_code = FT_ERR_SUCCESS;
        SSL_CTX_free(context);
        return (FT_FALSE);
    }
    // The TLS request path currently sends HTTP/1.1 on the wire.
    static constexpr unsigned char PROTOCOLS[] = {
        8, 'h', 't', 't', 'p', '/', '1', '.', '1'
    };
    connection_handle.negotiated_http2 = FT_FALSE;
    if (SSL_set_alpn_protos(ssl_session, PROTOCOLS, sizeof(PROTOCOLS)) != 0)
    {
        error_code = FT_ERR_IO;
        SSL_free(ssl_session);
        SSL_CTX_free(context);
        return (FT_FALSE);
    }
    if (SSL_set_fd(ssl_session, socket_wrapper.get_file_descriptor()) != 1)
    {
        api_request_set_ssl_error(ssl_session, 0);
        error_code = FT_ERR_SUCCESS;
        SSL_shutdown(ssl_session);
        SSL_free(ssl_session);
        SSL_CTX_free(context);
        return (FT_FALSE);
    }
    int32_t ssl_connect_result;

    ssl_connect_result = SSL_connect(ssl_session);
    if (ssl_connect_result <= 0)
    {
        api_request_set_ssl_error(ssl_session, ssl_connect_result);
        error_code = FT_ERR_SUCCESS;
        SSL_shutdown(ssl_session);
        SSL_free(ssl_session);
        SSL_CTX_free(context);
        connection_handle.negotiated_http2 = FT_FALSE;
        return (FT_FALSE);
    }
    connection_handle.tls_context = context;
    connection_handle.tls_session = ssl_session;
    if (!api_connection_pool_track_tls_session(connection_handle.tls_session))
    {
        SSL_shutdown(ssl_session);
        SSL_free(ssl_session);
        SSL_CTX_free(context);
        connection_handle.tls_context = ft_nullptr;
        connection_handle.tls_session = ft_nullptr;
        connection_handle.negotiated_http2 = FT_FALSE;
        error_code = FT_ERR_IO;
        return (FT_FALSE);
    }
    return (FT_TRUE);
}

static ft_bool api_https_receive_response(SSL *ssl_session, ft_string &response,
    ft_size_t &header_length, ft_bool &connection_close, ft_bool &chunked_encoding,
    ft_bool &has_length, int64_t &content_length, int32_t &error_code,
    const api_streaming_handler *streaming_handler, ft_size_t &decoded_size)
{
    ft_bool streaming_enabled;
    ft_bool headers_complete;
    ft_string header_storage;
    ft_string streaming_body_buffer;
    api_http_stream_body_state streaming_state;
    int32_t header_status_code;
    api_http_chunk_scan buffered_chunk_scan;
    ft_size_t header_scan_offset = 0U;
    char buffer[2048];

    streaming_enabled = (streaming_handler != ft_nullptr);
    headers_complete = FT_FALSE;
    header_status_code = -1;
    if (response.initialize() != FT_ERR_SUCCESS)
    {
        error_code = response.get_error();
        return (FT_FALSE);
    }
    if (streaming_enabled)
    {
        error_code = header_storage.initialize();
        if (error_code != FT_ERR_SUCCESS)
            return (FT_FALSE);
        error_code = streaming_body_buffer.initialize();
        if (error_code != FT_ERR_SUCCESS)
            return (FT_FALSE);
    }
    response.clear();
    header_length = 0;
    connection_close = FT_FALSE;
    chunked_encoding = FT_FALSE;
    has_length = FT_FALSE;
    content_length = 0;
    while (FT_TRUE)
    {
        ssize_t bytes_received;

        bytes_received = nw_ssl_read(ssl_session, buffer,
                sizeof(buffer) - 1);
        if (bytes_received < 0)
        {
            if (FT_ERR_SUCCESS == FT_ERR_SSL_WANT_READ || FT_ERR_SUCCESS == FT_ERR_SSL_WANT_WRITE)
                continue ;
            api_request_set_ssl_error(ssl_session,
                static_cast<int32_t>(bytes_received));
            error_code = FT_ERR_SUCCESS;
            if (error_code == FT_ERR_SUCCESS)
                error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
            return (FT_FALSE);
        }
        if (bytes_received == 0)
        {
            if (!headers_complete)
            {
                error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
                return (FT_FALSE);
            }
            if (!streaming_enabled)
            {
                if (!chunked_encoding && has_length)
                {
                    ft_size_t expected_size;

                    expected_size = static_cast<ft_size_t>(content_length);
                    if (response.size() < header_length + expected_size)
                    {
                        error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
                        return (FT_FALSE);
                    }
                }
                if (chunked_encoding)
                {
                    if (!api_http_chunked_body_complete(
                            response.c_str() + header_length,
                            response.size() - header_length,
                            buffered_chunk_scan, decoded_size))
                    {
                        error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
                        return (FT_FALSE);
                    }
                }
                break ;
            }
            if (!api_http_stream_flush_buffer(streaming_body_buffer, has_length,
                    content_length, chunked_encoding, streaming_state,
                    streaming_handler, error_code))
                return (FT_FALSE);
            if (chunked_encoding)
            {
                if (!streaming_state.final_sent || streaming_state.trailers_pending
                    || streaming_state.chunk_remaining >= 0
                    || streaming_body_buffer.size() > 0)
                {
                    error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
                    return (FT_FALSE);
                }
                break ;
            }
            if (has_length)
            {
                if (static_cast<int64_t>(streaming_state.delivered)
                    != content_length)
                {
                    error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
                    return (FT_FALSE);
                }
                if (!streaming_state.final_sent)
                {
                    if (!api_http_stream_invoke_body(streaming_handler,
                            ft_nullptr, 0, FT_TRUE, error_code))
                        return (FT_FALSE);
                    streaming_state.final_sent = FT_TRUE;
                }
                break ;
            }
            if (!api_http_stream_invoke_body(streaming_handler,
                    ft_nullptr, 0, FT_TRUE, error_code))
                return (FT_FALSE);
            streaming_state.final_sent = FT_TRUE;
            break ;
        }
        buffer[bytes_received] = '\0';
        if (!headers_complete)
        {
            response.append(buffer, static_cast<ft_size_t>(bytes_received));
            if (response.get_error() != FT_ERR_SUCCESS)
            {
                error_code = response.get_error();
                return (FT_FALSE);
            }
            const char *headers_start;
            const char *headers_end;

            headers_start = response.c_str();
            headers_end = ft_strstr(headers_start + header_scan_offset, "\r\n\r\n");
            if (!headers_end)
            {
                const ft_size_t response_size = response.size();
                if (response_size - header_scan_offset >= API_HTTP_HEADER_SCAN_BATCH_SIZE)
                    api_http_advance_header_scan_offset(headers_start, response_size,
                        header_scan_offset);
                if (!streaming_enabled && response_size >= sizeof(buffer))
                {
                    error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
                    return (FT_FALSE);
                }
                continue ;
            }
            headers_end += 2;
            header_length = static_cast<ft_size_t>(headers_end - headers_start)
                + 2;
            api_http_parse_headers(headers_start, headers_end,
                connection_close, chunked_encoding, has_length,
                content_length);
            if (!chunked_encoding && !has_length)
                connection_close = FT_TRUE;
            if (streaming_enabled)
            {
                error_code = header_storage.assign(response.c_str(), header_length);
                if (error_code != FT_ERR_SUCCESS)
                    return (FT_FALSE);
                const char *status_space;
                ft_size_t body_length;

                status_space = ft_strchr(header_storage.c_str(), ' ');
                if (status_space)
                    header_status_code = ft_atoi(status_space + 1);
                api_http_stream_invoke_headers(streaming_handler,
                    header_status_code, header_storage.c_str());
                body_length = response.size() - header_length;
                if (body_length > 0)
                {
                    if (!api_http_stream_receive_span(streaming_body_buffer,
                            response.c_str() + header_length, body_length, has_length,
                            content_length, chunked_encoding, streaming_state,
                            streaming_handler, error_code))
                        return (FT_FALSE);
                    if (streaming_state.final_sent)
                        return (FT_TRUE);
                }
                response = header_storage;
            }
            else
            {
                const ft_size_t body_size = response.size() - header_length;
                if (chunked_encoding)
                {
                    if (api_http_chunked_body_complete(
                            response.c_str() + header_length,
                            body_size, buffered_chunk_scan, decoded_size))
                        return (FT_TRUE);
                }
                else if (has_length && body_size >= static_cast<ft_size_t>(content_length))
                    return (FT_TRUE);
            }
            headers_complete = FT_TRUE;
            continue ;
        }
        if (!streaming_enabled)
        {
            response.append(buffer, static_cast<ft_size_t>(bytes_received));
            if (response.get_error() != FT_ERR_SUCCESS)
            {
                error_code = response.get_error();
                return (FT_FALSE);
            }
            if (chunked_encoding)
            {
                if (api_http_chunked_body_complete(
                        response.c_str() + header_length,
                        response.size() - header_length, buffered_chunk_scan, decoded_size))
                    return (FT_TRUE);
            }
            else if (has_length)
            {
                ft_size_t body_size;

                body_size = response.size() - header_length;
                if (body_size >= static_cast<ft_size_t>(content_length))
                    return (FT_TRUE);
            }
            continue ;
        }
        if (!api_http_stream_receive_span(streaming_body_buffer,
                buffer, static_cast<ft_size_t>(bytes_received), has_length,
                content_length, chunked_encoding, streaming_state,
                streaming_handler, error_code))
            return (FT_FALSE);
        if (streaming_state.final_sent)
            return (FT_TRUE);
    }
    if (response.size() == 0)
    {
        error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
        return (FT_FALSE);
    }
    if (streaming_enabled)
        return (FT_TRUE);
    const char *headers_start;
    const char *headers_end;

    headers_start = response.c_str();
    headers_end = ft_strstr(response.c_str(), "\r\n\r\n");
    if (!headers_end)
    {
        error_code = FT_ERR_SOCKET_RECEIVE_FAILED;
        return (FT_FALSE);
    }
    headers_end += 2;
    header_length = static_cast<ft_size_t>(headers_end - headers_start) + 2;
    api_http_parse_headers(headers_start, headers_end, connection_close,
        chunked_encoding, has_length, content_length);
    return (FT_TRUE);
}

static ft_bool api_https_execute_streaming_once(
    api_connection_pool_handle &connection_handle,
    const char *method, const char *path, const char *host_header,
    json_group *payload, const char *headers, int32_t timeout,
    const char *ca_certificate, ft_bool verify_peer,
    const api_streaming_handler *streaming_handler, ft_bool &connection_close,
    ft_bool &request_started, int32_t &error_code)
{
    connection_close = FT_FALSE;
    if (!api_https_ensure_session(connection_handle, timeout,
            ca_certificate, verify_peer, error_code))
        return (FT_FALSE);
    SSL *ssl_session = connection_handle.tls_session;

    ft_string request;

    if (!api_https_prepare_request(method, path, host_header, payload,
            headers, request, error_code))
        return (FT_FALSE);
    request_started = FT_TRUE;
    if (!api_http_stream_json_payload(payload, api_https_send_callback,
            ssl_session, error_code, request.c_str(), request.size()))
        return (FT_FALSE);

    ft_string response;
    ft_size_t header_length;
    ft_bool chunked_encoding;
    ft_bool has_length;
    int64_t content_length;
    ft_size_t decoded_size = 0U;

    chunked_encoding = FT_FALSE;
    has_length = FT_FALSE;
    content_length = 0;
    if (!api_https_receive_response(ssl_session, response, header_length,
            connection_close, chunked_encoding, has_length, content_length,
            error_code, streaming_handler, decoded_size))
        return (FT_FALSE);
    error_code = FT_ERR_SUCCESS;
    return (FT_TRUE);
}

static ft_bool api_https_prepare_request(const char *method, const char *path,
    const char *host_header, json_group *payload, const char *headers,
    ft_string &request, int32_t &error_code)
{
    if (host_header == ft_nullptr)
        error_code = FT_ERR_INVALID_ARGUMENT;
    else
        error_code = api_http_build_request_header(request, method, path, host_header, payload, headers);
    return (error_code == FT_ERR_SUCCESS);
}

static char *api_https_execute_once(
    api_connection_pool_handle &connection_handle,
    const char *method, const char *path, const char *host_header,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const char *ca_certificate, ft_bool verify_peer, int32_t &error_code)
{
    if (!api_https_ensure_session(connection_handle, timeout,
            ca_certificate, verify_peer, error_code))
        return (ft_nullptr);
    SSL *ssl_session = connection_handle.tls_session;

    ft_string request;

    if (!api_https_prepare_request(method, path, host_header, payload,
            headers, request, error_code))
        return (ft_nullptr);
    if (!api_http_stream_json_payload(payload, api_https_send_callback,
            ssl_session, error_code, request.c_str(), request.size()))
        return (ft_nullptr);

    ft_string response;
    ft_size_t header_length;
    ft_bool connection_close;
    ft_bool chunked_encoding;
    ft_bool has_length;
    int64_t content_length;
    ft_size_t decoded_size = 0U;

    if (!api_https_receive_response(ssl_session, response, header_length,
            connection_close, chunked_encoding, has_length, content_length,
            error_code, ft_nullptr, decoded_size))
        return (ft_nullptr);
    if (status)
    {
        *status = -1;
        const char *space = ft_strchr(response.c_str(), ' ');
        if (space)
            *status = ft_atoi(space + 1);
    }
    const char *result_source = response.c_str() + header_length;
    ft_size_t result_length = response.size() - header_length;
    if (chunked_encoding)
    {
        if (connection_close)
            api_connection_pool_disable_store(connection_handle);
        char *const decoded_body = api_http_copy_chunked_body(
            result_source, result_length, decoded_size);
        error_code = FT_ERR_SUCCESS;
        if (decoded_body == ft_nullptr)
            error_code = FT_ERR_NO_MEMORY;
        return (decoded_body);
    }
    if (has_length)
    {
        const ft_size_t expected_length = static_cast<ft_size_t>(content_length);
        if (result_length < expected_length)
        {
            error_code = FT_ERR_IO;
            return (ft_nullptr);
        }
        result_length = expected_length;
    }
    else
        result_length = ft_strlen_size_t(result_source);
    if (connection_close)
        api_connection_pool_disable_store(connection_handle);
    char *result_body;

    result_body = static_cast<char*>(cma_malloc(result_length + 1));
    if (!result_body)
    {
        if (FT_TRUE)
            error_code = FT_ERR_NO_MEMORY;
        else
            error_code = FT_ERR_SUCCESS;
        return (ft_nullptr);
    }
    if (result_length > 0)
        ft_memcpy(result_body, result_source, result_length);
    result_body[result_length] = '\0';
    error_code = FT_ERR_SUCCESS;
    return (result_body);
}

char *api_https_execute(api_connection_pool_handle &connection_handle,
    const char *method, const char *path, const char *host_header,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const char *ca_certificate, ft_bool verify_peer, const char *host,
    uint16_t port, const char *security_identity,
    const api_retry_policy *retry_policy, int32_t &error_code)
{
    int32_t attempt_index;
    int32_t current_delay;

    const api_retry_attempt_settings retry_settings = api_retry_get_attempt_settings(retry_policy);
    const int32_t max_attempts = retry_settings.max_attempts;
    current_delay = retry_settings.initial_delay;
    attempt_index = 0;
    while (attempt_index < max_attempts)
    {
        if (!api_retry_circuit_allow(connection_handle, retry_policy,
                error_code))
            return (ft_nullptr);
        ft_bool socket_ready;
        ft_bool should_retry;

        socket_ready = api_https_prepare_socket(connection_handle, host, port,
                timeout, security_identity, error_code);
        if (socket_ready)
        {
            char *result_body;

            result_body = api_https_execute_once(connection_handle, method, path,
                    host_header, payload, headers, status, timeout,
                    ca_certificate, verify_peer, error_code);
            if (result_body)
            {
                api_retry_circuit_record_success(connection_handle,
                    retry_policy);
                return (result_body);
            }
        }
        should_retry = api_https_should_retry(error_code);
        if (!should_retry)
            return (ft_nullptr);
        api_retry_circuit_record_failure(connection_handle, retry_policy);
        api_connection_pool_evict(connection_handle);
        attempt_index++;
        if (attempt_index >= max_attempts)
            break ;
        if (current_delay > 0)
            current_delay = api_retry_wait_and_advance(current_delay, retry_settings);
    }
    if (error_code == FT_ERR_SUCCESS)
        error_code = FT_ERR_IO;
    return (ft_nullptr);
}

ft_bool api_https_execute_streaming(api_connection_pool_handle &connection_handle,
    const char *method, const char *path, const char *host_header,
    json_group *payload, const char *headers, int32_t timeout,
    const char *ca_certificate, ft_bool verify_peer, const char *host,
    uint16_t port, const char *security_identity,
    const api_retry_policy *retry_policy,
    const api_streaming_handler *streaming_handler, int32_t &error_code)
{
    int32_t attempt_index;
    int32_t current_delay;
    int32_t allowed_attempts;
    ft_bool implicit_retry_added;

    const api_retry_attempt_settings retry_settings = api_retry_get_attempt_settings(retry_policy);
    const int32_t max_attempts = retry_settings.max_attempts;
    current_delay = retry_settings.initial_delay;
    attempt_index = 0;
    allowed_attempts = max_attempts;
    implicit_retry_added = FT_FALSE;
    while (attempt_index < allowed_attempts)
    {
        if (!api_retry_circuit_allow(connection_handle, retry_policy,
                error_code))
            return (FT_FALSE);
        ft_bool socket_ready;
        ft_bool should_retry;
        ft_bool request_started = FT_FALSE;

        socket_ready = api_https_prepare_socket(connection_handle, host, port,
                timeout, security_identity, error_code);
        if (socket_ready)
        {
            ft_bool connection_close;
            ft_bool success;

            connection_close = FT_FALSE;
            success = api_https_execute_streaming_once(connection_handle,
                    method, path, host_header, payload, headers, timeout,
                    ca_certificate, verify_peer, streaming_handler,
                    connection_close, request_started, error_code);
            if (success)
            {
                api_retry_circuit_record_success(connection_handle,
                    retry_policy);
                if (connection_close)
                    api_connection_pool_disable_store(connection_handle);
                return (FT_TRUE);
            }
        }
        should_retry = api_https_should_retry(error_code);
        // A write may already have reached the server, and callbacks may have seen response data.
        if (!should_retry || (!retry_policy && request_started))
            return (FT_FALSE);
        api_retry_circuit_record_failure(connection_handle, retry_policy);
        if (!implicit_retry_added && retry_policy == ft_nullptr)
        {
            allowed_attempts = 2;
            implicit_retry_added = FT_TRUE;
        }
        api_connection_pool_evict(connection_handle);
        attempt_index++;
        if (attempt_index >= allowed_attempts)
            break ;
        if (current_delay > 0)
            current_delay = api_retry_wait_and_advance(current_delay, retry_settings);
    }
    if (error_code == FT_ERR_SUCCESS)
        error_code = FT_ERR_IO;
    return (FT_FALSE);
}

#endif
