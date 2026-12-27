#include "test_scheduler_fault_fixture.hpp"

namespace
{

bool fill_heap(ft_task_scheduler &task)
{
    do
    {
        auto slot = task.schedule_after(std::chrono::hours(2), count_call);
        if (!slot.value.valid())
            return (false);
    } while (task._scheduled.size() < task._scheduled.capacity());
    return (true);
}

int32_t allocation_case(ft_task_scheduler &task, int32_t id)
{
    const char *sites[] = { "", "promise_adoption", "submit_capture",
        "submit_capture", "submit_callable", "submit_node", "submit_metric",
        "promise_adoption", "state_object", "state_adoption", "after_capture",
        "after_capture", "after_callable", "heap_admission", "state_adoption",
        "every_callable", "heap_admission" };
    if ((id == 13 || id == 16) && !fill_heap(task))
        return (2);
    const auto pending = task.get_scheduled_task_count();
    if (id == 3 || id == 11)
        ordinal = 2U;
    ft_future<int32_t> output;
    cma_leak_summary before{};
    cma_leak_summary after{};
    if (cma_get_leak_summary(&before) != FT_ERR_SUCCESS)
        return (3);
    arm(task, sites[id]);
    bool rejected = false;
    if (id <= 6)
    {
        const auto status = task.submit(output, count_call);
        if (id == 6)
            return (!hit.load() || pt_mutex_fail_lock_for_test || status != FT_ERR_SUCCESS
                || !output.valid() || output.get() != 61 || executions.load() != 1);
        rejected = status == FT_ERR_NO_MEMORY && !output.valid();
    }
    else if (id <= 13)
    {
        auto result = task.schedule_after(std::chrono::hours(1), count_call);
        rejected = !result.value.valid() && !result.key.valid();
        if (id == 11)
            rejected = rejected && task.get_error() == FT_ERR_NO_MEMORY;
    }
    else
    {
        auto handle = task.schedule_every(std::chrono::hours(1), count_call);
        rejected = !handle.valid();
    }
    thread_probe::scheduler_site.store(ft_nullptr);
    if (!hit.load() || cma_test_request_ordinal || !cma_test_denied_bytes || !rejected
        || executions.load() || task.get_scheduled_task_count() != pending
        || task.get_queue_size() || cma_get_leak_summary(&after) != FT_ERR_SUCCESS
        || before.live_block_count != after.live_block_count || before.live_bytes != after.live_bytes)
        return (4);
    if (id <= 5)
        return (task.submit(output, count_call) != FT_ERR_SUCCESS
            || output.get() != 61 || executions.load() != 1);
    auto retry = task.schedule_after(std::chrono::milliseconds(1), count_call);
    return (!retry.key.valid() || retry.key.get() != 61 || executions.load() != 1
        || task.get_scheduled_task_count() != pending);
}

template <typename Duration>
int32_t invalid_period(ft_task_scheduler &task, Duration duration)
{
    auto handle = task.schedule_every(duration, count_call);
    const auto status = task.get_error();
    return (status != FT_ERR_INVALID_ARGUMENT || handle.valid()
        || task.get_scheduled_task_count() || executions.load());
}

int32_t submission(int32_t id)
{
    ft_task_scheduler task(1U);
    static std::atomic<ft_bool> timer_ready{FT_FALSE};
    timer_ready.store(FT_FALSE);
    thread_probe::scheduler_site.store([](const void *, const char *name) -> bool
    {
        if (std::strcmp(name, "empty_wait") == 0)
            timer_ready.store(FT_TRUE);
        return (false);
    });
    if (task.initialize() != FT_ERR_SUCCESS)
        return (5);
    // Both thread startup records must be released before taking the leak baseline.
    while (!timer_ready.load() || task._queue._waiting_workers.load() != 1U)
        std::this_thread::yield();
    thread_probe::scheduler_site.store(ft_nullptr);
    if (id <= 16)
        return (allocation_case(task, id));
    if (id == 17)
        return (invalid_period(task, std::chrono::milliseconds(0)));
    if (id == 18)
        return (invalid_period(task, std::chrono::milliseconds(-1)));
    if (id == 19)
        return (invalid_period(task, std::chrono::microseconds(999)));
    const std::chrono::duration<uint64_t, std::milli> large(uint64_t{1} << 63U);
    if (id == 20)
        return (invalid_period(task, large));
    if (id == 21)
    {
        auto result = task.schedule_after(large, count_call);
        return (task.get_error() != FT_ERR_INVALID_ARGUMENT || result.value.valid()
            || result.key.valid() || task.get_scheduled_task_count() || executions.load());
    }
    if (id == 22)
    {
        arm(task, "timer_clone");
        auto result = task.schedule_after(std::chrono::milliseconds(1), count_call);
        return (!result.key.valid() || result.key.get() != 61 || !inline_call.load()
            || !hit.load() || task.destroy() != FT_ERR_SUCCESS || executions.load() != 1);
    }
    if (id == 23)
    {
        arm(task, "reinsert");
        auto handle = task.schedule_every(std::chrono::milliseconds(2), count_call);
        while (!injected.load() || !handle._state.get()->is_cancelled())
            std::this_thread::yield();
        return (task.get_scheduled_task_count() || executions.load() != 1);
    }
    auto result = task.schedule_after(std::chrono::milliseconds(1), []() { ++executions; });
    if (!result.key.valid())
        return (6);
    result.key.get();
    return (result.key.get_error() != FT_ERR_SUCCESS
        || task.destroy() != FT_ERR_SUCCESS || executions.load() != 1);
}
}

