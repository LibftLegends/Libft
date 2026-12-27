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

// ENC-L03a
FT_TEST(test_encryption_enc_l03a)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// ENC-L03c
FT_TEST(test_encryption_enc_l03c)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    return (1);
}

// ENC-L03d
FT_TEST(test_encryption_enc_l03d)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// ENC-L03e
FT_TEST(test_encryption_enc_l03e)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    return (1);
}

// ENC-L03f
FT_TEST(test_encryption_enc_l03f)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "encryption_aead_context::initialize",
        "encryption_aead_context::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L37
FT_TEST(test_encryption_enc_l37)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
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
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-L28
FT_TEST(test_encryption_enc_l28)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(const encryption_aead_context&)",
        "encryption_aead_context::initialize(const encryption_aead_context&)", [&]() { (void)owner.initialize(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L31
FT_TEST(test_encryption_enc_l31)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-L34
FT_TEST(test_encryption_enc_l34)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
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

// ENC-AL-01
FT_TEST(test_encryption_enc_al_01)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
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
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AL-02
FT_TEST(test_encryption_enc_al_02)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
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
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AL-03
FT_TEST(test_encryption_enc_al_03)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-04
FT_TEST(test_encryption_enc_al_04)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-05
FT_TEST(test_encryption_enc_al_05)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(const encryption_aead_context&)",
        "encryption_aead_context::initialize(const encryption_aead_context&)", [&]() { (void)owner.initialize(source); },
        [&]() { return (owner._initialised && owner._context); }));
    return (1);
}

// ENC-AL-06
FT_TEST(test_encryption_enc_al_06)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(const encryption_aead_context&)",
        "encryption_aead_context::initialize(const encryption_aead_context&)", [&]() { (void)owner.initialize(source); },
        [&]() { return (!owner._context); }));
    return (1);
}

// ENC-AL-07
FT_TEST(test_encryption_enc_al_07)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(const encryption_aead_context&)",
        "encryption_aead_context::initialize(const encryption_aead_context&)", [&]() { (void)owner.initialize(owner); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-AL-08
FT_TEST(test_encryption_enc_al_08)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    return (1);
}

// ENC-L38
FT_TEST(test_encryption_enc_l38)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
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
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-L29
FT_TEST(test_encryption_enc_l29)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(encryption_aead_context&&)",
        "encryption_aead_context::initialize(encryption_aead_context&&)", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L32
FT_TEST(test_encryption_enc_l32)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-L35
FT_TEST(test_encryption_enc_l35)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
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

// ENC-AL-09
FT_TEST(test_encryption_enc_al_09)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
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
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-AL-10
FT_TEST(test_encryption_enc_al_10)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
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
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-AL-11
FT_TEST(test_encryption_enc_al_11)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-12
FT_TEST(test_encryption_enc_al_12)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-13
FT_TEST(test_encryption_enc_al_13)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(encryption_aead_context&&)",
        "encryption_aead_context::initialize(encryption_aead_context&&)", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (owner._initialised && owner._context); }));
    return (1);
}

// ENC-AL-14
FT_TEST(test_encryption_enc_al_14)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(encryption_aead_context&&)",
        "encryption_aead_context::initialize(encryption_aead_context&&)", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (!owner._context); }));
    return (1);
}

// ENC-AL-15
FT_TEST(test_encryption_enc_al_15)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize(encryption_aead_context&&)",
        "encryption_aead_context::initialize(encryption_aead_context&&)", [&]() { (void)owner.initialize(ft_move(owner)); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-AL-16
FT_TEST(test_encryption_enc_al_16)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    return (1);
}

// ENC-L04
FT_TEST(test_encryption_enc_l04)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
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
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-L30
FT_TEST(test_encryption_enc_l30)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::move",
        "encryption_aead_context::move", [&]() { (void)owner.move(source); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L33
FT_TEST(test_encryption_enc_l33)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-L36
FT_TEST(test_encryption_enc_l36)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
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

// ENC-AL-17
FT_TEST(test_encryption_enc_al_17)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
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
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-AL-18
FT_TEST(test_encryption_enc_al_18)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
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
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    return (1);
}

// ENC-AL-19
FT_TEST(test_encryption_enc_al_19)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-20
FT_TEST(test_encryption_enc_al_20)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._context && !source._mutex && !source._initialised);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-21
FT_TEST(test_encryption_enc_al_21)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::move",
        "encryption_aead_context::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._initialised && owner._context); }));
    return (1);
}

// ENC-AL-22
FT_TEST(test_encryption_enc_al_22)
{
    encryption_aead_context source;
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::move",
        "encryption_aead_context::move", [&]() { (void)owner.move(source); },
        [&]() { return (!owner._context); }));
    return (1);
}

// ENC-AL-23
FT_TEST(test_encryption_enc_al_23)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::move",
        "encryption_aead_context::move", [&]() { (void)owner.move(owner); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-AL-24
FT_TEST(test_encryption_enc_al_24)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    return (1);
}

// ENC-L08
FT_TEST(test_encryption_enc_l08)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::enable_thread_safety",
        "encryption_aead_context::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L09
FT_TEST(test_encryption_enc_l09)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::enable_thread_safety",
        "encryption_aead_context::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L10
FT_TEST(test_encryption_enc_l10)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::disable_thread_safety",
        "encryption_aead_context::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L11
