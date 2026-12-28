#include "encryption_file_test.hpp"
#include "encryption.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Numerics/RNG/rng.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Template/pair.hpp"

int32_t encryption_fill_secure_buffer(uint8_t *buffer, ft_size_t buffer_length)
{
    if (buffer == ft_nullptr || buffer_length == 0)
        return (FT_ERR_INVALID_ARGUMENT);
#ifdef LIBFT_TEST_BUILD
    if (encryption_file_probe::entropy(buffer, buffer_length) != FT_ERR_SUCCESS)
#else
    if (rng_secure_bytes(buffer, buffer_length) != FT_ERR_SUCCESS)
#endif
        return (FT_ERR_INTERNAL);
    return (FT_ERR_SUCCESS);
}

uint8_t *encryption_generate_symmetric_key(ft_size_t key_length)
{
    if (key_length == 0)
        return (ft_nullptr);
    uint8_t *key_buffer = static_cast<uint8_t *>(cma_malloc(key_length));
    if (key_buffer == ft_nullptr)
        return (ft_nullptr);
    if (encryption_fill_secure_buffer(key_buffer, key_length) != FT_ERR_SUCCESS)
    {
        (void)cmp_secure_memzero(key_buffer, key_length);
#ifdef LIBFT_TEST_BUILD
        encryption_file_probe::observe(key_buffer, key_length);
#endif
        cma_free(key_buffer);
        return (ft_nullptr);
    }
    return (key_buffer);
}

uint8_t *encryption_generate_initialization_vector(
    ft_size_t initialization_vector_length)
{
    return (encryption_generate_symmetric_key(initialization_vector_length));
}
