#ifndef API_REQUEST_ASYNC_INTERNAL_HPP
#define API_REQUEST_ASYNC_INTERNAL_HPP

#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif
#include "api.hpp"

struct api_async_request
{
    const char *host;
    uint16_t port;
    const char *method;
    const char *path;
    json_group *payload;
    const char *headers;
    int32_t timeout;
    api_callback callback;
    void *user_data;
};

// A started worker owns the request record and its text. Payload remains borrowed.
ft_bool api_async_submit(void (*worker)(api_async_request *),
    const char *host, uint16_t port, const char *method, const char *path,
    api_callback callback, void *user_data, json_group *payload,
    const char *headers, int32_t timeout);

#endif
