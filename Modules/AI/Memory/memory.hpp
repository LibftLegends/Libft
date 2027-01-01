#ifndef FT_AI_MEMORY_HPP
# define FT_AI_MEMORY_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_ai_memory
{
    uint64_t subject;
    uint32_t event;
    int32_t x;
    int32_t y;
    uint64_t observed;
    uint64_t lifetime;
};

struct ft_ai_memories
{
    ft_ai_memory *items;
    ft_size_t capacity;
};

int32_t ai_remember(ft_ai_memories memories, ft_ai_memory fact, uint64_t now) noexcept;
int32_t ai_recall(ft_ai_memories memories, uint64_t subject, uint32_t event,
    uint64_t now, ft_ai_memory &result) noexcept;

#endif
