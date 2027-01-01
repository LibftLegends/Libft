#include "../test_internal.hpp"

#include <cerrno>
#include "../../Modules/Networking/openssl_support.hpp"

#ifndef LIBFT_TEST_BUILD
#endif

#if defined(NETWORKING_HAS_OPENSSL) && NETWORKING_HAS_OPENSSL
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Printf/printf.hpp"
#include "../../Modules/API/api.hpp"
#include "../../Modules/API/tls_client.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/Networking/socket_class.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <thread>
#include <openssl/ssl.h>
#include <openssl/pem.h>
#include <openssl/x509.h>
#include <openssl/evp.h>

#ifdef _WIN32
# include <winsock2.h>
# include <ws2tcpip.h>
# include <windows.h>
# include <io.h>
# define TLS_TEST_CLOSE _close
# define TLS_TEST_WRITE _write
# define TLS_TEST_UNLINK _unlink
# define TLS_TEST_OPEN _open
# define TLS_TEST_FLAGS (_O_CREAT | _O_WRONLY | _O_BINARY | _O_TRUNC)
# define TLS_TEST_PERMISSIONS (_S_IREAD | _S_IWRITE)
#else
# include <unistd.h>
# include <sys/types.h>
# if defined(_WIN32) || defined(_WIN64)
#  include <winsock2.h>
#  include <ws2tcpip.h>
# else
#  include <sys/socket.h>
#  include <netinet/in.h>
#  include <arpa/inet.h>
# endif
# define TLS_TEST_CLOSE close
# define TLS_TEST_WRITE write
# define TLS_TEST_UNLINK unlink
# define TLS_TEST_OPEN open
# define TLS_TEST_FLAGS (O_CREAT | O_WRONLY | O_TRUNC)
# define TLS_TEST_PERMISSIONS (S_IRUSR | S_IWUSR)
#endif
#include <fcntl.h>
#include <cstdlib>
#include <sys/stat.h>

static int32_t tls_test_trust(const char *file)
{
#ifdef _WIN32
    if (!file)
        return (_putenv_s("SSL_CERT_FILE", ""));
    return (_putenv_s("SSL_CERT_FILE", file));
#else
    if (!file)
        return (unsetenv("SSL_CERT_FILE"));
    return (setenv("SSL_CERT_FILE", file, 1));
#endif
}

static const char g_tls_test_root_certificate[] =
"-----BEGIN CERTIFICATE-----\n"
"MIIDFTCCAf2gAwIBAgIUYGC5vRjg6dG3tyIaD79aIaxd82IwDQYJKoZIhvcNAQEL\n"
"BQAwGjEYMBYGA1UEAwwPTGliZnQgVGVzdCBSb290MB4XDTI1MTAyMTEwMDc1M1oX\n"
"DTM1MTAxOTEwMDc1M1owGjEYMBYGA1UEAwwPTGliZnQgVGVzdCBSb290MIIBIjAN\n"
"BgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEApk6RoTb/hmn6RbLMEUNdJxDt+aEN\n"
"RYtlm6Ep0apeQhTbmRgpERnWDW5ybPd6kEreMQJb476uIRhjyi33W2667VJ13bS0\n"
"kZNHzFP9GsWsV+vhDVHrs/kzK1vAQErae61ZefrUEI5CAG7VGdQFDuP9jxBNr39V\n"
"6xZLMp4jO4UCPvccpJKk0VolyxOlbEZSNIPcmUp7V73vNZkWRr15ExUC9KDQKWNt\n"
"oPwoLneDCIB71ddas70yQGTyss/ZEf5kJ5S1CblVd+qq8kuK9FhYgZOJpuRMvWcR\n"
"PJEjBMNMqVwjzheMPLjlkx4fokZUt6XkKyOzkIiOZTUEtktseykuAdKlaQIDAQAB\n"
"o1MwUTAdBgNVHQ4EFgQUm/5iRuCleY4PKnfNGJslPe/6f70wHwYDVR0jBBgwFoAU\n"
"m/5iRuCleY4PKnfNGJslPe/6f70wDwYDVR0TAQH/BAUwAwEB/zANBgkqhkiG9w0B\n"
"AQsFAAOCAQEAervIHl8+2xspm9ss2aSBCM5yOdspELWL4Xqs3J2v2C0R9UaYapVf\n"
"kuKwsxEf1hbpNglacghQEEJFBGjJmmFPYayTEA4rLUtjkzSTT79eMRIGRRbLJHz5\n"
"3mgw6jdj3lieFV3tTVZQ3BiLc8TToXIMDSOrgT9kukdvaKdPeKRbO8vLQFVx8PWY\n"
"RFaBO1eJPN8BtkFLZ05pmN+ZpnW+4pMA/gpxAdXbw3Ps9momobCsjqsLyyVeF3Hy\n"
"hQt9m5yERRBEYuyZkIDG2a2cXF4EGxoDUBjbFoZWNwiI86VvfxzycKa1PynkHlYs\n"
"JzqT6hi89fZSK2wuAd8nPCkaFYyIU+lO7Q==\n"
"-----END CERTIFICATE-----\n";

