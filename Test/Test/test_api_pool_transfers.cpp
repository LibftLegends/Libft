#include "test_parser_dom_fixture.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/API/api_internal.hpp"
#include "../../Modules/API/api_http_internal.hpp"
#include "../../Modules/Networking/networking.hpp"
#if NETWORKING_HAS_OPENSSL
# include <openssl/ssl.h>
#endif

namespace
{
struct live_pool_endpoint
{
    ft_socket listener;
    uint16_t port = 0;

    int32_t open(api_connection_pool_handle &handle)
    {
        SocketConfig configuration;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, configuration.initialize());
        configuration._type = SocketType::SERVER;
        configuration._port = 0U;
        ft_strlcpy(configuration._ip, "127.0.0.1", sizeof(configuration._ip));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, listener.initialize(configuration));
        sockaddr_in address{};
        socklen_t length = sizeof(address);
        FT_ASSERT_EQ(0, getsockname(listener.get_file_descriptor(),
            reinterpret_cast<sockaddr *>(&address), &length));
        port = ntohs(address.sin_port);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, handle.initialize());
        int32_t error = FT_ERR_SUCCESS;
        FT_ASSERT(api_http_prepare_plain_socket(handle, "127.0.0.1", port, 1000, error));
        FT_ASSERT(handle.has_socket);
        handle.should_store = FT_TRUE;
        return (1);
    }
};

ft_bool pool_descriptor_open(int32_t descriptor)
{
    int32_t error = 0;
    socklen_t length = sizeof(error);
    return (getsockopt(descriptor, SOL_SOCKET, SO_ERROR,
        reinterpret_cast<char *>(&error), &length) == 0);
}
}

