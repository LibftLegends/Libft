#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/PerformanceBudget/performance_budget.hpp"

FT_TEST(test_development_performance_budget_threshold)
{
    ft_budget_report report{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, check_budget(report,{1,2,0},{1,2,0}));
    FT_ASSERT_EQ(0U, report.last);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, check_budget(report,{2,3,1},{1,2,0}));
    FT_ASSERT_EQ(7U, report.last);
    FT_ASSERT_EQ(1U, report.violations);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, check_budget(report,{0,0,1},{1,2,0}));
    FT_ASSERT_EQ(4U, report.last);
    FT_ASSERT_EQ(3U, report.peak.bytes);
    return (1);
}

FT_TEST(test_development_performance_budget_overflow)
{
    ft_budget_report report{};
    report.frames = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, check_budget(report,{}, {}));
    FT_ASSERT_EQ(UINT64_MAX, report.frames);
    return (1);
}