int32_t scheduler_submit_child(int32_t id)
{
    std::atomic<bool> done{};
    std::thread watchdog([&]() {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(7);
        while (!done.load())
        {
            if (std::chrono::steady_clock::now() >= limit)
                std::_Exit(77);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    });
    const auto status = submission(id);
    thread_probe::scheduler_site.store(ft_nullptr);
    done.store(true);
    watchdog.join();
    return (status);
}

// TH-SF-01
FT_TEST(test_threading_th_sf_01)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_scheduler_submit));
    return (1);
}

// TH-SF-02
FT_TEST(test_threading_th_sf_02)
{
    FT_ASSERT_EQ(0, run_isolated_case(2, isolated_scheduler_submit));
    return (1);
}

// TH-SF-03
FT_TEST(test_threading_th_sf_03)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_scheduler_submit));
    return (1);
}

// TH-SF-04
FT_TEST(test_threading_th_sf_04)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_scheduler_submit));
    return (1);
}

// TH-SF-05
FT_TEST(test_threading_th_sf_05)
{
    FT_ASSERT_EQ(0, run_isolated_case(5, isolated_scheduler_submit));
    return (1);
}

// TH-SF-06
FT_TEST(test_threading_th_sf_06)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_scheduler_submit));
    return (1);
}

// TH-SF-07
FT_TEST(test_threading_th_sf_07)
{
    FT_ASSERT_EQ(0, run_isolated_case(7, isolated_scheduler_submit));
    return (1);
}

// TH-SF-08
FT_TEST(test_threading_th_sf_08)
{
    FT_ASSERT_EQ(0, run_isolated_case(8, isolated_scheduler_submit));
    return (1);
}

// TH-SF-09
FT_TEST(test_threading_th_sf_09)
{
    FT_ASSERT_EQ(0, run_isolated_case(9, isolated_scheduler_submit));
    return (1);
}

// TH-SF-10
FT_TEST(test_threading_th_sf_10)
{
    FT_ASSERT_EQ(0, run_isolated_case(10, isolated_scheduler_submit));
    return (1);
}

// TH-SF-11
FT_TEST(test_threading_th_sf_11)
{
    FT_ASSERT_EQ(0, run_isolated_case(11, isolated_scheduler_submit));
    return (1);
}

// TH-SF-12
FT_TEST(test_threading_th_sf_12)
{
    FT_ASSERT_EQ(0, run_isolated_case(12, isolated_scheduler_submit));
    return (1);
}

// TH-SF-13
FT_TEST(test_threading_th_sf_13)
{
    FT_ASSERT_EQ(0, run_isolated_case(13, isolated_scheduler_submit));
    return (1);
}

// TH-SF-14
FT_TEST(test_threading_th_sf_14)
{
    FT_ASSERT_EQ(0, run_isolated_case(14, isolated_scheduler_submit));
    return (1);
}

// TH-SF-15
FT_TEST(test_threading_th_sf_15)
{
    FT_ASSERT_EQ(0, run_isolated_case(15, isolated_scheduler_submit));
    return (1);
}

// TH-SF-16
FT_TEST(test_threading_th_sf_16)
{
    FT_ASSERT_EQ(0, run_isolated_case(16, isolated_scheduler_submit));
    return (1);
}

// TH-SF-17
FT_TEST(test_threading_th_sf_17)
{
    FT_ASSERT_EQ(0, run_isolated_case(17, isolated_scheduler_submit));
    return (1);
}

// TH-SF-18
FT_TEST(test_threading_th_sf_18)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_scheduler_submit));
    return (1);
}

// TH-SF-19
FT_TEST(test_threading_th_sf_19)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_scheduler_submit));
    return (1);
}

// TH-SF-20
FT_TEST(test_threading_th_sf_20)
{
    FT_ASSERT_EQ(0, run_isolated_case(20, isolated_scheduler_submit));
    return (1);
}

// TH-SF-21
FT_TEST(test_threading_th_sf_21)
{
    FT_ASSERT_EQ(0, run_isolated_case(21, isolated_scheduler_submit));
    return (1);
}

// TH-SF-22
FT_TEST(test_threading_th_sf_22)
{
    FT_ASSERT_EQ(0, run_isolated_case(22, isolated_scheduler_submit));
    return (1);
}

// TH-SF-23
FT_TEST(test_threading_th_sf_23)
{
    FT_ASSERT_EQ(0, run_isolated_case(23, isolated_scheduler_submit));
    return (1);
}

// TH-SF-24
FT_TEST(test_threading_th_sf_24)
{
    FT_ASSERT_EQ(0, run_isolated_case(24, isolated_scheduler_submit));
    return (1);
}
