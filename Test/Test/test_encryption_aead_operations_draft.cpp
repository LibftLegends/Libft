#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include <cstring>

#if NETWORKING_HAS_OPENSSL
#include "../../Modules/Encryption/encryption_aead_test.hpp"
#include "../../Modules/Template/move.hpp"
#include "test_parser_dom_fixture.hpp"
namespace
{
constexpr uint8_t key[16]{};
constexpr uint8_t iv[12]{};
constexpr uint8_t plain[16] = {0x07U, 0x07U, 0x07U, 0x07U, 0x07U, 0x07U, 0x07U, 0x07U,
    0x07U, 0x07U, 0x07U, 0x07U, 0x07U, 0x07U, 0x07U, 0x07U};
constexpr uint8_t cipher[16] = {0x04U, 0x8fU, 0xddU, 0xc9U, 0x67U, 0xb1U, 0xa4U, 0x95U,
    0xf4U, 0x2fU, 0xc5U, 0xbeU, 0x76U, 0xb5U, 0xf9U, 0x7fU};
constexpr uint8_t auth[16] = {0x5cU, 0xa0U, 0x6bU, 0x03U, 0x59U, 0x99U, 0xc4U, 0xd8U,
    0xf4U, 0xd6U, 0x33U, 0x3fU, 0xd3U, 0x5bU, 0xa3U, 0x97U};
}

// ENC-AO-01
FT_TEST(test_encryption_enc_ao_01)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    uint8_t wide[17]{};
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, owner.initialize_encrypt(wide, 17U, iv, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-02
FT_TEST(test_encryption_enc_ao_02)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize_encrypt(ft_nullptr, 16U, iv, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-03
FT_TEST(test_encryption_enc_ao_03)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize_encrypt(key, 16U, ft_nullptr, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-04
FT_TEST(test_encryption_enc_ao_04)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize_encrypt(key, 16U, iv, 0U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-05
FT_TEST(test_encryption_enc_ao_05)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.update_aad(key, 16U));
    return (1);
}

// ENC-AO-06
FT_TEST(test_encryption_enc_ao_06)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint8_t output[32]{};
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.update(plain, 16U, output, length));
    FT_ASSERT_EQ(0U, length);
    return (1);
}

// ENC-AO-07
FT_TEST(test_encryption_enc_ao_07)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint8_t tag[16]{};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.finalize(tag, 16U));
    return (1);
}

// ENC-AO-08
FT_TEST(test_encryption_enc_ao_08)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.set_tag(auth, 16U));
    return (1);
}

// ENC-AO-09
FT_TEST(test_encryption_enc_ao_09)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.update_aad(ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    return (1);
}

// ENC-AO-10
FT_TEST(test_encryption_enc_ao_10)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    uint8_t out[16];
    uint8_t expected[16];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.update(ft_nullptr, 16U, out, length));
    FT_ASSERT_EQ(0U, length);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 16U));
    return (1);
}

// ENC-AO-11
FT_TEST(test_encryption_enc_ao_11)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    ft_size_t count = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(ft_nullptr, 0U, ft_nullptr, count));
    FT_ASSERT_EQ(0U, count);
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-12
FT_TEST(test_encryption_enc_ao_12)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.set_tag(auth, 16U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-13
FT_TEST(test_encryption_enc_ao_13)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_decrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_tag(ft_nullptr, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tag(auth, 16U));
    return (1);
}

// ENC-AO-14
FT_TEST(test_encryption_enc_ao_14)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_decrypt(key, 16U, iv, 12U));
    uint8_t wide[17]{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_tag(wide, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tag(auth, 16U));
    return (1);
}

// ENC-AO-15
FT_TEST(test_encryption_enc_ao_15)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_decrypt(key, 16U, iv, 12U));
    uint8_t wide[17]{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_tag(wide, 17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tag(auth, 16U));
    return (1);
}

