#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <memory>
#include "test_isolated_case.hpp"
#include "../../Modules/Threading/thread_test_probe.hpp"
#include <thread>
#include <cstdlib>
#include "../../Modules/CMA/CMA.hpp"

namespace
{
ft_task_scheduler *subject;
ft_scheduled_task_handle *pending;
int32_t operation;
std::atomic<int32_t> calls{};
std::atomic<int32_t> unexpected{};
std::atomic<bool> observed{};
std::atomic<bool> armed{};
thread_local bool from_timer;

void intercept(const ft_task_trace_event &event)
{
    if (!event.timer_thread || event.phase != FT_TASK_TRACE_PHASE_ENQUEUED
        || armed.exchange(true))
        return ;
    from_timer = true;
    if (operation == 4)
    {
        pt_mutex_fail_lock_for_test = &subject->_queue._mutex;
        return ;
    }
    const auto count = subject->get_scheduled_task_count();
    pt_mutex_fail_lock_for_test = &subject->_scheduled_mutex;
    bool valid = false;
    if (operation == 1)
    {
        const bool cancelled = pending->cancel();
        valid = !cancelled && !pt_mutex_fail_lock_for_test
            && pending->_state.get()->is_cancelled();
        pt_mutex_fail_lock_for_test = ft_nullptr;
        valid = valid && count == 1 && subject->get_scheduled_task_count() == count
            && pending->cancel() && subject->get_scheduled_task_count() == 0;
    }
    else if (operation == 2)
    {
        auto result = subject->schedule_after(std::chrono::milliseconds(1),
            []() { return (++unexpected); });
        valid = !pt_mutex_fail_lock_for_test && !result.key.valid() && !result.value.valid();
    }
    else
    {
        auto handle = subject->schedule_every(std::chrono::milliseconds(1),
            []() { ++unexpected; });
        valid = !pt_mutex_fail_lock_for_test && !handle.valid();
    }
    pt_mutex_fail_lock_for_test = ft_nullptr;
    observed.store(valid && (operation == 1 || count == subject->get_scheduled_task_count()));
}

int32_t timer_operation(int32_t id)
{
    operation = id;
    ft_task_scheduler scheduler(1U);
    subject = &scheduler;
    if (scheduler.initialize() != FT_ERR_SUCCESS
        || task_scheduler_register_trace_sink(intercept) != 0)
        return (10);
    auto later_task = scheduler.schedule_after(std::chrono::hours(1), []() { return (++unexpected); });
    pending = &later_task.value;
    if (!pending->valid())
        return (11);
    auto trigger = scheduler.schedule_after(std::chrono::milliseconds(1), []() {
        if (operation == 4)
            observed.store(from_timer && !pt_mutex_fail_lock_for_test);
        ++calls;
        return (67);
    });
    const bool ready = trigger.key.valid() && trigger.key.get() == 67;
    const auto stopped = scheduler.destroy();
    task_scheduler_trace_destroy_for_tests();
    return (!ready || !observed.load() || calls.load() != 1
        || unexpected.load() != 0 || stopped != FT_ERR_SUCCESS);
}

std::atomic<bool> parked{};
void before_create()
{
    auto &probe = *thread_probe::current;
    if (probe.creates != probe.fail_create_at)
        return ;
    while (subject->_queue._waiting_workers.load() != static_cast<ft_size_t>(probe.creates - 1))
        std::this_thread::yield();
    parked.store(true);
}

int32_t startup(int32_t id)
{
    ft_task_scheduler scheduler(2U);
    subject = &scheduler;
    thread_probe::events probe{};
    probe.fail_create_at = id - 5;
    probe.all_joins = FT_TRUE;
    probe.on_create = before_create;
    std::atomic<bool> finished{};
    int32_t status = FT_ERR_SUCCESS;
    std::thread caller([&]() {
        thread_probe::current = &probe;
        status = scheduler.initialize();
        thread_probe::current = ft_nullptr;
        finished.store(true);
    });
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!finished.load() && std::chrono::steady_clock::now() < limit)
        std::this_thread::yield();
    const bool timeout = !finished.load();
    if (timeout && parked.load())
        scheduler._queue.shutdown();
    caller.join();
    int32_t expected = FT_ERR_INVALID_STATE;
    if (id == 8)
        expected = FT_ERR_SYSTEM;
    return (timeout || !parked.load() || status != expected
        || scheduler._initialised_state != FT_CLASS_STATE_DESTROYED
        || probe.creates != probe.fail_create_at || probe.joined != probe.creates - 1
        || scheduler.initialize() != FT_ERR_SUCCESS || scheduler.get_worker_total_count() != 2U
        || scheduler.destroy() != FT_ERR_SUCCESS);
}

