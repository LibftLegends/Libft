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

// ENC-AP-01
FT_TEST(test_encryption_enc_ap_01)
{
    encryption_aead_context owner;
    aead_probe::trace log(aead_probe::allocate);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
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
    return (1);
}

// ENC-AP-02
FT_TEST(test_encryption_enc_ap_02)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    aead_probe::trace log(aead_probe::allocate);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(1, log.calls[aead_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::copy]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::free_context]);
    FT_ASSERT(!source._mutex->lockState());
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

// ENC-AP-03
FT_TEST(test_encryption_enc_ap_03)
{
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    aead_probe::trace log(aead_probe::copy);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(source));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(1, log.calls[aead_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::copy]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT(!source._mutex->lockState());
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

// ENC-AP-04
FT_TEST(test_encryption_enc_ap_04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    encryption_aead_context owner;
    aead_probe::trace log(aead_probe::idle);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    FT_ASSERT_EQ(1, log.calls[aead_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::copy]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT(!source._mutex->lockState());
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

// ENC-AP-05
FT_TEST(test_encryption_enc_ap_05)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::reset);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::reset]);
    FT_ASSERT(!owner._initialised);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT(owner._initialised);
    return (1);
}

// ENC-AP-06
FT_TEST(test_encryption_enc_ap_06)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::configure);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::configure]);
    FT_ASSERT(!owner._initialised);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT(owner._initialised);
    return (1);
}

// ENC-AP-07
FT_TEST(test_encryption_enc_ap_07)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::select_mode);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize_encrypt(key, 16U, iv, 10U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::select_mode]);
    FT_ASSERT(!owner._initialised);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 10U));
    FT_ASSERT(owner._initialised);
    return (1);
}

// ENC-AP-08
FT_TEST(test_encryption_enc_ap_08)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::iv_size);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize_encrypt(key, 16U, iv, 10U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::iv_size]);
    FT_ASSERT(!owner._initialised);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 10U));
    FT_ASSERT(owner._initialised);
    return (1);
}

// ENC-AP-09
FT_TEST(test_encryption_enc_ap_09)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::install);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize_encrypt(key, 16U, iv, 10U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::install]);
    FT_ASSERT(!owner._initialised);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 10U));
    FT_ASSERT(owner._initialised);
    return (1);
}

// ENC-AP-10
FT_TEST(test_encryption_enc_ap_10)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::aad);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.update_aad(key, 16U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::aad]);
    FT_ASSERT(!owner._mutex->lockState());
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update_aad(key, 16U));
    return (1);
}

// ENC-AP-11
FT_TEST(test_encryption_enc_ap_11)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    uint8_t output[32]{};
    ft_size_t length = 99U;
    aead_probe::trace log(aead_probe::payload);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.update(plain, 16U, output, length));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::payload]);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT_EQ(0U, length);
    owner.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    {
        uint8_t retry_bytes[32]{};
        ft_size_t retry_length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, retry_bytes, retry_length));
        FT_ASSERT_EQ(16U, retry_length);
        FT_ASSERT_EQ(0, std::memcmp(retry_bytes, cipher, 16U));
        uint8_t tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(tag, auth, 16U));
    }
    return (1);
}

// ENC-AP-12
FT_TEST(test_encryption_enc_ap_12)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    uint8_t tag[16]{};
    aead_probe::trace log(aead_probe::finish);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.finalize(tag, 16U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::finish]);
    FT_ASSERT_EQ(0, log.calls[aead_probe::read_tag]);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT(!owner._initialised);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.finalize(tag, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t retry_tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(retry_tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(retry_tag, auth, 16U));
    }
    return (1);
}

// ENC-AP-14
FT_TEST(test_encryption_enc_ap_14)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    uint8_t tag[16]{};
    aead_probe::trace log(aead_probe::read_tag);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.finalize(tag, 16U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::finish]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::read_tag]);
    FT_ASSERT(!owner._mutex->lockState());
    FT_ASSERT(!owner._initialised);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.finalize(tag, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    {
        uint8_t output[32]{};
        ft_size_t length = 99U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(plain, 16U, output, length));
        FT_ASSERT_EQ(16U, length);
        FT_ASSERT_EQ(0, std::memcmp(output, cipher, 16U));
        uint8_t retry_tag[16]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(retry_tag, 16U));
        FT_ASSERT_EQ(0, std::memcmp(retry_tag, auth, 16U));
    }
    return (1);
}

