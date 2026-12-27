#include "../test_internal.hpp"
#include "../../Modules/Networking/networking_quic_experimental.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Template/vector.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#if NETWORKING_HAS_OPENSSL
#include <openssl/ssl.h>
#include <openssl/pem.h>

static const char g_quic_test_certificate[] =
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

static const char g_quic_test_key[] =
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

struct quic_test_tls_pair
{
    SSL_CTX *client_context;
    SSL_CTX *server_context;
    SSL *client_ssl;
    SSL *server_ssl;

    quic_test_tls_pair() noexcept
    {
        this->client_context = ft_nullptr;
        this->server_context = ft_nullptr;
        this->client_ssl = ft_nullptr;
        this->server_ssl = ft_nullptr;
        return ;
    }

    ~quic_test_tls_pair() noexcept
    {
        return ;
    }
};

static X509 *quic_test_load_certificate(const char *pem_data)
{
    BIO *bio_handle;
    X509 *certificate;

    if (pem_data == ft_nullptr)
        return (ft_nullptr);
    bio_handle = BIO_new_mem_buf(pem_data, -1);
    if (bio_handle == ft_nullptr)
        return (ft_nullptr);
    certificate = PEM_read_bio_X509(bio_handle, ft_nullptr, ft_nullptr, ft_nullptr);
    BIO_free(bio_handle);
    return (certificate);
}

static EVP_PKEY *quic_test_load_key(const char *pem_data)
{
    BIO *bio_handle;
    EVP_PKEY *key_handle;

    if (pem_data == ft_nullptr)
        return (ft_nullptr);
    bio_handle = BIO_new_mem_buf(pem_data, -1);
    if (bio_handle == ft_nullptr)
        return (ft_nullptr);
    key_handle = PEM_read_bio_PrivateKey(bio_handle, ft_nullptr, ft_nullptr, ft_nullptr);
    BIO_free(bio_handle);
    return (key_handle);
}

static bool quic_test_perform_handshake(SSL *client_ssl, SSL *server_ssl)
{
    bool client_done;
    bool server_done;

    client_done = false;
    server_done = false;
    while (!client_done || !server_done)
    {
        int client_result;
        int server_result;

        client_result = SSL_do_handshake(client_ssl);
        if (client_result == 1)
            client_done = true;
        else
        {
            int client_error;

            client_error = SSL_get_error(client_ssl, client_result);
            if (client_error != SSL_ERROR_WANT_READ && client_error != SSL_ERROR_WANT_WRITE)
                return (false);
        }
        server_result = SSL_do_handshake(server_ssl);
        if (server_result == 1)
            server_done = true;
        else
        {
            int server_error;

            server_error = SSL_get_error(server_ssl, server_result);
            if (server_error != SSL_ERROR_WANT_READ && server_error != SSL_ERROR_WANT_WRITE)
                return (false);
        }
    }
    return (true);
}

static bool quic_test_setup_tls_pair(quic_test_tls_pair &pair)
{
    SSL_library_init();
    const SSL_METHOD *client_method;
    const SSL_METHOD *server_method;

    client_method = TLS_client_method();
    server_method = TLS_server_method();
    pair.client_context = SSL_CTX_new(client_method);
    pair.server_context = SSL_CTX_new(server_method);
    if (pair.client_context == ft_nullptr || pair.server_context == ft_nullptr)
        return (false);
    SSL_CTX_set_min_proto_version(pair.client_context, TLS1_2_VERSION);
    SSL_CTX_set_max_proto_version(pair.client_context, TLS1_2_VERSION);
    SSL_CTX_set_min_proto_version(pair.server_context, TLS1_2_VERSION);
    SSL_CTX_set_max_proto_version(pair.server_context, TLS1_2_VERSION);
    if (SSL_CTX_set_cipher_list(pair.client_context, "AES128-GCM-SHA256") != 1)
        return (false);
    if (SSL_CTX_set_cipher_list(pair.server_context, "AES128-GCM-SHA256") != 1)
        return (false);
    SSL_CTX_set_verify(pair.client_context, SSL_VERIFY_NONE, ft_nullptr);
    X509 *certificate;
    EVP_PKEY *key_handle;

    certificate = quic_test_load_certificate(g_quic_test_certificate);
    key_handle = quic_test_load_key(g_quic_test_key);
    if (certificate == ft_nullptr || key_handle == ft_nullptr)
        return (false);
    if (SSL_CTX_use_certificate(pair.server_context, certificate) != 1)
        return (false);
    if (SSL_CTX_use_PrivateKey(pair.server_context, key_handle) != 1)
        return (false);
    X509_free(certificate);
    EVP_PKEY_free(key_handle);
    pair.client_ssl = SSL_new(pair.client_context);
    pair.server_ssl = SSL_new(pair.server_context);
    if (pair.client_ssl == ft_nullptr || pair.server_ssl == ft_nullptr)
        return (false);
    BIO *client_bio;
    BIO *server_bio;

    client_bio = ft_nullptr;
    server_bio = ft_nullptr;
    if (BIO_new_bio_pair(&client_bio, 0, &server_bio, 0) != 1)
        return (false);
    SSL_set_bio(pair.client_ssl, client_bio, client_bio);
    SSL_set_bio(pair.server_ssl, server_bio, server_bio);
    SSL_set_connect_state(pair.client_ssl);
    SSL_set_accept_state(pair.server_ssl);
    if (!quic_test_perform_handshake(pair.client_ssl, pair.server_ssl))
        return (false);
    return (true);
}