static const char g_tls_test_server_certificate[] =
"-----BEGIN CERTIFICATE-----\n"
"MIIDCDCCAfCgAwIBAgICEAAwDQYJKoZIhvcNAQELBQAwGjEYMBYGA1UEAwwPTGli\n"
"ZnQgVGVzdCBSb290MB4XDTI1MTAyMTEwMDgxNFoXDTI4MDEyNDEwMDgxNFowFDES\n"
"MBAGA1UEAwwJbG9jYWxob3N0MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKC\n"
"AQEAtuaAY54vZfFe422yWlt9xRky2XBPFindiooNhY9gxAOaUdOlaAhoMgXrsuGl\n"
"tCqxxS0Y2WYcTAQ+yXq4DE0QUVuyDgTaoDFQqFdZQh/mSxAiK6nveHgdZMoy5pwa\n"
"TgR5La2qnAQohm9EA1SyG4aByQxkU0EkP/rVqTLFE3m5Bn5n71czGc+zTCb6RrBW\n"
"eViK6FmpUzTcmYnqrQ579T2D/vhhX9Iz1UumqQ+FbFDXgWCVUC8cvSQH/HV/XrEd\n"
"VulRKCaiTfztKFtezVGytiXDbjavTBZvVzY2v/atTykYwVfLVjHbIl7H6fbmVdsT\n"
"a0X4Q4UQKQIUqPcgYe1fkSBopQIDAQABo14wXDAaBgNVHREEEzARgglsb2NhbGhv\n"
"c3SHBH8AAAEwHQYDVR0OBBYEFPxDmhTN56MX5fMD+suMcwYBenSvMB8GA1UdIwQY\n"
"MBaAFJv+YkbgpXmODyp3zRibJT3v+n+9MA0GCSqGSIb3DQEBCwUAA4IBAQBoVq3z\n"
"zxbPcDDCrLDetjWBHo5G0aNlBZH3wpwk7plqzBwGk7yn15DgoHNTJN6gTTTmF5bP\n"
"Bxj4KU3E/WN1H+om1R6atUH5yWFzGAhP/QFpxUoqP1E+vztkE5cIhrUGrn1NOCBm\n"
"hBVeCkrf1ZmY4InMRhLCk3wK1vkiY1dFMeTVGduO2LufSnPm6fg1zUhd8IeYgZve\n"
"gBWvlmx7zSerCLlpY97bKIlSAKwGijCPpVWb3IeVJH+8qd6dIyrcOx1rYvhnF314\n"
"RQXNzrMmTyhM60Wnq+2Vsa/tEXl54tHBJDixYPMJX1ktoZz+CP21KnhuwSDcFs20\n"
"8BEYI1YHVisx6+Dt\n"
"-----END CERTIFICATE-----\n";

