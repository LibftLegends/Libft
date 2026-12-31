#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Profiler/profiler.hpp"

struct profile_probe
{
    uint32_t events = 0U;
    uint32_t fail = 0U;
    uint64_t end = 19U;
};

static int32_t read_time(void *context, uint64_t &time) noexcept
{
    profile_probe &probe = *static_cast<profile_probe *>(context);

    if (probe.events == 0U)
    {
        probe.events = 1U;
        time = 10U;
    }
    else
    {
        probe.events = probe.events * 10U + 3U;
        time = probe.end;
    }
    if (probe.events == probe.fail)
        return (FT_ERR_SYS_MUTEX_LOCK_FAILED);
    return (FT_ERR_SUCCESS);
}

static int32_t do_work(void *context) noexcept
{
    profile_probe &probe = *static_cast<profile_probe *>(context);

    probe.events = probe.events * 10U + 2U;
    if (probe.events == probe.fail)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_development_profiler_begin)
{
    ft_profile_stats stats = {2U, 11U, 4U, 7U, 1U};
    profile_probe probe;

    probe.fail = 1U;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(1U, probe.events);
    FT_ASSERT_EQ(2U, stats.samples);
    FT_ASSERT_EQ(11U, stats.total);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(7U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    probe = {};
    stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(9U, stats.total);
    FT_ASSERT_EQ(9U, stats.minimum);
    FT_ASSERT_EQ(9U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_task)
{
    ft_profile_stats stats = {2U, 11U, 4U, 7U, 1U};
    profile_probe probe;

    probe.fail = 12U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(12U, probe.events);
    FT_ASSERT_EQ(2U, stats.samples);
    FT_ASSERT_EQ(11U, stats.total);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(7U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    probe = {};
    stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(9U, stats.total);
    FT_ASSERT_EQ(9U, stats.minimum);
    FT_ASSERT_EQ(9U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_end)
{
    ft_profile_stats stats = {2U, 11U, 4U, 7U, 1U};
    profile_probe probe;

    probe.fail = 123U;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(2U, stats.samples);
    FT_ASSERT_EQ(11U, stats.total);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(7U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    probe = {};
    stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(9U, stats.total);
    FT_ASSERT_EQ(9U, stats.minimum);
    FT_ASSERT_EQ(9U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_reverse)
{
    ft_profile_stats stats = {2U, 11U, 4U, 7U, 1U};
    profile_probe probe;

    probe.end = 9U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(2U, stats.samples);
    FT_ASSERT_EQ(11U, stats.total);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(7U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    probe = {};
    stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(9U, stats.total);
    FT_ASSERT_EQ(9U, stats.minimum);
    FT_ASSERT_EQ(9U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_no_clock)
{
    ft_profile_stats stats = {2U, 11U, 4U, 7U, 1U};
    profile_probe probe;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, profile_measure(stats, 8U, nullptr, do_work, &probe));
    FT_ASSERT_EQ(0U, probe.events);
    FT_ASSERT_EQ(2U, stats.samples);
    FT_ASSERT_EQ(11U, stats.total);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(7U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    probe = {};
    stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(9U, stats.total);
    FT_ASSERT_EQ(9U, stats.minimum);
    FT_ASSERT_EQ(9U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_no_task)
{
    ft_profile_stats stats = {2U, 11U, 4U, 7U, 1U};
    profile_probe probe;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, profile_measure(stats, 8U, read_time, nullptr, &probe));
    FT_ASSERT_EQ(0U, probe.events);
    FT_ASSERT_EQ(2U, stats.samples);
    FT_ASSERT_EQ(11U, stats.total);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(7U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    probe = {};
    stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(9U, stats.total);
    FT_ASSERT_EQ(9U, stats.minimum);
    FT_ASSERT_EQ(9U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}

FT_TEST(test_development_profiler_overflow)
{
    ft_profile_stats stats = {2U, 11U, 4U, 7U, 1U};
    profile_probe probe;

    stats.total = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(2U, stats.samples);
    FT_ASSERT_EQ(UINT64_MAX, stats.total);
    FT_ASSERT_EQ(4U, stats.minimum);
    FT_ASSERT_EQ(7U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    probe = {};
    stats = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile_measure(stats, 8U, read_time, do_work, &probe));
    FT_ASSERT_EQ(123U, probe.events);
    FT_ASSERT_EQ(1U, stats.samples);
    FT_ASSERT_EQ(9U, stats.total);
    FT_ASSERT_EQ(9U, stats.minimum);
    FT_ASSERT_EQ(9U, stats.maximum);
    FT_ASSERT_EQ(1U, stats.over_budget);
    return (1);
}