static void quic_test_teardown_tls_pair(quic_test_tls_pair &pair)
{
    if (pair.client_ssl != ft_nullptr)
    {
        SSL_free(pair.client_ssl);
        pair.client_ssl = ft_nullptr;
    }
    if (pair.server_ssl != ft_nullptr)
    {
        SSL_free(pair.server_ssl);
        pair.server_ssl = ft_nullptr;
    }
    if (pair.client_context != ft_nullptr)
    {
        SSL_CTX_free(pair.client_context);
        pair.client_context = ft_nullptr;
    }
    if (pair.server_context != ft_nullptr)
    {
        SSL_CTX_free(pair.server_context);
        pair.server_context = ft_nullptr;
    }
    return ;
}

#include "test_parser_argument_fixture.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Template/move.hpp"

namespace
{
struct scoped_quic_pair
{
    quic_test_tls_pair pair;
    quic_feature_configuration config;
    ft_bool previous = networking_quic_is_experimental_enabled();
    quic_provider_step failure = quic_failure_for_test;
    quic_provider_step observed = quic_observed_for_test;
    unsigned char sample[3] = {5U, 9U, 13U};
    quic_datagram_plaintext input;

    int32_t start()
    {
        FT_ASSERT(quic_test_setup_tls_pair(pair));
        FT_ASSERT(networking_quic_enable_experimental());
        config.enable_datagram_pacing = FT_TRUE;
        input.payload = sample;
        input.payload_length = sizeof(sample);
        quic_failure_for_test = quic_provider_step::idle;
        quic_observed_for_test = quic_provider_step::idle;
        return (1);
    }

    ~scoped_quic_pair()
    {
        quic_failure_for_test = failure;
        quic_observed_for_test = observed;
        if (!previous)
            (void)networking_quic_disable_experimental();
        quic_test_teardown_tls_pair(pair);
    }
};
}

// NET-Q01
FT_TEST(test_networking_quic_owner_configure_uninitialised)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::configure",
        "quic_experimental_session::configure", [&]() { (void)owner.configure(env.pair.client_ssl, env.config, FT_TRUE); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle); }));
    return (1);
}

// NET-Q02
FT_TEST(test_networking_quic_owner_configure_destroyed)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "quic_experimental_session::configure",
        "quic_experimental_session::configure", [&]() { (void)owner.configure(env.pair.client_ssl, env.config, FT_TRUE); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle); }));
    return (1);
}

// NET-Q03
FT_TEST(test_networking_quic_owner_encrypt_datagram_uninitialised)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::encrypt_datagram",
        "quic_experimental_session::encrypt_datagram", [&]() { (void)owner.encrypt_datagram(env.input, output); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle && output.size() == 1U && output[0] == 81U); }));
    return (1);
}

// NET-Q04
FT_TEST(test_networking_quic_owner_encrypt_datagram_destroyed)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "quic_experimental_session::encrypt_datagram",
        "quic_experimental_session::encrypt_datagram", [&]() { (void)owner.encrypt_datagram(env.input, output); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle && output.size() == 1U && output[0] == 81U); }));
    return (1);
}

// NET-Q05
FT_TEST(test_networking_quic_owner_decrypt_datagram_uninitialised)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    quic_experimental_session peer;
    ft_vector<unsigned char> wire;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT(peer.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT(peer.encrypt_datagram(env.input, wire));
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::decrypt_datagram",
        "quic_experimental_session::decrypt_datagram", [&]() { (void)owner.decrypt_datagram(wire, ft_nullptr, 0U, output); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle && output.size() == 1U && output[0] == 81U); }));
    return (1);
}

// NET-Q06
FT_TEST(test_networking_quic_owner_decrypt_datagram_destroyed)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    quic_experimental_session peer;
    ft_vector<unsigned char> wire;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT(peer.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT(peer.encrypt_datagram(env.input, wire));
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "quic_experimental_session::decrypt_datagram",
        "quic_experimental_session::decrypt_datagram", [&]() { (void)owner.decrypt_datagram(wire, ft_nullptr, 0U, output); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle && output.size() == 1U && output[0] == 81U); }));
    return (1);
}

// NET-Q07
FT_TEST(test_networking_quic_owner_get_feature_configuration_uninitialised)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::get_feature_configuration",
        "quic_experimental_session::get_feature_configuration", [&]() { (void)owner.get_feature_configuration(env.config); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle); }));
    return (1);
}

// NET-Q08
FT_TEST(test_networking_quic_owner_get_feature_configuration_destroyed)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "quic_experimental_session::get_feature_configuration",
        "quic_experimental_session::get_feature_configuration", [&]() { (void)owner.get_feature_configuration(env.config); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle); }));
    return (1);
}

// NET-Q09
FT_TEST(test_networking_quic_owner_decrypt_datagram_argument_uninitialised)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.server_ssl, env.config, FT_FALSE));
    ft_vector<unsigned char> wire;
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::decrypt_datagram",
        "ft_vector::", [&]() { (void)owner.decrypt_datagram(wire, ft_nullptr, 0U, output); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle && output.size() == 1U && output[0] == 81U); }));
    return (1);
}