static const char g_tls_test_server_key[] =
"-----BEGIN PRIVATE KEY-----\n"
"MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQC25oBjni9l8V7j\n"
"bbJaW33FGTLZcE8WKd2Kig2Fj2DEA5pR06VoCGgyBeuy4aW0KrHFLRjZZhxMBD7J\n"
"ergMTRBRW7IOBNqgMVCoV1lCH+ZLECIrqe94eB1kyjLmnBpOBHktraqcBCiGb0QD\n"
"VLIbhoHJDGRTQSQ/+tWpMsUTebkGfmfvVzMZz7NMJvpGsFZ5WIroWalTNNyZieqt\n"
"Dnv1PYP++GFf0jPVS6apD4VsUNeBYJVQLxy9JAf8dX9esR1W6VEoJqJN/O0oW17N\n"
"UbK2JcNuNq9MFm9XNja/9q1PKRjBV8tWMdsiXsfp9uZV2xNrRfhDhRApAhSo9yBh\n"
"7V+RIGilAgMBAAECggEAU9otdn5pQJV+aUo7gI19hcVduK5ys7iR5xgPxvHK7VKx\n"
"h14+8QkZrAVm3+XvsD/6rGlWgST9SCSSHJD0nD8gggxF/4NeMB8r2WHifBxf2n4V\n"
"DGumbFa1MyY4W92peac3XyfFli2Z3rhYOCa2WUQ7cE8MF9c/pU18c0vhamJd34mB\n"
"5e9ECzjFG/dVQ96dmfwgGMfGLcayTUKKVHYZeCKT1OzVsIc3cDY66Gqm9XbpA5BX\n"
"NeWh9gyfyQnNRWUN3QSAEid/4P7UXzeOCc1ikO7k5xT/AizsXuaP6h1jSJZ69Y42\n"
"l+DKSoZ6uL8F6pmgikJEsyep4Njh/9EshjxpmZf2KQKBgQDePPI3Ig9nkzHJ69DR\n"
"BEop7IqAWaV1HYGB+tA3/2oRR7Rr8w3e/S6CEOo+BsNu8PUj10Cu/fBvH5BEZHSb\n"
"OmLYnSbDyV7oS6QW5qABT4w4Pfr5wWFg25ZZH1hZz8aIykENV/8AqXXfm3+dqumU\n"
"RaYUjcsjpfY5rbHgSSpNssmQ5wKBgQDSr6zTzJBBdTNpEprwCms3CgWqIQBmPayh\n"
"0xxa+uL46hMdgngGMKAOTL63m44Rp0Jv5xL/uAXCbXiLDs0wUPS2wJzYqz374aQq\n"
"8A3lbD6q/HtjjMCwy6frQQtFfZBNky/tQzwwr6voowpSLfjQe4CCe0HQOGKeXMQ3\n"
"bZlOCeGskwKBgCQomGQ+B3GbsmMfGieX4hU2JkbBzzjh5xtl2pDx3qkXGJTjw+L/\n"
"IJ0K8YHMCeo4DDqboCuYp5D8+rUV/x7uffyufQsn7WgwPm93cJsl/TN9aiNOwnBG\n"
"6gxwHCjotG23MqRgJ95MtCAApd/aWgzE1EPN2jpfm1NBHorWfKqNp1wLAoGBAJQU\n"
"88V9/1pytOrCL/JNcGQkAC0+utghuyeWiVSNCGDprPvNyuyW2riSSm4kwGs6A2FB\n"
"qcHgpvOsG9CpW6D9FbMpmFRVr+BNDSU8ypeZSEbH5TXoJTteOS0J75EtGvLbZBFA\n"
"c5rIrmx5w/RU6ZAnbgDH/08Jgo9KJoPK3bjTCzJPAoGARqIH0RezMX4qkb1xg/Cb\n"
"qz9lhSzAIN30IWDLZ2TqbSZ8dIOeCQcT/rbWRKrpx0ANbDELErvVZDMbTSVOIhQD\n"
"JFLd/j0tDlqZCwtPKNWdkzNHgALYWM8ByrBHCUzQOJ3jEnaDyOobaxnmUajhLbIy\n"
"I4tPGyBXqN2OMTNsjC0rkek=\n"
"-----END PRIVATE KEY-----\n";

struct tls_test_server_context
{
    ft_string certificate_path;
    ft_string key_path;
    ft_string request_data;
    std::atomic<bool> ready;
    std::atomic<bool> handshake_complete;
    std::atomic<bool> stop;
    const char *response_text;
    int listen_fd;
    int client_fd;
    unsigned short port;
    int result;
};

static void tls_signal_server_stop(tls_test_server_context &context)
{
    context.stop.store(true);
    return ;
}

static bool tls_write_temp_file(const char *prefix, const char *contents, ft_string &path)
{
    int file_descriptor;
    size_t total_written;
    size_t content_length;
    ssize_t write_result;

    if (!prefix || !contents)
        return (false);
    if (test_create_temp_file_from_template(prefix, &path, &file_descriptor)
        != FT_ERR_SUCCESS)
        return (false);
    content_length = ft_strlen(contents);
    total_written = 0;
    while (total_written < content_length)
    {
        write_result = TLS_TEST_WRITE(file_descriptor, contents + total_written,
            static_cast<unsigned int>(content_length - total_written));
        if (write_result <= 0)
        {
            TLS_TEST_CLOSE(file_descriptor);
            TLS_TEST_UNLINK(path.c_str());
            return (false);
        }
        total_written += static_cast<size_t>(write_result);
    }
    if (TLS_TEST_CLOSE(file_descriptor) != 0)
    {
        TLS_TEST_UNLINK(path.c_str());
        return (false);
    }
    if (path.get_error() != FT_ERR_SUCCESS)
    {
        TLS_TEST_UNLINK(path.c_str());
        return (false);
    }
    return (true);
}

