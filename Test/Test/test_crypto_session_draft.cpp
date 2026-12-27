#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Crypto/crypto_primitives.hpp"
#include <cstring>
#include "../../Modules/Crypto/crypto_session.hpp"

// CS-F01
FT_TEST(test_crypto_cs_f01)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    const uint8_t ref3[] = {
        0xbdU, 0xd4U, 0x6dU, 0xb7U, 0xe8U, 0x2fU, 0x74U, 0xbaU,
        0x84U, 0x1dU, 0x4cU, 0x53U, 0xd2U, 0xd3U, 0xa6U, 0x3fU,
        0xddU, 0xf9U, 0xf1U, 0xa2U, 0x83U, 0x3eU, 0x14U, 0xaaU,
        0x73U, 0x6dU, 0xe1U, 0x40U, 0xbcU, 0x17U, 0x12U, 0x12U
    };
    std::memcpy(expected + 71U, ref3, sizeof(ref3));
    const uint8_t ref4[] = {
        0x49U, 0xf7U, 0x6fU, 0x62U, 0xccU, 0xceU, 0x7eU, 0x20U,
        0x8eU, 0xafU, 0xe4U, 0x93U, 0x6fU, 0x8fU, 0x12U, 0x68U,
        0x1fU, 0x2bU, 0x38U, 0xa8U, 0xe8U, 0x1fU, 0x66U, 0x45U,
        0x94U, 0x50U, 0xf8U, 0xeeU, 0x6eU, 0xeeU, 0x2eU, 0xfaU
    };
    std::memcpy(expected + 104U, ref4, sizeof(ref4));
    const uint8_t ref5[] = {
        0x08U, 0xdcU, 0xcfU, 0x57U, 0xebU, 0xbcU, 0x2fU, 0x2fU,
        0x20U, 0xbbU, 0xffU, 0xe3U
    };
    std::memcpy(expected + 137U, ref5, sizeof(ref5));
    const uint8_t ref6[] = {
        0x22U, 0xaaU, 0x25U, 0xe7U, 0xb2U, 0x91U, 0x0aU, 0x81U,
        0x84U, 0x11U, 0x64U, 0xd6U
    };
    std::memcpy(expected + 150U, ref6, sizeof(ref6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F06
FT_TEST(test_crypto_cs_f06)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xa4U, 0xe0U, 0x92U, 0x92U, 0xb6U, 0x51U, 0xc2U, 0x78U,
        0xb9U, 0x77U, 0x2cU, 0x56U, 0x9fU, 0x5fU, 0xa9U, 0xbbU,
        0x13U, 0xd9U, 0x06U, 0xb4U, 0x6aU, 0xb6U, 0x8cU, 0x9dU,
        0xf9U, 0xdcU, 0x2bU, 0x44U, 0x09U, 0xf8U, 0xa2U, 0x09U
    };
    std::memset(data + 1U, 2, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    const uint8_t ref3[] = {
        0x49U, 0xf7U, 0x6fU, 0x62U, 0xccU, 0xceU, 0x7eU, 0x20U,
        0x8eU, 0xafU, 0xe4U, 0x93U, 0x6fU, 0x8fU, 0x12U, 0x68U,
        0x1fU, 0x2bU, 0x38U, 0xa8U, 0xe8U, 0x1fU, 0x66U, 0x45U,
        0x94U, 0x50U, 0xf8U, 0xeeU, 0x6eU, 0xeeU, 0x2eU, 0xfaU
    };
    std::memcpy(expected + 71U, ref3, sizeof(ref3));
    const uint8_t ref4[] = {
        0xbdU, 0xd4U, 0x6dU, 0xb7U, 0xe8U, 0x2fU, 0x74U, 0xbaU,
        0x84U, 0x1dU, 0x4cU, 0x53U, 0xd2U, 0xd3U, 0xa6U, 0x3fU,
        0xddU, 0xf9U, 0xf1U, 0xa2U, 0x83U, 0x3eU, 0x14U, 0xaaU,
        0x73U, 0x6dU, 0xe1U, 0x40U, 0xbcU, 0x17U, 0x12U, 0x12U
    };
    std::memcpy(expected + 104U, ref4, sizeof(ref4));
    const uint8_t ref5[] = {
        0x22U, 0xaaU, 0x25U, 0xe7U, 0xb2U, 0x91U, 0x0aU, 0x81U,
        0x84U, 0x11U, 0x64U, 0xd6U
    };
    std::memcpy(expected + 137U, ref5, sizeof(ref5));
    const uint8_t ref6[] = {
        0x08U, 0xdcU, 0xcfU, 0x57U, 0xebU, 0xbcU, 0x2fU, 0x2fU,
        0x20U, 0xbbU, 0xffU, 0xe3U
    };
    std::memcpy(expected + 150U, ref6, sizeof(ref6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::SERVER,
        data + 71U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F07
FT_TEST(test_crypto_cs_f07)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 72U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F08
FT_TEST(test_crypto_cs_f08)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 72U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F09
FT_TEST(test_crypto_cs_f09)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 105U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F10
FT_TEST(test_crypto_cs_f10)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 105U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F11
FT_TEST(test_crypto_cs_f11)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 138U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F12
FT_TEST(test_crypto_cs_f12)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 2U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F13
FT_TEST(test_crypto_cs_f13)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 2U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F14
FT_TEST(test_crypto_cs_f14)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 2U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F15
FT_TEST(test_crypto_cs_f15)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 35U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F16
FT_TEST(test_crypto_cs_f16)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 35U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F17
FT_TEST(test_crypto_cs_f17)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 35U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F18
FT_TEST(test_crypto_cs_f18)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 35U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F19
FT_TEST(test_crypto_cs_f19)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 68U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F20
FT_TEST(test_crypto_cs_f20)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 68U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F21
FT_TEST(test_crypto_cs_f21)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 68U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F22
FT_TEST(test_crypto_cs_f22)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    const uint8_t ref3[] = {
        0xbdU, 0xd4U, 0x6dU, 0xb7U, 0xe8U, 0x2fU, 0x74U, 0xbaU,
        0x84U, 0x1dU, 0x4cU, 0x53U, 0xd2U, 0xd3U, 0xa6U, 0x3fU,
        0xddU, 0xf9U, 0xf1U, 0xa2U, 0x83U, 0x3eU, 0x14U, 0xaaU,
        0x73U, 0x6dU, 0xe1U, 0x40U, 0xbcU, 0x17U, 0x12U, 0x12U
    };
    std::memcpy(expected + 71U, ref3, sizeof(ref3));
    const uint8_t ref4[] = {
        0x49U, 0xf7U, 0x6fU, 0x62U, 0xccU, 0xceU, 0x7eU, 0x20U,
        0x8eU, 0xafU, 0xe4U, 0x93U, 0x6fU, 0x8fU, 0x12U, 0x68U,
        0x1fU, 0x2bU, 0x38U, 0xa8U, 0xe8U, 0x1fU, 0x66U, 0x45U,
        0x94U, 0x50U, 0xf8U, 0xeeU, 0x6eU, 0xeeU, 0x2eU, 0xfaU
    };
    std::memcpy(expected + 117U, ref4, sizeof(ref4));
    const uint8_t ref5[] = {
        0x08U, 0xdcU, 0xcfU, 0x57U, 0xebU, 0xbcU, 0x2fU, 0x2fU,
        0x20U, 0xbbU, 0xffU, 0xe3U
    };
    std::memcpy(expected + 103U, ref5, sizeof(ref5));
    const uint8_t ref6[] = {
        0x22U, 0xaaU, 0x25U, 0xe7U, 0xb2U, 0x91U, 0x0aU, 0x81U,
        0x84U, 0x11U, 0x64U, 0xd6U
    };
    std::memcpy(expected + 150U, ref6, sizeof(ref6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 117U, data + 103U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F23
FT_TEST(test_crypto_cs_f23)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 71U, 0, 32U);
    std::memset(expected + 104U, 0, 32U);
    std::memset(expected + 137U, 0, 12U);
    std::memset(expected + 150U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(ft_nullptr, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F24
FT_TEST(test_crypto_cs_f24)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 71U, 0, 32U);
    std::memset(expected + 104U, 0, 32U);
    std::memset(expected + 137U, 0, 12U);
    std::memset(expected + 150U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, ft_nullptr, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F25
FT_TEST(test_crypto_cs_f25)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 71U, 0, 32U);
    std::memset(expected + 104U, 0, 32U);
    std::memset(expected + 137U, 0, 12U);
    std::memset(expected + 150U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, ft_nullptr, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F26
FT_TEST(test_crypto_cs_f26)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 104U, 0, 32U);
    std::memset(expected + 137U, 0, 12U);
    std::memset(expected + 150U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        ft_nullptr, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F27
FT_TEST(test_crypto_cs_f27)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 71U, 0, 32U);
    std::memset(expected + 137U, 0, 12U);
    std::memset(expected + 150U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, ft_nullptr, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F28
FT_TEST(test_crypto_cs_f28)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 71U, 0, 32U);
    std::memset(expected + 104U, 0, 32U);
    std::memset(expected + 150U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, ft_nullptr, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F29
FT_TEST(test_crypto_cs_f29)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 71U, 0, 32U);
    std::memset(expected + 104U, 0, 32U);
    std::memset(expected + 137U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, ft_nullptr));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F30
FT_TEST(test_crypto_cs_f30)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    std::memset(expected + 71U, 0, 32U);
    std::memset(expected + 104U, 0, 32U);
    std::memset(expected + 137U, 0, 12U);
    std::memset(expected + 150U, 0, 12U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 0U, crypto_session_role::CLIENT,
        data + 71U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F04
FT_TEST(test_crypto_cs_f04)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    const uint8_t peer[] = {
        0xceU, 0x8dU, 0x3aU, 0xd1U, 0xccU, 0xb6U, 0x33U, 0xecU,
        0x7bU, 0x70U, 0xc1U, 0x78U, 0x14U, 0xa5U, 0xc7U, 0x6eU,
        0xcdU, 0x02U, 0x96U, 0x85U, 0x05U, 0x0dU, 0x34U, 0x47U,
        0x45U, 0xbaU, 0x05U, 0x87U, 0x0eU, 0x58U, 0x7dU, 0x59U
    };
    std::memset(data + 1U, 1, 32U);
    std::memcpy(data + 34U, peer, sizeof(peer));
    std::memcpy(data + 67U, "abc", 3U);
    uint8_t expected[164];
    std::memcpy(expected, data, sizeof(data));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_session_keys(data + 1U, data + 34U, data + 67U, 3U, crypto_session_role::CLIENT,
        data + 68U, data + 104U, data + 137U, data + 150U));
    FT_ASSERT_EQ(0, std::memcmp(data, expected, sizeof(data)));
    return (1);
}

// CS-F02
FT_TEST(test_crypto_cs_f02)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    std::memset(data, 1, 32U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_derive_key_update(data, 0x0102030405060708ULL, data + 32U, data + 64U));
    const uint8_t answer[] = {
        0xd2U, 0xaeU, 0x83U, 0x5fU, 0x89U, 0xf4U, 0x26U, 0x80U,
        0x09U, 0xb1U, 0x21U, 0xd1U, 0xa1U, 0x6fU, 0x8dU, 0x38U,
        0xdbU, 0xb5U, 0x64U, 0x1eU, 0xcbU, 0x54U, 0x7cU, 0x45U,
        0x29U, 0x97U, 0xc2U, 0xa0U, 0xf6U, 0x34U, 0x9aU, 0xddU,
        0xd4U, 0x1fU, 0xfcU, 0x71U, 0x01U, 0x5bU, 0x64U, 0xa3U,
        0x07U, 0xffU, 0xb5U, 0xfaU
    };
    FT_ASSERT_EQ(0, std::memcmp(answer, data + 32U, sizeof(answer)));
    return (1);
}

// CS-F31
FT_TEST(test_crypto_cs_f31)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    std::memset(data, 1, 32U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_key_update(data, 0x0102030405060708ULL, ft_nullptr, data + 64U));
    const uint8_t cleared[] = {
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U
    };
    FT_ASSERT_EQ(0, std::memcmp(cleared, data + 64U, sizeof(cleared)));
    return (1);
}

// CS-F32
FT_TEST(test_crypto_cs_f32)
{
    uint8_t data[164];
    std::memset(data, 0xa5, sizeof(data));
    std::memset(data, 1, 32U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_derive_key_update(data, 0x0102030405060708ULL, data + 32U, ft_nullptr));
    const uint8_t cleared[] = {
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
    };
    FT_ASSERT_EQ(0, std::memcmp(cleared, data + 32U, sizeof(cleared)));
    return (1);
}