// NET-Q10
FT_TEST(test_networking_quic_owner_decrypt_datagram_argument_destroyed)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.server_ssl, env.config, FT_FALSE));
    ft_vector<unsigned char> wire;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.destroy());
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "quic_experimental_session::decrypt_datagram",
        "ft_vector::", [&]() { (void)owner.decrypt_datagram(wire, ft_nullptr, 0U, output); },
        [&]() { return (quic_observed_for_test == quic_provider_step::idle && output.size() == 1U && output[0] == 81U); }));
    return (1);
}

// NET-Q11
FT_TEST(test_networking_quic_owner_duplicate)
{
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "quic_experimental_session::initialize",
        "quic_experimental_session::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-Q12
FT_TEST(test_networking_quic_owner_fresh_cleanup)
{
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-Q13
FT_TEST(test_networking_quic_owner_twice)
{
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-Q14
FT_TEST(test_networking_quic_owner_configured_reuse)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._receive_iv.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_iv.is_initialised());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT(owner.encrypt_datagram(env.input, output));
    return (1);
}

// NET-Q15
FT_TEST(test_networking_quic_owner_transfer_15)
{
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::initialize",
        "quic_experimental_session::initialize", [&]() { (void)owner.initialize(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-Q16
FT_TEST(test_networking_quic_owner_transfer_16)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!owner._configured && !owner._ssl_session);
    return (1);
}

// NET-Q17
FT_TEST(test_networking_quic_owner_transfer_17)
{
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::initialize",
        "quic_experimental_session::initialize", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-Q18
FT_TEST(test_networking_quic_owner_transfer_18)
{
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!owner._configured && !owner._ssl_session);
    return (1);
}

// NET-Q19
FT_TEST(test_networking_quic_owner_transfer_19)
{
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "quic_experimental_session::initialize",
        "quic_experimental_session::initialize", [&]() { (void)owner.move(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-Q20
FT_TEST(test_networking_quic_owner_transfer_20)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!owner._configured && !owner._ssl_session);
    return (1);
}

// NET-Q21
FT_TEST(test_networking_quic_owner_transfer_21)
{
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    quic_experimental_session &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_iv.is_initialised());
    FT_ASSERT(!owner._configured);
    return (1);
}

// NET-Q22
FT_TEST(test_networking_quic_owner_transfer_22)
{
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    quic_experimental_session &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_iv.is_initialised());
    FT_ASSERT(!owner._configured);
    return (1);
}

// NET-Q23
FT_TEST(test_networking_quic_owner_transfer_23)
{
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    quic_experimental_session &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_iv.is_initialised());
    FT_ASSERT(!owner._configured);
    return (1);
}

// NET-Q24
FT_TEST(test_networking_quic_owner_transfer_24)
{
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_iv.is_initialised());
    FT_ASSERT(!owner._configured);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// NET-Q25
FT_TEST(test_networking_quic_owner_transfer_25)
{
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_iv.is_initialised());
    FT_ASSERT(!owner._configured);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-Q26
FT_TEST(test_networking_quic_owner_transfer_26)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    quic_experimental_session source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_key.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._send_iv.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._receive_iv.is_initialised());
    FT_ASSERT(!owner._configured);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-Q27
FT_TEST(test_networking_quic_owner_configure_failure_27)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(!owner.configure(ft_nullptr, env.config, FT_TRUE));
    FT_ASSERT(quic_observed_for_test == quic_provider_step::idle);
    quic_failure_for_test = quic_provider_step::idle;
    FT_ASSERT(owner._configured && owner._outbound);
    FT_ASSERT(owner._ssl_session == env.pair.client_ssl);
    quic_experimental_session receiver;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.initialize());
    FT_ASSERT(receiver.configure(env.pair.server_ssl, env.config, FT_FALSE));
    ft_vector<unsigned char> wire;
    ft_vector<unsigned char> restored;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT(owner.encrypt_datagram(env.input, wire));
    FT_ASSERT(receiver.decrypt_datagram(wire, ft_nullptr, 0U, restored));
    FT_ASSERT_EQ(sizeof(env.sample), restored.size());
    FT_ASSERT_EQ(0, std::memcmp(env.sample, restored.begin(), sizeof(env.sample)));
    return (1);
}

// NET-Q28
FT_TEST(test_networking_quic_owner_configure_failure_28)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    std::unique_ptr<SSL, decltype(&SSL_free)> unconnected(SSL_new(env.pair.client_context), SSL_free);
    FT_ASSERT(unconnected.get());
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(!owner.configure(unconnected.get(), env.config, FT_TRUE));
    FT_ASSERT(quic_observed_for_test == quic_provider_step::idle);
    quic_failure_for_test = quic_provider_step::idle;
    FT_ASSERT(owner._configured && owner._outbound);
    FT_ASSERT(owner._ssl_session == env.pair.client_ssl);
    quic_experimental_session receiver;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.initialize());
    FT_ASSERT(receiver.configure(env.pair.server_ssl, env.config, FT_FALSE));
    ft_vector<unsigned char> wire;
    ft_vector<unsigned char> restored;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT(owner.encrypt_datagram(env.input, wire));
    FT_ASSERT(receiver.decrypt_datagram(wire, ft_nullptr, 0U, restored));
    FT_ASSERT_EQ(sizeof(env.sample), restored.size());
    FT_ASSERT_EQ(0, std::memcmp(env.sample, restored.begin(), sizeof(env.sample)));
    return (1);
}

