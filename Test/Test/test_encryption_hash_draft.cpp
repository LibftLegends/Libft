#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include <cstring>

// ENC-H01
FT_TEST(test_encryption_enc_h01)
{
    uint8_t out[20];
    uint8_t expected[20];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    sha1_hash(ft_nullptr, 1U, out);
    std::memset(expected, 0, sizeof(expected));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 20U));
    return (1);
}

// ENC-H03
FT_TEST(test_encryption_enc_h03)
{
    char input[] = "abc";
    sha1_hash(input, 3U, ft_nullptr);
    FT_ASSERT_EQ(0, std::memcmp(input, "abc", 4U));
    return (1);
}

// ENC-H02
FT_TEST(test_encryption_enc_h02)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    sha256_hash(ft_nullptr, 1U, out);
    std::memset(expected, 0, sizeof(expected));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H04
FT_TEST(test_encryption_enc_h04)
{
    char input[] = "abc";
    sha256_hash(input, 3U, ft_nullptr);
    FT_ASSERT_EQ(0, std::memcmp(input, "abc", 4U));
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// ENC-H05
FT_TEST(test_encryption_enc_h05)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, sha3_256_hash("x", 1U, ft_nullptr));
    return (1);
}

// ENC-H06
FT_TEST(test_encryption_enc_h06)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, sha3_256_hash(ft_nullptr, 1U, out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H13
FT_TEST(test_encryption_enc_h13)
{
    uint8_t input[135];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[32]{};
    const uint8_t expected[] = {
        0x12U, 0xfaU, 0x8bU, 0x3dU, 0x36U, 0x6fU, 0x54U, 0x30U,
        0x5dU, 0x82U, 0xb8U, 0xefU, 0xf1U, 0xdaU, 0xe1U, 0xdfU,
        0x85U, 0x04U, 0x6eU, 0xe3U, 0x2eU, 0xc8U, 0x2dU, 0x6fU,
        0x6eU, 0x29U, 0x0fU, 0x8eU, 0x9cU, 0xaeU, 0x2fU, 0x90U
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sha3_256_hash(input, sizeof(input), out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H14
FT_TEST(test_encryption_enc_h14)
{
    uint8_t input[136];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[32]{};
    const uint8_t expected[] = {
        0x89U, 0xe6U, 0x99U, 0xb3U, 0x68U, 0x5bU, 0xe6U, 0x73U,
        0xffU, 0x90U, 0xf2U, 0x6eU, 0x21U, 0x5dU, 0xd8U, 0x14U,
        0x0bU, 0x53U, 0x64U, 0xe1U, 0xf9U, 0x31U, 0xf2U, 0x7cU,
        0x60U, 0x00U, 0xdcU, 0x18U, 0x4eU, 0xe0U, 0x53U, 0x3cU
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sha3_256_hash(input, sizeof(input), out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H15
FT_TEST(test_encryption_enc_h15)
{
    uint8_t input[137];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[32]{};
    const uint8_t expected[] = {
        0x50U, 0xbfU, 0x5cU, 0xd6U, 0xf1U, 0x90U, 0x60U, 0x58U,
        0xd8U, 0x63U, 0xc6U, 0xd0U, 0x2aU, 0x7bU, 0x7dU, 0xd7U,
        0xbeU, 0xd5U, 0x31U, 0xbdU, 0xcaU, 0x5dU, 0xabU, 0x2bU,
        0x55U, 0xb1U, 0x35U, 0xd2U, 0x95U, 0xcbU, 0x72U, 0xa1U
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sha3_256_hash(input, sizeof(input), out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H07
FT_TEST(test_encryption_enc_h07)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, sha3_512_hash("x", 1U, ft_nullptr));
    return (1);
}

// ENC-H08
FT_TEST(test_encryption_enc_h08)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, sha3_512_hash(ft_nullptr, 1U, out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H16
FT_TEST(test_encryption_enc_h16)
{
    uint8_t input[71];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[64]{};
    const uint8_t expected[] = {
        0xc2U, 0x4aU, 0xccU, 0xf0U, 0xabU, 0xf1U, 0x0fU, 0xf1U,
        0x5fU, 0x14U, 0xdcU, 0xcbU, 0x4eU, 0x43U, 0x38U, 0xdaU,
        0xa5U, 0x71U, 0xc2U, 0x18U, 0x79U, 0x95U, 0x50U, 0xc5U,
        0xe6U, 0x23U, 0x52U, 0xabU, 0x04U, 0x13U, 0xbcU, 0x08U,
        0x0dU, 0x8fU, 0xdfU, 0xb8U, 0xceU, 0x60U, 0xccU, 0x8cU,
        0x10U, 0xd1U, 0xa0U, 0x03U, 0x84U, 0x79U, 0x8eU, 0xcaU,
        0x91U, 0x0fU, 0x74U, 0xa4U, 0x82U, 0x2eU, 0x85U, 0x40U,
        0xfcU, 0xbbU, 0xabU, 0xa3U, 0xc5U, 0xbcU, 0x1eU, 0xf3U
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sha3_512_hash(input, sizeof(input), out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H17
FT_TEST(test_encryption_enc_h17)
{
    uint8_t input[72];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[64]{};
    const uint8_t expected[] = {
        0xbfU, 0xdcU, 0x8bU, 0xbcU, 0x06U, 0xc6U, 0x21U, 0xb5U,
        0x04U, 0x48U, 0x1fU, 0x84U, 0x3dU, 0xfaU, 0x15U, 0x4cU,
        0x5cU, 0xf8U, 0x67U, 0x1eU, 0xf4U, 0x49U, 0x64U, 0x89U,
        0x3dU, 0x7fU, 0xbdU, 0x2aU, 0x3dU, 0x3fU, 0x24U, 0x39U,
        0x1aU, 0x08U, 0x4eU, 0x5fU, 0xe7U, 0xc2U, 0xfcU, 0x20U,
        0x9eU, 0x24U, 0x23U, 0x50U, 0x25U, 0xacU, 0x20U, 0xf9U,
        0x6fU, 0x4cU, 0x81U, 0x0dU, 0x63U, 0x7bU, 0xa7U, 0x59U,
        0x03U, 0x97U, 0x4cU, 0xf5U, 0x77U, 0xcfU, 0xdcU, 0x6fU
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sha3_512_hash(input, sizeof(input), out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H18
FT_TEST(test_encryption_enc_h18)
{
    uint8_t input[73];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[64]{};
    const uint8_t expected[] = {
        0x51U, 0x26U, 0x7dU, 0x35U, 0xacU, 0x01U, 0x7aU, 0x70U,
        0x3fU, 0x50U, 0x5eU, 0x88U, 0xafU, 0xd3U, 0xc6U, 0x5dU,
        0x02U, 0x4bU, 0x54U, 0x61U, 0x4eU, 0x06U, 0x1bU, 0x67U,
        0x8bU, 0x73U, 0x68U, 0x79U, 0x25U, 0xb3U, 0xe9U, 0x17U,
        0x7bU, 0x77U, 0x02U, 0xefU, 0x51U, 0xc3U, 0x1dU, 0xb4U,
        0x3bU, 0xa1U, 0x0cU, 0xfbU, 0x69U, 0x84U, 0x09U, 0xbaU,
        0xe3U, 0x90U, 0xbdU, 0x53U, 0x04U, 0xb6U, 0x93U, 0x46U,
        0x1fU, 0x82U, 0x7bU, 0x86U, 0xefU, 0xb3U, 0xceU, 0x6fU
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sha3_512_hash(input, sizeof(input), out));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H09
FT_TEST(test_encryption_enc_h09)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, blake2b_hash("x", 1U, ft_nullptr, 64U));
    return (1);
}

// ENC-H10
FT_TEST(test_encryption_enc_h10)
{
    uint8_t out[64];
    uint8_t expected[64];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, blake2b_hash(ft_nullptr, 1U, out, 64U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H19
FT_TEST(test_encryption_enc_h19)
{
    uint8_t input[127];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[64]{};
    const uint8_t expected[] = {
        0x48U, 0xecU, 0xdaU, 0x87U, 0x67U, 0x10U, 0x0bU, 0x97U,
        0x41U, 0xd2U, 0x20U, 0x29U, 0x5bU, 0x2aU, 0x4dU, 0xdeU,
        0xe3U, 0x46U, 0x04U, 0x3aU, 0x91U, 0xb9U, 0xcaU, 0xb8U,
        0x07U, 0x7cU, 0xcbU, 0xe1U, 0x07U, 0x9cU, 0xadU, 0x8fU,
        0x63U, 0xfaU, 0xf2U, 0x35U, 0xafU, 0x00U, 0x23U, 0x33U,
        0xefU, 0x9aU, 0x79U, 0x3aU, 0x87U, 0x5dU, 0xd9U, 0x8cU,
        0xe2U, 0x7dU, 0xa6U, 0xc7U, 0x0eU, 0xc1U, 0xbcU, 0x31U,
        0x82U, 0x43U, 0x57U, 0xd1U, 0x45U, 0x49U, 0x5fU, 0xe7U
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blake2b_hash(input, sizeof(input), out, 64U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H20
FT_TEST(test_encryption_enc_h20)
{
    uint8_t input[128];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[64]{};
    const uint8_t expected[] = {
        0xa6U, 0x0fU, 0x05U, 0x57U, 0x1dU, 0x05U, 0xc7U, 0xcfU,
        0x7bU, 0x46U, 0x14U, 0x67U, 0x39U, 0xe8U, 0x5fU, 0xecU,
        0x06U, 0x03U, 0xa1U, 0x67U, 0xf6U, 0xf8U, 0x18U, 0x51U,
        0x24U, 0x38U, 0x8fU, 0x5bU, 0xc4U, 0x17U, 0x5fU, 0xc9U,
        0x6bU, 0x7aU, 0x9cU, 0xa2U, 0x6fU, 0xeaU, 0x78U, 0x8cU,
        0xacU, 0xd6U, 0x08U, 0xdfU, 0x9bU, 0x93U, 0xe7U, 0xf0U,
        0xc5U, 0x85U, 0x4cU, 0x7cU, 0x16U, 0x07U, 0xc6U, 0x15U,
        0x44U, 0x2cU, 0x88U, 0xb4U, 0xcfU, 0x98U, 0x9bU, 0x67U
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blake2b_hash(input, sizeof(input), out, 64U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H21
FT_TEST(test_encryption_enc_h21)
{
    uint8_t input[129];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[64]{};
    const uint8_t expected[] = {
        0xd0U, 0xc5U, 0x1dU, 0xa7U, 0xc0U, 0x7aU, 0x55U, 0xdfU,
        0xe2U, 0x8cU, 0xb7U, 0x2bU, 0xb7U, 0x8eU, 0xdcU, 0x67U,
        0xd4U, 0xe6U, 0xb5U, 0x05U, 0x5bU, 0x94U, 0xa9U, 0x9bU,
        0x8eU, 0x5dU, 0x4fU, 0xfdU, 0x2aU, 0x87U, 0x92U, 0x29U,
        0x62U, 0x96U, 0xa4U, 0x10U, 0xaeU, 0x3aU, 0xabU, 0x69U,
        0xaaU, 0xfdU, 0xb7U, 0x70U, 0x6dU, 0xb0U, 0xe9U, 0xa2U,
        0xe5U, 0x5fU, 0x09U, 0xdbU, 0x0cU, 0x31U, 0x0aU, 0xb4U,
        0x09U, 0x2eU, 0x7eU, 0x8bU, 0xc7U, 0xc8U, 0x59U, 0x2aU
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blake2b_hash(input, sizeof(input), out, 64U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 64U));
    return (1);
}

// ENC-H25
FT_TEST(test_encryption_enc_h25)
{
    uint8_t out[65];
    uint8_t expected[65];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blake2b_hash("x", 1U, out, 0U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 65U));
    return (1);
}

// ENC-H26
FT_TEST(test_encryption_enc_h26)
{
    uint8_t out[65];
    uint8_t expected[65];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blake2b_hash("x", 1U, out, 65U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 65U));
    return (1);
}

// ENC-H11
FT_TEST(test_encryption_enc_h11)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, blake2s_hash("x", 1U, ft_nullptr, 32U));
    return (1);
}

// ENC-H12
FT_TEST(test_encryption_enc_h12)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, blake2s_hash(ft_nullptr, 1U, out, 32U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H22
FT_TEST(test_encryption_enc_h22)
{
    uint8_t input[63];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[32]{};
    const uint8_t expected[] = {
        0x10U, 0x40U, 0xf8U, 0xa1U, 0x5eU, 0x03U, 0x07U, 0xbcU,
        0xf3U, 0xa4U, 0x94U, 0x73U, 0x06U, 0x98U, 0x85U, 0x3bU,
        0x01U, 0xb7U, 0x9aU, 0x72U, 0xa4U, 0x94U, 0xdeU, 0x97U,
        0xd8U, 0x61U, 0x2aU, 0x85U, 0x38U, 0x30U, 0x5fU, 0x23U
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blake2s_hash(input, sizeof(input), out, 32U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H23
FT_TEST(test_encryption_enc_h23)
{
    uint8_t input[64];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[32]{};
    const uint8_t expected[] = {
        0x2fU, 0xacU, 0x0fU, 0x29U, 0xeeU, 0x5fU, 0x19U, 0x6dU,
        0xecU, 0x49U, 0xe7U, 0xd1U, 0x34U, 0x5fU, 0x54U, 0x20U,
        0xb8U, 0x9fU, 0x10U, 0xf2U, 0x65U, 0x73U, 0x24U, 0xccU,
        0x7fU, 0xbeU, 0xc3U, 0x17U, 0x36U, 0x3eU, 0x2cU, 0xd3U
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blake2s_hash(input, sizeof(input), out, 32U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H24
FT_TEST(test_encryption_enc_h24)
{
    uint8_t input[65];
    std::memset(input, 0x5a, sizeof(input));
    uint8_t out[32]{};
    const uint8_t expected[] = {
        0x50U, 0x5fU, 0xb1U, 0x55U, 0x3dU, 0x1bU, 0xb5U, 0xd4U,
        0x26U, 0xc0U, 0x00U, 0xecU, 0x56U, 0x40U, 0x80U, 0x98U,
        0x9bU, 0xb5U, 0x30U, 0x45U, 0xa2U, 0xe2U, 0x98U, 0xe1U,
        0xceU, 0x23U, 0xefU, 0xddU, 0x0bU, 0x6cU, 0x61U, 0xdaU
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blake2s_hash(input, sizeof(input), out, 32U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H27
FT_TEST(test_encryption_enc_h27)
{
    uint8_t out[33];
    uint8_t expected[33];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blake2s_hash("x", 1U, out, 0U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 33U));
    return (1);
}

// ENC-H28
FT_TEST(test_encryption_enc_h28)
{
    uint8_t out[33];
    uint8_t expected[33];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blake2s_hash("x", 1U, out, 33U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 33U));
    return (1);
}

// ENC-H29
FT_TEST(test_encryption_enc_h29)
{
    uint8_t out[32];
    uint8_t expected[32];
    std::memset(out, 0xa5, sizeof(out));
    std::memcpy(expected, out, sizeof(out));
    hmac_sha256(ft_nullptr, 1U, "x", 1U, out);
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 32U));
    return (1);
}

// ENC-H30
FT_TEST(test_encryption_enc_h30)
{
    uint8_t key[] = {7U};
    hmac_sha256(key, 1U, "x", 1U, ft_nullptr);
    FT_ASSERT_EQ(7U, key[0]);
    return (1);
}
#endif
