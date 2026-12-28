#include "api.hpp"
#include "api_internal.hpp"
#include "api_http_internal.hpp"
#include "api_http_common.hpp"
#include "api_request_metrics.hpp"
#include "../Networking/socket_class.hpp"
#include "../Networking/networking.hpp"
#include "../Networking/openssl_support.hpp"
#include "../../Core/CPP_class/class_string.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Diagnostics/Logger/logger.hpp"
#include "../../System/Time/time.hpp"
#include <errno.h>
#include <cstdio>
#include <utility>
#include "../../Core/Template/move.hpp"

#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

static int32_t api_request_prepare_connection_handle(api_connection_pool_handle &handle,
    int32_t &error_code) noexcept
{
    int32_t initialize_result = handle.initialize();
    if (initialize_result != FT_ERR_SUCCESS)
        error_code = initialize_result;
    return (initialize_result);
}

static int32_t api_request_initialize_plain_config(SocketConfig &configuration,
    const char *ip_address, uint16_t port, int32_t timeout)
{
    const int32_t error_code = configuration.initialize();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    configuration._type = SocketType::CLIENT;
    configuration._ip[0] = '\0';
    if (ip_address != ft_nullptr)
    {
        ft_strncpy(configuration._ip, ip_address, sizeof(configuration._ip) - 1U);
        configuration._ip[sizeof(configuration._ip) - 1U] = '\0';
    }
    configuration._port = port;
    configuration._recv_timeout = timeout;
    configuration._send_timeout = timeout;
    return (FT_ERR_SUCCESS);
}

#ifdef LIBFT_TEST_BUILD
static api_request_wait_until_ready_hook g_api_request_wait_hook = ft_nullptr;
#endif

#ifdef DEBUG
static void api_request_debug_log(const char *message)
{
    std::FILE *file_pointer;

    file_pointer = api_open_debug_log("tmp/build_logs/api_request_debug.log");
    if (!file_pointer)
        return ;
    std::fprintf(file_pointer, "%s\n", message);
    std::fclose(file_pointer);
    return ;
}
#else
#define api_request_debug_log(message) do { } while (0)
#endif

#ifdef LIBFT_TEST_BUILD
void api_request_set_downgrade_wait_hook(
    api_request_wait_until_ready_hook hook)
{
    g_api_request_wait_hook = hook;
    return ;
}
#endif

ft_bool api_request(const char *ip_address, uint16_t port,
    const char *method, const char *path,
    const api_streaming_handler *streaming_handler, json_group *payload,
    const char *headers, int32_t timeout, ft_bool enable_http2,
    ft_bool *used_http2, const api_retry_policy *retry_policy)
{
    if (streaming_handler)
        streaming_handler->require_active();
    if (retry_policy)
        retry_policy->require_active();
    ft_bool http2_used_local;
    ft_bool request_success;
    int32_t error_code = FT_ERR_SUCCESS;

    if (used_http2)
        *used_http2 = FT_FALSE;
    if (!streaming_handler)
    {
        error_code = FT_ERR_INVALID_ARGUMENT;
        return (FT_FALSE);
    }
    http2_used_local = FT_FALSE;
    if (enable_http2)
    {
        request_success = api_request_stream_http2(ip_address, port, method, path,
                streaming_handler, payload, headers, timeout,
                &http2_used_local, retry_policy);
        if (!request_success)
        {
            error_code = FT_ERR_IO;
            if (error_code == FT_ERR_SUCCESS)
                error_code = FT_ERR_IO;
            return (FT_FALSE);
        }
        if (used_http2)
            *used_http2 = http2_used_local;
        return (FT_TRUE);
    }
    request_success = api_request_stream(ip_address, port, method, path,
            streaming_handler, payload, headers, timeout, retry_policy);
    if (!request_success)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (FT_FALSE);
    }
    if (used_http2)
        *used_http2 = FT_FALSE;
    return (FT_TRUE);
}