// NET-Q30
FT_TEST(test_networking_quic_owner_configure_failure_30)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    quic_failure_for_test = quic_provider_step::configure;
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(!owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT(quic_observed_for_test == quic_provider_step::configure);
    quic_failure_for_test = quic_provider_step::idle;
    FT_ASSERT(!owner._configured && !owner._ssl_session);
    FT_ASSERT_EQ(0U, owner._send_key.size());
    FT_ASSERT_EQ(0U, owner._receive_key.size());
    FT_ASSERT_EQ(0U, owner._send_iv.size());
    FT_ASSERT_EQ(0U, owner._receive_iv.size());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT(owner._configured && owner._outbound);
    FT_ASSERT(owner._ssl_session == env.pair.client_ssl);
    quic_experimental_session receiver;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.initialize());
    FT_ASSERT(receiver.configure(env.pair.server_ssl, env.config, FT_FALSE));
    ft_vector<unsigned char> wire;
    ft_vector<unsigned char> restored;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT(owner.encrypt_datagram(env.input, wire));
    FT_ASSERT(receiver.decrypt_datagram(wire, ft_nullptr, 0U, restored));
    FT_ASSERT_EQ(sizeof(env.sample), restored.size());
    FT_ASSERT_EQ(0, std::memcmp(env.sample, restored.begin(), sizeof(env.sample)));
    return (1);
}

// NET-Q31
FT_TEST(test_networking_quic_owner_configure_failure_31)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    quic_failure_for_test = quic_provider_step::configure;
    quic_observed_for_test = quic_provider_step::idle;
    FT_ASSERT(!owner.configure(env.pair.server_ssl, env.config, FT_FALSE));
    FT_ASSERT(quic_observed_for_test == quic_provider_step::configure);
    quic_failure_for_test = quic_provider_step::idle;
    FT_ASSERT(owner._configured && owner._outbound);
    FT_ASSERT(owner._ssl_session == env.pair.client_ssl);
    quic_experimental_session receiver;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.initialize());
    FT_ASSERT(receiver.configure(env.pair.server_ssl, env.config, FT_FALSE));
    ft_vector<unsigned char> wire;
    ft_vector<unsigned char> restored;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored.initialize());
    FT_ASSERT(owner.encrypt_datagram(env.input, wire));
    FT_ASSERT(receiver.decrypt_datagram(wire, ft_nullptr, 0U, restored));
    FT_ASSERT_EQ(sizeof(env.sample), restored.size());
    FT_ASSERT_EQ(0, std::memcmp(env.sample, restored.begin(), sizeof(env.sample)));
    return (1);
}

// NET-Q29
FT_TEST(test_networking_quic_owner_query_sentinel)
{
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    quic_feature_configuration config;
    config.enable_datagram_pacing = FT_TRUE;
    config.enable_loss_recovery = FT_TRUE;
    FT_ASSERT(!owner.get_feature_configuration(config));
    FT_ASSERT(config.enable_datagram_pacing && config.enable_loss_recovery);
    return (1);
}

// NET-Q32
FT_TEST(test_networking_quic_owner_encrypt_32)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    ft_vector<unsigned char> output;
    FT_ASSERT(owner.encrypt_datagram(env.input, output));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output.is_initialised());
    FT_ASSERT_EQ(1U, owner._send_sequence);
    FT_ASSERT_EQ(sizeof(env.sample) + 16U, output.size());
    return (1);
}

// NET-Q33
FT_TEST(test_networking_quic_owner_encrypt_33)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT(owner.encrypt_datagram(env.input, output));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output.is_initialised());
    FT_ASSERT_EQ(1U, owner._send_sequence);
    FT_ASSERT_EQ(sizeof(env.sample) + 16U, output.size());
    return (1);
}

// NET-Q34
FT_TEST(test_networking_quic_owner_decrypt_34)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.server_ssl, env.config, FT_FALSE));
    quic_experimental_session peer;
    ft_vector<unsigned char> wire;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT(peer.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT(peer.encrypt_datagram(env.input, wire));
    ft_vector<unsigned char> output;
    FT_ASSERT(owner.decrypt_datagram(wire, ft_nullptr, 0U, output));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output.is_initialised());
    FT_ASSERT_EQ(1U, owner._receive_sequence);
    FT_ASSERT_EQ(sizeof(env.sample), output.size());
    FT_ASSERT_EQ(0, std::memcmp(env.sample, output.begin(), output.size()));
    return (1);
}

// NET-Q35
FT_TEST(test_networking_quic_owner_decrypt_35)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.server_ssl, env.config, FT_FALSE));
    quic_experimental_session peer;
    ft_vector<unsigned char> wire;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT(peer.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT(peer.encrypt_datagram(env.input, wire));
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT(owner.decrypt_datagram(wire, ft_nullptr, 0U, output));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output.is_initialised());
    FT_ASSERT_EQ(1U, owner._receive_sequence);
    FT_ASSERT_EQ(sizeof(env.sample), output.size());
    FT_ASSERT_EQ(0, std::memcmp(env.sample, output.begin(), output.size()));
    return (1);
}