// API-POOL-L08
FT_TEST(test_api_pool_copy_destroyed_to_fresh)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L09
FT_TEST(test_api_pool_copy_destroyed_to_destroyed)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L10
FT_TEST(test_api_pool_copy_destroyed_to_live)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    live_pool_endpoint prior;
    FT_ASSERT_EQ(1, prior.open(destination));
    const int32_t replaced = destination.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT(!pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L11
FT_TEST(test_api_pool_rvalue_destroyed_to_fresh)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L12
FT_TEST(test_api_pool_rvalue_destroyed_to_destroyed)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L13
FT_TEST(test_api_pool_rvalue_destroyed_to_live)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    live_pool_endpoint prior;
    FT_ASSERT_EQ(1, prior.open(destination));
    const int32_t replaced = destination.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT(!pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L14
FT_TEST(test_api_pool_move_destroyed_to_fresh)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L15
FT_TEST(test_api_pool_move_destroyed_to_destroyed)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L16
FT_TEST(test_api_pool_move_destroyed_to_live)
{
    api_connection_pool_handle source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_connection_pool_handle destination;
    live_pool_endpoint prior;
    FT_ASSERT_EQ(1, prior.open(destination));
    const int32_t replaced = destination.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT(!pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(!destination.has_socket);
    return (1);
}

// API-POOL-L17
FT_TEST(test_api_pool_copy_live_to_self)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.key == "original");
    FT_ASSERT(source.has_socket && source.should_store);
    FT_ASSERT_EQ(descriptor, source.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(source.tls_session == session && source.tls_context == context);
    FT_ASSERT(source.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L18
FT_TEST(test_api_pool_rvalue_live_to_self)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.key == "original");
    FT_ASSERT(source.has_socket && source.should_store);
    FT_ASSERT_EQ(descriptor, source.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(source.tls_session == session && source.tls_context == context);
    FT_ASSERT(source.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L21
FT_TEST(test_api_pool_copy_live_to_destroyed)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT(!destination.has_socket && destination.should_store);
    FT_ASSERT(destination.key == "original");
    FT_ASSERT(destination.security_mode == source.security_mode);
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(!destination.tls_session && !destination.tls_context);
    #endif
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.key == "original");
    FT_ASSERT(source.has_socket && source.should_store);
    FT_ASSERT_EQ(descriptor, source.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(source.tls_session == session && source.tls_context == context);
    FT_ASSERT(source.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L22
FT_TEST(test_api_pool_copy_live_to_live)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    api_connection_pool_handle destination;
    live_pool_endpoint prior;
    FT_ASSERT_EQ(1, prior.open(destination));
    const int32_t replaced = destination.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT(!pool_descriptor_open(replaced));
    FT_ASSERT(!destination.has_socket && destination.should_store);
    FT_ASSERT(destination.key == "original");
    FT_ASSERT(destination.security_mode == source.security_mode);
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(!destination.tls_session && !destination.tls_context);
    #endif
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.key == "original");
    FT_ASSERT(source.has_socket && source.should_store);
    FT_ASSERT_EQ(descriptor, source.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(source.tls_session == session && source.tls_context == context);
    FT_ASSERT(source.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L23
FT_TEST(test_api_pool_rvalue_live_to_fresh)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source.has_socket && !source.should_store);
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(!source.tls_session && !source.tls_context);
    #endif
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT(destination.key == "original");
    FT_ASSERT(destination.has_socket && destination.should_store);
    FT_ASSERT_EQ(descriptor, destination.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(destination.tls_session == session && destination.tls_context == context);
    FT_ASSERT(destination.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L24
FT_TEST(test_api_pool_rvalue_live_to_destroyed)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source.has_socket && !source.should_store);
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(!source.tls_session && !source.tls_context);
    #endif
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT(destination.key == "original");
    FT_ASSERT(destination.has_socket && destination.should_store);
    FT_ASSERT_EQ(descriptor, destination.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(destination.tls_session == session && destination.tls_context == context);
    FT_ASSERT(destination.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L25
FT_TEST(test_api_pool_rvalue_live_to_live)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    api_connection_pool_handle destination;
    live_pool_endpoint prior;
    FT_ASSERT_EQ(1, prior.open(destination));
    const int32_t replaced = destination.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT(!pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source.has_socket && !source.should_store);
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(!source.tls_session && !source.tls_context);
    #endif
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT(destination.key == "original");
    FT_ASSERT(destination.has_socket && destination.should_store);
    FT_ASSERT_EQ(descriptor, destination.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(destination.tls_session == session && destination.tls_context == context);
    FT_ASSERT(destination.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L27
FT_TEST(test_api_pool_move_live_to_destroyed)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    api_connection_pool_handle destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source.has_socket && !source.should_store);
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(!source.tls_session && !source.tls_context);
    #endif
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT(destination.key == "original");
    FT_ASSERT(destination.has_socket && destination.should_store);
    FT_ASSERT_EQ(descriptor, destination.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(destination.tls_session == session && destination.tls_context == context);
    FT_ASSERT(destination.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

// API-POOL-L28
FT_TEST(test_api_pool_move_live_to_live)
{
    api_connection_pool_handle source;
    live_pool_endpoint original;
    FT_ASSERT_EQ(1, original.open(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.assign("original", 8));
    const int32_t descriptor = source.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    source.tls_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(source.tls_context != ft_nullptr);
    source.tls_session = SSL_new(source.tls_context);
    FT_ASSERT(source.tls_session != ft_nullptr);
    FT_ASSERT(api_connection_pool_track_tls_session(source.tls_session));
    source.security_mode = api_connection_security_mode::TLS;
    SSL *session = source.tls_session;
    SSL_CTX *context = source.tls_context;
    #endif
    api_connection_pool_handle destination;
    live_pool_endpoint prior;
    FT_ASSERT_EQ(1, prior.open(destination));
    const int32_t replaced = destination.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT(!pool_descriptor_open(replaced));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source.has_socket && !source.should_store);
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(!source.tls_session && !source.tls_context);
    #endif
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT(destination.key == "original");
    FT_ASSERT(destination.has_socket && destination.should_store);
    FT_ASSERT_EQ(descriptor, destination.socket.get_file_descriptor());
    FT_ASSERT(pool_descriptor_open(descriptor));
    #if NETWORKING_HAS_OPENSSL
    FT_ASSERT(destination.tls_session == session && destination.tls_context == context);
    FT_ASSERT(destination.security_mode == api_connection_security_mode::TLS);
    #endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT(!pool_descriptor_open(descriptor));
    return (1);
}

extern thread_local ft_bool (*api_pool_test_before_allocation)(ft_bool);

namespace
{
struct pool_idle_settings
{
    const ft_bool enabled = api_connection_pool_is_enabled();
    const ft_size_t limit = api_connection_pool_get_max_idle();

    pool_idle_settings()
    {
        api_connection_pool_set_enabled(FT_TRUE);
        api_connection_pool_set_max_idle(4);
    }

    ~pool_idle_settings()
    {
        api_connection_pool_set_max_idle(limit);
        api_connection_pool_set_enabled(enabled);
    }
};
}

// API-POOL-A01
FT_TEST(test_api_idle_denied_entry)
{
    pool_idle_settings settings;
    live_pool_endpoint endpoint;
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(1, endpoint.open(handle));
    const int32_t descriptor = handle.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    FT_ASSERT(handle.key.size() > 0);
    static thread_local uint32_t stages;
    stages = 0;
    const auto prior = api_pool_test_before_allocation;
    api_pool_test_before_allocation = [](ft_bool key) -> ft_bool
    {
        stages += 1U + key;
        return (FT_FALSE);
    };
    api_connection_pool_mark_idle(handle);
    api_pool_test_before_allocation = prior;
    FT_ASSERT_EQ(1U, stages);
    FT_ASSERT(!handle.has_socket);
    FT_ASSERT(!pool_descriptor_open(descriptor));
    api_connection_pool_handle probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT(!api_connection_pool_acquire(probe, "127.0.0.1", endpoint.port,
        api_connection_security_mode::PLAIN, ft_nullptr));
    FT_ASSERT(!probe.from_pool && !probe.has_socket);
    return (1);
}

// API-POOL-A02
FT_TEST(test_api_idle_denied_key)
{
    pool_idle_settings settings;
    live_pool_endpoint endpoint;
    api_connection_pool_handle handle;
    FT_ASSERT_EQ(1, endpoint.open(handle));
    const int32_t descriptor = handle.socket.get_file_descriptor();
    FT_ASSERT(pool_descriptor_open(descriptor));
    FT_ASSERT(handle.key.size() > 0);
    static thread_local uint32_t stages;
    stages = 0;
    const auto prior = api_pool_test_before_allocation;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    static thread_local parser_heap *active;
    active = &heap;
    api_pool_test_before_allocation = [](ft_bool key) -> ft_bool
    {
        ++stages;
        if (key && active->deny() != FT_ERR_SUCCESS)
            stages = 99;
        return (FT_TRUE);
    };
    api_connection_pool_mark_idle(handle);
    api_pool_test_before_allocation = prior;
    active = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(heap.control));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(2U, stages);
    FT_ASSERT(!handle.has_socket);
    FT_ASSERT(!pool_descriptor_open(descriptor));
    api_connection_pool_handle probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT(!api_connection_pool_acquire(probe, "127.0.0.1", endpoint.port,
        api_connection_security_mode::PLAIN, ft_nullptr));
    FT_ASSERT(!probe.from_pool && !probe.has_socket);
    return (1);
}