static bool tls_get_socket_port(int socket_fd, unsigned short &port_value)
{
    struct sockaddr_storage address;
    socklen_t address_length;

    if (socket_fd < 0)
        return (false);
    address_length = sizeof(address);
    if (getsockname(socket_fd, reinterpret_cast<struct sockaddr*>(&address), &address_length) != 0)
        return (false);
    if (address.ss_family == AF_INET)
    {
        const struct sockaddr_in *ipv4_address;

        ipv4_address = reinterpret_cast<const struct sockaddr_in*>(&address);
        port_value = ntohs(ipv4_address->sin_port);
        return (true);
    }
    if (address.ss_family == AF_INET6)
    {
        const struct sockaddr_in6 *ipv6_address;

        ipv6_address = reinterpret_cast<const struct sockaddr_in6*>(&address);
        port_value = ntohs(ipv6_address->sin6_port);
        return (true);
    }
    return (false);
}

static void tls_test_server_run(tls_test_server_context *context)
{
    SSL_CTX *ssl_context;
    SSL *ssl_session;
    struct sockaddr_in server_address;
    struct sockaddr_storage client_address;
    socklen_t client_length;

    if (context == ft_nullptr)
        return ;
    context->result = -1;
    context->listen_fd = -1;
    context->client_fd = -1;
    context->ready.store(false);
    context->handshake_complete.store(false);
    context->stop.store(false);
    ssl_context = SSL_CTX_new(TLS_server_method());
    if (!ssl_context)
        return ;
    if (SSL_CTX_use_certificate_file(ssl_context, context->certificate_path.c_str(), SSL_FILETYPE_PEM) != 1)
    {
        SSL_CTX_free(ssl_context);
        return ;
    }
    if (SSL_CTX_use_PrivateKey_file(ssl_context, context->key_path.c_str(), SSL_FILETYPE_PEM) != 1)
    {
        SSL_CTX_free(ssl_context);
        return ;
    }
    if (SSL_CTX_check_private_key(ssl_context) != 1)
    {
        SSL_CTX_free(ssl_context);
        return ;
    }
    context->listen_fd = nw_socket(AF_INET, SOCK_STREAM, 0);
    if (context->listen_fd < 0)
    {
        SSL_CTX_free(ssl_context);
        return ;
    }
    ft_bzero(&server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    server_address.sin_port = 0;
    if (nw_bind(context->listen_fd, reinterpret_cast<struct sockaddr*>(&server_address), sizeof(server_address)) != 0)
    {
        nw_close(context->listen_fd);
        context->listen_fd = -1;
        SSL_CTX_free(ssl_context);
        return ;
    }
    if (nw_listen(context->listen_fd, 1) != 0)
    {
        nw_close(context->listen_fd);
        context->listen_fd = -1;
        SSL_CTX_free(ssl_context);
        return ;
    }
    if (!tls_get_socket_port(context->listen_fd, context->port))
    {
        nw_close(context->listen_fd);
        context->listen_fd = -1;
        SSL_CTX_free(ssl_context);
        return ;
    }
    context->ready.store(true);
    client_length = sizeof(client_address);
    // Keep descriptor ownership on the worker, even during early cancellation.
    while (!context->stop.load())
    {
        int32_t listener = context->listen_fd;
        int32_t ready = nw_poll(&listener, 1, ft_nullptr, 0, 25);
        if (ready < 0)
            break ;
        if (ready > 0)
        {
            context->client_fd = nw_accept(context->listen_fd,
                reinterpret_cast<struct sockaddr*>(&client_address), &client_length);
            break ;
        }
    }
    if (context->client_fd < 0)
    {
        nw_close(context->listen_fd);
        context->listen_fd = -1;
        SSL_CTX_free(ssl_context);
        return ;
    }
    ssl_session = SSL_new(ssl_context);
    if (!ssl_session)
    {
        nw_close(context->client_fd);
        nw_close(context->listen_fd);
        SSL_CTX_free(ssl_context);
        return ;
    }
    if (SSL_set_fd(ssl_session, context->client_fd) != 1)
    {
        SSL_free(ssl_session);
        nw_close(context->client_fd);
        nw_close(context->listen_fd);
        SSL_CTX_free(ssl_context);
        return ;
    }
    if (SSL_accept(ssl_session) <= 0)
    {
        SSL_free(ssl_session);
        nw_close(context->client_fd);
        context->client_fd = -1;
        nw_close(context->listen_fd);
        context->listen_fd = -1;
        SSL_CTX_free(ssl_context);
        return ;
    }
    context->handshake_complete.store(true);
    if (context->response_text != ft_nullptr)
    {
        char request_buffer[2048];
        int32_t request_length;
        int32_t bytes_sent;
        int32_t response_length;

        request_length = SSL_read(ssl_session, request_buffer,
            sizeof(request_buffer) - 1);
        if (request_length <= 0)
        {
            SSL_free(ssl_session);
            nw_close(context->client_fd);
            context->client_fd = -1;
            nw_close(context->listen_fd);
            context->listen_fd = -1;
            SSL_CTX_free(ssl_context);
            return ;
        }
        request_buffer[request_length] = '\0';
        context->request_data = request_buffer;
        if (context->request_data.get_error() != FT_ERR_SUCCESS)
        {
            SSL_free(ssl_session);
            nw_close(context->client_fd);
            context->client_fd = -1;
            nw_close(context->listen_fd);
            context->listen_fd = -1;
            SSL_CTX_free(ssl_context);
            return ;
        }
        response_length = ft_strlen(context->response_text);
        bytes_sent = SSL_write(ssl_session, context->response_text,
            response_length);
        if (bytes_sent != response_length)
        {
            SSL_free(ssl_session);
            nw_close(context->client_fd);
            context->client_fd = -1;
            nw_close(context->listen_fd);
            context->listen_fd = -1;
            SSL_CTX_free(ssl_context);
            return ;
        }
        context->stop.store(true);
    }
    while (!context->stop.load())
        time_sleep_ms(5);
    SSL_shutdown(ssl_session);
    SSL_free(ssl_session);
    if (context->client_fd >= 0)
    {
        nw_close(context->client_fd);
        context->client_fd = -1;
    }
    if (context->listen_fd >= 0)
    {
        nw_close(context->listen_fd);
        context->listen_fd = -1;
    }
    SSL_CTX_free(ssl_context);
    context->result = 0;
    return ;
}

static bool tls_compute_expected_fingerprint(ft_string &fingerprint)
{
    BIO *memory;
    X509 *certificate;
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digest_length;
    size_t index;
    char byte_buffer[3];

    fingerprint.clear();
    if (fingerprint.get_error() != FT_ERR_SUCCESS)
        return (false);
    memory = BIO_new_mem_buf(g_tls_test_server_certificate, -1);
    if (!memory)
        return (false);
    certificate = PEM_read_bio_X509(memory, ft_nullptr, ft_nullptr, ft_nullptr);
    BIO_free(memory);
    if (!certificate)
        return (false);
    if (X509_digest(certificate, EVP_sha256(), digest, &digest_length) != 1)
    {
        X509_free(certificate);
        return (false);
    }
    index = 0;
    while (index < digest_length)
    {
        if (pf_snprintf(byte_buffer, sizeof(byte_buffer), "%02X", digest[index]) < 0)
        {
            X509_free(certificate);
            return (false);
        }
        fingerprint.append(byte_buffer, 2);
        if (fingerprint.get_error() != FT_ERR_SUCCESS)
        {
            X509_free(certificate);
            return (false);
        }
        if (index + 1 < digest_length)
        {
            fingerprint.append(':');
            if (fingerprint.get_error() != FT_ERR_SUCCESS)
            {
                X509_free(certificate);
                return (false);
            }
        }
        index++;
    }
    X509_free(certificate);
    return (true);
}

FT_TEST(test_api_tls_client_populates_handshake_diagnostics)
{
    ft_string ca_path;
    ft_string cert_path;
    ft_string key_path;
    tls_test_server_context server_context;
    ft_thread server_thread;
    const char *original_cert_file;
    ft_string original_cert_file_copy;
    bool has_original_cert_file;
    ft_string fingerprint;
    bool fingerprint_result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, fingerprint.initialize());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, original_cert_file_copy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_context.certificate_path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_context.key_path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_context.request_data.initialize());
    if (!tls_write_temp_file("/tmp/libft_tls_root", g_tls_test_root_certificate, ca_path))
        return (0);
    if (!tls_write_temp_file("/tmp/libft_tls_cert", g_tls_test_server_certificate, cert_path))
    {
        TLS_TEST_UNLINK(ca_path.c_str());
        return (0);
    }
    if (!tls_write_temp_file("/tmp/libft_tls_key", g_tls_test_server_key, key_path))
    {
        TLS_TEST_UNLINK(ca_path.c_str());
        TLS_TEST_UNLINK(cert_path.c_str());
        return (0);
    }
    original_cert_file = getenv("SSL_CERT_FILE");
    has_original_cert_file = (original_cert_file != ft_nullptr);
    if (has_original_cert_file)
    {
        original_cert_file_copy = original_cert_file;
        if (original_cert_file_copy.get_error() != FT_ERR_SUCCESS)
        {
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
    }
    if (tls_test_trust(ca_path.c_str()) != 0)
    {
        TLS_TEST_UNLINK(ca_path.c_str());
        TLS_TEST_UNLINK(cert_path.c_str());
        TLS_TEST_UNLINK(key_path.c_str());
        return (0);
    }
    server_context.certificate_path = cert_path;
    server_context.key_path = key_path;
    server_context.ready.store(false);
    server_context.handshake_complete.store(false);
    server_context.stop.store(false);
    server_context.response_text = ft_nullptr;
    server_context.listen_fd = -1;
    server_context.client_fd = -1;
    server_thread = ft_thread(tls_test_server_run, &server_context);
    if (server_thread.joinable() == false)
    {
        if (has_original_cert_file)
            tls_test_trust(original_cert_file_copy.c_str());
        else
            tls_test_trust(ft_nullptr);
        TLS_TEST_UNLINK(ca_path.c_str());
        TLS_TEST_UNLINK(cert_path.c_str());
        TLS_TEST_UNLINK(key_path.c_str());
        return (0);
    }
    while (!server_context.ready.load())
        time_sleep_ms(5);
    if (!server_context.ready.load())
    {
        tls_signal_server_stop(server_context);
        server_thread.join();
        if (has_original_cert_file)
            tls_test_trust(original_cert_file_copy.c_str());
        else
            tls_test_trust(ft_nullptr);
        TLS_TEST_UNLINK(ca_path.c_str());
        TLS_TEST_UNLINK(cert_path.c_str());
        TLS_TEST_UNLINK(key_path.c_str());
        return (0);
    }
    int test_result;

    test_result = 0;
    {
        api_tls_client client;
        const int32_t initialized = client.initialize("localhost", server_context.port, 2000);
        if (initialized != FT_ERR_SUCCESS || !client.is_valid())
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        while (!server_context.handshake_complete.load())
            time_sleep_ms(5);
        if (!client.refresh_handshake_diagnostics())
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        const api_tls_handshake_diagnostics &diagnostics = client.get_handshake_diagnostics();

        FT_ASSERT_EQ(FT_ERR_SUCCESS, diagnostics.protocol.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, diagnostics.cipher.get_error());

        if (diagnostics.protocol.size() == 0)
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        if (diagnostics.cipher.size() == 0)
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        if (diagnostics.certificates.size() == 0)
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        const api_tls_certificate_diagnostics &leaf = diagnostics.certificates[0];

        FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.subject.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.issuer.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.serial_number.get_error());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, leaf.fingerprint_sha256.get_error());

        if (!(leaf.subject == "CN=localhost"))
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        if (!(leaf.issuer == "CN=Libft Test Root"))
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        if (!(leaf.serial_number == "1000"))
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        fingerprint_result = tls_compute_expected_fingerprint(fingerprint);
        if (!fingerprint_result)
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        if (!(leaf.fingerprint_sha256 == fingerprint))
        {
            tls_signal_server_stop(server_context);
            server_thread.join();
            if (has_original_cert_file)
                tls_test_trust(original_cert_file_copy.c_str());
            else
                tls_test_trust(ft_nullptr);
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
        tls_signal_server_stop(server_context);
        test_result = 1;
    }
    server_thread.join();
    if (has_original_cert_file)
        tls_test_trust(original_cert_file_copy.c_str());
    else
        tls_test_trust(ft_nullptr);
    TLS_TEST_UNLINK(ca_path.c_str());
    TLS_TEST_UNLINK(cert_path.c_str());
    TLS_TEST_UNLINK(key_path.c_str());
    return (test_result);
}

