#include "memory.hpp"

static ft_bool current_memory(const ft_ai_memory &item, uint64_t now) noexcept
{
    return (item.subject && item.observed <= now && now - item.observed < item.lifetime);
}

int32_t ai_remember(ft_ai_memories memories, ft_ai_memory fact, uint64_t now) noexcept
{
    if (!memories.items || !memories.capacity || !fact.subject || fact.observed > now)
        return (FT_ERR_INVALID_ARGUMENT);
    if (!current_memory(fact, now))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0;
    ft_ai_memory *candidate = nullptr;
    while (index < memories.capacity)
    {
        ft_ai_memory &item = memories.items[index++];
        if (item.subject == fact.subject && item.event == fact.event)
        {
            if (item.observed > fact.observed)
                return (FT_ERR_INVALID_OPERATION);
            item = fact;
            return (FT_ERR_SUCCESS);
        }
        if (!candidate && !current_memory(item, now))
            candidate = &item;
    }
    if (!candidate)
        return (FT_ERR_FULL);
    *candidate = fact;
    return (FT_ERR_SUCCESS);
}

int32_t ai_recall(ft_ai_memories memories, uint64_t subject, uint32_t event,
    uint64_t now, ft_ai_memory &result) noexcept
{
    if (!memories.items || !memories.capacity || !subject)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    while (index < memories.capacity)
    {
        const ft_ai_memory &item = memories.items[index++];
        if (item.subject == subject && item.event == event && current_memory(item, now))
        {
            result = item;
            return (FT_ERR_SUCCESS);
        }
    }
    return (FT_ERR_NOT_FOUND);
}
