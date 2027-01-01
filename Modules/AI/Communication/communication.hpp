#ifndef FT_AI_COMMUNICATION_HPP
# define FT_AI_COMMUNICATION_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../AI/Memory/memory.hpp"

struct ft_ai_listener
{
    uint64_t id;
    int32_t x;
    int32_t y;
    ft_ai_memories memory;
};

int32_t ai_broadcast(const ft_ai_listener &sender, ft_ai_listener *listeners,
    ft_size_t count, uint32_t range, ft_ai_memory message, uint64_t now,
    ft_size_t &cursor) noexcept;

#endif
