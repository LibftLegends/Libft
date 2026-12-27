#include "test_scheduler_fault_fixture.hpp"

namespace
{
bool released(ft_task_scheduler &task)
{
    return (!task._scheduled_mutex._native_mutex && !task._queue_metrics_mutex._native_mutex
        && !task._worker_metrics_mutex._native_mutex && !task._queue._mutex._native_mutex
        && !task._running.load() && task._initialised_state == FT_CLASS_STATE_DESTROYED);
}

int32_t setup_failure(int32_t id)
{
    const char *names[] = {"", "init_queue_metric", "init_worker_metric",
        "init_ready", "reserve_workers"};
    ft_task_scheduler task(1U);
    thread_probe::events probe{};
    thread_probe::current = &probe;
    arm(task, names[id]);
    ft_size_t count = 1U;
    if (id == 4)
        count = 32U;
    const auto status = task.initialize(count);
    thread_probe::current = ft_nullptr;
    thread_probe::scheduler_site.store(ft_nullptr);
    if (!hit.load() || probe.creates || status == FT_ERR_SUCCESS || !released(task)
        || pt_mutex_fail_native_allocation_for_test)
        return (2);
    if (id == 4 && (cma_test_denied_bytes != count * sizeof(ft_thread)
        || status != FT_ERR_NO_MEMORY))
        return (3);
    return (task.initialize(1U) != FT_ERR_SUCCESS || task.get_worker_total_count() != 1U
        || task.destroy() != FT_ERR_SUCCESS);
}

int32_t worker_fault(int32_t id)
{
    const char *names[] = {"worker_active", "worker_decrement", "worker_idle"};
    ft_task_scheduler task(1U);
    if (task.initialize() != FT_ERR_SUCCESS)
        return (4);
    arm(task, names[id - 5]);
    ft_future<int32_t> first;
    if (task.submit(first, count_call) != FT_ERR_SUCCESS || first.get() != 61)
        return (5);
    while (!hit.load())
        std::this_thread::yield();
    ft_future<int32_t> second;
    if (task.submit(second, []() { return (33); }) != FT_ERR_SUCCESS || second.get() != 33)
        return (6);
    return (task.destroy() != FT_ERR_SUCCESS || executions.load() != 1);
}

bool terminal(ft_future<int32_t> &future)
{
    if (!future.valid())
        return (false);
    future.wait();
    return (future.get_error() == FT_ERR_TERMINATED);
}

int32_t timer_fault(int32_t id)
{
    const char *names[] = {"timer_lock", "empty_wait", "timed_wait", "deadline",
        "pop", "timer_metric"};
    ft_task_scheduler task(1U);
    arm(task, names[id - 8]);
    if (task.initialize() != FT_ERR_SUCCESS)
        return (7);
    if (id == 9)
    {
        while (!hit.load() || task.get_error() == FT_ERR_SUCCESS)
            std::this_thread::yield();
        (void)task.destroy();
        return (!injected.load() || !released(task));
    }
    std::chrono::milliseconds delay = std::chrono::hours(1);
    if (id >= 12)
        delay = std::chrono::milliseconds(2);
    auto result = task.schedule_after(delay, count_call);
    if (id == 8)
        injected.store(true);
    if (!result.key.valid() || !result.value.valid())
        return (8);
    while (!hit.load())
        std::this_thread::yield();
    if (id == 13)
    {
        if (result.key.get() != 61)
            return (9);
        auto retry = task.schedule_after(delay, count_call);
        return (!retry.key.valid() || retry.key.get() != 61
            || task.destroy() != FT_ERR_SUCCESS || executions.load() != 2);
    }
    while (task.get_error() == FT_ERR_SUCCESS)
        std::this_thread::yield();
    (void)task.destroy();
    return (!terminal(result.key) || !released(task) || executions.load()
        || !injected.load());
}

int32_t release_fault(const void *mutex)
{
    if (mutex == &target->_scheduled_mutex)
    {
        hit.store(true);
        return (FT_ERR_IO);
    }
    return (FT_ERR_SUCCESS);
}

int32_t stop_fault(int32_t id)
{
    ft_task_scheduler task(1U);
    target = &task;
    if (task.initialize() != FT_ERR_SUCCESS)
        return (10);
    thread_probe::events probe{};
    probe.all_joins = FT_TRUE;
    thread_probe::current = &probe;
    int32_t expected = FT_ERR_IO;
    if (id == 14)
    {
        pt_mutex_fail_lock_for_test = &task._scheduled_mutex;
        expected = FT_ERR_SYS_MUTEX_LOCK_FAILED;
    }
    else if (id == 15)
        pt_fail_after_broadcast_for_test = &task._scheduled_condition;
    else
        pt_after_mutex_destroy_for_test = release_fault;
    const auto status = task.destroy();
    thread_probe::current = ft_nullptr;
    pt_after_mutex_destroy_for_test = ft_nullptr;
    return (status != expected || !released(task) || probe.joined != 2
        || pt_mutex_fail_lock_for_test || pt_fail_after_broadcast_for_test
        || (id == 16 && !hit.load()));
}

std::atomic<bool> release_gate{};
void release_at_stop(char stage)
{
    if (stage == 'Q')
        release_gate.store(true);
}

int32_t retire(int32_t id)
{
    std::atomic<int32_t> retired{};
    std::atomic<bool> started{};
    ft_task_scheduler task(1U);
    if (task.initialize() != FT_ERR_SUCCESS)
        return (11);
    auto token = std::shared_ptr<int32_t>(new int32_t(1),
        [&](int32_t *p) { delete p; ++retired; });
    if (id == 19)
    {
        ft_future<int32_t> gate;
        ft_future<int32_t> pending;
        if (task.submit(gate, [&]() {
                started.store(true);
                while (!release_gate.load())
                    std::this_thread::yield();
                return (1);
            }) != FT_ERR_SUCCESS)
            return (12);
        while (!started.load())
            std::this_thread::yield();
        if (task.submit(pending, [token]() { return (*token + ++executions); }) != FT_ERR_SUCCESS
            || task.get_queue_size() != 1)
        {
            release_gate.store(true);
            return (13);
        }
        token.reset();
        thread_probe::scheduler_cleanup = release_at_stop;
        const auto status = task.destroy();
        thread_probe::scheduler_cleanup = ft_nullptr;
        return (status != FT_ERR_SUCCESS || !terminal(pending) || retired.load() != 1
            || executions.load() || gate.get() != 1);
    }
    auto pair = task.schedule_after(std::chrono::hours(1),
        [token]() { return (*token + ++executions); });
    token.reset();
    if (!pair.value.valid() || task.get_scheduled_task_count() != 1 || retired.load())
        return (14);
    if (id == 17 && task.destroy() != FT_ERR_SUCCESS)
        return (15);
    if (id == 18 && !pair.value.cancel())
        return (16);
    return (!terminal(pair.key) || retired.load() != 1 || executions.load());
}

int32_t scheduler_failure(int32_t id)
{
    if (id <= 4)
        return (setup_failure(id));
    if (id <= 7)
        return (worker_fault(id));
    if (id <= 13)
        return (timer_fault(id));
    if (id <= 16)
        return (stop_fault(id));
    return (retire(id));
}
}

