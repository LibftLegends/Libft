#include "../../../Modules/API/api.hpp"
#include "../../../Modules/API/api_http_internal.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include <cstdio>
#include <memory>
#include <string>

#if NETWORKING_HAS_OPENSSL

static ft_bool advance_handshake(SSL *session)
{
    if (SSL_is_init_finished(session))
        return (FT_TRUE);
    const int32_t status = SSL_do_handshake(session);
    if (status == 1)
        return (FT_TRUE);
    const int32_t error = SSL_get_error(session, status);
    return (error == SSL_ERROR_WANT_READ || error == SSL_ERROR_WANT_WRITE);
}

struct response_capture
{
    int32_t status;
    ft_size_t received;
    ft_bool complete;
};

static void capture_headers(int32_t status, const char *, void *context)
{
    static_cast<response_capture *>(context)->status = status;
    return ;
}

static ft_bool capture_body(const char *data, ft_size_t size, ft_bool final, void *context)
{
    auto &capture = *static_cast<response_capture *>(context);
    ft_size_t index = 0U;
    while (index < size)
    {
        if (static_cast<uint8_t>(data[index]) != (capture.received + index) % 251U)
            return (FT_FALSE);
        ++index;
    }
    capture.received += size;
    capture.complete = final;
    return (FT_TRUE);
}

static int32_t run_case(api_connection_pool_handle &connection, SSL *server,
    api_streaming_handler &handler, const std::string &reply)
{
    if (SSL_write(server, reply.data(), static_cast<int32_t>(reply.size()))
        != static_cast<int32_t>(reply.size()))
        return (1);
    response_capture capture{-1, 0U, FT_FALSE};
    handler.set_user_data(&capture);
    int32_t error_code = FT_ERR_SUCCESS;
    if (!api_https_execute_streaming(connection, "GET", "/audit", "localhost",
            ft_nullptr, ft_nullptr, 0, ft_nullptr, FT_TRUE, "localhost", 443U,
            "verify:1", ft_nullptr, &handler, error_code)
        || error_code != FT_ERR_SUCCESS || capture.status != 200
        || capture.received != 65536U || !capture.complete)
    {
        std::fprintf(stderr, "response status=%d error=%d complete=%u\n",
            capture.status, error_code, capture.complete);
        return (1);
    }
    char request[512];
    const int32_t length = SSL_read(server, request, sizeof(request));
    constexpr char EXPECTED[] = "GET /audit HTTP/1.1\r\nHost: localhost\r\n";
    if (length < static_cast<int32_t>(sizeof(EXPECTED) - 1U)
        || ft_memcmp(request, EXPECTED, sizeof(EXPECTED) - 1U) != 0)
        return (1);
    return (0);
}

#endif

int main(int argument_count, char **arguments)
{
#if NETWORKING_HAS_OPENSSL
    if (argument_count != 4)
        return (1);
    std::unique_ptr<SSL_CTX, decltype(&SSL_CTX_free)> client_context(
        SSL_CTX_new(TLS_client_method()), SSL_CTX_free);
    std::unique_ptr<SSL_CTX, decltype(&SSL_CTX_free)> server_context(
        SSL_CTX_new(TLS_server_method()), SSL_CTX_free);
    if (!client_context || !server_context
        || SSL_CTX_load_verify_locations(client_context.get(), arguments[1], nullptr) != 1
        || SSL_CTX_use_certificate_chain_file(server_context.get(), arguments[2]) != 1
        || SSL_CTX_use_PrivateKey_file(server_context.get(), arguments[3], SSL_FILETYPE_PEM) != 1)
        return (1);
    SSL_CTX_set_verify(client_context.get(), SSL_VERIFY_PEER, nullptr);
    std::unique_ptr<SSL, decltype(&SSL_free)> client(SSL_new(client_context.get()), SSL_free);
    std::unique_ptr<SSL, decltype(&SSL_free)> server(SSL_new(server_context.get()), SSL_free);
    BIO *client_bio = nullptr;
    BIO *server_bio = nullptr;
    if (!client || !server || SSL_set1_host(client.get(), "localhost") != 1
        || BIO_new_bio_pair(&client_bio, 262144U, &server_bio, 262144U) != 1)
        return (1);
    SSL_set_bio(client.get(), client_bio, client_bio);
    SSL_set_bio(server.get(), server_bio, server_bio);
    SSL_set_connect_state(client.get());
    SSL_set_accept_state(server.get());
    uint32_t attempt = 0U;
    while ((!SSL_is_init_finished(client.get()) || !SSL_is_init_finished(server.get()))
        && attempt < 32U)
    {
        if (!advance_handshake(client.get()) || !advance_handshake(server.get()))
            return (1);
        ++attempt;
    }
    if (!SSL_is_init_finished(client.get()) || !SSL_is_init_finished(server.get())
        || SSL_get_verify_result(client.get()) != X509_V_OK)
        return (1);
    api_connection_pool_handle connection;
    api_streaming_handler handler;
    if (connection.initialize() != FT_ERR_SUCCESS || handler.initialize() != FT_ERR_SUCCESS
        || !api_connection_pool_track_tls_session(client.get()))
        return (1);
    handler.set_headers_callback(capture_headers);
    handler.set_body_callback(capture_body);
    connection.has_socket = FT_TRUE;
    connection.security_mode = api_connection_security_mode::TLS;
    connection.tls_session = client.release();
    std::string body(65536U, '\0');
    ft_size_t index = 0U;
    while (index < body.size())
    {
        body[index] = static_cast<char>(index % 251U);
        ++index;
    }
    const std::string fixed = "HTTP/1.1 200 OK\r\nContent-Length: 65536\r\n\r\n" + body;
    const std::string chunked = "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n10000\r\n"
        + body + "\r\n0\r\nX-Test: trailer\r\n\r\n";
    if (run_case(connection, server.get(), handler, fixed) != 0
        || run_case(connection, server.get(), handler, chunked) != 0)
        return (1);
    std::puts("Verified TLS session: exact 64 KiB fixed and chunked replies");
    if (connection.destroy() != FT_ERR_SUCCESS)
        return (1);
    return (0);
#else
    (void)argument_count;
    (void)arguments;
    return (1);
#endif
}
