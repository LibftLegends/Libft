#include "test_api_mutex_failure.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/API/tls_client.hpp"
#include "../../Modules/Networking/networking.hpp"

#if NETWORKING_HAS_OPENSSL
namespace
{
int32_t empty_tls_owner(api_tls_client &client)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client._host.initialize("localhost"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client._socket.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client._handshake_diagnostics.protocol.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client._handshake_diagnostics.cipher.initialize("cipher"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client._handshake_diagnostics.certificates.initialize());
    client._initialised_state = FT_CLASS_STATE_INITIALISED;
    return (1);
}

int32_t local_tls_owner(api_tls_client &client)
{
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    client._ctx = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(client._ctx);
    client._ssl = SSL_new(client._ctx);
    FT_ASSERT(client._ssl);
    const int32_t descriptor = nw_socket(AF_INET, SOCK_STREAM, 0);
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT(client._socket.reset(descriptor));
    return (1);
}
}

// API-TLS-L01
FT_TEST(test_api_tls_client_duplicate_initialize_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED, "api_tls_client::initialize",
        [&]() { (void)client.initialize(); }, "initialize called on initialised instance"));
    return (1);
}

// API-TLS-L02
FT_TEST(test_api_tls_client_enable_thread_safety_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::enable_thread_safety",
        [&]() { (void)client.enable_thread_safety(); }));
    return (1);
}

// API-TLS-L03
FT_TEST(test_api_tls_client_enable_thread_safety_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::enable_thread_safety",
        [&]() { (void)client.enable_thread_safety(); }));
    return (1);
}

// API-TLS-L04
FT_TEST(test_api_tls_client_disable_thread_safety_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::disable_thread_safety",
        [&]() { (void)client.disable_thread_safety(); }));
    return (1);
}

// API-TLS-L05
FT_TEST(test_api_tls_client_disable_thread_safety_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::disable_thread_safety",
        [&]() { (void)client.disable_thread_safety(); }));
    return (1);
}

// API-TLS-L06
FT_TEST(test_api_tls_client_is_valid_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::is_valid",
        [&]() { (void)client.is_valid(); }));
    return (1);
}

// API-TLS-L07
FT_TEST(test_api_tls_client_is_valid_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::is_valid",
        [&]() { (void)client.is_valid(); }));
    return (1);
}

// API-TLS-L08
FT_TEST(test_api_tls_client_request_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::request",
        [&]() { (void)client.request("GET", "/check"); }));
    return (1);
}

// API-TLS-L09
FT_TEST(test_api_tls_client_request_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::request",
        [&]() { (void)client.request("GET", "/check"); }));
    return (1);
}

// API-TLS-L10
FT_TEST(test_api_tls_client_request_json_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::request",
        [&]() { (void)client.request_json("GET", "/check"); }));
    return (1);
}

// API-TLS-L11
FT_TEST(test_api_tls_client_request_json_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::request",
        [&]() { (void)client.request_json("GET", "/check"); }));
    return (1);
}

// API-TLS-L12
FT_TEST(test_api_tls_client_request_async_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::request_async",
        [&]() { (void)client.request_async("GET", "/check", ft_nullptr, ft_nullptr, [](char *, int32_t, void *) {}); }));
    return (1);
}

// API-TLS-L13
FT_TEST(test_api_tls_client_request_async_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::request_async",
        [&]() { (void)client.request_async("GET", "/check", ft_nullptr, ft_nullptr, [](char *, int32_t, void *) {}); }));
    return (1);
}

// API-TLS-L14
FT_TEST(test_api_tls_client_refresh_diagnostics_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::populate_handshake_diagnostics",
        [&]() { (void)client.refresh_handshake_diagnostics(); }));
    return (1);
}

// API-TLS-L15
FT_TEST(test_api_tls_client_refresh_diagnostics_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::populate_handshake_diagnostics",
        [&]() { (void)client.refresh_handshake_diagnostics(); }));
    return (1);
}

// API-TLS-L16
FT_TEST(test_api_tls_client_get_diagnostics_uninitialized_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::get_handshake_diagnostics",
        [&]() { (void)client.get_handshake_diagnostics(); }));
    return (1);
}

// API-TLS-L17
FT_TEST(test_api_tls_client_get_diagnostics_destroyed_aborts)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_DESTROYED, "api_tls_client::get_handshake_diagnostics",
        [&]() { (void)client.get_handshake_diagnostics(); }));
    return (1);
}

// API-TLS-L18
FT_TEST(test_api_tls_client_duplicate_configured_initialize)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED, "api_tls_client::initialize",
        [&]() { (void)client.initialize("localhost", 443, 1000); }, "initialize called on initialised instance"));
    return (1);
}

