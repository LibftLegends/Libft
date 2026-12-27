#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Crypto/crypto_primitives.hpp"
#include <cstring>
#include "../../Modules/Crypto/crypto_chacha20.hpp"
#include "../../Modules/Crypto/crypto_poly1305.hpp"
#include "../../Modules/Crypto/crypto_aead.hpp"
#include "../../Modules/Crypto/crypto_x25519.hpp"

namespace
{
    const uint8_t key[32] = {
        0x80U, 0x81U, 0x82U, 0x83U, 0x84U, 0x85U, 0x86U, 0x87U,
        0x88U, 0x89U, 0x8aU, 0x8bU, 0x8cU, 0x8dU, 0x8eU, 0x8fU,
        0x90U, 0x91U, 0x92U, 0x93U, 0x94U, 0x95U, 0x96U, 0x97U,
        0x98U, 0x99U, 0x9aU, 0x9bU, 0x9cU, 0x9dU, 0x9eU, 0x9fU
    };
    const uint8_t nonce[12] = {
        0x07U, 0x00U, 0x00U, 0x00U, 0x40U, 0x41U, 0x42U, 0x43U,
        0x44U, 0x45U, 0x46U, 0x47U
    };
    const uint8_t associated_data[12] = {
        0x50U, 0x51U, 0x52U, 0x53U, 0xc0U, 0xc1U, 0xc2U, 0xc3U,
        0xc4U, 0xc5U, 0xc6U, 0xc7U
    };
    const uint8_t plaintext[] =
        "Ladies and Gentlemen of the class of '99: If I could offer you only "
        "one tip for the future, sunscreen would be it.";
    const uint8_t expected_ciphertext[114] = {
        0xd3U, 0x1aU, 0x8dU, 0x34U, 0x64U, 0x8eU, 0x60U, 0xdbU,
        0x7bU, 0x86U, 0xafU, 0xbcU, 0x53U, 0xefU, 0x7eU, 0xc2U,
        0xa4U, 0xadU, 0xedU, 0x51U, 0x29U, 0x6eU, 0x08U, 0xfeU,
        0xa9U, 0xe2U, 0xb5U, 0xa7U, 0x36U, 0xeeU, 0x62U, 0xd6U,
        0x3dU, 0xbeU, 0xa4U, 0x5eU, 0x8cU, 0xa9U, 0x67U, 0x12U,
        0x82U, 0xfaU, 0xfbU, 0x69U, 0xdaU, 0x92U, 0x72U, 0x8bU,
        0x1aU, 0x71U, 0xdeU, 0x0aU, 0x9eU, 0x06U, 0x0bU, 0x29U,
        0x05U, 0xd6U, 0xa5U, 0xb6U, 0x7eU, 0xcdU, 0x3bU, 0x36U,
        0x92U, 0xddU, 0xbdU, 0x7fU, 0x2dU, 0x77U, 0x8bU, 0x8cU,
        0x98U, 0x03U, 0xaeU, 0xe3U, 0x28U, 0x09U, 0x1bU, 0x58U,
        0xfaU, 0xb3U, 0x24U, 0xe4U, 0xfaU, 0xd6U, 0x75U, 0x94U,
        0x55U, 0x85U, 0x80U, 0x8bU, 0x48U, 0x31U, 0xd7U, 0xbcU,
        0x3fU, 0xf4U, 0xdeU, 0xf0U, 0x8eU, 0x4bU, 0x7aU, 0x9dU,
        0xe5U, 0x76U, 0xd2U, 0x65U, 0x86U, 0xceU, 0xc6U, 0x4bU,
        0x61U, 0x16U
    };
    const uint8_t expected_tag[16] = {
        0x1aU, 0xe1U, 0x0bU, 0x59U, 0x4fU, 0x09U, 0xe2U, 0x6aU,
        0x7eU, 0x90U, 0x2eU, 0xcbU, 0xd0U, 0x60U, 0x06U, 0x91U
    };
const uint8_t once[32] = {
    0x7bU, 0xacU, 0x2bU, 0x25U, 0x2dU, 0xb4U, 0x47U, 0xafU,
    0x09U, 0xb6U, 0x7aU, 0x55U, 0xa4U, 0xe9U, 0x55U, 0x84U,
    0x0aU, 0xe1U, 0xd6U, 0x73U, 0x10U, 0x75U, 0xd9U, 0xebU,
    0x2aU, 0x93U, 0x75U, 0x78U, 0x3eU, 0xd5U, 0x53U, 0xffU
};
const uint8_t zero[32]{};
}