// NET-Q36
FT_TEST(test_networking_quic_owner_encrypt_36)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.client_ssl, env.config, FT_TRUE));
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    const auto before = owner._send_sequence;
    quic_observed_for_test = quic_provider_step::idle;
    quic_failure_for_test = quic_provider_step::encrypt;
    FT_ASSERT(!owner.encrypt_datagram(env.input, output));
    FT_ASSERT(quic_observed_for_test == quic_provider_step::encrypt);
    quic_failure_for_test = quic_provider_step::idle;
    FT_ASSERT_EQ(before, owner._send_sequence);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(81U, output[0]);
    FT_ASSERT(owner.encrypt_datagram(env.input, output));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output.is_initialised());
    FT_ASSERT_EQ(1U, owner._send_sequence);
    FT_ASSERT_EQ(sizeof(env.sample) + 16U, output.size());
    return (1);
}

// NET-Q37
FT_TEST(test_networking_quic_owner_decrypt_37)
{
    scoped_quic_pair env;
    FT_ASSERT(env.start());
    quic_experimental_session owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.configure(env.pair.server_ssl, env.config, FT_FALSE));
    quic_experimental_session peer;
    ft_vector<unsigned char> wire;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wire.initialize());
    FT_ASSERT(peer.configure(env.pair.client_ssl, env.config, FT_TRUE));
    FT_ASSERT(peer.encrypt_datagram(env.input, wire));
    ft_vector<unsigned char> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(81U));
    const auto before = owner._receive_sequence;
    quic_observed_for_test = quic_provider_step::idle;
    quic_failure_for_test = quic_provider_step::decrypt;
    FT_ASSERT(!owner.decrypt_datagram(wire, ft_nullptr, 0U, output));
    FT_ASSERT(quic_observed_for_test == quic_provider_step::decrypt);
    quic_failure_for_test = quic_provider_step::idle;
    FT_ASSERT_EQ(before, owner._receive_sequence);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(81U, output[0]);
    FT_ASSERT(owner.decrypt_datagram(wire, ft_nullptr, 0U, output));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, output.is_initialised());
    FT_ASSERT_EQ(1U, owner._receive_sequence);
    FT_ASSERT_EQ(sizeof(env.sample), output.size());
    FT_ASSERT_EQ(0, std::memcmp(env.sample, output.begin(), output.size()));
    return (1);
}

FT_TEST(test_networking_quic_feature_toggle)
{
    FT_ASSERT(networking_quic_disable_experimental());
    FT_ASSERT(!networking_quic_is_experimental_enabled());
    FT_ASSERT(networking_quic_enable_experimental());
    FT_ASSERT(networking_quic_is_experimental_enabled());
    FT_ASSERT(networking_quic_disable_experimental());
    FT_ASSERT(!networking_quic_is_experimental_enabled());
    return (1);
}

FT_TEST(test_networking_quic_configure_requires_feature)
{
    quic_test_tls_pair pair;

    FT_ASSERT(quic_test_setup_tls_pair(pair));
    FT_ASSERT(networking_quic_disable_experimental());
    quic_experimental_session session;
    quic_feature_configuration configuration;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT(!session.configure(pair.client_ssl, configuration, true));
    FT_ASSERT(networking_quic_enable_experimental());
    FT_ASSERT(session.configure(pair.client_ssl, configuration, true));
    quic_test_teardown_tls_pair(pair);
    FT_ASSERT(networking_quic_disable_experimental());
    return (1);
}