FT_TEST(test_api_request_string_tls_success)
{
    ft_string ca_path;
    ft_string cert_path;
    ft_string key_path;
    tls_test_server_context server_context;
    ft_thread server_thread;
    const char *original_cert_file;
    ft_string original_cert_file_copy;
    ft_bool has_original_cert_file;
    char *response_body;
    int32_t status_code;
    const char *request_headers;
    static const char tls_http_response[] =
        "HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nOK";

    FT_ASSERT_EQ(FT_ERR_SUCCESS, original_cert_file_copy.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_context.certificate_path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_context.key_path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_context.request_data.initialize());
    if (!tls_write_temp_file("/tmp/libft_tls_root", g_tls_test_root_certificate, ca_path))
        return (0);
    if (!tls_write_temp_file("/tmp/libft_tls_cert", g_tls_test_server_certificate, cert_path))
    {
        TLS_TEST_UNLINK(ca_path.c_str());
        return (0);
    }
    if (!tls_write_temp_file("/tmp/libft_tls_key", g_tls_test_server_key, key_path))
    {
        TLS_TEST_UNLINK(ca_path.c_str());
        TLS_TEST_UNLINK(cert_path.c_str());
        return (0);
    }
    original_cert_file = getenv("SSL_CERT_FILE");
    has_original_cert_file = (original_cert_file != ft_nullptr);
    if (has_original_cert_file)
    {
        original_cert_file_copy = original_cert_file;
        if (original_cert_file_copy.get_error() != FT_ERR_SUCCESS)
        {
            TLS_TEST_UNLINK(ca_path.c_str());
            TLS_TEST_UNLINK(cert_path.c_str());
            TLS_TEST_UNLINK(key_path.c_str());
            return (0);
        }
    }
    if (tls_test_trust(ca_path.c_str()) != 0)
    {
        TLS_TEST_UNLINK(ca_path.c_str());
        TLS_TEST_UNLINK(cert_path.c_str());
        TLS_TEST_UNLINK(key_path.c_str());
        return (0);
    }
    server_context.certificate_path = cert_path;
    server_context.key_path = key_path;
    server_context.ready.store(false);
    server_context.handshake_complete.store(false);
    server_context.stop.store(false);
    server_context.response_text = tls_http_response;
    server_context.listen_fd = -1;
    server_context.client_fd = -1;
    server_thread = ft_thread(tls_test_server_run, &server_context);
    if (server_thread.joinable() == false)
    {
        if (has_original_cert_file)
            tls_test_trust(original_cert_file_copy.c_str());
        else
            tls_test_trust(ft_nullptr);
        TLS_TEST_UNLINK(ca_path.c_str());
        TLS_TEST_UNLINK(cert_path.c_str());
        TLS_TEST_UNLINK(key_path.c_str());
        return (0);
    }
    while (!server_context.ready.load())
        time_sleep_ms(5);
    status_code = 0;
    request_headers = "X-Test: value\r\n";
    response_body = api_request_string_tls("localhost", server_context.port,
        "GET", "/health", ft_nullptr, request_headers, &status_code, 2000);
    server_thread.join();
    FT_ASSERT_EQ(200, status_code);
    FT_ASSERT(response_body != ft_nullptr);
    FT_ASSERT(ft_strcmp(response_body, "OK") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_context.request_data.get_error());
    FT_ASSERT(ft_strstr(server_context.request_data.c_str(),
        "GET /health HTTP/1.1\r\nHost: localhost")
        == server_context.request_data.c_str());
    FT_ASSERT(ft_strstr(server_context.request_data.c_str(),
        "\r\nX-Test: value\r\n") != ft_nullptr);
    cma_free(response_body);
    if (has_original_cert_file)
        tls_test_trust(original_cert_file_copy.c_str());
    else
        tls_test_trust(ft_nullptr);
    TLS_TEST_UNLINK(ca_path.c_str());
    TLS_TEST_UNLINK(cert_path.c_str());
    TLS_TEST_UNLINK(key_path.c_str());
    return (1);
}