// ENC-AP-13
FT_TEST(test_encryption_enc_ap_13)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_decrypt(key, 16U, iv, 12U));
    uint8_t output[32]{};
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(cipher, 16U, output, length));
    FT_ASSERT_EQ(16U, length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tag(auth, 16U));
    aead_probe::trace log(aead_probe::finish);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.finalize(ft_nullptr, 0U));
    FT_ASSERT(log.consumed);
    FT_ASSERT(!owner._initialised);
    return (1);
}

// ENC-AP-15
FT_TEST(test_encryption_enc_ap_15)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_decrypt(key, 16U, iv, 12U));
    uint8_t output[32]{};
    ft_size_t length = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update(cipher, 16U, output, length));
    FT_ASSERT_EQ(16U, length);
    aead_probe::trace log(aead_probe::write_tag);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.set_tag(auth, 16U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_tag(auth, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.finalize(ft_nullptr, 0U));
    FT_ASSERT_EQ(0, std::memcmp(output, plain, 16U));
    return (1);
}

// ENC-AP-16
FT_TEST(test_encryption_enc_ap_16)
{
    uint8_t out[18];
    uint8_t expected[18];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    std::memset(expected + 1U, 0, 16U);
    aead_probe::trace log(aead_probe::partial);
    FT_ASSERT(!encryption_aead_decrypt(key, 16U, iv, 12U, ft_nullptr, 0U,
        cipher, 16U, auth, 16U, out + 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::partial]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 18U));
    return (1);
}

// ENC-AP-17
FT_TEST(test_encryption_enc_ap_17)
{
    uint8_t out[18];
    uint8_t expected[18];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    std::memset(expected + 1U, 0, 16U);
    aead_probe::trace log(aead_probe::short_count);
    FT_ASSERT(!encryption_aead_decrypt(key, 16U, iv, 12U, ft_nullptr, 0U,
        cipher, 16U, auth, 16U, out + 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::short_count]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 18U));
    return (1);
}

// ENC-AP-18
FT_TEST(test_encryption_enc_ap_18)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    aead_probe::trace log(aead_probe::reset);
    owner.reset();
    FT_ASSERT(log.consumed);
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    return (1);
}

// ENC-AP-19
FT_TEST(test_encryption_enc_ap_19)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    aead_probe::trace log(aead_probe::release);
    FT_ASSERT_EQ(FT_ERR_IO, owner.destroy());
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(12, log.releases);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._context && !owner._mutex && !owner._initialised);
    return (1);
}

// ENC-AP-20
FT_TEST(test_encryption_enc_ap_20)
{
    aead_probe::trace log(aead_probe::idle);
    {
        encryption_aead_context owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    }
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(12, log.releases);
    return (1);
}

// ENC-AP-21
FT_TEST(test_encryption_enc_ap_21)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    aead_probe::trace log(aead_probe::release);
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(source));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(12, log.releases);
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

// ENC-AP-22
FT_TEST(test_encryption_enc_ap_22)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    aead_probe::trace log(aead_probe::release);
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(ft_move(source)));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(12, log.releases);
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

// ENC-AP-23
FT_TEST(test_encryption_enc_ap_23)
{
    encryption_aead_context owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize_encrypt(key, 16U, iv, 12U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    encryption_aead_context source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize_encrypt(key, 16U, iv, 12U));
    aead_probe::trace log(aead_probe::release);
    FT_ASSERT_EQ(FT_ERR_IO, owner.move(source));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[aead_probe::release]);
    FT_ASSERT_EQ(1, log.calls[aead_probe::free_context]);
    FT_ASSERT_EQ(12, log.releases);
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
#endif