// API-TLS-L19
FT_TEST(test_api_tls_client_copy_fresh_source)
{
    api_tls_client source;
    api_tls_client client;
    FT_ASSERT_EQ(1, local_tls_owner(client));
    SSL *session = client._ssl;
    SSL_CTX *context = client._ctx;
    const int32_t descriptor = client._socket.get();
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_INITIALISED, "api_tls_client::initialize(copy)",
        "api_tls_client::initialize(copy)", [&]() { (void)client.initialize(source); },
        [&]() { return (client._ssl == session && client._ctx == context
            && client._socket._socket_fd == descriptor && source._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// API-TLS-L20
FT_TEST(test_api_tls_client_rvalue_fresh_source)
{
    api_tls_client source;
    api_tls_client client;
    FT_ASSERT_EQ(1, local_tls_owner(client));
    SSL *session = client._ssl;
    SSL_CTX *context = client._ctx;
    const int32_t descriptor = client._socket.get();
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_INITIALISED, "api_tls_client::initialize(move)",
        "api_tls_client::initialize(move)", [&]() { (void)client.initialize(ft_move(source)); },
        [&]() { return (client._ssl == session && client._ctx == context
            && client._socket._socket_fd == descriptor && source._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// API-TLS-L21
FT_TEST(test_api_tls_client_move_fresh_source)
{
    api_tls_client source;
    api_tls_client client;
    FT_ASSERT_EQ(1, local_tls_owner(client));
    SSL *session = client._ssl;
    SSL_CTX *context = client._ctx;
    const int32_t descriptor = client._socket.get();
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_INITIALISED, "api_tls_client::initialize(move)",
        "api_tls_client::initialize(move)", [&]() { (void)client.move(source); },
        [&]() { return (client._ssl == session && client._ctx == context
            && client._socket._socket_fd == descriptor && source._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// API-TLS-L22
FT_TEST(test_api_tls_client_copy_destroyed_source)
{
    api_tls_client source;
    FT_ASSERT_EQ(1, empty_tls_owner(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._initialised_state);
    return (1);
}

// API-TLS-L23
FT_TEST(test_api_tls_client_rvalue_destroyed_source)
{
    api_tls_client source;
    FT_ASSERT_EQ(1, empty_tls_owner(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._initialised_state);
    return (1);
}

// API-TLS-L24
FT_TEST(test_api_tls_client_move_destroyed_source)
{
    api_tls_client source;
    FT_ASSERT_EQ(1, empty_tls_owner(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    api_tls_client client;
    FT_ASSERT_EQ(1, local_tls_owner(client));
    const int32_t descriptor = client._socket.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._initialised_state);
    FT_ASSERT(!client._ssl && !client._ctx);
    int32_t error = 0;
    socklen_t length = sizeof(error);
    FT_ASSERT_NEQ(0, getsockopt(descriptor, SOL_SOCKET, SO_ERROR,
        reinterpret_cast<char *>(&error), &length));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    return (1);
}

// API-TLS-L25
FT_TEST(test_api_tls_client_copy_self)
{
    api_tls_client source;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    const int32_t descriptor = source._socket.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._ssl == session && source._ctx == context);
    FT_ASSERT_EQ(descriptor, source._socket.get());
    return (1);
}

// API-TLS-L26
FT_TEST(test_api_tls_client_rvalue_self)
{
    api_tls_client source;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    const int32_t descriptor = source._socket.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._ssl == session && source._ctx == context);
    FT_ASSERT_EQ(descriptor, source._socket.get());
    return (1);
}

// API-TLS-L27
FT_TEST(test_api_tls_client_move_self)
{
    api_tls_client source;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    const int32_t descriptor = source._socket.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._ssl == session && source._ctx == context);
    FT_ASSERT_EQ(descriptor, source._socket.get());
    return (1);
}

// API-TLS-L28
FT_TEST(test_api_tls_client_move_into_destroyed)
{
    api_tls_client source;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    const int32_t descriptor = source._socket.get();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, client._initialised_state);
    FT_ASSERT(client._ssl == session && client._ctx == context);
    FT_ASSERT_EQ(descriptor, client._socket.get());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._ssl && !source._ctx && source._socket._socket_fd < 0);
    return (1);
}

// API-TLS-A01
FT_TEST(test_api_tls_client_configured_initialize_rejects_null_host)
{
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.initialize(ft_nullptr, 443, 1000));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._host.is_initialised());
    FT_ASSERT(!client._ssl && !client._ctx && client._socket._socket_fd < 0);
    return (1);
}

// API-TLS-A02
FT_TEST(test_api_tls_client_configured_initialize_rejects_empty_host)
{
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.initialize("", 443, 1000));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._host.is_initialised());
    FT_ASSERT(!client._ssl && !client._ctx && client._socket._socket_fd < 0);
    return (1);
}

// API-TLS-A03
FT_TEST(test_api_tls_client_initialize_requires_configured_endpoint)
{
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._host.is_initialised());
    FT_ASSERT(!client._ssl && !client._ctx && client._socket._socket_fd < 0);
    return (1);
}

// API-TLS-A04
FT_TEST(test_api_tls_client_configured_initialize_host_allocation_failure)
{
    api_tls_client client;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const int32_t result = client.initialize("localhost", 443, 1000);
    const ft_size_t denied = heap.control.denied_size;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(heap.control));
    FT_ASSERT(denied > 0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.initialize("", 443, 1000));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._host.is_initialised());
    FT_ASSERT(!client._ssl && !client._ctx && client._socket._socket_fd < 0);
    return (1);
}