// ENC-AO-16
FT_TEST(test_encryption_enc_ao_16)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    uint8_t wide[17]{};
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.finalize(wide, 0U));
    FT_ASSERT_EQ(0, log.calls[aead_probe::finish]);
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-17
FT_TEST(test_encryption_enc_ao_17)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    uint8_t wide[17]{};
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.finalize(wide, 17U));
    FT_ASSERT_EQ(0, log.calls[aead_probe::finish]);
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-18
FT_TEST(test_encryption_enc_ao_18)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    uint8_t tag[16]{};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.finalize(tag, 16U));
    return (1);
}

// ENC-AO-19
FT_TEST(test_encryption_enc_ao_19)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    uint8_t output[32]{};
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.update(plain, 16U, output, length));
    FT_ASSERT_EQ(0U, length);
    return (1);
}

// ENC-AO-20
FT_TEST(test_encryption_enc_ao_20)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint8_t secret[24]{};
    uint8_t input[16]{};
    const uint8_t expected[] = {
        0x98U, 0xe7U, 0x24U, 0x7cU, 0x07U, 0xf0U, 0xfeU, 0x41U,
        0x1cU, 0x26U, 0x7eU, 0x43U, 0x84U, 0xb0U, 0xf6U, 0x00U,
        0x2fU, 0xf5U, 0x8dU, 0x80U, 0x03U, 0x39U, 0x27U, 0xabU,
        0x8eU, 0xf4U, 0xd4U, 0x58U, 0x75U, 0x14U, 0xf0U, 0xfbU
    };
    uint8_t output[32]{};
    ft_size_t length = 99U;
    uint8_t tag[16]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(secret, sizeof(secret), iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(input, 16U, output, length));
    FT_ASSERT_EQ(16U, length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
    FT_ASSERT_EQ(0, std::memcmp(output, expected, 16U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected + 16U, 16U));
    return (1);
}

// ENC-AO-21
FT_TEST(test_encryption_enc_ao_21)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint8_t secret[32]{};
    uint8_t input[16]{};
    const uint8_t expected[] = {
        0xceU, 0xa7U, 0x40U, 0x3dU, 0x4dU, 0x60U, 0x6bU, 0x6eU,
        0x07U, 0x4eU, 0xc5U, 0xd3U, 0xbaU, 0xf3U, 0x9dU, 0x18U,
        0xd0U, 0xd1U, 0xc8U, 0xa7U, 0x99U, 0x99U, 0x6bU, 0xf0U,
        0x26U, 0x5bU, 0x98U, 0xb5U, 0xd4U, 0x8aU, 0xb9U, 0x19U
    };
    uint8_t output[32]{};
    ft_size_t length = 99U;
    uint8_t tag[16]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(secret, sizeof(secret), iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(input, 16U, output, length));
    FT_ASSERT_EQ(16U, length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
    FT_ASSERT_EQ(0, std::memcmp(output, expected, 16U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected + 16U, 16U));
    return (1);
}

// ENC-AO-22
FT_TEST(test_encryption_enc_ao_22)
{
    const uint8_t expected[16] = {
        0x21U, 0xc2U, 0xebU, 0x20U, 0xcdU, 0x22U, 0x14U, 0xdbU,
        0xdfU, 0x34U, 0xc9U, 0xb8U, 0x2eU, 0xcbU, 0x7eU, 0xd2U
    };
    uint8_t tag[16]{};
    FT_ASSERT(encryption_aead_encrypt(key, 16U, iv, 12U, key, 16U, ft_nullptr, 0U, ft_nullptr, tag, 16U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected, 16U));
    return (1);
}

// ENC-AO-23
FT_TEST(test_encryption_enc_ao_23)
{
    const uint8_t expected[16] = {
        0x21U, 0xc2U, 0xebU, 0x20U, 0xcdU, 0x22U, 0x14U, 0xdbU,
        0xdfU, 0x34U, 0xc9U, 0xb8U, 0x2eU, 0xcbU, 0x7eU, 0xd2U
    };
    FT_ASSERT(encryption_aead_decrypt(key, 16U, iv, 12U, key, 16U, ft_nullptr, 0U, expected, 16U, ft_nullptr));
    return (1);
}

