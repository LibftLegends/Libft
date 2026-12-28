#include "rng.hpp"
#include "rng_provider_test_hooks.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Template/pair.hpp"

int32_t rng_secure_bytes(unsigned char *buffer, ft_size_t length)
{
    if (buffer == ft_nullptr && length > 0)
        return (FT_ERR_INVALID_ARGUMENT);
#ifdef LIBFT_TEST_BUILD
    if (rng_bytes_for_test)
        return (rng_bytes_for_test(buffer, length));
#endif
    return (cmp_rng_secure_bytes(buffer, length));
}

uint32_t ft_random_uint32(void)
{
    unsigned char byte_buffer[4];
    int32_t error_code;
    uint32_t random_value;
    ft_size_t index;

    error_code = rng_secure_bytes(byte_buffer, 4);
    if (error_code != FT_ERR_SUCCESS)
    {
        random_value = static_cast<uint32_t>(ft_random_int()) & 0xFFFFU;
        random_value |= (static_cast<uint32_t>(ft_random_int()) & 0xFFFFU) << 16;
        return (random_value);
    }
    random_value = 0;
    index = 0;
    while (index < 4)
    {
        random_value |= static_cast<uint32_t>(byte_buffer[index]) << (index * 8);
        index++;
    }
    return (random_value);
}
