#include "profiler.hpp"

int32_t profile_record(ft_profile_stats &stats, uint64_t elapsed, uint64_t budget) noexcept
{
    if (stats.over_budget > stats.samples || stats.minimum > stats.maximum
        || stats.maximum > stats.total || (!stats.samples && stats.total))
        return (FT_ERR_INVALID_STATE);
    if (stats.samples == UINT64_MAX || elapsed > UINT64_MAX - stats.total)
        return (FT_ERR_OUT_OF_RANGE);
    if (!stats.samples || elapsed < stats.minimum)
        stats.minimum = elapsed;
    if (elapsed > stats.maximum)
        stats.maximum = elapsed;
    ++stats.samples;
    stats.total += elapsed;
    if (elapsed > budget)
        ++stats.over_budget;
    return (FT_ERR_SUCCESS);
}

int32_t profile_measure(ft_profile_stats &stats, uint64_t budget, ft_profile_clock clock,
    ft_profile_task task, void *context) noexcept
{
    if (!clock || !task)
        return (FT_ERR_INVALID_ARGUMENT);
    uint64_t begin = 0U;
    uint64_t end = 0U;
    int32_t status = clock(context, begin);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = task(context);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = clock(context, end);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (end < begin)
        return (FT_ERR_INVALID_STATE);
    return (profile_record(stats, end - begin, budget));
}