namespace
{
struct tls_copy_peer
{
    ft_string root;
    ft_string certificate;
    ft_string key;
    ft_string prior;
    ft_bool changed = FT_FALSE;
    ft_socket listener;
    uint16_t port = 0;
    SSL_CTX *context = ft_nullptr;
    SSL *sessions[2]{};
    int32_t sockets[2]{-1, -1};
    std::thread worker;
    int32_t served = 0;

    void run(int32_t server)
    {
        int32_t index = 0;
        while (index < 2)
        {
            int32_t ready = server;
            if (nw_poll(&ready, 1, ft_nullptr, 0, 4000) <= 0)
                return ;
            sockets[index] = nw_accept(server, ft_nullptr, ft_nullptr);
            if (sockets[index] < 0
                || cmp_socket_set_io_timeout(sockets[index], 3000) != FT_ERR_SUCCESS)
                return ;
            sessions[index] = SSL_new(context);
            if (!sessions[index] || SSL_set_fd(sessions[index], sockets[index]) != 1
                || SSL_accept(sessions[index]) != 1)
                return ;
            ++index;
        }
        const char *paths[] = {"GET /source ", "GET /copy "};
        const char *responses[] = {
            "HTTP/1.1 200 OK\r\nContent-Length: 1\r\n\r\nS",
            "HTTP/1.1 200 OK\r\nContent-Length: 1\r\n\r\nC"
        };
        while (index > 0)
        {
            --index;
            char bytes[2048]{};
            int32_t offset = 0;
            while (!ft_strstr(bytes, "\r\n\r\n"))
            {
                const int32_t count = SSL_read(sessions[index], bytes + offset, 2047 - offset);
                if (count <= 0)
                    return ;
                offset += count;
            }
            const int32_t length = ft_strlen(responses[index]);
            if (ft_strstr(bytes, paths[index]) != bytes
                || SSL_write(sessions[index], responses[index], length) != length)
                return ;
            ++served;
        }
    }

