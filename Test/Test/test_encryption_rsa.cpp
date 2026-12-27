#include "../test_internal.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/RNG/rng_internal.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_rsa_generate_key_pair_null_output_sets_errno)
{
    uint64_t private_key_value = 17U;
    uint64_t modulus_value = 21U;
    int result_value = rsa_generate_key_pair(nullptr, &private_key_value, &modulus_value, 32);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result_value);
    FT_ASSERT_EQ(17U, private_key_value);
    FT_ASSERT_EQ(21U, modulus_value);
    return (1);
}

FT_TEST(test_rsa_generate_key_pair_mod_inverse_failure_sets_errno)
{
    uint64_t public_key_value = 0;
    uint64_t private_key_value = 0;
    uint64_t modulus_value = 0;
    rsa_set_force_mod_inverse_failure(true);
    int result_value = rsa_generate_key_pair(&public_key_value, &private_key_value, &modulus_value, 32);
    rsa_set_force_mod_inverse_failure(false);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, result_value);
    FT_ASSERT_EQ(0U, public_key_value);
    FT_ASSERT_EQ(0U, private_key_value);
    FT_ASSERT_EQ(0U, modulus_value);
    return (1);
}

FT_TEST(test_rsa_generate_key_pair_success_clears_errno)
{
    uint64_t public_key_value = 0;
    uint64_t private_key_value = 0;
    uint64_t modulus_value = 0;
    ft_seed_random_engine(1234u);
    int result_value = rsa_generate_key_pair(&public_key_value, &private_key_value, &modulus_value, 32);
    FT_ASSERT_EQ(0, result_value);
    FT_ASSERT(public_key_value != 0);
    FT_ASSERT(private_key_value != 0);
    FT_ASSERT(modulus_value != 0);
    return (1);
}

FT_TEST(test_rsa_key_size_boundaries_and_large_key_round_trip)
{
    uint64_t public_key = 1U;
    uint64_t private_key = 2U;
    uint64_t modulus = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        rsa_generate_key_pair(&public_key, &private_key, &modulus, 5));
    FT_ASSERT_EQ(1U, public_key);
    FT_ASSERT_EQ(2U, private_key);
    FT_ASSERT_EQ(3U, modulus);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        rsa_generate_key_pair(&public_key, &private_key, &modulus, 65));
    FT_ASSERT_EQ(1U, public_key);
    FT_ASSERT_EQ(2U, private_key);
    FT_ASSERT_EQ(3U, modulus);
    ft_seed_random_engine(1234U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        rsa_generate_key_pair(&public_key, &private_key, &modulus, 6));
    FT_ASSERT(modulus == 15U || modulus == 21U || modulus == 35U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        rsa_generate_key_pair(&public_key, &private_key, &modulus, 64));
    FT_ASSERT(modulus > UINT64_C(0xffffffff));
    const uint64_t message = modulus - 2U;
    FT_ASSERT_EQ(message, rsa_decrypt(rsa_encrypt(message, public_key, modulus),
        private_key, modulus));
    return (1);
}

FT_TEST(test_rsa_modular_power_with_full_width_modulus)
{
    constexpr uint64_t MESSAGE = UINT64_C(0xfedcba9876543210);
    constexpr uint64_t MODULUS = UINT64_C(0xffffffffffffffc5);
    FT_ASSERT_EQ(UINT64_C(0xf2130846478e5833), rsa_encrypt(MESSAGE, 65537U, MODULUS));
    FT_ASSERT_EQ(UINT64_C(0x819afd05db094784),
        rsa_decrypt(MESSAGE, UINT64_C(0xf123456789abcdef), MODULUS));
    FT_ASSERT_EQ(0U, rsa_encrypt(MESSAGE, 1U, 0U));
    FT_ASSERT_EQ(0U, rsa_decrypt(MESSAGE, 0U, 1U));
    return (1);
}
