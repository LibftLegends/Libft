#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <thread>

static ft_bool scheduler_idle(ft_task_scheduler &scheduler)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (std::chrono::steady_clock::now() < deadline)
    {
        // On a fresh scheduler the timer creates its condition at its first
        // wait, after releasing its startup allocation. The worker alone can
        // be idle while that allocation is still counted in a leak baseline.
        if (scheduler._scheduled_condition._condition_initialised.load(std::memory_order_acquire)
            && scheduler._queue._waiting_workers.load() == 1
            && scheduler.get_worker_idle_count() == 1
            && scheduler.get_worker_active_count() == 0
            && scheduler.get_worker_total_count() == 1U
            && scheduler.get_queue_size() == 0 && scheduler.get_scheduled_task_count() == 0)
            return (FT_TRUE);
        std::this_thread::yield();
    }
    return (FT_FALSE);
}

// TS-L02
FT_TEST(test_threading_ts_l02)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_task_scheduler::initialize",
        "ft_task_scheduler::initialize", [&]() { (void)scheduler.initialize(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TS-L03
FT_TEST(test_threading_ts_l03)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    return (1);
}

// TS-L04
FT_TEST(test_threading_ts_l04)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, scheduler._initialised_state);
    return (1);
}

// TS-L05
FT_TEST(test_threading_ts_l05)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, scheduler._initialised_state);
    return (1);
}

// TS-L06
FT_TEST(test_threading_ts_l06)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize(2U));
    FT_ASSERT_EQ(2U, scheduler.get_worker_total_count());
    return (1);
}

// TS-R01
FT_TEST(test_threading_ts_r01)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    cma_leak_summary before = {};
    cma_leak_summary after = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1));
    const auto result = scheduler.enable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0));
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!scheduler.is_thread_safe());
    FT_ASSERT(!scheduler._state_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&after));
    FT_ASSERT_EQ(before.live_block_count, after.live_block_count);
    FT_ASSERT_EQ(0, scheduler.enable_thread_safety());
    FT_ASSERT(scheduler.is_thread_safe());
    return (1);
}

// TS-R02
FT_TEST(test_threading_ts_r02)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    cma_leak_summary before = {};
    cma_leak_summary after = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    const auto saved = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const auto result = scheduler.enable_thread_safety();
    const bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(-1, result);
    FT_ASSERT(!scheduler.is_thread_safe());
    FT_ASSERT(!scheduler._state_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&after));
    FT_ASSERT_EQ(before.live_block_count, after.live_block_count);
    FT_ASSERT_EQ(0, scheduler.enable_thread_safety());
    FT_ASSERT(scheduler.is_thread_safe());
    return (1);
}

// TS-R03
FT_TEST(test_threading_ts_r03)
{
    ft_task_scheduler scheduler(1U);
    const auto saved = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = true;
    const auto result = scheduler.initialize();
    const bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = saved;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, scheduler._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    return (1);
}

// TS-R04
FT_TEST(test_threading_ts_r04)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    ft_future<int32_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1));
    const auto result = scheduler.submit(output, []() { return (37); });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.submit(output, []() { return (37); }));
    FT_ASSERT_EQ(37, output.get());
    return (1);
}

// TS-R05
FT_TEST(test_threading_ts_r05)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1));
    auto denied = scheduler.schedule_after(std::chrono::milliseconds(1), []() { return (41); });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0));
    FT_ASSERT(!denied.key.valid());
    FT_ASSERT(!denied.value.valid());
    auto retry = scheduler.schedule_after(std::chrono::milliseconds(1), []() { return (41); });
    FT_ASSERT(retry.key.valid());
    FT_ASSERT_EQ(41, retry.key.get());
    return (1);
}

// TS-R06
FT_TEST(test_threading_ts_r06)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(scheduler_idle(scheduler));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1));
    auto denied = scheduler.schedule_every(std::chrono::hours(1), []() {});
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0));
    FT_ASSERT(!denied.valid());
    auto retry = scheduler.schedule_every(std::chrono::hours(1), []() {});
    FT_ASSERT(retry.valid());
    FT_ASSERT(retry.cancel());
    return (1);
}

// TS-R07
FT_TEST(test_threading_ts_r07)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT_EQ(0, scheduler.disable_thread_safety());
    FT_ASSERT_EQ(0, scheduler.disable_thread_safety());
    FT_ASSERT(!scheduler.is_thread_safe());
    FT_ASSERT(!scheduler._state_mutex);
    return (1);
}

// TS-R08
FT_TEST(test_threading_ts_r08)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT_EQ(0, scheduler.enable_thread_safety());
    FT_ASSERT(scheduler.is_thread_safe());
    FT_ASSERT_EQ(0, scheduler.enable_thread_safety());
    FT_ASSERT(scheduler.is_thread_safe());
    return (1);
}

// TS-R09
FT_TEST(test_threading_ts_r09)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT_EQ(0, scheduler.enable_thread_safety());
    bool acquired = false;
    FT_ASSERT_EQ(0, scheduler.unlock(false));
    FT_ASSERT_EQ(0, scheduler.lock(&acquired));
    FT_ASSERT(acquired);
    FT_ASSERT_EQ(0, scheduler.unlock(acquired));
    return (1);
}

// TS-R10
FT_TEST(test_threading_ts_r10)
{
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT_EQ(0, scheduler.enable_thread_safety());
    FT_ASSERT(scheduler.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    FT_ASSERT(!scheduler.is_thread_safe());
    FT_ASSERT(!scheduler._state_mutex);
    return (1);
}

// TCS-L01
FT_TEST(test_threading_tcs_l01)
{
    std::atomic<int32_t> retired(0);
    std::atomic<int32_t> calls(0);
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    auto token = std::shared_ptr<int32_t>(new int32_t(23),
        [&](int32_t *p) { delete p; ++retired; });
    std::weak_ptr<int32_t> probe(token);
    auto pair = scheduler.schedule_after(std::chrono::hours(1),
        [token, &calls]() { ++calls; return (*token); });
    token.reset();
    FT_ASSERT(pair.value.valid());
    FT_ASSERT(pair.key.valid());
    FT_ASSERT_EQ(1LL, scheduler.get_scheduled_task_count());
    FT_ASSERT(!probe.expired());
    FT_ASSERT(pair.value.cancel());
    FT_ASSERT_EQ(0LL, scheduler.get_scheduled_task_count());
    FT_ASSERT(probe.expired());
    FT_ASSERT_EQ(1, retired.load());
    FT_ASSERT_EQ(0, calls.load());
    return (1);
}