    int32_t start()
    {
        const char *original = getenv("SSL_CERT_FILE");
        if (original)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize(original));
        }
        FT_ASSERT(tls_write_temp_file("/tmp/libft_copy_root", g_tls_test_root_certificate, root));
        FT_ASSERT(tls_write_temp_file("/tmp/libft_copy_cert", g_tls_test_server_certificate, certificate));
        FT_ASSERT(tls_write_temp_file("/tmp/libft_copy_key", g_tls_test_server_key, key));
        FT_ASSERT_EQ(0, tls_test_trust(root.c_str()));
        changed = FT_TRUE;
        context = SSL_CTX_new(TLS_server_method());
        FT_ASSERT(context);
        FT_ASSERT_EQ(1, SSL_CTX_use_certificate_file(context, certificate.c_str(), SSL_FILETYPE_PEM));
        FT_ASSERT_EQ(1, SSL_CTX_use_PrivateKey_file(context, key.c_str(), SSL_FILETYPE_PEM));
        FT_ASSERT_EQ(1, SSL_CTX_check_private_key(context));
        SocketConfig config;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, config.initialize());
        config._type = SocketType::SERVER;
        config._port = 0;
        ft_strlcpy(config._ip, "127.0.0.1", sizeof(config._ip));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, listener.initialize(config));
        const int32_t descriptor = listener.get_file_descriptor();
        FT_ASSERT(tls_get_socket_port(descriptor, port));
        worker = std::thread([this, descriptor]() { run(descriptor); });
        return (1);
    }

    ~tls_copy_peer()
    {
        if (worker.joinable())
            worker.join();
        int32_t index = 0;
        while (index < 2)
        {
            SSL_free(sessions[index]);
            if (sockets[index] >= 0)
                (void)nw_close(sockets[index]);
            ++index;
        }
        SSL_CTX_free(context);
        if (changed && prior.is_initialised())
            (void)tls_test_trust(prior.c_str());
        else if (changed)
            (void)tls_test_trust(ft_nullptr);
        if (root.is_initialised())
            TLS_TEST_UNLINK(root.c_str());
        if (certificate.is_initialised())
            TLS_TEST_UNLINK(certificate.c_str());
        if (key.is_initialised())
            TLS_TEST_UNLINK(key.c_str());
    }
};
}

// API-TLS-L29
FT_TEST(test_api_tls_client_copy_reconnects_independently)
{
    tls_copy_peer peer;
    FT_ASSERT_EQ(1, peer.start());
    api_tls_client source;
    api_tls_client copy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("localhost", peer.port, 3000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(source));
    FT_ASSERT(source._ssl && copy._ssl && source._ssl != copy._ssl);
    FT_ASSERT_NEQ(source._socket.get(), copy._socket.get());
    int32_t status = -1;
    char *body = copy.request("GET", "/copy", ft_nullptr, ft_nullptr, &status);
    const ft_bool copied = body && !ft_strcmp(body, "C");
    cma_free(body);
    FT_ASSERT(copied && status == 200);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.destroy());
    status = -1;
    body = source.request("GET", "/source", ft_nullptr, ft_nullptr, &status);
    const ft_bool original = body && !ft_strcmp(body, "S");
    cma_free(body);
    FT_ASSERT(original && status == 200);
    peer.worker.join();
    FT_ASSERT_EQ(2, peer.served);
    return (1);
}

#endif
