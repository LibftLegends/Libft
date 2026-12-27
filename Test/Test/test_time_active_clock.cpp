#include "../test_internal.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/Time/time_clock_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

static ft_bool active_clock_elapsed_at_least(uint64_t elapsed_microseconds,
    uint64_t minimum_microseconds)
{
    if (elapsed_microseconds < minimum_microseconds)
        return (FT_FALSE);
    return (FT_TRUE);
}

FT_TEST(test_time_active_clock_start_and_report_microseconds)
{
    t_active_clock clock;
    uint64_t elapsed_microseconds;

    time_active_clock_init(&clock);
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_start(&clock));
    time_sleep_ms(10);
    elapsed_microseconds = time_active_clock_report(&clock);
    FT_ASSERT_EQ(FT_TRUE, active_clock_elapsed_at_least(elapsed_microseconds,
        5000));
    FT_ASSERT_EQ(FT_TRUE, clock.running);
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_start(ft_nullptr));
    return (1);
}

FT_TEST(test_time_active_clock_stop_and_resume_excludes_pause)
{
    t_active_clock clock;
    uint64_t elapsed_before_stop;
    uint64_t elapsed_while_stopped;
    uint64_t elapsed_after_resume;

    time_active_clock_init(&clock);
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_start(&clock));
    time_sleep_ms(8);
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_stop(&clock));
    elapsed_before_stop = time_active_clock_report(&clock);
    time_sleep_ms(20);
    elapsed_while_stopped = time_active_clock_report(&clock);
    FT_ASSERT_EQ(elapsed_before_stop, elapsed_while_stopped);
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_resume(&clock));
    time_sleep_ms(8);
    elapsed_after_resume = time_active_clock_report(&clock);
    FT_ASSERT_EQ(FT_TRUE, active_clock_elapsed_at_least(
        elapsed_after_resume, elapsed_before_stop + 4000));
    return (1);
}

namespace
{
thread_local uint64_t active_sample;
thread_local int32_t active_queries;

static int32_t scripted_active_read(uint64_t *out)
{
    ++active_queries;
    if (active_sample == 0)
        return (FT_ERR_INVALID_OPERATION);
    *out = active_sample;
    return (FT_ERR_SUCCESS);
}

struct active_read_scope
{
    decltype(g_time_active_read) saved = g_time_active_read;

    explicit active_read_scope(uint64_t sample)
    {
        active_sample = sample;
        active_queries = 0;
        g_time_active_read = scripted_active_read;
    }

    ~active_read_scope()
    {
        g_time_active_read = saved;
    }
};
}

FT_TEST(test_time_active_clock_restart_and_independent_clocks)
{
    active_read_scope script(10);
    t_active_clock first{};
    t_active_clock second{};

    FT_ASSERT_EQ(FT_TRUE, time_active_clock_start(&first));
    active_sample = 13;
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_start(&second));
    active_sample = 25;
    FT_ASSERT_EQ(15U, time_active_clock_report(&first));
    active_sample = 28;
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_restart(&first));
    FT_ASSERT_EQ(28U, first.started_microseconds);
    FT_ASSERT_EQ(0U, first.accumulated_microseconds);
    FT_ASSERT_EQ(13U, second.started_microseconds);
    active_sample = 30;
    FT_ASSERT_EQ(2U, time_active_clock_report(&first));
    FT_ASSERT_EQ(17U, time_active_clock_report(&second));
    FT_ASSERT_EQ(6, active_queries);
    return (1);
}

// TCK-01
FT_TEST(test_time_clock_boundary_start_unchanged)
{
    active_read_scope script(0);
    t_active_clock value{17U, 10U, FT_TRUE};
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_start(&value));
    FT_ASSERT_EQ(0, active_queries);
    FT_ASSERT_EQ(17U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_TRUE, value.running);
    return (1);
}

// TCK-02
FT_TEST(test_time_clock_boundary_stop_unchanged)
{
    active_read_scope script(0);
    t_active_clock value{17U, 10U, FT_FALSE};
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_stop(&value));
    FT_ASSERT_EQ(0, active_queries);
    FT_ASSERT_EQ(17U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_FALSE, value.running);
    return (1);
}

// TCK-03
FT_TEST(test_time_clock_boundary_start_failure)
{
    active_read_scope script(0);
    t_active_clock value{17U, 10U, FT_FALSE};
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_start(&value));
    FT_ASSERT_EQ(1, active_queries);
    FT_ASSERT_EQ(17U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_FALSE, value.running);
    return (1);
}

// TCK-04
FT_TEST(test_time_clock_boundary_stop_failure)
{
    active_read_scope script(0);
    t_active_clock value{17U, 10U, FT_TRUE};
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_stop(&value));
    FT_ASSERT_EQ(1, active_queries);
    FT_ASSERT_EQ(17U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_TRUE, value.running);
    active_sample = 13;
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_stop(&value));
    FT_ASSERT_EQ(20U, value.accumulated_microseconds);
    FT_ASSERT_EQ(FT_FALSE, value.running);
    FT_ASSERT_EQ(2, active_queries);
    return (1);
}

// TCK-05
FT_TEST(test_time_clock_boundary_resume_failure)
{
    active_read_scope script(0);
    t_active_clock value{17U, 10U, FT_FALSE};
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_resume(&value));
    FT_ASSERT_EQ(1, active_queries);
    FT_ASSERT_EQ(17U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_FALSE, value.running);
    return (1);
}

// TCK-06
FT_TEST(test_time_clock_boundary_restart_failure)
{
    active_read_scope script(0);
    t_active_clock value{17U, 10U, FT_TRUE};
    FT_ASSERT_EQ(FT_FALSE, time_active_clock_restart(&value));
    FT_ASSERT_EQ(1, active_queries);
    FT_ASSERT_EQ(17U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_TRUE, value.running);
    return (1);
}

// TCK-07
FT_TEST(test_time_clock_boundary_report_failure)
{
    active_read_scope script(0);
    t_active_clock value{17U, 10U, FT_TRUE};
    FT_ASSERT_EQ(17U, time_active_clock_report(&value));
    FT_ASSERT_EQ(1, active_queries);
    FT_ASSERT_EQ(17U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_TRUE, value.running);
    return (1);
}

// TCK-08
FT_TEST(test_time_clock_boundary_stop_saturates)
{
    active_read_scope script(13);
    t_active_clock value{UINT64_MAX - 2U, 10U, FT_TRUE};
    FT_ASSERT_EQ(FT_TRUE, time_active_clock_stop(&value));
    FT_ASSERT_EQ(1, active_queries);
    FT_ASSERT_EQ(UINT64_MAX, value.accumulated_microseconds);
    FT_ASSERT_EQ(0U, value.started_microseconds);
    FT_ASSERT_EQ(FT_FALSE, value.running);
    return (1);
}

// TCK-09
FT_TEST(test_time_clock_boundary_report_saturates)
{
    active_read_scope script(13);
    t_active_clock value{UINT64_MAX - 2U, 10U, FT_TRUE};
    FT_ASSERT_EQ(UINT64_MAX, time_active_clock_report(&value));
    FT_ASSERT_EQ(1, active_queries);
    FT_ASSERT_EQ(UINT64_MAX - 2U, value.accumulated_microseconds);
    FT_ASSERT_EQ(10U, value.started_microseconds);
    FT_ASSERT_EQ(FT_TRUE, value.running);
    return (1);
}