// ENC-AO-24
FT_TEST(test_encryption_enc_ao_24)
{
    uint8_t out[16];
    uint8_t expected[16];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT(!encryption_aead_encrypt(key, 16U, iv, 12U, ft_nullptr, 0U, plain, 16U, out, ft_nullptr, 16U));
    FT_ASSERT_EQ(0, log.calls[aead_probe::payload]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 16U));
    return (1);
}

// ENC-AO-25
FT_TEST(test_encryption_enc_ao_25)
{
    uint8_t out[16];
    uint8_t expected[16];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT(!encryption_aead_decrypt(key, 16U, iv, 12U, ft_nullptr, 0U, cipher, 16U, ft_nullptr, 16U, out));
    FT_ASSERT_EQ(0, log.calls[aead_probe::payload]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 16U));
    return (1);
}

// ENC-AO-26
FT_TEST(test_encryption_enc_ao_26)
{
    uint8_t out[16];
    uint8_t expected[16];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT(!encryption_aead_encrypt(key, 16U, iv, 12U, ft_nullptr, 0U, ft_nullptr, 16U, out, tag, 16U));
    FT_ASSERT_EQ(0, log.calls[aead_probe::payload]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 16U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected, 16U));
    return (1);
}

// ENC-AO-27
FT_TEST(test_encryption_enc_ao_27)
{
    uint8_t out[16];
    uint8_t expected[16];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT(!encryption_aead_encrypt(key, 16U, iv, 12U, ft_nullptr, 0U, plain, 16U, ft_nullptr, tag, 16U));
    FT_ASSERT_EQ(0, log.calls[aead_probe::payload]);
    FT_ASSERT_EQ(0, std::memcmp(tag, expected, 16U));
    return (1);
}

// ENC-AO-28
FT_TEST(test_encryption_enc_ao_28)
{
    uint8_t out[16];
    uint8_t expected[16];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT(!encryption_aead_decrypt(key, 16U, iv, 12U, ft_nullptr, 0U, ft_nullptr, 16U, auth, 16U, out));
    FT_ASSERT_EQ(0, log.calls[aead_probe::payload]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 16U));
    return (1);
}

// ENC-AO-29
FT_TEST(test_encryption_enc_ao_29)
{
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT(!encryption_aead_decrypt(key, 16U, iv, 12U, ft_nullptr, 0U, cipher, 16U, auth, 16U, ft_nullptr));
    FT_ASSERT_EQ(0, log.calls[aead_probe::payload]);
    return (1);
}

// ENC-AO-30
FT_TEST(test_encryption_enc_ao_30)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::idle);
    uint8_t out[16];
    uint8_t expected[16];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    ft_size_t count = 99U;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.update(plain, 16U, out, count));
    }
    FT_ASSERT_EQ(0, log.calls[aead_probe::payload]);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 16U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-31
FT_TEST(test_encryption_enc_ao_31)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::idle);
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.update_aad(key, 16U));
    }
    FT_ASSERT_EQ(0, log.calls[aead_probe::aad]);
    FT_ASSERT(!owner._mutex->lockState());
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-32
FT_TEST(test_encryption_enc_ao_32)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::idle);
    {
        parser_lock_error fault;
        owner.reset();
    }
    FT_ASSERT_EQ(0, log.calls[aead_probe::reset]);
    FT_ASSERT(!owner._mutex->lockState());
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-33
FT_TEST(test_encryption_enc_ao_33)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::idle);
    uint8_t tmp[16]{};
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.finalize(tmp, 16U));
    }
    FT_ASSERT_EQ(0, log.calls[aead_probe::finish]);
    FT_ASSERT(!owner._mutex->lockState());
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AO-34
FT_TEST(test_encryption_enc_ao_34)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_decrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::idle);
    uint8_t output[32]{};
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(cipher, 16U, output, length));
    FT_ASSERT_EQ(16U, length);
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.set_tag(auth, 16U));
    }
    FT_ASSERT_EQ(0, log.calls[aead_probe::write_tag]);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tag(auth, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(ft_nullptr, 0U));
    FT_ASSERT_EQ(0, std::memcmp(output, plain, 16U));
    return (1);
}
#endif
