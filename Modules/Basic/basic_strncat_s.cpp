#include <cstddef>
#include "basic.hpp"
#include "../Errno/errno.hpp"

static void zero_buffer(char *buffer, ft_size_t buffer_size)
{
    if (!buffer || buffer_size == 0)
        return ;
    ft_size_t index = 0;
    while (index < buffer_size)
    {
        buffer[index] = '\0';
        ++index;
    }
    return ;
}

int32_t ft_strncat_s(char *destination, ft_size_t destination_size,
                        const char *source, ft_size_t maximum_append_length)
{
    if (!destination || !source)
    {
        zero_buffer(destination, destination_size);
        return (FT_ERR_INVALID_POINTER);
    }
    if (destination_size == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t destination_length = ft_strnlen(destination, destination_size);
    if (destination_length == destination_size)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t scan_limit = destination_size - destination_length;
    if (maximum_append_length < scan_limit)
        scan_limit = maximum_append_length + 1U;
    const ft_size_t source_length = ft_strnlen(source, scan_limit);
    if (source_length == scan_limit)
    {
        zero_buffer(destination, destination_size);
        return (FT_ERR_INVALID_ARGUMENT);
    }
    (void)ft_memcpy(destination + destination_length, source, source_length);
    destination[destination_length + source_length] = '\0';
    return (FT_ERR_SUCCESS);
}
