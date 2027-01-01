#ifndef FT_AI_SCHEDULE_HPP
# define FT_AI_SCHEDULE_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_ai_routine
{
    uint32_t start;
    uint32_t duration;
    uint32_t action;
    int32_t priority;
};

int32_t ai_routine_at(const ft_ai_routine *routines, ft_size_t count, uint32_t period,
    uint64_t tick, uint32_t &action, uint32_t &remaining) noexcept;

#endif