FT_TEST(test_networking_quic_encrypt_roundtrip)
{
    quic_test_tls_pair pair;
    int32_t cleanup_error;

    FT_ASSERT(quic_test_setup_tls_pair(pair));
    FT_ASSERT(networking_quic_enable_experimental());
    quic_experimental_session client_session;
    quic_experimental_session server_session;
    quic_feature_configuration client_configuration;
    quic_feature_configuration server_configuration;

    client_configuration.enable_datagram_pacing = true;
    server_configuration.enable_loss_recovery = true;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client_session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, server_session.initialize());
    FT_ASSERT(client_session.configure(pair.client_ssl, client_configuration, true));
    FT_ASSERT(server_session.configure(pair.server_ssl, server_configuration, false));
    quic_datagram_plaintext plaintext;

    static const unsigned char payload[] = {'h', 'e', 'l', 'l', 'o'};
    static const unsigned char associated_data[] = {0x01, 0x02, 0x03};
    plaintext.payload = payload;
    plaintext.payload_length = sizeof(payload);
    plaintext.associated_data = associated_data;
    plaintext.associated_data_length = sizeof(associated_data);
    ft_vector<unsigned char> ciphertext;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ciphertext.initialize());

    FT_ASSERT(client_session.encrypt_datagram(plaintext, ciphertext));
    ft_vector<unsigned char> decrypted_payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, decrypted_payload.initialize());

    FT_ASSERT(server_session.decrypt_datagram(ciphertext, associated_data,
            sizeof(associated_data), decrypted_payload));
    FT_ASSERT_EQ(sizeof(payload), decrypted_payload.size());
    size_t index;

    index = 0;
    while (index < sizeof(payload))
    {
        FT_ASSERT_EQ(static_cast<int>(payload[index]),
            static_cast<int>(decrypted_payload[index]));
        index++;
    }
    unsigned char large_payload[64] = {0xA5};
    plaintext.payload = large_payload;
    plaintext.payload_length = sizeof(large_payload);
    ft_vector<unsigned char> allocation_output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, allocation_output.initialize());
    {
        const auto before = client_session._send_sequence;
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        FT_ASSERT(!client_session.encrypt_datagram(
        plaintext, allocation_output));
        FT_ASSERT_EQ(80U, heap.control.denied_size);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(before, client_session._send_sequence);
    }
    FT_ASSERT_EQ(0U, allocation_output.size());
    FT_ASSERT(client_session.encrypt_datagram(plaintext, ciphertext));
    {
        const auto before = server_session._receive_sequence;
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        FT_ASSERT(!server_session.decrypt_datagram(
        ciphertext, associated_data, sizeof(associated_data), allocation_output));
        FT_ASSERT_EQ(64U, heap.control.denied_size);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(before, server_session._receive_sequence);
    }
    FT_ASSERT_EQ(0U, allocation_output.size());
    FT_ASSERT(server_session.decrypt_datagram(ciphertext, associated_data,
        sizeof(associated_data), ciphertext));
    FT_ASSERT_EQ(sizeof(large_payload), ciphertext.size());
    FT_ASSERT_EQ(0, ft_memcmp(ciphertext.begin(), large_payload,
        sizeof(large_payload)));
    plaintext.payload = ft_nullptr;
    plaintext.payload_length = 0U;
    FT_ASSERT(client_session.encrypt_datagram(plaintext, ciphertext));
    FT_ASSERT(server_session.decrypt_datagram(ciphertext, associated_data,
        sizeof(associated_data), decrypted_payload));
    FT_ASSERT_EQ(0U, decrypted_payload.size());
    quic_feature_configuration echoed_configuration;

    FT_ASSERT(client_session.get_feature_configuration(echoed_configuration));
    FT_ASSERT(echoed_configuration.enable_datagram_pacing);
    FT_ASSERT(!echoed_configuration.enable_loss_recovery);
    cleanup_error = decrypted_payload.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_error);
    cleanup_error = ciphertext.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_error);
    cleanup_error = server_session.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_error);
    cleanup_error = client_session.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_error);
    quic_test_teardown_tls_pair(pair);
    FT_ASSERT(networking_quic_disable_experimental());
    return (1);
}

#ifdef LIBFT_TEST_BUILD
FT_TEST(test_networking_quic_nonce_xors_sequence_into_trailing_bytes)
{
    quic_experimental_session session;
    ft_vector<unsigned char> base_iv;
    unsigned char nonce[EVP_MAX_IV_LENGTH];
    const unsigned char expected[] = {
        0xA5, 0xA5, 0xA5, 0xA5, 0xA4, 0xA7,
        0xA6, 0xA1, 0xA0, 0xA3, 0xA2, 0xAD
    };

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base_iv.initialize());
    base_iv.resize(sizeof(expected), 0xA5U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base_iv.get_error());
    FT_ASSERT_EQ(sizeof(expected), session.prepare_nonce(
        UINT64_C(0x0102030405060708), base_iv, nonce));
    FT_ASSERT_EQ(0, ft_memcmp(expected, nonce, sizeof(expected)));
    FT_ASSERT_EQ(sizeof(expected), session.prepare_nonce(0U, base_iv, nonce));
    FT_ASSERT_EQ(0, ft_memcmp(base_iv.begin(), nonce, sizeof(expected)));
    return (1);
}
#endif
#endif

#if NETWORKING_HAS_OPENSSL && defined(LIBFT_TEST_BUILD)
#include "../../Modules/Networking/ssl_wrapper.hpp"
#include "../../Modules/Networking/networking_tls_aead.hpp"
#include "test_parser_dom_fixture.hpp"

extern thread_local uint32_t ssl_write_calls_for_test;
extern thread_local uint32_t tls_fail_stage_for_test;
extern thread_local uint32_t tls_seen_stage_for_test;

namespace
{
struct tls_wrapper_fixture
{
    quic_test_tls_pair pair;
    uint32_t previous = tls_fail_stage_for_test;
    uint32_t seen = tls_seen_stage_for_test;

    tls_wrapper_fixture()
    {
        tls_fail_stage_for_test = 0U;
        tls_seen_stage_for_test = 0U;
    }

    ~tls_wrapper_fixture()
    {
        tls_fail_stage_for_test = previous;
        tls_seen_stage_for_test = seen;
        quic_test_teardown_tls_pair(pair);
    }
};
}

// NTLS-01
FT_TEST(test_networking_ssl_wrapper_null_session_read_status)
{
    unsigned char byte = 73U;
    int32_t status = SSL_ERROR_NONE;
    FT_ASSERT_EQ(-1, networking_ssl_read_with_status(ft_nullptr, &byte, 1U, status));
    FT_ASSERT_EQ(SSL_ERROR_SSL, status);
    FT_ASSERT_EQ(73U, byte);
    return (1);
}

