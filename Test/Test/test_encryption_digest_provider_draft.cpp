#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include <cstring>

#if NETWORKING_HAS_OPENSSL
#include "../../Modules/Encryption/encryption_digest_test.hpp"

// ENC-DP-01
FT_TEST(test_encryption_enc_dp_01)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::fetch);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, sha3_256_hash("abc", 3U, out));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-DP-02
FT_TEST(test_encryption_enc_dp_02)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::allocate);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, sha3_256_hash("abc", 3U, out));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-DP-03
FT_TEST(test_encryption_enc_dp_03)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::setup);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, sha3_256_hash("abc", 3U, out));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::setup]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-DP-04
FT_TEST(test_encryption_enc_dp_04)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::update);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, sha3_256_hash("abc", 3U, out));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::update]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-DP-05
FT_TEST(test_encryption_enc_dp_05)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::finish);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, sha3_256_hash("abc", 3U, out));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::finish]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-DP-06
FT_TEST(test_encryption_enc_dp_06)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::wrong_size);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, sha3_256_hash("abc", 3U, out));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::wrong_size]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-DP-07
FT_TEST(test_encryption_enc_dp_07)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::fetch);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, blake2b_hash("abc", 3U, out, 64U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::fetch]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-DP-08
FT_TEST(test_encryption_enc_dp_08)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::allocate);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, blake2b_hash("abc", 3U, out, 64U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(0, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-DP-09
FT_TEST(test_encryption_enc_dp_09)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::setup);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, blake2b_hash("abc", 3U, out, 64U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::setup]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-DP-10
FT_TEST(test_encryption_enc_dp_10)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::update);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, blake2b_hash("abc", 3U, out, 64U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::update]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-DP-11
FT_TEST(test_encryption_enc_dp_11)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::finish);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, blake2b_hash("abc", 3U, out, 64U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::finish]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-DP-12
FT_TEST(test_encryption_enc_dp_12)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::wrong_size);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, blake2b_hash("abc", 3U, out, 64U));
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(1, log.calls[digest_probe::wrong_size]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::allocate]);
    FT_ASSERT_EQ(1, log.calls[digest_probe::free_context]);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-DP-13
FT_TEST(test_encryption_enc_dp_13)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::finish);
    const uint8_t key[] = {7U};
    hmac_sha256(key, 1U, "abc", 3U, out);
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    FT_ASSERT(log.wiped);
    return (1);
}

// ENC-DP-14
FT_TEST(test_encryption_enc_dp_14)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    digest_probe::trace log(digest_probe::wrong_size);
    const uint8_t key[] = {7U};
    hmac_sha256(key, 1U, "abc", 3U, out);
    FT_ASSERT(log.consumed);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    FT_ASSERT(log.wiped);
    return (1);
}
#endif
