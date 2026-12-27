#include "encryption_file_test.hpp"
#include "encryption.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../CMA/CMA.hpp"
#include "../Errno/errno.hpp"
#include "../RNG/rng.hpp"
#include "../Compatebility/compatebility_internal.hpp"

const char *be_get_encryption_key(void)
{
    constexpr ft_size_t KEY_LENGTH = 32U;
    constexpr uint8_t ALPHABET_SIZE = 26U;
    constexpr uint8_t UNBIASED_LIMIT = (256U / ALPHABET_SIZE) * ALPHABET_SIZE;
    uint8_t random_bytes[48];
    char *key = static_cast<char *>(cma_malloc(KEY_LENGTH + 1U));
    if (key == ft_nullptr)
        return (ft_nullptr);

    ft_size_t written = 0;
    while (written < KEY_LENGTH)
    {
#ifdef LIBFT_TEST_BUILD
        if (encryption_file_probe::entropy(random_bytes, sizeof(random_bytes)) != FT_ERR_SUCCESS)
#else
        if (rng_secure_bytes(random_bytes, sizeof(random_bytes)) != FT_ERR_SUCCESS)
#endif
        {
            (void)cmp_secure_memzero(random_bytes, sizeof(random_bytes));
#ifdef LIBFT_TEST_BUILD
            encryption_file_probe::observe(random_bytes, sizeof(random_bytes));
#endif
            (void)cmp_secure_memzero(key, KEY_LENGTH + 1U);
#ifdef LIBFT_TEST_BUILD
            encryption_file_probe::observe(key, KEY_LENGTH + 1U);
#endif
            cma_free(key);
            return (ft_nullptr);
        }
        // Accept only complete groups of 26 values before folding into A-Z.
        ft_size_t index = 0;
        while (index < sizeof(random_bytes) && written < KEY_LENGTH)
        {
            if (random_bytes[index] < UNBIASED_LIMIT)
                key[written++] = static_cast<char>('A' + random_bytes[index] % ALPHABET_SIZE);
            ++index;
        }
    }
    (void)cmp_secure_memzero(random_bytes, sizeof(random_bytes));
    key[KEY_LENGTH] = '\0';
    return (key);
}
