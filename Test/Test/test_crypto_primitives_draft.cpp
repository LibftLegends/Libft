#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Crypto/crypto_primitives.hpp"
#include <cstring>

#include "../../Modules/Crypto/crypto_primitives_internal.hpp"
#include "../../Modules/Crypto/crypto_random.hpp"
#include "../../Modules/Crypto/crypto_test_hooks.hpp"

namespace
{
struct random_scope
{
    ~random_scope() { (void)crypto_test_random_clear(); }
};
}

// CRY-P01
FT_TEST(test_crypto_cry_p01)
{
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_secure_wipe(output, 0U));
    ft_size_t index = 0;
    while (index < sizeof(output))
    {
        FT_ASSERT_EQ(0xa5U, output[index]);
        ++index;
    }
    return (1);
}

// CRY-P02
FT_TEST(test_crypto_cry_p02)
{
    const uint8_t key[32] = {1U};
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    const uint8_t zero[32]{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hmac_sha256(key, sizeof(key), ft_nullptr, 1U, output));
    FT_ASSERT_EQ(0, std::memcmp(zero, output, sizeof(output)));
    return (1);
}

// CRY-HL-01
FT_TEST(test_crypto_cry_hl_01)
{
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hkdf_sha256_expand_labels(ft_nullptr, labels, 1U));
    FT_ASSERT_EQ(0, std::memcmp(first, seed, sizeof(seed)));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-02
FT_TEST(test_crypto_cry_hl_02)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hkdf_sha256_expand_labels(key, ft_nullptr, 1U));
    FT_ASSERT_EQ(0, std::memcmp(first, seed, sizeof(seed)));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-03
FT_TEST(test_crypto_cry_hl_03)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hkdf_sha256_expand_labels(key, labels, 0U));
    FT_ASSERT_EQ(0, std::memcmp(first, seed, sizeof(seed)));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-04
FT_TEST(test_crypto_cry_hl_04)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };
    labels[1].info = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hkdf_sha256_expand_labels(key, labels, 2U));
    FT_ASSERT_EQ(0, std::memcmp(first, seed, sizeof(seed)));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-05
FT_TEST(test_crypto_cry_hl_05)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };
    labels[1].output = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hkdf_sha256_expand_labels(key, labels, 2U));
    FT_ASSERT_EQ(0, std::memcmp(first, seed, sizeof(seed)));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-06
FT_TEST(test_crypto_cry_hl_06)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };
    labels[1].output_length = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hkdf_sha256_expand_labels(key, labels, 2U));
    FT_ASSERT_EQ(0, std::memcmp(first, seed, sizeof(seed)));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-07
FT_TEST(test_crypto_cry_hl_07)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };
    labels[1].output_length = 33U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, crypto_hkdf_sha256_expand_labels(key, labels, 2U));
    FT_ASSERT_EQ(0, std::memcmp(first, seed, sizeof(seed)));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-08
FT_TEST(test_crypto_cry_hl_08)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };
    labels[0].output_length = 32U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_hkdf_sha256_expand_labels(key, labels, 1U));
    const uint8_t expected_first[] = {
        0x0eU, 0x19U, 0x71U, 0x49U, 0x82U, 0x86U, 0xcbU, 0xdaU,
        0x7cU, 0x4eU, 0xc4U, 0xceU, 0x9cU, 0x8fU, 0xc9U, 0xaaU,
        0x67U, 0xa7U, 0x0dU, 0x25U, 0x58U, 0x93U, 0x1aU, 0x35U,
        0x08U, 0xa9U, 0x55U, 0x00U, 0x4cU, 0x01U, 0x74U, 0x21U
    };
    FT_ASSERT_EQ(0, std::memcmp(expected_first, first, 32U));
    FT_ASSERT_EQ(0xa5U, first[32]);
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-09
FT_TEST(test_crypto_cry_hl_09)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };
    labels[0].info = ft_nullptr;
    labels[0].info_length = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_hkdf_sha256_expand_labels(key, labels, 1U));
    const uint8_t expected_first[] = {
        0x00U, 0x42U, 0x8cU, 0x35U, 0x0bU, 0xfaU, 0x16U, 0xe2U,
        0x29U
    };
    FT_ASSERT_EQ(0, std::memcmp(expected_first, first, 9U));
    FT_ASSERT_EQ(0xa5U, first[9]);
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-10
FT_TEST(test_crypto_cry_hl_10)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };

    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_hkdf_sha256_expand_labels(key, labels, 2U));
    const uint8_t expected_first[] = {
        0x0eU, 0x19U, 0x71U, 0x49U, 0x82U, 0x86U, 0xcbU, 0xdaU,
        0x7cU
    };
    FT_ASSERT_EQ(0, std::memcmp(expected_first, first, 9U));
    FT_ASSERT_EQ(0xa5U, first[9]);
    const uint8_t expected_second[] = {
        0x9fU, 0x5cU, 0xfdU, 0x54U, 0x68U, 0xeeU, 0x78U, 0x34U,
        0x5dU, 0x9fU, 0xc1U, 0x47U, 0x6fU
    };
    FT_ASSERT_EQ(0, std::memcmp(expected_second, second, 13U));
    FT_ASSERT_EQ(0xa5U, second[13]);
    return (1);
}

// CRY-HL-11
FT_TEST(test_crypto_cry_hl_11)
{
    const uint8_t key[32] = {1U};
    uint8_t first[33];
    uint8_t second[33];
    uint8_t seed[33];
    std::memset(seed, 0xa5, sizeof(seed));
    std::memcpy(first, seed, sizeof(seed));
    std::memcpy(second, seed, sizeof(seed));
    const uint8_t info[] = {7U, 8U};
    crypto_hkdf_sha256_label labels[] = {
        {info, 1U, first, 9U},
        {info + 1U, 1U, second, 13U}
    };

    ft_bool wiped = FT_FALSE;
    test_label_wiped = &wiped;
    test_label_status = [](ft_size_t index) -> int32_t {
        if (index == 1U)
            return (FT_ERR_IO);
        return (FT_ERR_SUCCESS);
    };
    const auto result = crypto_hkdf_sha256_expand_labels(key, labels, 2U);
    test_label_status = ft_nullptr;
    test_label_wiped = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT(wiped);
    std::memset(seed, 0, 9U);
    FT_ASSERT_EQ(0, std::memcmp(seed, first, sizeof(first)));
    std::memset(seed, 0xa5, sizeof(seed));
    FT_ASSERT_EQ(0, std::memcmp(second, seed, sizeof(seed)));
    return (1);
}

// CRY-HL-12
FT_TEST(test_crypto_cry_hl_12)
{
    const uint8_t key[32] = {1U};
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_hkdf_sha256_extract(key, sizeof(key), ft_nullptr, 1U, output));
    return (1);
}

// CRYR-04
FT_TEST(test_crypto_cryr_04)
{
    random_scope restore;
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    const uint8_t zero[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_test_random_seed(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_test_random_fail_next());
    FT_ASSERT_EQ(FT_ERR_IO, crypto_random_bytes(output + 1U, 30U));
    FT_ASSERT_EQ(0xa5U, output[0]);
    FT_ASSERT_EQ(0xa5U, output[31]);
    FT_ASSERT_EQ(0, std::memcmp(output + 1U, zero, 30U));
    return (1);
}
