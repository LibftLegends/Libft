#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include <cstring>

#if NETWORKING_HAS_OPENSSL
#include "../../Modules/Encryption/encryption_digest_test.hpp"
#include <type_traits>

static_assert(!std::is_copy_constructible_v<hmac_sha256_stream>);
static_assert(!std::is_copy_assignable_v<hmac_sha256_stream>);

namespace
{
const uint8_t key[] = {7U};
const uint8_t answer[32] = {
    0xb7U, 0x2fU, 0x59U, 0x66U, 0x60U, 0x33U, 0xa9U, 0x49U,
    0x7eU, 0x15U, 0x96U, 0xc0U, 0x81U, 0x41U, 0x17U, 0x1fU,
    0x9eU, 0x1dU, 0xd5U, 0xdcU, 0x85U, 0xd1U, 0x29U, 0xdeU,
    0x6dU, 0xddU, 0xbcU, 0xbbU, 0x0cU, 0xfcU, 0x5cU, 0xf2U
};
}

// ENC-HS-01
FT_TEST(test_encryption_enc_hs_01)
{
    digest_probe::trace log(digest_probe::idle);
    hmac_sha256_stream owner;
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(!owner.finished);
    FT_ASSERT_EQ(0, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    return (1);
}

// ENC-HS-02
FT_TEST(test_encryption_enc_hs_02)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        digest_probe::trace log(digest_probe::idle);
        {
            hmac_sha256_stream inactive;
            (void)inactive;
        }
        FT_ASSERT_EQ(0, log.calls[digest_probe::fetch]);
        FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
        FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
        FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    }
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-03
FT_TEST(test_encryption_enc_hs_03)
{
    digest_probe::trace log(digest_probe::idle);
    EVP_MAC *mac = ft_nullptr;
    EVP_MAC_CTX *context = ft_nullptr;
    {
        hmac_sha256_stream owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
        mac = owner.mac_handle;
        context = owner.context_handle;
    }
    if (log.calls[digest_probe::free_context] == 0)
        EVP_MAC_CTX_free(context);
    if (log.calls[digest_probe::free_mac] == 0)
        EVP_MAC_free(mac);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    return (1);
}

// ENC-HS-04
FT_TEST(test_encryption_enc_hs_04)
{
    digest_probe::trace log(digest_probe::idle);
    {
        hmac_sha256_stream owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
        hmac_sha256_stream_cleanup(owner);
    }
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    return (1);
}

// ENC-HS-05
FT_TEST(test_encryption_enc_hs_05)
{
    digest_probe::trace log(digest_probe::idle);
    hmac_sha256_stream owner;
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(!owner.finished);
    FT_ASSERT_EQ(0, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    return (1);
}

// ENC-HS-06
FT_TEST(test_encryption_enc_hs_06)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    hmac_sha256_stream_cleanup(owner);
    digest_probe::trace log(digest_probe::idle);
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(owner.finished);
    FT_ASSERT_EQ(0, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    return (1);
}

// ENC-HS-07
FT_TEST(test_encryption_enc_hs_07)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    digest_probe::trace log(digest_probe::idle);
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(owner.finished);
    return (1);
}

// ENC-HS-08
FT_TEST(test_encryption_enc_hs_08)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    digest_probe::trace log(digest_probe::idle);
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(owner.finished);
    return (1);
}

// ENC-HS-09
FT_TEST(test_encryption_enc_hs_09)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-10
FT_TEST(test_encryption_enc_hs_10)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-11
FT_TEST(test_encryption_enc_hs_11)
{
    hmac_sha256_stream owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "hmac_sha256_stream_update",
        "hmac_sha256_stream_update", [&]() { (void)hmac_sha256_stream_update(owner, "abc", 3U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-HS-12
FT_TEST(test_encryption_enc_hs_12)
{
    hmac_sha256_stream owner;
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "hmac_sha256_stream_final",
        "hmac_sha256_stream_final", [&]() { (void)hmac_sha256_stream_final(owner, out, sizeof(out)); },
        [&]() { return (std::memcmp(out, expected, 32U) == 0); }));
    return (1);
}

// ENC-HS-13
FT_TEST(test_encryption_enc_hs_13)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "hmac_sha256_stream_update",
        "hmac_sha256_stream_update", [&]() { (void)hmac_sha256_stream_update(owner, "abc", 3U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-HS-14
FT_TEST(test_encryption_enc_hs_14)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    hmac_sha256_stream_cleanup(owner);
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "hmac_sha256_stream_final",
        "hmac_sha256_stream_final", [&]() { (void)hmac_sha256_stream_final(owner, out, sizeof(out)); },
        [&]() { return (std::memcmp(out, expected, 32U) == 0); }));
    return (1);
}