ft_bool api_request_stream(const char *ip_address, uint16_t port,
    const char *method, const char *path,
    const api_streaming_handler *streaming_handler, json_group *payload,
    const char *headers, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (streaming_handler)
        streaming_handler->require_active();
    if (retry_policy)
        retry_policy->require_active();
    if (ft_log_get_api_logging())
    {
        const char *log_ip = "(null)";
        const char *log_method = "(null)";
        const char *log_path = "(null)";

        if (ip_address)
            log_ip = ip_address;
        if (method)
            log_method = method;
        if (path)
            log_path = path;
        ft_log_debug("api_request_stream %s:%u %s %s", log_ip, port,
            log_method, log_path);
    }
    int32_t error_code = FT_ERR_SUCCESS;
    if (!streaming_handler)
    {
        error_code = FT_ERR_INVALID_ARGUMENT;
        return (FT_FALSE);
    }
    const api_transport_hooks *hooks;

    hooks = api_get_transport_hooks();
    if (hooks && hooks->request_stream)
    {
        ft_bool hook_result = hooks->request_stream(ip_address, port, method, path,
                streaming_handler, payload, headers, timeout, retry_policy,
                hooks->user_data);
        if (!hook_result)
            error_code = FT_ERR_IO;
        return (hook_result);
    }

    api_connection_pool_handle connection_handle;
    ft_bool pooled_connection;
    if (api_request_prepare_connection_handle(connection_handle, error_code) != FT_ERR_SUCCESS)
        return (FT_FALSE);

    pooled_connection = api_connection_pool_acquire(connection_handle, ip_address, port,
            api_connection_security_mode::PLAIN, ft_nullptr);
    if (!pooled_connection)
    {
        if (!api_retry_circuit_allow(connection_handle, retry_policy,
                error_code))
            return (FT_FALSE);
        SocketConfig configuration;
        error_code = api_request_initialize_plain_config(configuration, ip_address, port, timeout);
        if (error_code != FT_ERR_SUCCESS)
            return (FT_FALSE);
        const int32_t socket_setup_error = connection_handle.socket.initialize(configuration);
        if (socket_setup_error != FT_ERR_SUCCESS)
        {
            if (api_is_configuration_socket_error(socket_setup_error))
                error_code = socket_setup_error;
            else
                error_code = FT_ERR_SOCKET_CONNECT_FAILED;
            api_retry_circuit_record_failure(connection_handle, retry_policy);
            return (FT_FALSE);
        }
        connection_handle.has_socket = FT_TRUE;
        connection_handle.socket_timeout_ms = timeout;
    }
    struct api_connection_return_guard
    {
        api_connection_pool_handle *handle;
        ft_bool success;
        api_connection_return_guard(api_connection_pool_handle &value)
        {
            handle = &value;
            success = FT_FALSE;
            return ;
        }
        ~api_connection_return_guard()
        {
            if (!handle)
                return ;
            if (success)
            {
                api_connection_pool_mark_idle(*handle);
                return ;
            }
            api_connection_pool_evict(*handle);
            return ;
        }
        void set_success(void)
        {
            success = FT_TRUE;
            return ;
        }
    } connection_guard(connection_handle);
    if (!connection_handle.has_socket)
    {
        error_code = FT_ERR_IO;
        return (FT_FALSE);
    }
    ft_bool result;

    result = api_http_execute_plain_streaming(connection_handle, method, path,
            ip_address, payload, headers, timeout, ip_address, port, retry_policy,
            streaming_handler, error_code);
    if (!result)
        return (FT_FALSE);
    connection_guard.set_success();
    return (FT_TRUE);
}

