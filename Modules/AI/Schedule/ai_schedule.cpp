#include "schedule.hpp"

int32_t ai_routine_at(const ft_ai_routine *routines, ft_size_t count, uint32_t period,
    uint64_t tick, uint32_t &action, uint32_t &remaining) noexcept
{
    if (!routines || !period || &action == &remaining)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_ai_routine *best = nullptr;
    uint32_t left = 0;
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_ai_routine &entry = routines[index++];
        if (entry.start >= period || !entry.duration || entry.duration > period)
            return (FT_ERR_INVALID_ARGUMENT);
        uint64_t elapsed = (tick % period + period - entry.start) % period;
        if (elapsed < entry.duration && (!best || entry.priority > best->priority))
        {
            best = &entry;
            left = entry.duration - static_cast<uint32_t>(elapsed);
        }
    }
    if (!best)
        return (FT_ERR_NOT_FOUND);
    action = best->action;
    remaining = left;
    return (FT_ERR_SUCCESS);
}
