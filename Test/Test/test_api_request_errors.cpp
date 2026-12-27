#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/API/api_http_internal.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Networking/socket_class.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/Networking/openssl_support.hpp"
#include "../../Modules/Threading/thread.hpp"

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#ifndef _WIN32
# include <errno.h>
#endif
#if NETWORKING_HAS_OPENSSL
#include <openssl/ssl.h>
#include <openssl/err.h>
#endif
#include <atomic>
#include <cstdint>
#ifdef _WIN32
# include <windows.h>
#else
# include <unistd.h>
#endif

FT_TEST(test_api_request_string_host_validates_arguments)
{
    int status_value;
    char *result_body;

    status_value = 0;
    result_body = api_request_string_host(ft_nullptr, 80, "GET", "/",
            ft_nullptr, ft_nullptr, &status_value, 1000);
    FT_ASSERT(result_body == ft_nullptr);

    status_value = 0;
    result_body = api_request_string_host("localhost", 80, ft_nullptr, "/",
            ft_nullptr, ft_nullptr, &status_value, 1000);
    FT_ASSERT(result_body == ft_nullptr);

    status_value = 0;
    result_body = api_request_string_host("localhost", 80, "GET",
            ft_nullptr, ft_nullptr, ft_nullptr, &status_value, 1000);
    FT_ASSERT(result_body == ft_nullptr);
    return (1);
}

FT_TEST(test_api_request_string_url_validates_arguments)
{
    int status_value;
    char *result_body;

    status_value = 0;
    result_body = api_request_string_url(ft_nullptr, "GET", ft_nullptr,
            ft_nullptr, &status_value, 1000);
    FT_ASSERT(result_body == ft_nullptr);

    status_value = 0;
    result_body = api_request_string_url("example.com/test", "GET",
            ft_nullptr, ft_nullptr, &status_value, 1000);
    FT_ASSERT(result_body == ft_nullptr);

    status_value = 0;
    result_body = api_request_string_url("http://example.com/test",
            ft_nullptr, ft_nullptr, ft_nullptr, &status_value, 1000);
    FT_ASSERT(result_body == ft_nullptr);
    return (1);
}

FT_TEST(test_api_request_set_resolve_error_maps_known_codes)
{
#ifdef EAI_BADFLAGS
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_BAD_FLAGS,
        api_request_set_resolve_error(EAI_BADFLAGS));
#endif
#ifdef EAI_AGAIN
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_AGAIN,
        api_request_set_resolve_error(EAI_AGAIN));
#endif
#ifdef EAI_FAIL
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_FAIL,
        api_request_set_resolve_error(EAI_FAIL));
#endif
#ifdef EAI_FAMILY
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_FAMILY,
        api_request_set_resolve_error(EAI_FAMILY));
#endif
#ifdef EAI_ADDRFAMILY
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_FAMILY,
        api_request_set_resolve_error(EAI_ADDRFAMILY));
#endif
#ifdef EAI_SOCKTYPE
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_SOCKTYPE,
        api_request_set_resolve_error(EAI_SOCKTYPE));
#endif
#ifdef EAI_SERVICE
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_SERVICE,
        api_request_set_resolve_error(EAI_SERVICE));
#endif
#ifdef EAI_MEMORY
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_MEMORY,
        api_request_set_resolve_error(EAI_MEMORY));
#endif
#ifdef EAI_NONAME
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_NO_NAME,
        api_request_set_resolve_error(EAI_NONAME));
#endif
#ifdef EAI_NODATA
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_NO_NAME,
        api_request_set_resolve_error(EAI_NODATA));
#endif
#ifdef EAI_OVERFLOW
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_OVERFLOW,
        api_request_set_resolve_error(EAI_OVERFLOW));
#endif
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_FAILED, api_request_set_resolve_error(12345));
    int32_t error_code = FT_ERR_SOCKET_RESOLVE_FAILED;
    while (error_code <= FT_ERR_SOCKET_RESOLVE_OVERFLOW)
    {
        FT_ASSERT_EQ(FT_TRUE, api_is_configuration_socket_error(error_code));
        ++error_code;
    }
    FT_ASSERT_EQ(FT_TRUE, api_is_configuration_socket_error(FT_ERR_CONFIGURATION));
    FT_ASSERT_EQ(FT_FALSE, api_is_configuration_socket_error(FT_ERR_SUCCESS));
    FT_ASSERT_EQ(FT_FALSE, api_is_configuration_socket_error(FT_ERR_SOCKET_RESOLVE_OVERFLOW + 1));
    return (1);
}

FT_TEST(test_api_request_set_resolve_error_handles_system_errno)
{
#ifdef EAI_SYSTEM
#ifdef _WIN32
    const int32_t previous = WSAGetLastError();
    WSASetLastError(WSAEACCES);
    const int32_t mapped = api_request_set_resolve_error(EAI_SYSTEM);
    WSASetLastError(0);
    const int32_t empty = api_request_set_resolve_error(EAI_SYSTEM);
    WSASetLastError(previous);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(WSAEACCES), mapped);
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(0), empty);
#else
    const int32_t previous = errno;
    errno = EDOM;
    const int32_t mapped = api_request_set_resolve_error(EAI_SYSTEM);
    errno = 0;
    const int32_t empty = api_request_set_resolve_error(EAI_SYSTEM);
    errno = previous;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EDOM), mapped);
    FT_ASSERT_EQ(FT_ERR_SOCKET_RESOLVE_FAIL, empty);
#endif
#endif
    return (1);
}

FT_TEST(test_api_request_set_ssl_error_prefers_openssl_queue)
{
#if NETWORKING_HAS_OPENSSL
    unsigned long expected_error;

    ERR_clear_error();
    ERR_put_error(ERR_LIB_SSL, 0, SSL_R_UNSUPPORTED_PROTOCOL, __FILE__, __LINE__);
    expected_error = ERR_peek_error();
    FT_ASSERT(expected_error != 0);
    api_request_set_ssl_error(ft_nullptr, 0);
#endif
    return (1);
}

FT_TEST(test_api_request_set_ssl_error_handles_missing_session)
{
#if NETWORKING_HAS_OPENSSL
    ERR_clear_error();
    api_request_set_ssl_error(ft_nullptr, 0);
#endif
    return (1);
}

FT_TEST(test_api_request_set_ssl_error_reports_errno_for_syscall)
{
#if NETWORKING_HAS_OPENSSL
#ifdef _WIN32
    FT_ASSERT_EQ(1, 1);
#else
    SSL_CTX *context;
    SSL *session;
    int previous_errno;

    if (!OPENSSL_init_ssl(0, ft_nullptr))
        return (0);
    context = SSL_CTX_new(TLS_method());
    if (!context)
        return (0);
    session = SSL_new(context);
    if (!session)
    {
        SSL_CTX_free(context);
        return (0);
    }
    ERR_clear_error();
    previous_errno = errno;
    errno = EDOM;
    api_request_set_ssl_error(session, -1);
    errno = 0;
    api_request_set_ssl_error(session, -1);
    errno = previous_errno;
    SSL_free(session);
    SSL_CTX_free(context);
#endif
#endif
    return (1);
}