ft_bool api_request_stream_http2(const char *ip_address, uint16_t port,
    const char *method, const char *path,
    const api_streaming_handler *streaming_handler, json_group *payload,
    const char *headers, int32_t timeout, ft_bool *used_http2,
    const api_retry_policy *retry_policy)
{
    if (streaming_handler)
        streaming_handler->require_active();
    if (retry_policy)
        retry_policy->require_active();
    if (used_http2)
        *used_http2 = FT_FALSE;
    if (ft_log_get_api_logging())
    {
        const char *log_ip = "(null)";
        const char *log_method = "(null)";
        const char *log_path = "(null)";

        if (ip_address)
            log_ip = ip_address;
        if (method)
            log_method = method;
        if (path)
            log_path = path;
        ft_log_debug("api_request_stream_http2 %s:%u %s %s", log_ip, port,
            log_method, log_path);
    }
    int32_t error_code = FT_ERR_SUCCESS;
    if (!streaming_handler)
    {
        error_code = FT_ERR_INVALID_ARGUMENT;
        return (FT_FALSE);
    }
    const api_transport_hooks *hooks;

    hooks = api_get_transport_hooks();
    if (hooks && hooks->request_stream_http2)
    {
        ft_bool hook_result = hooks->request_stream_http2(ip_address, port, method, path,
                streaming_handler, payload, headers, timeout, used_http2,
                retry_policy, hooks->user_data);
        if (!hook_result)
            error_code = FT_ERR_IO;
        return (hook_result);
    }

    api_connection_pool_handle connection_handle;
    ft_bool pooled_connection;
    if (api_request_prepare_connection_handle(connection_handle, error_code) != FT_ERR_SUCCESS)
        return (FT_FALSE);

    pooled_connection = api_connection_pool_acquire(connection_handle, ip_address, port,
            api_connection_security_mode::PLAIN, ft_nullptr);
    if (!pooled_connection)
    {
        if (!api_retry_circuit_allow(connection_handle, retry_policy,
                error_code))
            return (FT_FALSE);
        SocketConfig configuration;
        error_code = api_request_initialize_plain_config(configuration, ip_address, port, timeout);
        if (error_code != FT_ERR_SUCCESS)
            return (FT_FALSE);
        const int32_t socket_setup_error = connection_handle.socket.initialize(configuration);
        if (socket_setup_error != FT_ERR_SUCCESS)
        {
            if (api_is_configuration_socket_error(socket_setup_error))
                error_code = socket_setup_error;
            else
                error_code = FT_ERR_SOCKET_CONNECT_FAILED;
            api_retry_circuit_record_failure(connection_handle, retry_policy);
            return (FT_FALSE);
        }
        connection_handle.has_socket = FT_TRUE;
        connection_handle.socket_timeout_ms = timeout;
    }
    struct api_connection_return_guard
    {
        api_connection_pool_handle *handle;
        ft_bool success;
        api_connection_return_guard(api_connection_pool_handle &value)
        {
            handle = &value;
            success = FT_FALSE;
            return ;
        }
        ~api_connection_return_guard()
        {
            if (!handle)
                return ;
            if (success)
            {
                api_connection_pool_mark_idle(*handle);
                return ;
            }
            api_connection_pool_evict(*handle);
            return ;
        }
        void set_success(void)
        {
            success = FT_TRUE;
            return ;
        }
    } connection_guard(connection_handle);
    if (!connection_handle.has_socket)
    {
        error_code = FT_ERR_IO;
        return (FT_FALSE);
    }
    ft_bool http2_used_local;

    http2_used_local = FT_FALSE;
#if NETWORKING_HAS_OPENSSL
    ft_bool result;
    result = api_http_execute_plain_http2_streaming(connection_handle, method,
            path, ip_address, payload, headers, timeout, ip_address, port, retry_policy,
            streaming_handler, http2_used_local, error_code);
    if (!result)
    {
        error_code = FT_ERR_SUCCESS;
        result = api_http_execute_plain_streaming(connection_handle, method,
                path, ip_address, payload, headers, timeout, ip_address, port, retry_policy,
                streaming_handler, error_code);
        if (!result)
            return (FT_FALSE);
        http2_used_local = FT_FALSE;
    }
#else
    error_code = FT_ERR_INVALID_OPERATION;
    return (FT_FALSE);
#endif
    connection_guard.set_success();
    if (used_http2)
        *used_http2 = http2_used_local;
    return (FT_TRUE);
}