std::atomic<bool> release_worker{};
char order[5]{};
int32_t steps{};
void record_step(char step)
{
    if (steps < 4)
        order[steps] = step;
    ++steps;
    if (step == 'Q')
        release_worker.store(true);
}

int32_t teardown()
{
    std::atomic<bool> entered{};
    ft_task_scheduler scheduler(1U);
    ft_future<int32_t> result;
    if (scheduler.initialize() != FT_ERR_SUCCESS || scheduler.enable_thread_safety()
        || scheduler.submit(result, [&]() {
            entered.store(true);
            while (!release_worker.load())
                std::this_thread::yield();
            return (42);
        }) != FT_ERR_SUCCESS)
        return (12);
    while (!entered.load())
        std::this_thread::yield();
    int32_t status = FT_ERR_SYSTEM;
    std::thread caller([&]() {
        thread_probe::scheduler_cleanup = record_step;
        status = scheduler.destroy();
        thread_probe::scheduler_cleanup = ft_nullptr;
    });
    caller.join();
    return (status != FT_ERR_SUCCESS || result.get() != 42 || steps != 4
        || order[0] != 'S' || order[1] != 'Q'
        || !((order[2] == 'W' && order[3] == 'T') || (order[2] == 'T' && order[3] == 'W')));
}
}

static int32_t check_initialized_future(void)
{
    std::atomic<int32_t> ran{};
    ft_task_scheduler scheduler(1U);
    ft_future<int32_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    ft_size_t before = 0;
    ft_size_t after = 0;
    ft_size_t freed = 0;
    // Create workers inside the guard. On POSIX a fork cannot inherit
    // running workers to release locks they held in the parent.
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_future::initialize",
        "ft_future::initialize", [&]()
        {
            if (scheduler.initialize() == FT_ERR_SUCCESS
                && cma_get_stats(&before, &freed) == FT_ERR_SUCCESS)
                (void)scheduler.submit(output, [&]() { ++ran; return (79); });
            return ;
        }, [&]()
        {
            return (cma_get_stats(&after, &freed) == FT_ERR_SUCCESS && before == after
                && !output.valid() && !ran.load() && scheduler.get_queue_size() == 0);
        }));
    return (1);
}

int32_t schedops_child(int32_t id)
{
    // The guard forks and starts a worker in its child. Run before the
    // watchdog so the fork happens in a fresh single-threaded process.
    if (id == 6)
        return (check_initialized_future() != 1);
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
    int32_t status = 13;
    if (id <= 4)
        status = timer_operation(id);
    else if (id == 9)
        status = teardown();
    else
        status = startup(id);
    done.store(true);
    watchdog.join();
    return (status);
}

// TS-OP-01
FT_TEST(test_threading_ts_op_01)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_schedops));
    return (1);
}

// TS-OP-02
FT_TEST(test_threading_ts_op_02)
{
    FT_ASSERT_EQ(0, run_isolated_case(2, isolated_schedops));
    return (1);
}

// TS-OP-03
FT_TEST(test_threading_ts_op_03)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_schedops));
    return (1);
}

// TS-OP-04
FT_TEST(test_threading_ts_op_04)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_schedops));
    return (1);
}

// TS-OP-07
FT_TEST(test_threading_ts_op_07)
{
    FT_ASSERT_EQ(0, run_isolated_case(7, isolated_schedops));
    return (1);
}

// TS-OP-08
FT_TEST(test_threading_ts_op_08)
{
    FT_ASSERT_EQ(0, run_isolated_case(8, isolated_schedops));
    return (1);
}

// TS-OP-09
FT_TEST(test_threading_ts_op_09)
{
    FT_ASSERT_EQ(0, run_isolated_case(9, isolated_schedops));
    return (1);
}

// TS-OP-05
FT_TEST(test_threading_ts_op_05)
{
    std::atomic<int32_t> ran{};
    ft_task_scheduler scheduler(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.initialize());
    ft_future<int32_t> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scheduler.submit(output, [&]() { ++ran; return (79); }));
    FT_ASSERT_EQ(79, output.get());
    FT_ASSERT_EQ(1, ran.load());
    return (1);
}

// TS-OP-06
FT_TEST(test_threading_ts_op_06)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_schedops));
    return (1);
}
