#ifndef FT_DEVELOPMENT_PROFILER_HPP
# define FT_DEVELOPMENT_PROFILER_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_profile_stats
{
    uint64_t samples = 0U;
    uint64_t total = 0U;
    uint64_t minimum = 0U;
    uint64_t maximum = 0U;
    uint64_t over_budget = 0U;
};

typedef int32_t (*ft_profile_clock)(void *context, uint64_t &time) noexcept;
typedef int32_t (*ft_profile_task)(void *context) noexcept;

int32_t profile_record(ft_profile_stats &stats, uint64_t elapsed, uint64_t budget) noexcept;
int32_t profile_measure(ft_profile_stats &stats, uint64_t budget, ft_profile_clock clock,
    ft_profile_task task, void *context) noexcept;

#endif
