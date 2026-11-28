#ifndef CROSS_PROCESS_LAYOUT_HPP
#define CROSS_PROCESS_LAYOUT_HPP

#include "cross_process.hpp"
#include "../Errno/errno.hpp"
#include <cerrno>
#include <limits>

struct cross_process_memory_layout
{
    ft_size_t data_offset;
    ft_size_t readable_length;
    ft_size_t writable_length;
    ft_size_t error_offset;
    ft_bool has_error_slot;
};

inline int32_t cp_memory_layout(const cross_process_message &message, cross_process_memory_layout &layout)
{
    if (message.stack_base_address == 0U || message.remote_memory_address < message.stack_base_address
        || message.remote_memory_size > std::numeric_limits<ft_size_t>::max())
    {
        errno = EINVAL;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    const uint64_t offset = message.remote_memory_address - message.stack_base_address;
    if (offset >= message.remote_memory_size)
    {
        errno = EINVAL;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    layout.data_offset = static_cast<ft_size_t>(offset);
    layout.readable_length = static_cast<ft_size_t>(message.remote_memory_size - offset);
    layout.writable_length = layout.readable_length;
    layout.error_offset = 0;
    layout.has_error_slot = message.error_memory_address != 0U;
    if (layout.has_error_slot == FT_TRUE)
    {
        if (message.error_memory_address < message.remote_memory_address)
        {
            errno = EINVAL;
            return (FT_ERR_INVALID_ARGUMENT);
        }
        const uint64_t error_offset = message.error_memory_address - message.stack_base_address;
        if (error_offset > message.remote_memory_size
            || sizeof(int32_t) > message.remote_memory_size - error_offset)
        {
            errno = EINVAL;
            return (FT_ERR_INVALID_ARGUMENT);
        }
        layout.error_offset = static_cast<ft_size_t>(error_offset);
        layout.writable_length = layout.error_offset - layout.data_offset;
    }
    return (FT_ERR_SUCCESS);
}

#endif