// CCF-04a
FT_TEST(test_crypto_ccf_04a)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_xor(ft_nullptr, nonce, 1U, plaintext, 114U, out));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-04b
FT_TEST(test_crypto_ccf_04b)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_xor(key, ft_nullptr, 1U, plaintext, 114U, out));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-07a
FT_TEST(test_crypto_ccf_07a)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_poly1305_auth(ft_nullptr, plaintext, 114U, once));
    return (1);
}

// CCF-07b
FT_TEST(test_crypto_ccf_07b)
{
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_poly1305_auth(tag, plaintext, 114U, ft_nullptr));
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-07c
FT_TEST(test_crypto_ccf_07c)
{
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_poly1305_auth(tag, ft_nullptr, 114U, once));
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-12a
FT_TEST(test_crypto_ccf_12a)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_seal(ft_nullptr, nonce, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT(out.empty());
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-12b
FT_TEST(test_crypto_ccf_12b)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_seal(key, ft_nullptr, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT(out.empty());
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-12c
FT_TEST(test_crypto_ccf_12c)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_seal(key, nonce, associated_data, 12U, plaintext, 114U, out, ft_nullptr));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-12d
FT_TEST(test_crypto_ccf_12d)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_seal(key, nonce, ft_nullptr, 12U, plaintext, 114U, out, tag));
    FT_ASSERT(out.empty());
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-12e
FT_TEST(test_crypto_ccf_12e)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_open(ft_nullptr, nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-12f
FT_TEST(test_crypto_ccf_12f)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_open(key, ft_nullptr, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-12g
FT_TEST(test_crypto_ccf_12g)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_open(key, nonce, associated_data, 12U, expected_ciphertext, 114U, ft_nullptr, out));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-12h
FT_TEST(test_crypto_ccf_12h)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_open(key, nonce, ft_nullptr, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-12i
FT_TEST(test_crypto_ccf_12i)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_chacha20_poly1305_open(key, nonce, associated_data, 12U, ft_nullptr, 114U, expected_tag, out));
    FT_ASSERT(out.empty());
    return (1);
}

// CCF-17a
FT_TEST(test_crypto_ccf_17a)
{
    uint8_t out[32];
    std::memset(out, 0xa5, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_x25519_public_key(ft_nullptr, out));
    FT_ASSERT_EQ(0, std::memcmp(out, zero, sizeof(out)));
    return (1);
}

// CCF-17b
FT_TEST(test_crypto_ccf_17b)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_x25519_public_key(key, ft_nullptr));
    return (1);
}

// CCF-17c
FT_TEST(test_crypto_ccf_17c)
{
    uint8_t out[32];
    std::memset(out, 0xa5, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_x25519_shared_secret(ft_nullptr, once, out));
    FT_ASSERT_EQ(0, std::memcmp(out, zero, sizeof(out)));
    return (1);
}

// CCF-17d
FT_TEST(test_crypto_ccf_17d)
{
    uint8_t out[32];
    std::memset(out, 0xa5, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_x25519_shared_secret(key, ft_nullptr, out));
    FT_ASSERT_EQ(0, std::memcmp(out, zero, sizeof(out)));
    return (1);
}

// CCF-17e
FT_TEST(test_crypto_ccf_17e)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_x25519_shared_secret(key, once, ft_nullptr));
    return (1);
}

// CCF-18
FT_TEST(test_crypto_ccf_18)
{
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_poly1305_auth_aead(tag, once, associated_data, 12U, expected_ciphertext, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected_tag, sizeof(tag)));
    return (1);
}

// CCF-19
FT_TEST(test_crypto_ccf_19)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_poly1305_auth_aead(ft_nullptr, once, associated_data, 12U, expected_ciphertext, 114U));
    return (1);
}

// CCF-20
FT_TEST(test_crypto_ccf_20)
{
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_poly1305_auth_aead(tag, ft_nullptr, associated_data, 12U, expected_ciphertext, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-21
FT_TEST(test_crypto_ccf_21)
{
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_poly1305_auth_aead(tag, once, ft_nullptr, 12U, expected_ciphertext, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-22
FT_TEST(test_crypto_ccf_22)
{
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_poly1305_auth_aead(tag, once, associated_data, 12U, ft_nullptr, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, sizeof(tag)));
    return (1);
}

// CCF-23
FT_TEST(test_crypto_ccf_23)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_chacha20_xor(key, nonce, 1U, plaintext, 114U, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], expected_ciphertext, 114U));
    return (1);
}

// CCF-24
FT_TEST(test_crypto_ccf_24)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.destroy());
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_chacha20_poly1305_seal(key, nonce, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], expected_ciphertext, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected_tag, sizeof(tag)));
    return (1);
}

// CCF-25
FT_TEST(test_crypto_ccf_25)
{
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_chacha20_poly1305_open(key, nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}
