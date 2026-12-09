#include "../test_internal.hpp"
#include "../../Modules/Encryption/encryption.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "compatebility_system_test_hooks.hpp"
#include <cerrno>
#include <cstring>
#if defined(_WIN32) || defined(_WIN64)
# include <windows.h>
#endif

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_encryption_key_random)
{
    const char *first_key;
    const char *second_key;

    first_key = be_get_encryption_key();
    FT_ASSERT(first_key != ft_nullptr);
    second_key = be_get_encryption_key();
    FT_ASSERT(second_key != ft_nullptr);
    const ft_bool keys_differ = std::strcmp(first_key, second_key) != 0;
    const ft_bool valid_format =
        std::strspn(first_key, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 32U
        && first_key[32] == '\0'
        && std::strspn(second_key, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 32U
        && second_key[32] == '\0';
    (void)encryption_secure_wipe_string(const_cast<char *>(first_key));
    (void)encryption_secure_wipe_string(const_cast<char *>(second_key));
    cma_free(const_cast<char *>(first_key));
    cma_free(const_cast<char *>(second_key));
    FT_ASSERT_EQ(FT_TRUE, keys_differ);
    FT_ASSERT_EQ(FT_TRUE, valid_format);
    return (1);
}

FT_TEST(test_encryption_key_returns_null_when_operating_system_entropy_fails)
{
#if defined(_WIN32) || defined(_WIN64)
    cmp_force_rng_windows_acquire_failure(ERROR_ACCESS_DENIED);
#else
    cmp_force_rng_open_failure(EACCES);
#endif
    const char *key = be_get_encryption_key();
#if defined(_WIN32) || defined(_WIN64)
    cmp_clear_force_rng_windows_failures();
#else
    cmp_clear_force_rng_failures();
#endif
    if (key != ft_nullptr)
    {
        (void)encryption_secure_wipe_string(const_cast<char *>(key));
        cma_free(const_cast<char *>(key));
    }
    FT_ASSERT(key == ft_nullptr);
    return (1);
}
