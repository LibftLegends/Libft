#include "promise.hpp"
#include "../Networking/openssl_support.hpp"
#include "../CMA/CMA.hpp"
#include "../Errno/errno.hpp"

api_promise::api_promise() noexcept
    : ft_promise<json_group *>(defer_initialization{})
{
    return ;
}

api_promise::~api_promise() noexcept
{
    return ;
}

ft_bool api_promise::request(const char *ip_address, uint16_t port,
                          const char *method, const char *path,
                          json_group *payload,
                          const char *headers, int32_t *status,
                          int32_t timeout)
{
    this->require_pending_owner("api_promise::request");
    json_group *response_body = api_request_json(ip_address, port, method, path, payload,
                                        headers, status, timeout);
    if (!response_body)
        return (FT_FALSE);
    if (this->try_set_value(response_body) == FT_ERR_SUCCESS)
        return (FT_TRUE);
    json_free_groups(response_body);
    return (FT_FALSE);
}

api_string_promise::api_string_promise() noexcept
    : ft_promise<char *>(defer_initialization{})
{
    return ;
}

api_string_promise::~api_string_promise() noexcept
{
    return ;
}

ft_bool api_string_promise::request(const char *ip_address, uint16_t port,
                                 const char *method, const char *path,
                                 json_group *payload,
                                 const char *headers, int32_t *status,
                                 int32_t timeout)
{
    this->require_pending_owner("api_string_promise::request");
    char *response_body = api_request_string(ip_address, port, method, path, payload,
                                    headers, status, timeout);
    if (!response_body)
        return (FT_FALSE);
    if (this->try_set_value(response_body) == FT_ERR_SUCCESS)
        return (FT_TRUE);
    cma_free(response_body);
    return (FT_FALSE);
}

api_tls_promise::api_tls_promise() noexcept
    : ft_promise<json_group *>(defer_initialization{})
{
    return ;
}

api_tls_promise::~api_tls_promise() noexcept
{
    return ;
}

ft_bool api_tls_promise::request(const char *host, uint16_t port,
                              const char *method, const char *path,
                              json_group *payload,
                              const char *headers, int32_t *status,
                              int32_t timeout)
{
    this->require_pending_owner("api_tls_promise::request");
#if NETWORKING_HAS_OPENSSL
    json_group *response_body = api_request_json_tls(host, port, method, path, payload,
                                            headers, status, timeout);
    if (!response_body)
        return (FT_FALSE);
    if (this->try_set_value(response_body) == FT_ERR_SUCCESS)
        return (FT_TRUE);
    json_free_groups(response_body);
    return (FT_FALSE);
#else
    (void)host;
    (void)port;
    (void)method;
    (void)path;
    (void)payload;
    (void)headers;
    (void)status;
    (void)timeout;
    return (FT_FALSE);
#endif
}

api_tls_string_promise::api_tls_string_promise() noexcept
    : ft_promise<char *>(defer_initialization{})
{
    return ;
}

api_tls_string_promise::~api_tls_string_promise() noexcept
{
    return ;
}

ft_bool api_tls_string_promise::request(const char *host, uint16_t port,
                                     const char *method, const char *path,
                                     json_group *payload,
                                     const char *headers, int32_t *status,
                                     int32_t timeout)
{
    this->require_pending_owner("api_tls_string_promise::request");
#if NETWORKING_HAS_OPENSSL
    char *response_body = api_request_string_tls(host, port, method, path, payload,
                                        headers, status, timeout);
    if (!response_body)
        return (FT_FALSE);
    if (this->try_set_value(response_body) == FT_ERR_SUCCESS)
        return (FT_TRUE);
    cma_free(response_body);
    return (FT_FALSE);
#else
    (void)host;
    (void)port;
    (void)method;
    (void)path;
    (void)payload;
    (void)headers;
    (void)status;
    (void)timeout;
    return (FT_FALSE);
#endif
}