char *api_request_string(const char *ip_address, uint16_t port,
    const char *method, const char *path, json_group *payload,
    const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (retry_policy)
        retry_policy->require_active();
    if (ft_log_get_api_logging())
    {
        const char *log_ip = "(null)";
        const char *log_method = "(null)";
        const char *log_path = "(null)";
        if (ip_address)
            log_ip = ip_address;
        if (method)
            log_method = method;
        if (path)
            log_path = path;
        ft_log_debug("api_request_string %s:%u %s %s",
            log_ip, port, log_method, log_path);
    }
    const api_transport_hooks *hooks;
    int32_t error_code = FT_ERR_SUCCESS;

    hooks = api_get_transport_hooks();
    if (hooks && hooks->request_string)
    {
        char *hook_result = hooks->request_string(ip_address, port, method, path, payload,
                headers, status, timeout, retry_policy, hooks->user_data);
        if (!hook_result)
            error_code = FT_ERR_IO;
        return (hook_result);
    }
    char *metrics_result_body;
    int32_t metrics_status_storage;
    int32_t *metrics_status_pointer;

    metrics_result_body = ft_nullptr;
    metrics_status_storage = -1;
    if (status)
        metrics_status_pointer = status;
    else
        metrics_status_pointer = &metrics_status_storage;
    api_request_metrics_guard metrics_guard;
    (void)metrics_guard.initialize_for_request(ip_address, port, method, path, headers, payload,
        &metrics_result_body, metrics_status_pointer,
        &error_code);

    api_connection_pool_handle connection_handle;
    ft_bool pooled_connection;
    if (api_request_prepare_connection_handle(connection_handle, error_code) != FT_ERR_SUCCESS)
        return (ft_nullptr);

    pooled_connection = api_connection_pool_acquire(connection_handle, ip_address, port,
            api_connection_security_mode::PLAIN, ft_nullptr);
    if (!pooled_connection)
    {
        api_request_debug_log("request_string: no pooled connection");
        if (!api_retry_circuit_allow(connection_handle, retry_policy,
                error_code))
        {
            api_request_debug_log("request_string: circuit blocked");
            return (ft_nullptr);
        }
        SocketConfig configuration;
        error_code = api_request_initialize_plain_config(configuration, ip_address, port, timeout);
        if (error_code != FT_ERR_SUCCESS)
            return (ft_nullptr);
        const int32_t socket_setup_error = connection_handle.socket.initialize(configuration);
        if (socket_setup_error != FT_ERR_SUCCESS)
        {
            api_request_debug_log("request_string: socket initialize failed");
            if (api_is_configuration_socket_error(socket_setup_error))
                error_code = socket_setup_error;
            else
                error_code = FT_ERR_SOCKET_CONNECT_FAILED;
            api_retry_circuit_record_failure(connection_handle, retry_policy);
            return (ft_nullptr);
        }
        connection_handle.has_socket = FT_TRUE;
        connection_handle.socket_timeout_ms = timeout;
        api_request_debug_log("request_string: socket initialize ok");
    }
    struct api_connection_return_guard
    {
        api_connection_pool_handle *handle;
        ft_bool success;
        api_connection_return_guard(api_connection_pool_handle &value)
        {
            handle = &value;
            success = FT_FALSE;
            return ;
        }
        ~api_connection_return_guard()
        {
            if (!handle)
                return ;
            if (success)
            {
                api_connection_pool_mark_idle(*handle);
                return ;
            }
            api_connection_pool_evict(*handle);
            return ;
        }
        void set_success(void)
        {
            success = FT_TRUE;
            return ;
        }
    } connection_guard(connection_handle);
    if (!connection_handle.has_socket)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    metrics_result_body = api_http_execute_plain(connection_handle, method,
            path, ip_address, payload, headers, status, timeout, ip_address, port,
            retry_policy, error_code);
    if (!metrics_result_body)
    {
        api_request_debug_log("request_string: api_http_execute_plain returned null");
        return (ft_nullptr);
    }
    connection_guard.set_success();
    api_request_debug_log("request_string: success");
    return (metrics_result_body);
}

