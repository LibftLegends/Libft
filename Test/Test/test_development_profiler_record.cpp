#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Profiler/profiler.hpp"

FT_TEST(test_development_profiler_zero)
{
    ft_profile_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 0U, 0U));
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(0U, stats.minimum);
    FT_ASSERT_EQ(0U, stats.maximum);
    FT_ASSERT_EQ(0U, stats.total);
    FT_ASSERT_EQ(0U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_exact)
{
    ft_profile_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 5U, 5U));
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(5U, stats.minimum);
    FT_ASSERT_EQ(5U, stats.maximum);
    FT_ASSERT_EQ(5U, stats.total);
    FT_ASSERT_EQ(0U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_above)
{
    ft_profile_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 6U, 5U));
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(6U, stats.minimum);
    FT_ASSERT_EQ(6U, stats.maximum);
    FT_ASSERT_EQ(6U, stats.total);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_below)
{
    ft_profile_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 4U, 5U));
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(4U, stats.maximum);
    FT_ASSERT_EQ(4U, stats.total);
    FT_ASSERT_EQ(0U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_largest)
{
    ft_profile_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, UINT64_MAX, 0U));
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(UINT64_MAX, stats.minimum);
    FT_ASSERT_EQ(UINT64_MAX, stats.maximum);
    FT_ASSERT_EQ(UINT64_MAX, stats.total);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_samples)
{
    ft_profile_stats stats = {UINT64_MAX, 0U, 0U, 0U, 0U};
    const ft_profile_stats original = stats;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, profile_record(stats, 1U, 0U));
    FT_ASSERT_EQ(original.samples, stats.samples);
    FT_ASSERT_EQ(original.total, stats.total);
    FT_ASSERT_EQ(original.minimum, stats.minimum);
    FT_ASSERT_EQ(original.maximum, stats.maximum);
    FT_ASSERT_EQ(original.over_budget, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_total)
{
    ft_profile_stats stats = {1U, UINT64_MAX, UINT64_MAX, UINT64_MAX, 1U};
    const ft_profile_stats original = stats;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, profile_record(stats, 1U, 0U));
    FT_ASSERT_EQ(original.samples, stats.samples);
    FT_ASSERT_EQ(original.total, stats.total);
    FT_ASSERT_EQ(original.minimum, stats.minimum);
    FT_ASSERT_EQ(original.maximum, stats.maximum);
    FT_ASSERT_EQ(original.over_budget, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_inverted)
{
    ft_profile_stats stats = {2U, 8U, 4U, 3U, 1U};
    const ft_profile_stats original = stats;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, profile_record(stats, 1U, 0U));
    FT_ASSERT_EQ(original.samples, stats.samples);
    FT_ASSERT_EQ(original.total, stats.total);
    FT_ASSERT_EQ(original.minimum, stats.minimum);
    FT_ASSERT_EQ(original.maximum, stats.maximum);
    FT_ASSERT_EQ(original.over_budget, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_misses)
{
    ft_profile_stats stats = {2U, 8U, 3U, 5U, 3U};
    const ft_profile_stats original = stats;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, profile_record(stats, 1U, 0U));
    FT_ASSERT_EQ(original.samples, stats.samples);
    FT_ASSERT_EQ(original.total, stats.total);
    FT_ASSERT_EQ(original.minimum, stats.minimum);
    FT_ASSERT_EQ(original.maximum, stats.maximum);
    FT_ASSERT_EQ(original.over_budget, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_high)
{
    ft_profile_stats stats = {1U, 3U, 1U, 4U, 0U};
    const ft_profile_stats original = stats;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, profile_record(stats, 1U, 0U));
    FT_ASSERT_EQ(original.samples, stats.samples);
    FT_ASSERT_EQ(original.total, stats.total);
    FT_ASSERT_EQ(original.minimum, stats.minimum);
    FT_ASSERT_EQ(original.maximum, stats.maximum);
    FT_ASSERT_EQ(original.over_budget, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_empty)
{
    ft_profile_stats stats = {0U, 1U, 0U, 0U, 0U};
    const ft_profile_stats original = stats;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, profile_record(stats, 1U, 0U));
    FT_ASSERT_EQ(original.samples, stats.samples);
    FT_ASSERT_EQ(original.total, stats.total);
    FT_ASSERT_EQ(original.minimum, stats.minimum);
    FT_ASSERT_EQ(original.maximum, stats.maximum);
    FT_ASSERT_EQ(original.over_budget, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_series)
{
    ft_profile_stats stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 5U, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 2U, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 8U, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_record(stats, 4U, 5U));
    FT_ASSERT_EQ(4U, stats.samples);
    FT_ASSERT_EQ(19U, stats.total);
    FT_ASSERT_EQ(2U, stats.minimum);
    FT_ASSERT_EQ(8U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}