int32_t schedtimer_child(int32_t id)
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
    const auto status = scheduler_failure(id);
    thread_probe::scheduler_site.store(ft_nullptr);
    done.store(true);
    watchdog.join();
    return (status);
}

// TH-STF-01
FT_TEST(test_threading_th_stf_01)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_schedtimer));
    return (1);
}

// TH-STF-02
FT_TEST(test_threading_th_stf_02)
{
    FT_ASSERT_EQ(0, run_isolated_case(2, isolated_schedtimer));
    return (1);
}

// TH-STF-03
FT_TEST(test_threading_th_stf_03)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_schedtimer));
    return (1);
}

// TH-STF-04
FT_TEST(test_threading_th_stf_04)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_schedtimer));
    return (1);
}

// TH-STF-05
FT_TEST(test_threading_th_stf_05)
{
    FT_ASSERT_EQ(0, run_isolated_case(5, isolated_schedtimer));
    return (1);
}

// TH-STF-06
FT_TEST(test_threading_th_stf_06)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_schedtimer));
    return (1);
}

// TH-STF-07
FT_TEST(test_threading_th_stf_07)
{
    FT_ASSERT_EQ(0, run_isolated_case(7, isolated_schedtimer));
    return (1);
}

// TH-STF-08
FT_TEST(test_threading_th_stf_08)
{
    FT_ASSERT_EQ(0, run_isolated_case(8, isolated_schedtimer));
    return (1);
}

// TH-STF-09
FT_TEST(test_threading_th_stf_09)
{
    FT_ASSERT_EQ(0, run_isolated_case(9, isolated_schedtimer));
    return (1);
}

// TH-STF-10
FT_TEST(test_threading_th_stf_10)
{
    FT_ASSERT_EQ(0, run_isolated_case(10, isolated_schedtimer));
    return (1);
}

// TH-STF-11
FT_TEST(test_threading_th_stf_11)
{
    FT_ASSERT_EQ(0, run_isolated_case(11, isolated_schedtimer));
    return (1);
}

// TH-STF-12
FT_TEST(test_threading_th_stf_12)
{
    FT_ASSERT_EQ(0, run_isolated_case(12, isolated_schedtimer));
    return (1);
}

// TH-STF-13
FT_TEST(test_threading_th_stf_13)
{
    FT_ASSERT_EQ(0, run_isolated_case(13, isolated_schedtimer));
    return (1);
}

// TH-STF-14
FT_TEST(test_threading_th_stf_14)
{
    FT_ASSERT_EQ(0, run_isolated_case(14, isolated_schedtimer));
    return (1);
}

// TH-STF-15
FT_TEST(test_threading_th_stf_15)
{
    FT_ASSERT_EQ(0, run_isolated_case(15, isolated_schedtimer));
    return (1);
}

// TH-STF-16
FT_TEST(test_threading_th_stf_16)
{
    FT_ASSERT_EQ(0, run_isolated_case(16, isolated_schedtimer));
    return (1);
}

// TH-STF-17
FT_TEST(test_threading_th_stf_17)
{
    FT_ASSERT_EQ(0, run_isolated_case(17, isolated_schedtimer));
    return (1);
}

// TH-STF-18
FT_TEST(test_threading_th_stf_18)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_schedtimer));
    return (1);
}

// TH-STF-19
FT_TEST(test_threading_th_stf_19)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_schedtimer));
    return (1);
}
