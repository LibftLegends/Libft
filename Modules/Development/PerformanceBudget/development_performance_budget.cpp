#include "performance_budget.hpp"

#include <algorithm>

int32_t check_budget(ft_budget_report &report, ft_frame_cost cost, ft_frame_cost limit) noexcept
{
    if (report.frames == UINT64_MAX || report.violations > report.frames)
        return (FT_ERR_OUT_OF_RANGE);
    uint32_t mask = 0;
    if (cost.nanoseconds > limit.nanoseconds)
        mask |= 1U;
    if (cost.bytes > limit.bytes)
        mask |= 2U;
    if (cost.allocations > limit.allocations)
        mask |= 4U;
    report.peak.nanoseconds = std::max(report.peak.nanoseconds, cost.nanoseconds);
    report.peak.bytes = std::max(report.peak.bytes, cost.bytes);
    report.peak.allocations = std::max(report.peak.allocations, cost.allocations);
    report.frames++;
    if (mask)
        report.violations++;
    report.last = mask;
    return (FT_ERR_SUCCESS);
}
