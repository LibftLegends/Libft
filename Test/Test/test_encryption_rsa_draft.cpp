#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include "../../Modules/RNG/rng_internal.hpp"

// RSA-F01a
FT_TEST(test_encryption_rsa_f01a)
{
    FT_ASSERT_EQ(4U, rsa_encrypt(21U, 1U, 17U));
    return (1);
}

// RSA-F01b
FT_TEST(test_encryption_rsa_f01b)
{
    FT_ASSERT_EQ(4U, rsa_decrypt(21U, 1U, 17U));
    return (1);
}

// RSA-F02
FT_TEST(test_encryption_rsa_f02)
{
    uint64_t pub = 0;
    uint64_t priv = 0;
    uint64_t modulus = 0;
    ft_seed_random_engine(1234U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rsa_generate_key_pair(&pub, &priv, &modulus, 6U));
    FT_ASSERT(modulus > 2U);
    FT_ASSERT_EQ(2U, rsa_decrypt(rsa_encrypt(2U, pub, modulus), priv, modulus));
    return (1);
}

// RSA-F03b
FT_TEST(test_encryption_rsa_f03b)
{
    uint64_t pub = 41U;
    uint64_t other = 52U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rsa_generate_key_pair(&pub, ft_nullptr, &other, 32U));
    FT_ASSERT_EQ(41U, pub);
    FT_ASSERT_EQ(52U, other);
    return (1);
}

// RSA-F03c
FT_TEST(test_encryption_rsa_f03c)
{
    uint64_t pub = 41U;
    uint64_t other = 52U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rsa_generate_key_pair(&pub, &other, ft_nullptr, 32U));
    FT_ASSERT_EQ(41U, pub);
    FT_ASSERT_EQ(52U, other);
    return (1);
}