char *api_request_string_http2(const char *ip_address, uint16_t port,
    const char *method, const char *path, json_group *payload,
    const char *headers, int32_t *status, int32_t timeout, ft_bool *used_http2,
    const api_retry_policy *retry_policy)
{
    if (retry_policy)
        retry_policy->require_active();
    if (used_http2)
        *used_http2 = FT_FALSE;
    if (ft_log_get_api_logging())
    {
        const char *log_ip = "(null)";
        const char *log_method = "(null)";
        const char *log_path = "(null)";
        if (ip_address)
            log_ip = ip_address;
        if (method)
            log_method = method;
        if (path)
            log_path = path;
        ft_log_debug("api_request_string_http2 %s:%u %s %s",
            log_ip, port, log_method, log_path);
    }
    const api_transport_hooks *hooks;
    int32_t error_code = FT_ERR_SUCCESS;

    hooks = api_get_transport_hooks();
    if (hooks && hooks->request_string_http2)
    {
        char *hook_result = hooks->request_string_http2(ip_address, port, method, path,
                payload, headers, status, timeout, used_http2, retry_policy,
                hooks->user_data);
        if (!hook_result)
            error_code = FT_ERR_IO;
        return (hook_result);
    }
    char *metrics_result_body;
    int32_t metrics_status_storage;
    int32_t *metrics_status_pointer;

    metrics_result_body = ft_nullptr;
    metrics_status_storage = -1;
    if (status)
        metrics_status_pointer = status;
    else
        metrics_status_pointer = &metrics_status_storage;
    api_request_metrics_guard metrics_guard;
    (void)metrics_guard.initialize_for_request(ip_address, port, method, path, headers, payload,
        &metrics_result_body, metrics_status_pointer,
        &error_code);

    api_connection_pool_handle connection_handle;
    ft_bool pooled_connection;
    ft_bool downgrade_due_to_connect_failure;
    if (api_request_prepare_connection_handle(connection_handle, error_code) != FT_ERR_SUCCESS)
        return (ft_nullptr);

    downgrade_due_to_connect_failure = FT_FALSE;
    pooled_connection = api_connection_pool_acquire(connection_handle, ip_address, port,
            api_connection_security_mode::PLAIN, ft_nullptr);
    if (!pooled_connection)
    {
        if (!api_retry_circuit_allow(connection_handle, retry_policy,
                error_code))
            return (ft_nullptr);
        SocketConfig configuration;
        error_code = api_request_initialize_plain_config(configuration, ip_address, port, timeout);
        if (error_code != FT_ERR_SUCCESS)
            return (ft_nullptr);
        const int32_t socket_setup_error = connection_handle.socket.initialize(configuration);
        if (socket_setup_error != FT_ERR_SUCCESS)
        {
            if (api_is_configuration_socket_error(socket_setup_error))
                error_code = socket_setup_error;
            else
            {
                error_code = FT_ERR_SOCKET_CONNECT_FAILED;
                downgrade_due_to_connect_failure = FT_TRUE;
            }
            api_retry_circuit_record_failure(connection_handle, retry_policy);
            if (!downgrade_due_to_connect_failure)
                return (ft_nullptr);
        }
        if (!downgrade_due_to_connect_failure)
        {
            connection_handle.has_socket = FT_TRUE;
            connection_handle.socket_timeout_ms = timeout;
        }
    }
    struct api_connection_return_guard
    {
        api_connection_pool_handle *handle;
        ft_bool success;
        api_connection_return_guard(api_connection_pool_handle &value)
        {
            handle = &value;
            success = FT_FALSE;
            return ;
        }
        ~api_connection_return_guard()
        {
            if (!handle)
                return ;
            if (success)
            {
                api_connection_pool_mark_idle(*handle);
                return ;
            }
            api_connection_pool_evict(*handle);
            return ;
        }
        void set_success(void)
        {
            success = FT_TRUE;
            return ;
        }
    } connection_guard(connection_handle);
    if (downgrade_due_to_connect_failure)
    {
#ifdef LIBFT_TEST_BUILD
        if (g_api_request_wait_hook)
        {
            ft_bool wait_ready;

            wait_ready = g_api_request_wait_hook();
            if (!wait_ready)
                return (ft_nullptr);
        }
#endif
#if NETWORKING_HAS_OPENSSL
        int32_t attempt_index;
        int32_t current_delay;

        const api_retry_attempt_settings retry_settings = api_retry_get_attempt_settings(retry_policy);
        const int32_t max_attempts = retry_settings.max_attempts;
        current_delay = retry_settings.initial_delay;
        attempt_index = 0;
        while (attempt_index < max_attempts)
        {
            ft_bool socket_ready;
            ft_bool should_retry;

            if (!api_retry_circuit_allow(connection_handle, retry_policy,
                    error_code))
                return (ft_nullptr);
            error_code = FT_ERR_SUCCESS;
            socket_ready = api_http_prepare_plain_socket(connection_handle, ip_address,
                    port, timeout, error_code);
            if (socket_ready)
            {
                metrics_result_body = api_http_execute_plain(connection_handle,
                        method, path, ip_address, payload, headers, status, timeout,
                        ip_address, port, retry_policy, error_code);
                if (metrics_result_body)
                {
                    connection_guard.set_success();
                    if (used_http2)
                        *used_http2 = FT_FALSE;
                    return (metrics_result_body);
                }
            }
            should_retry = api_http_should_retry_plain(error_code);
            if (!should_retry)
                return (ft_nullptr);
            api_retry_circuit_record_failure(connection_handle, retry_policy);
            api_connection_pool_evict(connection_handle);
            attempt_index = attempt_index + 1;
            if (attempt_index >= max_attempts)
                break ;
            if (current_delay > 0)
                current_delay = api_retry_wait_and_advance(current_delay, retry_settings);
        }
#else
        error_code = FT_ERR_INVALID_OPERATION;
        if (used_http2)
            *used_http2 = FT_FALSE;
        return (ft_nullptr);
#endif
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        if (used_http2)
            *used_http2 = FT_FALSE;
        return (ft_nullptr);
    }
    if (!connection_handle.has_socket)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    ft_bool http2_used_local;

    http2_used_local = FT_FALSE;
#if NETWORKING_HAS_OPENSSL
    metrics_result_body = api_http_execute_plain_http2(connection_handle,
            method, path, ip_address, payload, headers, status, timeout, ip_address, port,
            retry_policy, http2_used_local, error_code);
    if (!metrics_result_body)
    {
        ft_bool fallback_socket_alive;
        int32_t previous_error_code;

        fallback_socket_alive = FT_FALSE;
        if (connection_handle.has_socket)
            fallback_socket_alive = api_http_plain_socket_is_alive(connection_handle);
        if (!fallback_socket_alive)
        {
            connection_handle.socket.close_socket();
            connection_handle.has_socket = FT_FALSE;
            connection_handle.from_pool = FT_FALSE;
            connection_handle.socket_timeout_ms = 0;
        }
        connection_handle.should_store = pooled_connection;
        connection_handle.negotiated_http2 = FT_FALSE;
#if NETWORKING_HAS_OPENSSL
        connection_handle.tls_session = ft_nullptr;
        connection_handle.tls_context = ft_nullptr;
#endif
        previous_error_code = error_code;
        error_code = FT_ERR_SUCCESS;
        metrics_result_body = api_http_execute_plain(connection_handle, method,
                path, ip_address, payload, headers, status, timeout, ip_address, port,
                retry_policy, error_code);
        if (!metrics_result_body)
        {
            if (previous_error_code != FT_ERR_SUCCESS
                && previous_error_code != FT_ERR_SOCKET_CONNECT_FAILED
                && error_code == FT_ERR_SOCKET_CONNECT_FAILED)
            {
                error_code = previous_error_code;
            }
            return (ft_nullptr);
        }
        http2_used_local = FT_FALSE;
    }
#else
    error_code = FT_ERR_INVALID_OPERATION;
    return (ft_nullptr);
#endif
    connection_guard.set_success();
    if (used_http2)
        *used_http2 = http2_used_local;
    return (metrics_result_body);
}