// API-TLS-A05
FT_TEST(test_api_tls_client_request_null_method_preserves_status)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    int32_t status = 712;
    FT_ASSERT(client.request(ft_nullptr, "/", ft_nullptr, ft_nullptr, &status) == ft_nullptr);
    FT_ASSERT_EQ(712, status);
    return (1);
}

// API-TLS-A06
FT_TEST(test_api_tls_client_request_null_path_preserves_status)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    int32_t status = 712;
    FT_ASSERT(client.request("GET", ft_nullptr, ft_nullptr, ft_nullptr, &status) == ft_nullptr);
    FT_ASSERT_EQ(712, status);
    return (1);
}

// API-TLS-A07
FT_TEST(test_api_tls_client_request_async_null_callback_creates_no_worker)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT(!client.request_async("GET", "/", ft_nullptr, ft_nullptr, ft_nullptr));
    FT_ASSERT(!client._async_workers);
    return (1);
}

// API-TLS-A08
FT_TEST(test_api_tls_client_is_valid_without_session_is_false)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT(!client.is_valid());
    FT_ASSERT(!client._socket.is_valid() && !client._ssl && !client._ctx);
    return (1);
}

// API-TLS-A09
FT_TEST(test_api_tls_client_refresh_diagnostics_without_session_is_false)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT(!client.refresh_handshake_diagnostics());
    const auto &diagnostics = client.get_handshake_diagnostics();
    FT_ASSERT(diagnostics.protocol == "prior");
    FT_ASSERT(diagnostics.cipher == "cipher");
    FT_ASSERT_EQ(0U, diagnostics.certificates.size());
    return (1);
}

extern thread_local ft_bool *api_tls_test_deny_worker;

// API-TLS-A10
FT_TEST(test_api_tls_client_worker_denial_recovery)
{
    std::atomic<uint32_t> calls{0};
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.enable_thread_safety());
    const auto callback = [](char *, int32_t, void *data)
    {
        ++*static_cast<std::atomic<uint32_t> *>(data);
    };
    ft_bool reached = FT_FALSE;
    auto *prior = api_tls_test_deny_worker;
    api_tls_test_deny_worker = &reached;
    const ft_bool submitted = client.request_async("GET", "/", ft_nullptr, ft_nullptr, callback, &calls);
    api_tls_test_deny_worker = prior;
    FT_ASSERT(reached && !submitted && !client._async_workers);
    FT_ASSERT_EQ(0U, calls.load());
    FT_ASSERT(client.request_async("GET", "/", ft_nullptr, ft_nullptr, callback, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(1U, calls.load());
    return (1);
}


// API-01a
FT_TEST(test_api_tls_invalid_port)
{
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.initialize("localhost", 0, 1000));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._host.is_initialised());
    FT_ASSERT(!client._ssl && !client._ctx && client._socket._socket_fd < 0);
    return (1);
}

// API-01b
FT_TEST(test_api_tls_invalid_timeout)
{
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.initialize("localhost", 443, -1));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._host.is_initialised());
    FT_ASSERT(!client._ssl && !client._ctx && client._socket._socket_fd < 0);
    return (1);
}

// API-02a
FT_TEST(test_api_tls_guard_precedes_null_arguments)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "api_tls_client::request",
        [&]() { (void)client.request(ft_nullptr, ft_nullptr); }));
    return (1);
}