FT_TEST(test_encryption_enc_l11)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::disable_thread_safety",
        "encryption_aead_context::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L12
FT_TEST(test_encryption_enc_l12)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::is_thread_safe",
        "encryption_aead_context::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L13
FT_TEST(test_encryption_enc_l13)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::is_thread_safe",
        "encryption_aead_context::is_thread_safe", [&]() { (void)owner.is_thread_safe(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L14
FT_TEST(test_encryption_enc_l14)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize_encrypt",
        "encryption_aead_context::initialize_encrypt", [&]() { (void)owner.initialize_encrypt(key, 16U, iv, 12U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L15
FT_TEST(test_encryption_enc_l15)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::initialize_encrypt",
        "encryption_aead_context::initialize_encrypt", [&]() { (void)owner.initialize_encrypt(key, 16U, iv, 12U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L16
FT_TEST(test_encryption_enc_l16)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::initialize_decrypt",
        "encryption_aead_context::initialize_decrypt", [&]() { (void)owner.initialize_decrypt(key, 16U, iv, 12U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L17
FT_TEST(test_encryption_enc_l17)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::initialize_decrypt",
        "encryption_aead_context::initialize_decrypt", [&]() { (void)owner.initialize_decrypt(key, 16U, iv, 12U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L18
FT_TEST(test_encryption_enc_l18)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::update_aad",
        "encryption_aead_context::update_aad", [&]() { (void)owner.update_aad(key, 16U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L19
FT_TEST(test_encryption_enc_l19)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::update_aad",
        "encryption_aead_context::update_aad", [&]() { (void)owner.update_aad(key, 16U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L20
FT_TEST(test_encryption_enc_l20)
{
    encryption_aead_context owner;
    uint8_t output[32]{};
    ft_size_t length = 99U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::update",
        "encryption_aead_context::update", [&]() { (void)owner.update(plain, 16U, output, length); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L21
FT_TEST(test_encryption_enc_l21)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t output[32]{};
    ft_size_t length = 99U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::update",
        "encryption_aead_context::update", [&]() { (void)owner.update(plain, 16U, output, length); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L22
FT_TEST(test_encryption_enc_l22)
{
    encryption_aead_context owner;
    uint8_t tag[16]{};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::finalize",
        "encryption_aead_context::finalize", [&]() { (void)owner.finalize(tag, 16U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L23
FT_TEST(test_encryption_enc_l23)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t tag[16]{};
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::finalize",
        "encryption_aead_context::finalize", [&]() { (void)owner.finalize(tag, 16U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L24
FT_TEST(test_encryption_enc_l24)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::set_tag",
        "encryption_aead_context::set_tag", [&]() { (void)owner.set_tag(auth, 16U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L25
FT_TEST(test_encryption_enc_l25)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::set_tag",
        "encryption_aead_context::set_tag", [&]() { (void)owner.set_tag(auth, 16U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L26
FT_TEST(test_encryption_enc_l26)
{
    encryption_aead_context owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "encryption_aead_context::reset",
        "encryption_aead_context::reset", [&]() { (void)owner.reset(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L27
FT_TEST(test_encryption_enc_l27)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "encryption_aead_context::reset",
        "encryption_aead_context::reset", [&]() { (void)owner.reset(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-L39
FT_TEST(test_encryption_enc_l39)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto status = owner.enable_thread_safety();
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ENC-L40
FT_TEST(test_encryption_enc_l40)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = owner.enable_thread_safety();
    const auto consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// ENC-L41
FT_TEST(test_encryption_enc_l41)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = owner.initialize(source);
    const auto consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-L42
FT_TEST(test_encryption_enc_l42)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.initialize(source));
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-L43
FT_TEST(test_encryption_enc_l43)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    {
        parser_lock_error fault;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.move(source));
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AL-25
FT_TEST(test_encryption_enc_al_25)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._context && !owner._initialised && !owner._cipher);
    FT_ASSERT_EQ(0U, owner._initialization_vector_length);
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
    return (1);
}

// ENC-AL-26
FT_TEST(test_encryption_enc_al_26)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    return (1);
}

// ENC-AL-27
FT_TEST(test_encryption_enc_al_27)
{
    aead_probe::trace log(aead_probe::idle);
    {
        encryption_aead_context owner;
        (void)owner;
    }
    FT_ASSERT_EQ(0, log.calls[aead_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-28
FT_TEST(test_encryption_enc_al_28)
{
    aead_probe::trace log(aead_probe::idle);
    {
        encryption_aead_context owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    }
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    return (1);
}

// ENC-AL-29
FT_TEST(test_encryption_enc_al_29)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._context && !owner._initialised && !owner._cipher);
    FT_ASSERT_EQ(0U, owner._initialization_vector_length);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._context && !source._initialised && !source._cipher);
    FT_ASSERT_EQ(0U, source._initialization_vector_length);
    FT_ASSERT(source._context != owner._context);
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AL-30
FT_TEST(test_encryption_enc_al_30)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *mutex = owner._mutex;
    owner.reset();
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._context && !owner._initialised && !owner._cipher);
    FT_ASSERT_EQ(0U, owner._initialization_vector_length);
    FT_ASSERT(!owner._encrypt_mode && owner._mutex == mutex);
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
    return (1);
}
#endif