json_group *api_request_json(const char *ip_address, uint16_t port,
    const char *method, const char *path, json_group *payload,
    const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    int32_t error_code = FT_ERR_SUCCESS;
    char *body = api_request_string(ip_address, port, method, path, payload,
            headers, status, timeout, retry_policy);
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

json_group *api_request_json_http2(const char *ip_address, uint16_t port,
    const char *method, const char *path, json_group *payload,
    const char *headers, int32_t *status, int32_t timeout, ft_bool *used_http2,
    const api_retry_policy *retry_policy)
{
    ft_bool http2_used_local;
    char *body;

    http2_used_local = FT_FALSE;
    int32_t error_code = FT_ERR_SUCCESS;
    body = api_request_string_http2(ip_address, port, method, path, payload,
            headers, status, timeout, &http2_used_local, retry_policy);
    if (used_http2)
        *used_http2 = http2_used_local;
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

static ft_bool api_request_resolve_host(const char *host, uint16_t port,
    char (&ip_buffer)[INET6_ADDRSTRLEN]) noexcept
{
    char port_string[6];
    api_http_format_service_port(port_string, port);
    networking_resolved_address address;
    return (networking_dns_resolve_first(host, port_string, AF_UNSPEC, SOCK_STREAM, 0, 0, address)
        && networking_resolved_address_to_string(address, ip_buffer, sizeof(ip_buffer)));
}

ft_bool api_request_stream_host(const char *host, uint16_t port,
    const char *method, const char *path,
    const api_streaming_handler *streaming_handler, json_group *payload,
    const char *headers, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (streaming_handler)
        streaming_handler->require_active();
    if (retry_policy)
        retry_policy->require_active();
    if (!host || !method || !path || !streaming_handler)
        return (FT_FALSE);
    const api_transport_hooks *hooks;

    hooks = api_get_transport_hooks();
    if (hooks && hooks->request_stream_host)
    {
        return (hooks->request_stream_host(host, port, method, path,
                streaming_handler, payload, headers, timeout, retry_policy,
                hooks->user_data));
    }
    char ip_buffer[INET6_ADDRSTRLEN];
    if (!api_request_resolve_host(host, port, ip_buffer))
        return (FT_FALSE);
    return (api_request_stream(ip_buffer, port, method, path,
        streaming_handler, payload, headers, timeout, retry_policy));
}

char *api_request_string_host(const char *host, uint16_t port,
    const char *method, const char *path, json_group *payload,
    const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (retry_policy)
        retry_policy->require_active();
    if (!host || !method || !path)
        return (ft_nullptr);
    const api_transport_hooks *hooks;

    hooks = api_get_transport_hooks();
    if (hooks && hooks->request_string_host)
    {
        char *hook_result = hooks->request_string_host(host, port, method,
                path, payload, headers, status, timeout, retry_policy,
                hooks->user_data);
        return (hook_result);
    }
    char ip_buffer[INET6_ADDRSTRLEN];
    if (!api_request_resolve_host(host, port, ip_buffer))
        return (ft_nullptr);
    char *result = api_request_string(ip_buffer, port, method, path, payload,
            headers, status, timeout, retry_policy);
    return (result);
}

json_group *api_request_json_host(const char *host, uint16_t port,
    const char *method, const char *path, json_group *payload,
    const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    int32_t error_code = FT_ERR_SUCCESS;
    char *body = api_request_string_host(host, port, method, path, payload,
            headers, status, timeout, retry_policy);
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

char *api_request_string_bearer(const char *ip_address, uint16_t port,
    const char *method, const char *path, const char *token,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (!token)
        return (api_request_string(ip_address, port, method, path, payload,
                                   headers, status, timeout, retry_policy));
    ft_string header_string;
    if (api_http_build_authorization_headers(header_string, headers,
            api_http_authorization_scheme::BEARER, token) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (api_request_string(ip_address, port, method, path, payload,
                               header_string.c_str(), status, timeout,
                               retry_policy));
}

json_group *api_request_json_bearer(const char *ip_address, uint16_t port,
    const char *method, const char *path, const char *token,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    int32_t error_code = FT_ERR_SUCCESS;
    char *body = api_request_string_bearer(ip_address, port, method, path, token,
            payload, headers, status, timeout, retry_policy);
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

char *api_request_string_basic(const char *ip_address, uint16_t port,
    const char *method, const char *path, const char *credentials,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (!credentials)
        return (api_request_string(ip_address, port, method, path, payload,
                                   headers, status, timeout, retry_policy));
    ft_string header_string;
    if (api_http_build_authorization_headers(header_string, headers,
            api_http_authorization_scheme::BASIC, credentials) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (api_request_string(ip_address, port, method, path, payload,
                               header_string.c_str(), status, timeout,
                               retry_policy));
}

json_group *api_request_json_basic(const char *ip_address, uint16_t port,
    const char *method, const char *path, const char *credentials,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    int32_t error_code = FT_ERR_SUCCESS;
    char *body = api_request_string_basic(ip_address, port, method, path, credentials,
            payload, headers, status, timeout, retry_policy);
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

char *api_request_string_host_bearer(const char *host, uint16_t port,
    const char *method, const char *path, const char *token,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (!token)
        return (api_request_string_host(host, port, method, path, payload,
                                        headers, status, timeout,
                                        retry_policy));
    ft_string header_string;
    if (api_http_build_authorization_headers(header_string, headers,
            api_http_authorization_scheme::BEARER, token) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (api_request_string_host(host, port, method, path, payload,
                                   header_string.c_str(), status, timeout,
                                   retry_policy));
}

json_group *api_request_json_host_bearer(const char *host, uint16_t port,
    const char *method, const char *path, const char *token,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    int32_t error_code = FT_ERR_SUCCESS;
    char *body = api_request_string_host_bearer(host, port, method, path, token,
            payload, headers, status, timeout, retry_policy);
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

char *api_request_string_host_basic(const char *host, uint16_t port,
    const char *method, const char *path, const char *credentials,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (!credentials)
        return (api_request_string_host(host, port, method, path, payload,
                                        headers, status, timeout,
                                        retry_policy));
    ft_string header_string;
    if (api_http_build_authorization_headers(header_string, headers,
            api_http_authorization_scheme::BASIC, credentials) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    return (api_request_string_host(host, port, method, path, payload,
                                   header_string.c_str(), status, timeout,
                                   retry_policy));
}

json_group *api_request_json_host_basic(const char *host, uint16_t port,
    const char *method, const char *path, const char *credentials,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    int32_t error_code = FT_ERR_SUCCESS;
    char *body = api_request_string_host_basic(host, port, method, path,
            credentials, payload, headers, status, timeout,
            retry_policy);
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

struct api_request_url_parts
{
    const char *host;
    ft_size_t host_length;
    const char *path;
    ft_size_t scheme_length;
    const char *port_text;
};

static int32_t api_request_split_url(const char *url, api_request_url_parts &parts) noexcept
{
    if (url == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const char *scheme_end = ft_strstr(url, "://");
    if (scheme_end == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);

    const char *authority_start = scheme_end + 3;
    const char *authority_end = authority_start;
    const char *port_delimiter = ft_nullptr;
    while (*authority_end != '\0' && *authority_end != '/')
    {
        if (*authority_end == ':' && port_delimiter == ft_nullptr)
            port_delimiter = authority_end;
        ++authority_end;
    }
    const char *host_end = authority_end;
    if (port_delimiter != ft_nullptr)
        host_end = port_delimiter;
    parts.host = authority_start;
    parts.host_length = static_cast<ft_size_t>(host_end - authority_start);
    parts.path = "/";
    if (*authority_end == '/')
        parts.path = authority_end;
    parts.scheme_length = static_cast<ft_size_t>(scheme_end - url);
    parts.port_text = port_delimiter;
    return (FT_ERR_SUCCESS);
}

static void api_request_url_protocol(const char *url,
    const api_request_url_parts &parts, uint16_t &port, ft_bool &tls) noexcept
{
    constexpr char HTTPS_SCHEME[] = "https";
    tls = (parts.scheme_length == sizeof(HTTPS_SCHEME) - 1U
        && ft_memcmp(url, HTTPS_SCHEME, sizeof(HTTPS_SCHEME) - 1U) == 0);
    port = 80U;
    if (tls)
        port = 443U;
    if (parts.port_text != ft_nullptr)
        port = static_cast<uint16_t>(ft_atoi(parts.port_text + 1));
    return ;
}

int32_t api_request_parse_url(const char *url, ft_string &host, const char *&path,
    uint16_t &port, ft_bool &tls)
{
    api_request_url_parts parts;
    const int32_t split_error = api_request_split_url(url, parts);
    if (split_error != FT_ERR_SUCCESS)
        return (split_error);
    const int32_t assign_error = host.assign(parts.host, parts.host_length);
    if (assign_error != FT_ERR_SUCCESS)
        return (assign_error);
    api_request_url_protocol(url, parts, port, tls);
    path = parts.path;
    return (FT_ERR_SUCCESS);
}

char *api_request_string_url(const char *url, const char *method,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    if (ft_log_get_api_logging())
    {
        const char *log_url = "(null)";
        const char *log_method = "(null)";
        if (url)
            log_url = url;
        if (method)
            log_method = method;
        ft_log_debug("api_request_string_url %s %s",
            log_url, log_method);
    }
    int32_t error_code = FT_ERR_SUCCESS;
    if (!method)
    {
        error_code = FT_ERR_INVALID_ARGUMENT;
        return (ft_nullptr);
    }
    api_request_url_parts parts;
    if (api_request_split_url(url, parts) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    char local_host[128];
    ft_string long_host;
    const char *host;
    if (parts.host_length < sizeof(local_host))
    {
        ft_memcpy(local_host, parts.host, parts.host_length);
        local_host[parts.host_length] = '\0';
        host = local_host;
    }
    else
    {
        if (long_host.initialize() != FT_ERR_SUCCESS
            || long_host.assign(parts.host, parts.host_length) != FT_ERR_SUCCESS)
            return (ft_nullptr);
        host = long_host.c_str();
    }
    ft_bool tls;
    uint16_t port;
    api_request_url_protocol(url, parts, port, tls);
    char *result;
    if (tls)
    {
#if NETWORKING_HAS_OPENSSL
        result = api_request_string_tls(host, port, method,
                parts.path, payload, headers, status, timeout,
                retry_policy);
#else
        error_code = FT_ERR_INVALID_OPERATION;
        return (ft_nullptr);
#endif
    }
    else
        result = api_request_string_host(host, port, method,
                parts.path, payload, headers, status, timeout,
                retry_policy);
    if (!result)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}

json_group *api_request_json_url(const char *url, const char *method,
    json_group *payload, const char *headers, int32_t *status, int32_t timeout,
    const api_retry_policy *retry_policy)
{
    int32_t error_code = FT_ERR_SUCCESS;
    char *body = api_request_string_url(url, method, payload,
            headers, status, timeout, retry_policy);
    if (!body)
    {
        error_code = FT_ERR_IO;
        if (error_code == FT_ERR_SUCCESS)
            error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    json_group *result = json_read_from_string(body);
    cma_free(body);
    if (!result)
    {
        error_code = FT_ERR_IO;
        return (ft_nullptr);
    }
    error_code = FT_ERR_SUCCESS;
    return (result);
}