// NTLS-02
FT_TEST(test_networking_ssl_wrapper_null_session_write_status)
{
    unsigned char byte = 73U;
    int32_t status = SSL_ERROR_NONE;
    const auto calls = ssl_write_calls_for_test;
    FT_ASSERT_EQ(-1, networking_ssl_write_with_status(ft_nullptr, &byte, 1U, status));
    FT_ASSERT_EQ(SSL_ERROR_SSL, status);
    FT_ASSERT_EQ(73U, byte);
    FT_ASSERT_EQ(calls, ssl_write_calls_for_test);
    return (1);
}

// NTLS-03
FT_TEST(test_networking_ssl_wrapper_read_c_facade_reports_retry)
{
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    unsigned char byte = 59U;
    FT_ASSERT_EQ(0, SSL_pending(fixture.pair.client_ssl));
    FT_ASSERT_EQ(0, nw_ssl_read(fixture.pair.client_ssl, &byte, 1U));
    FT_ASSERT(SSL_want_read(fixture.pair.client_ssl));
    FT_ASSERT_EQ(59U, byte);
    return (1);
}

// NTLS-04
FT_TEST(test_networking_tls_export_keys_rejects_null_session_transactionally)
{
    tls_wrapper_fixture fixture;
    ft_vector<unsigned char> send_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.push_back(23U));
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(24U));
    ft_vector<unsigned char> receive_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.push_back(25U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(26U));
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT_EQ(0U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_key.size());
    FT_ASSERT_EQ(23U, send_key[0]);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(24U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_key.size());
    FT_ASSERT_EQ(25U, receive_key[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(26U, receive_iv[0]);
    return (1);
}

// NTLS-05
FT_TEST(test_networking_tls_initialize_contexts_rejects_null_session_without_setup)
{
    tls_wrapper_fixture fixture;
    encryption_aead_context sender;
    encryption_aead_context receiver;
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(23U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(24U));
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT_EQ(0U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(23U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(24U, receive_iv[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sender._initialised_state);
    FT_ASSERT(sender._context == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, receiver._initialised_state);
    FT_ASSERT(receiver._context == ft_nullptr);
    return (1);
}

// NTLS-06
FT_TEST(test_networking_tls_export_keys_rejects_unnegotiated_session_without_output_change)
{
    tls_wrapper_fixture fixture;
    fixture.pair.client_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(fixture.pair.client_context != ft_nullptr);
    fixture.pair.client_ssl = SSL_new(fixture.pair.client_context);
    FT_ASSERT(fixture.pair.client_ssl != ft_nullptr);
    FT_ASSERT(!SSL_is_init_finished(fixture.pair.client_ssl));
    ft_vector<unsigned char> send_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.push_back(23U));
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(24U));
    ft_vector<unsigned char> receive_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.push_back(25U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(26U));
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT_EQ(0U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_key.size());
    FT_ASSERT_EQ(23U, send_key[0]);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(24U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_key.size());
    FT_ASSERT_EQ(25U, receive_key[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(26U, receive_iv[0]);
    return (1);
}

// NTLS-07
FT_TEST(test_networking_tls_initialize_contexts_rejects_unnegotiated_session_without_output_change)
{
    tls_wrapper_fixture fixture;
    fixture.pair.client_context = SSL_CTX_new(TLS_client_method());
    FT_ASSERT(fixture.pair.client_context != ft_nullptr);
    fixture.pair.client_ssl = SSL_new(fixture.pair.client_context);
    FT_ASSERT(fixture.pair.client_ssl != ft_nullptr);
    FT_ASSERT(!SSL_is_init_finished(fixture.pair.client_ssl));
    encryption_aead_context sender;
    encryption_aead_context receiver;
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(23U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(24U));
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT_EQ(0U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(23U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(24U, receive_iv[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sender._initialised_state);
    FT_ASSERT(sender._context == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, receiver._initialised_state);
    FT_ASSERT(receiver._context == ft_nullptr);
    return (1);
}

// NTLS-08
FT_TEST(test_networking_tls_export_keys_propagates_exporter_failure)
{
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    ft_vector<unsigned char> send_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.push_back(23U));
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(24U));
    ft_vector<unsigned char> receive_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.push_back(25U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(26U));
    tls_fail_stage_for_test = 1U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT_EQ(1U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_key.size());
    FT_ASSERT_EQ(23U, send_key[0]);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(24U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_key.size());
    FT_ASSERT_EQ(25U, receive_key[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(26U, receive_iv[0]);
    return (1);
}

// NTLS-09
FT_TEST(test_networking_tls_initialize_contexts_propagates_exporter_failure)
{
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    encryption_aead_context sender;
    encryption_aead_context receiver;
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(23U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(24U));
    tls_fail_stage_for_test = 1U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT_EQ(1U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(23U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(24U, receive_iv[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sender._initialised_state);
    FT_ASSERT(sender._context == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, receiver._initialised_state);
    FT_ASSERT(receiver._context == ft_nullptr);
    return (1);
}

// NTLS-10
FT_TEST(test_networking_tls_export_send_key_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    ft_vector<unsigned char> send_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.push_back(23U));
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(24U));
    ft_vector<unsigned char> receive_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.push_back(25U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(26U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 2U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT_EQ(2U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_key.size());
    FT_ASSERT_EQ(23U, send_key[0]);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(24U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_key.size());
    FT_ASSERT_EQ(25U, receive_key[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(26U, receive_iv[0]);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT(send_key.size() > 1U);
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_key.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    return (1);
}

// NTLS-11
FT_TEST(test_networking_tls_export_send_iv_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    ft_vector<unsigned char> send_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.push_back(23U));
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(24U));
    ft_vector<unsigned char> receive_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.push_back(25U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(26U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 3U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT_EQ(3U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_key.size());
    FT_ASSERT_EQ(23U, send_key[0]);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(24U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_key.size());
    FT_ASSERT_EQ(25U, receive_key[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(26U, receive_iv[0]);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT(send_key.size() > 1U);
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_key.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    return (1);
}

// NTLS-12
FT_TEST(test_networking_tls_export_receive_key_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    ft_vector<unsigned char> send_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.push_back(23U));
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(24U));
    ft_vector<unsigned char> receive_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.push_back(25U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(26U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 4U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT_EQ(4U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_key.size());
    FT_ASSERT_EQ(23U, send_key[0]);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(24U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_key.size());
    FT_ASSERT_EQ(25U, receive_key[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(26U, receive_iv[0]);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT(send_key.size() > 1U);
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_key.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    return (1);
}

// NTLS-13
FT_TEST(test_networking_tls_export_receive_iv_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    ft_vector<unsigned char> send_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_key.push_back(23U));
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(24U));
    ft_vector<unsigned char> receive_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_key.push_back(25U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(26U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 5U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT_EQ(5U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_key.size());
    FT_ASSERT_EQ(23U, send_key[0]);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(24U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_key.size());
    FT_ASSERT_EQ(25U, receive_key[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(26U, receive_iv[0]);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_export_aead_keys(fixture.pair.client_ssl, FT_TRUE,
        send_key, send_iv, receive_key, receive_iv));
    FT_ASSERT(send_key.size() > 1U);
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_key.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    return (1);
}

// NTLS-14
FT_TEST(test_networking_tls_contexts_send_iv_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    encryption_aead_context sender;
    encryption_aead_context receiver;
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(23U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(24U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 2U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT_EQ(2U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(23U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(24U, receive_iv[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sender._initialised_state);
    FT_ASSERT(sender._context == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, receiver._initialised_state);
    FT_ASSERT(receiver._context == ft_nullptr);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    FT_ASSERT(sender._initialised && receiver._initialised);
    return (1);
}

// NTLS-15
FT_TEST(test_networking_tls_contexts_receive_iv_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    encryption_aead_context sender;
    encryption_aead_context receiver;
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(23U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(24U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 3U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT_EQ(3U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(23U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(24U, receive_iv[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sender._initialised_state);
    FT_ASSERT(sender._context == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, receiver._initialised_state);
    FT_ASSERT(receiver._context == ft_nullptr);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    FT_ASSERT(sender._initialised && receiver._initialised);
    return (1);
}

// NTLS-16
FT_TEST(test_networking_tls_contexts_send_provider_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    encryption_aead_context sender;
    encryption_aead_context receiver;
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(23U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(24U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 6U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT_EQ(6U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(23U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(24U, receive_iv[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sender._initialised_state);
    FT_ASSERT(sender._context == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, receiver._initialised_state);
    FT_ASSERT(receiver._context == ft_nullptr);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    FT_ASSERT(sender._initialised && receiver._initialised);
    return (1);
}

// NTLS-17
FT_TEST(test_networking_tls_contexts_receive_provider_failure)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    tls_wrapper_fixture fixture;
    FT_ASSERT(quic_test_setup_tls_pair(fixture.pair));
    encryption_aead_context sender;
    encryption_aead_context receiver;
    ft_vector<unsigned char> send_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, send_iv.push_back(23U));
    ft_vector<unsigned char> receive_iv;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receive_iv.push_back(24U));
    const auto live_slots = heap.control.allocation_slots;
    tls_fail_stage_for_test = 7U;
    FT_ASSERT_EQ(FT_FALSE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT_EQ(7U, tls_seen_stage_for_test);
    FT_ASSERT_EQ(1U, send_iv.size());
    FT_ASSERT_EQ(23U, send_iv[0]);
    FT_ASSERT_EQ(1U, receive_iv.size());
    FT_ASSERT_EQ(24U, receive_iv[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sender._initialised_state);
    FT_ASSERT(sender._context == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, receiver._initialised_state);
    FT_ASSERT(receiver._context == ft_nullptr);
    FT_ASSERT_EQ(live_slots, heap.control.allocation_slots);
    tls_fail_stage_for_test = 0U;
    FT_ASSERT_EQ(FT_TRUE, networking_tls_initialize_aead_contexts(fixture.pair.client_ssl, FT_TRUE,
        sender, receiver, send_iv, receive_iv));
    FT_ASSERT(send_iv.size() > 1U);
    FT_ASSERT(receive_iv.size() > 1U);
    FT_ASSERT(sender._initialised && receiver._initialised);
    return (1);
}
#endif