// API-03a
FT_TEST(test_api_tls_destroy_twice_uninitialised)
{
    api_tls_client client;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._ssl && !client._ctx && !client._mutex && !client._async_workers);
    FT_ASSERT(client._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, client._initialised_state);
    FT_ASSERT(!client._ssl && !client._ctx && !client._mutex && !client._async_workers);
    FT_ASSERT(client._socket._socket_fd < 0);
    return (1);
}

// API-03b
FT_TEST(test_api_tls_destroy_twice_destroyed)
{
    api_tls_client client;
    FT_ASSERT_EQ(1, local_tls_owner(client));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._initialised_state);
    FT_ASSERT(!client._ssl && !client._ctx && !client._mutex && !client._async_workers);
    FT_ASSERT(client._socket._socket_fd < 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._initialised_state);
    FT_ASSERT(!client._ssl && !client._ctx && !client._mutex && !client._async_workers);
    FT_ASSERT(client._socket._socket_fd < 0);
    return (1);
}

// API-04a
FT_TEST(test_api_tls_replace_live_owner)
{
    api_tls_client source;
    api_tls_client target;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    FT_ASSERT_EQ(1, local_tls_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._host.assign("source", 6));
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    FT_ASSERT(session != target._ssl && context != target._ctx);
    FT_ASSERT_EQ(0U, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._ssl == session && target._ctx == context && target._host == "source");
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._ssl && !source._ctx);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    return (1);
}

// API-TLS-F01
FT_TEST(test_api_tls_denied_source_lock)
{
    api_tls_client source;
    api_tls_client target;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    FT_ASSERT_EQ(1, local_tls_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._host.assign("source", 6));
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    FT_ASSERT(session != target._ssl && context != target._ctx);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    SSL *prior = target._ssl;
    SSL_CTX *previous = target._ctx;
    FT_ASSERT(!source._is_shutting_down.load());
    uint32_t result;
    {
        parser_lock_error deny;
        result = target.move(source);
    }
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_SYS_MUTEX_LOCK_FAILED), result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._ssl == session && source._ctx == context && !source._is_shutting_down.load());
    FT_ASSERT(source._handshake_diagnostics.protocol == "prior");
    FT_ASSERT(source._handshake_diagnostics.cipher == "cipher");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._ssl == prior && target._ctx == previous);
    return (1);
}

// API-TLS-F02
FT_TEST(test_api_tls_denied_target_lock)
{
    api_tls_client source;
    api_tls_client target;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    FT_ASSERT_EQ(1, local_tls_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._host.assign("source", 6));
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    FT_ASSERT(session != target._ssl && context != target._ctx);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    SSL *prior = target._ssl;
    SSL_CTX *previous = target._ctx;
    FT_ASSERT(!source._is_shutting_down.load());
    uint32_t result;
    {
        parser_lock_error deny;
        result = target.move(source);
    }
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_SYS_MUTEX_LOCK_FAILED), result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._ssl == session && source._ctx == context && !source._is_shutting_down.load());
    FT_ASSERT(source._handshake_diagnostics.protocol == "prior");
    FT_ASSERT(source._handshake_diagnostics.cipher == "cipher");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT(target._ssl == prior && target._ctx == previous);
    return (1);
}

// API-TLS-F03
FT_TEST(test_api_tls_denied_diagnostics_lock)
{
    api_tls_client source;
    api_tls_client target;
    FT_ASSERT_EQ(1, local_tls_owner(source));
    FT_ASSERT_EQ(1, local_tls_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._host.assign("source", 6));
    SSL *session = source._ssl;
    SSL_CTX *context = source._ctx;
    FT_ASSERT(session != target._ssl && context != target._ctx);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._handshake_diagnostics.certificates.enable_thread_safety());
    FT_ASSERT(!source._is_shutting_down.load());
    uint32_t result;
    {
        parser_lock_error deny;
        result = target.move(source);
    }
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_SYS_MUTEX_LOCK_FAILED), result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._ssl == session && source._ctx == context && !source._is_shutting_down.load());
    FT_ASSERT(source._handshake_diagnostics.protocol == "prior");
    FT_ASSERT(source._handshake_diagnostics.cipher == "cipher");
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._ssl && !target._ctx);
    return (1);
}

// API-TLS-F04
FT_TEST(test_api_tls_denied_wrapper_mutex)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(1, api_mutex_failure(client, heap, FT_FALSE));
    return (1);
}

// API-TLS-F05
FT_TEST(test_api_tls_denied_native_mutex)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    api_tls_client client;
    FT_ASSERT_EQ(1, empty_tls_owner(client));
    FT_ASSERT_EQ(1, api_mutex_failure(client, heap, FT_TRUE));
    return (1);
}

#endif
