#include "encryption.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

int32_t encryption_secure_wipe(void *buffer, ft_size_t buffer_size)
{
    if (buffer == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (buffer_size == 0)
        return (FT_ERR_SUCCESS);
    return (cmp_secure_memzero(buffer, buffer_size));
}

int32_t encryption_secure_wipe_string(char *string_buffer)
{
    if (string_buffer == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t string_length = ft_strlen_size_t(string_buffer);
    if (string_length == FT_SYSTEM_SIZE_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    return (encryption_secure_wipe(string_buffer, string_length + 1U));
}
