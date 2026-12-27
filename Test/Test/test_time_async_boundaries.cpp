#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/Time/time_async_test_hooks.hpp"

namespace
{
thread_local int64_t first_ms;
thread_local int64_t second_ms;
thread_local int32_t clock_reads;
thread_local int32_t dispatches;
thread_local int32_t requested_ms;
thread_local int32_t ready;
thread_local event_loop *observed_loop;

static int64_t read_async_clock()
{
    ++clock_reads;
    if (clock_reads == 1)
        return (first_ms);
    return (second_ms);
}

static int32_t run_async_loop(event_loop *loop, int32_t timeout)
{
    ++dispatches;
    requested_ms = timeout;
    observed_loop = loop;
    return (ready);
}

struct sleep_scope
{
    decltype(g_time_async_now) saved_now = g_time_async_now;
    decltype(g_time_async_run) saved_run = g_time_async_run;
    event_loop loop{};

    sleep_scope(int64_t first, int64_t second)
    {
        event_loop_init(&loop);
        first_ms = first;
        second_ms = second;
        clock_reads = 0;
        dispatches = 0;
        requested_ms = -1;
        ready = 0;
        observed_loop = ft_nullptr;
        g_time_async_now = read_async_clock;
    }

    ~sleep_scope()
    {
        g_time_async_now = saved_now;
        g_time_async_run = saved_run;
        event_loop_clear(&loop);
    }
};
}

// TIME-SB-02
FT_TEST(test_time_async_boundary_remaining_expired)
{
    sleep_scope script(100, 100);
    t_time_async_sleep state{};
    state.deadline = time_monotonic_point_create(INT64_MIN);
    state.completed = FT_FALSE;
    FT_ASSERT_EQ(0, time_async_sleep_remaining_ms(&state));
    FT_ASSERT_EQ(INT64_MIN, state.deadline.milliseconds);
    FT_ASSERT_EQ(1, clock_reads);
    FT_ASSERT_EQ(FT_TRUE, state.completed);
    return (1);
}

// TIME-SB-03
FT_TEST(test_time_async_boundary_poll_stopped)
{
    sleep_scope script(100, 100);
    t_time_async_sleep state{};
    state.deadline = time_monotonic_point_create(110);
    state.completed = FT_FALSE;
    script.loop.stopping = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, time_async_sleep_poll(&script.loop, &state));
    FT_ASSERT_EQ(110, state.deadline.milliseconds);
    FT_ASSERT_EQ(1, clock_reads);
    FT_ASSERT_EQ(FT_FALSE, state.completed);
    return (1);
}

// TIME-SB-10
FT_TEST(test_time_async_boundary_poll_expired)
{
    sleep_scope script(100, 100);
    t_time_async_sleep state{};
    state.deadline = time_monotonic_point_create(INT64_MIN);
    state.completed = FT_FALSE;
    script.loop.stopping = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_async_sleep_poll(&script.loop, &state));
    FT_ASSERT_EQ(INT64_MIN, state.deadline.milliseconds);
    FT_ASSERT_EQ(1, clock_reads);
    FT_ASSERT_EQ(FT_TRUE, state.completed);
    return (1);
}

// TIME-SB-11
FT_TEST(test_time_async_boundary_deadline_saturation)
{
    sleep_scope script(1, 1);
    t_time_async_sleep state{};
    time_async_sleep_init(&state, INT64_MAX);
    FT_ASSERT_EQ(INT64_MAX, state.deadline.milliseconds);
    FT_ASSERT_EQ(1, clock_reads);
    FT_ASSERT_EQ(FT_FALSE, state.completed);
    return (1);
}

// TIME-SB-12
FT_TEST(test_time_async_boundary_remaining_saturation)
{
    sleep_scope script(-2, -2);
    t_time_async_sleep state{};
    state.deadline = time_monotonic_point_create(INT64_MAX);
    state.completed = FT_FALSE;
    FT_ASSERT_EQ(INT64_MAX, time_async_sleep_remaining_ms(&state));
    FT_ASSERT_EQ(INT64_MAX, state.deadline.milliseconds);
    FT_ASSERT_EQ(1, clock_reads);
    FT_ASSERT_EQ(FT_FALSE, state.completed);
    return (1);
}

// TIME-SB-13
FT_TEST(test_time_async_boundary_timeout_clamp)
{
    sleep_scope script(0, 0);
    t_time_async_sleep state{};
    state.deadline = time_monotonic_point_create(INT64_MAX);
    state.completed = FT_FALSE;
    g_time_async_run = run_async_loop;
    ready = 1;
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, time_async_sleep_poll(&script.loop, &state));
    FT_ASSERT_EQ(1, dispatches);
    FT_ASSERT(observed_loop == &script.loop);
    FT_ASSERT_EQ(INT32_MAX, requested_ms);
    FT_ASSERT_EQ(INT64_MAX, state.deadline.milliseconds);
    FT_ASSERT_EQ(1, clock_reads);
    FT_ASSERT_EQ(FT_FALSE, state.completed);
    return (1);
}

// TIME-SB-14
FT_TEST(test_time_async_boundary_before_deadline)
{
    sleep_scope script(100, 105);
    t_time_async_sleep state{};
    state.deadline = time_monotonic_point_create(110);
    state.completed = FT_FALSE;
    g_time_async_run = run_async_loop;
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, time_async_sleep_poll(&script.loop, &state));
    FT_ASSERT_EQ(1, dispatches);
    FT_ASSERT(observed_loop == &script.loop);
    FT_ASSERT_EQ(10, requested_ms);
    FT_ASSERT_EQ(110, state.deadline.milliseconds);
    FT_ASSERT_EQ(2, clock_reads);
    FT_ASSERT_EQ(FT_FALSE, state.completed);
    return (1);
}

// TIME-SB-15
FT_TEST(test_time_async_boundary_at_deadline)
{
    sleep_scope script(100, 110);
    t_time_async_sleep state{};
    state.deadline = time_monotonic_point_create(110);
    state.completed = FT_FALSE;
    g_time_async_run = run_async_loop;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, time_async_sleep_poll(&script.loop, &state));
    FT_ASSERT_EQ(1, dispatches);
    FT_ASSERT(observed_loop == &script.loop);
    FT_ASSERT_EQ(10, requested_ms);
    FT_ASSERT_EQ(110, state.deadline.milliseconds);
    FT_ASSERT_EQ(2, clock_reads);
    FT_ASSERT_EQ(FT_TRUE, state.completed);
    return (1);
}