// ENC-HS-15
FT_TEST(test_encryption_enc_hs_15)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "hmac_sha256_stream_update",
        "hmac_sha256_stream_update", [&]() { (void)hmac_sha256_stream_update(owner, "abc", 3U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// ENC-HS-16
FT_TEST(test_encryption_enc_hs_16)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "hmac_sha256_stream_final",
        "hmac_sha256_stream_final", [&]() { (void)hmac_sha256_stream_final(owner, out, sizeof(out)); },
        [&]() { return (std::memcmp(out, expected, 32U) == 0); }));
    return (1);
}

// ENC-HS-17
FT_TEST(test_encryption_enc_hs_17)
{
    hmac_sha256_stream owner;
    digest_probe::trace log(digest_probe::idle);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, hmac_sha256_stream_init(owner, ft_nullptr, 1U));
    FT_ASSERT_EQ(0, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    return (1);
}

// ENC-HS-18
FT_TEST(test_encryption_enc_hs_18)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    digest_probe::trace log(digest_probe::idle);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, hmac_sha256_stream_init(owner, ft_nullptr, 1U));
    FT_ASSERT_EQ(0, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-19
FT_TEST(test_encryption_enc_hs_19)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, hmac_sha256_stream_update(owner, ft_nullptr, 1U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-20
FT_TEST(test_encryption_enc_hs_20)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, ft_nullptr, 0U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-21
FT_TEST(test_encryption_enc_hs_21)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    digest_probe::trace log(digest_probe::idle);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, hmac_sha256_stream_final(owner, ft_nullptr, 32U));
    FT_ASSERT_EQ(0, log.calls[digest_probe::finish]);
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-22
FT_TEST(test_encryption_enc_hs_22)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    uint8_t out[31];
    uint8_t expected[31];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, hmac_sha256_stream_final(owner, out, 31U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 31U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-23
FT_TEST(test_encryption_enc_hs_23)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    uint8_t out[40];
    uint8_t expected[40];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, out, 40U));
    FT_ASSERT_EQ(0, std::memcmp(out, answer, 32U));
    FT_ASSERT_EQ(0, std::memcmp(out + 32U, expected + 32U, 8U));
    return (1);
}

// ENC-HS-24
FT_TEST(test_encryption_enc_hs_24)
{
    hmac_sha256_stream owner;
    digest_probe::trace log(digest_probe::fetch);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, hmac_sha256_stream_init(owner, key, 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(owner.finished);
    return (1);
}

// ENC-HS-25
FT_TEST(test_encryption_enc_hs_25)
{
    hmac_sha256_stream owner;
    digest_probe::trace log(digest_probe::allocate);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, hmac_sha256_stream_init(owner, key, 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(owner.finished);
    return (1);
}

// ENC-HS-26
FT_TEST(test_encryption_enc_hs_26)
{
    hmac_sha256_stream owner;
    digest_probe::trace log(digest_probe::setup);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, hmac_sha256_stream_init(owner, key, 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::setup]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT(!owner.initialised && !owner.context_handle && !owner.mac_handle);
    FT_ASSERT(owner.finished);
    return (1);
}

// ENC-HS-27
FT_TEST(test_encryption_enc_hs_27)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    auto *original = owner.context_handle;
    digest_probe::trace log(digest_probe::fetch);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, hmac_sha256_stream_init(owner, key, 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT(original == owner.context_handle);
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-28
FT_TEST(test_encryption_enc_hs_28)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    auto *original = owner.context_handle;
    digest_probe::trace log(digest_probe::allocate);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, hmac_sha256_stream_init(owner, key, 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT(original == owner.context_handle);
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-29
FT_TEST(test_encryption_enc_hs_29)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    auto *original = owner.context_handle;
    digest_probe::trace log(digest_probe::setup);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, hmac_sha256_stream_init(owner, key, 1U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::setup]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT(original == owner.context_handle);
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-30
FT_TEST(test_encryption_enc_hs_30)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    digest_probe::trace log(digest_probe::update);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, hmac_sha256_stream_update(owner, "abc", 3U));
    FT_ASSERT(log.consumed);
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-31
FT_TEST(test_encryption_enc_hs_31)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    digest_probe::trace log(digest_probe::finish);
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, hmac_sha256_stream_final(owner, out, 32U));
    FT_ASSERT(log.consumed);
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}

// ENC-HS-32
FT_TEST(test_encryption_enc_hs_32)
{
    hmac_sha256_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    digest_probe::trace log(digest_probe::wrong_size);
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, hmac_sha256_stream_final(owner, out, 32U));
    FT_ASSERT(log.consumed);
    hmac_sha256_stream_cleanup(owner);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_mac]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_init(owner, key, sizeof(key)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_update(owner, "abc", 3U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, hmac_sha256_stream_final(owner, digest, sizeof(digest)));
        FT_ASSERT_EQ(0, std::memcmp(digest, answer, 32U));
    }
    return (1);
}
#endif
