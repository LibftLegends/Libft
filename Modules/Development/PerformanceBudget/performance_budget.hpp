#ifndef FT_DEVELOPMENT_PERFORMANCE_BUDGET_HPP
# define FT_DEVELOPMENT_PERFORMANCE_BUDGET_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_frame_cost
{
    uint64_t nanoseconds;
    uint64_t bytes;
    uint64_t allocations;
};

struct ft_budget_report
{
    ft_frame_cost peak;
    uint64_t frames;
    uint64_t violations;
    uint32_t last;
};

int32_t check_budget(ft_budget_report &report, ft_frame_cost cost, ft_frame_cost limit) noexcept;

#endif
