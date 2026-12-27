#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_concurrency_probe.hpp"
#include "test_parser_dom_fixture.hpp"
#include <thread>
#include <atomic>
#include <chrono>

#include "test_isolated_case.hpp"
#include <cstdlib>

namespace
{
std::atomic<uint32_t> arrivals{0};
std::atomic<bool> pause_wake{false};
std::atomic<bool> paused{false};
std::atomic<bool> proceed{false};
thread_local bool announced = false;

template <typename Predicate>
void until_ready(Predicate ready)
{
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!ready())
    {
        if (std::chrono::steady_clock::now() >= end)
            std::_Exit(71);
        std::this_thread::yield();
    }
}

void observe(std::unique_lock<std::mutex> &lock, bool waking)
{
    if (!waking && !announced)
    {
        announced = true;
        ++arrivals;
    }
    if (waking && pause_wake.exchange(false))
    {
        lock.unlock();
        paused.store(true);
        until_ready([]() { return (proceed.load()); });
        lock.lock();
    }
}

void await_arrivals(uint32_t expected)
{
    until_ready([&]() { return (arrivals.load() == expected); });
}

int32_t barrier_pair(ft_barrier &owner)
{
    const auto target = arrivals.load() + 1U;
    const auto before = concurrency_probe::generation(owner);
    int32_t first = FT_ERR_INTERNAL;
    std::thread worker([&]() {
        concurrency_wait::observe = observe;
        first = owner.arrive_and_wait();
    });
    await_arrivals(target);
    const auto waiting = concurrency_probe::waiting(owner);
    const auto second = owner.arrive_and_wait();
    worker.join();
    if (waiting != 1U || first != FT_ERR_SUCCESS || second != FT_ERR_SUCCESS
        || concurrency_probe::generation(owner) != before + 1U)
        return (12);
    return (0);
}

int32_t handoff_case(int32_t id)
{
    ft_cancellation_source source;
    if (source.initialize() != FT_ERR_SUCCESS)
        return (1);
    const auto token = source.get_token();
    if (!token.is_valid())
        return (2);
    if (id == 18 || id == 107)
    {
        ft_once owner;
        if (owner.initialize() != FT_ERR_SUCCESS)
            return (3);
        std::atomic<uint32_t> calls{0};
        ft_function<int32_t()> status([&]() -> int32_t { ++calls; return (FT_ERR_SUCCESS); });
        ft_function<void()> action([&]() { ++calls; });
        int32_t left = FT_ERR_INTERNAL;
        int32_t right = FT_ERR_INTERNAL;
        auto race = [&](int32_t &result, bool use_void) {
            ++arrivals;
            until_ready([]() { return (proceed.load()); });
            if (use_void)
                result = owner.call_void(action);
            else
                result = owner.call(status);
        };
        std::thread first([&]() { race(left, false); });
        std::thread second([&]() { race(right, id == 18); });
        await_arrivals(2);
        proceed.store(true);
        first.join();
        second.join();
        if (left != FT_ERR_SUCCESS || right != FT_ERR_SUCCESS || calls.load() != 1U || !owner.has_run())
            return (4);
        return (0);
    }
    const bool replacing = id >= 3 && id <= 10;
    pause_wake.store(replacing);
    int32_t result = FT_ERR_INTERNAL;
    int32_t action = FT_ERR_INTERNAL;
    if (id == 3 || id == 4 || id >= 400)
    {
        ft_barrier owner;
        if (owner.initialize(2U) != FT_ERR_SUCCESS)
            return (5);
        if (id == 411)
        {
            if (barrier_pair(owner))
                return (6);
            return (barrier_pair(owner));
        }
        std::thread waiter([&]() {
            concurrency_wait::observe = observe;
            if (id == 3 || id == 406)
                result = owner.arrive_and_wait();
            else
                result = owner.arrive_and_wait(token);
        });
        await_arrivals(1U);
        const auto waiting = concurrency_probe::waiting(owner);
        if (id == 408)
            action = source.request_cancel();
        else
            action = owner.destroy();
        if (replacing)
        {
            until_ready([]() { return (paused.load()); });
            if (owner.initialize(2U) != FT_ERR_SUCCESS)
                std::_Exit(7);
            proceed.store(true);
        }
        waiter.join();
        if (waiting != 1U || action != FT_ERR_SUCCESS || result != FT_ERR_TERMINATED)
            return (8);
        if (id == 408)
        {
            if (concurrency_probe::waiting(owner) != 0U)
                return (9);
            return (barrier_pair(owner));
        }
        if (replacing && (concurrency_probe::generation(owner) || concurrency_probe::waiting(owner)))
            return (10);
        return (token.is_cancellation_requested() != FT_FALSE);
    }
    if ((id >= 5 && id <= 7) || id == 19 || (id >= 200 && id < 300))
    {
        ft_countdown_latch owner;
        if (owner.initialize(1U) != FT_ERR_SUCCESS)
            return (11);
        auto wait = [&](int32_t &outcome) {
            concurrency_wait::observe = observe;
            if (id == 6 || id == 215 || id == 206)
                outcome = owner.wait_for(5000U);
            else if (id == 7 || id == 216 || id == 217 || id == 207)
                outcome = owner.wait(token);
            else
                outcome = owner.wait();
        };
        std::thread first([&]() { wait(result); });
        if (id == 19)
        {
            int32_t other = FT_ERR_INTERNAL;
            std::thread second([&]() { wait(other); });
            await_arrivals(2U);
            action = owner.count_down();
            first.join();
            second.join();
            return (action != FT_ERR_SUCCESS || result != FT_ERR_SUCCESS
                || other != FT_ERR_SUCCESS || owner.get_count() != 0U);
        }
        await_arrivals(1U);
        const bool countdown = id == 206 || id == 207;
        if (countdown)
            action = owner.count_down();
        else if (id == 217)
            action = source.request_cancel();
        else
            action = owner.destroy();
        if (replacing)
        {
            until_ready([]() { return (paused.load()); });
            if (owner.initialize(3U) != FT_ERR_SUCCESS)
                std::_Exit(13);
            proceed.store(true);
        }
        first.join();
        if (id == 217)
            return (action != FT_ERR_SUCCESS || !token.is_cancellation_requested()
                || result != FT_ERR_TERMINATED || owner.get_count() != 1U);
        if (action != FT_ERR_SUCCESS || token.is_cancellation_requested())
            return (14);
        if (countdown)
            return (result != FT_ERR_SUCCESS || owner.get_count() != 0U);
        return (result != FT_ERR_TERMINATED || (replacing && owner.get_count() != 3U));
    }

    ft_thread_safe_queue<int32_t> owner;
    if (owner.initialize() != FT_ERR_SUCCESS)
        return (15);
    int32_t output = -9;
    std::thread waiter([&]() {
        concurrency_wait::observe = observe;
        if (id == 8 || id == 318)
            result = owner.blocking_pop(&output);
        else if (id == 9 || id == 319 || id == 307)
            result = owner.blocking_pop_for(&output, 5000U);
        else
            result = owner.blocking_pop(&output, token);
    });
    await_arrivals(1U);
    const bool pushing = id == 307 || id == 308;
    if (pushing)
        action = owner.push(73);
    else if (id == 309)
        action = source.request_cancel();
    else
        action = owner.destroy();
    if (replacing)
    {
        until_ready([]() { return (paused.load()); });
        if (owner.initialize() != FT_ERR_SUCCESS || owner.push(37) != FT_ERR_SUCCESS)
            std::_Exit(16);
        proceed.store(true);
    }
    waiter.join();
    if (action != FT_ERR_SUCCESS || (token.is_cancellation_requested() != (id == 309)))
        return (17);
    if (pushing)
        return (result != FT_ERR_SUCCESS || output != 73 || !owner.empty());
    if (result != FT_ERR_TERMINATED || output != -9)
        return (18);
    if (replacing && (owner.try_pop(&output) != FT_ERR_SUCCESS || output != 37 || !owner.empty()))
        return (19);
    return (0);
}
}

int32_t handoff_child(int32_t id)
{
    std::atomic<bool> done{false};
    std::thread watchdog([&]() {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(8);
        while (!done.load())
        {
            if (std::chrono::steady_clock::now() >= limit)
                std::_Exit(72);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    });
    const auto result = handoff_case(id);
    done.store(true);
    watchdog.join();
    return (result);
}

// TH-CU-03
FT_TEST(test_threading_concurrency_03)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_handoff));
    return (1);
}

// TH-CU-04
FT_TEST(test_threading_concurrency_04)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_handoff));
    return (1);
}

// TH-CU-05
FT_TEST(test_threading_concurrency_05)
{
    FT_ASSERT_EQ(0, run_isolated_case(5, isolated_handoff));
    return (1);
}

// TH-CU-06
FT_TEST(test_threading_concurrency_06)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_handoff));
    return (1);
}

// TH-CU-07
FT_TEST(test_threading_concurrency_07)
{
    FT_ASSERT_EQ(0, run_isolated_case(7, isolated_handoff));
    return (1);
}

// TH-CU-08
FT_TEST(test_threading_concurrency_08)
{
    FT_ASSERT_EQ(0, run_isolated_case(8, isolated_handoff));
    return (1);
}

// TH-CU-09
FT_TEST(test_threading_concurrency_09)
{
    FT_ASSERT_EQ(0, run_isolated_case(9, isolated_handoff));
    return (1);
}

// TH-CU-10
FT_TEST(test_threading_concurrency_10)
{
    FT_ASSERT_EQ(0, run_isolated_case(10, isolated_handoff));
    return (1);
}

// TH-CU-18
FT_TEST(test_threading_concurrency_18)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_handoff));
    return (1);
}

// TH-CU-19
FT_TEST(test_threading_concurrency_19)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_handoff));
    return (1);
}

// ON-O07
FT_TEST(test_threading_on_o07)
{
    FT_ASSERT_EQ(0, run_isolated_case(107, isolated_handoff));
    return (1);
}

// CL-L14
FT_TEST(test_threading_cl_l14)
{
    FT_ASSERT_EQ(0, run_isolated_case(214, isolated_handoff));
    return (1);
}

// CL-L15
FT_TEST(test_threading_cl_l15)
{
    FT_ASSERT_EQ(0, run_isolated_case(215, isolated_handoff));
    return (1);
}

// CL-L16
FT_TEST(test_threading_cl_l16)
{
    FT_ASSERT_EQ(0, run_isolated_case(216, isolated_handoff));
    return (1);
}

// CL-L17
FT_TEST(test_threading_cl_l17)
{
    FT_ASSERT_EQ(0, run_isolated_case(217, isolated_handoff));
    return (1);
}

// CL-O06
FT_TEST(test_threading_cl_o06)
{
    FT_ASSERT_EQ(0, run_isolated_case(206, isolated_handoff));
    return (1);
}

// CL-O07
FT_TEST(test_threading_cl_o07)
{
    FT_ASSERT_EQ(0, run_isolated_case(207, isolated_handoff));
    return (1);
}

// TQ-L18
FT_TEST(test_threading_tq_l18)
{
    FT_ASSERT_EQ(0, run_isolated_case(318, isolated_handoff));
    return (1);
}

// TQ-L19
FT_TEST(test_threading_tq_l19)
{
    FT_ASSERT_EQ(0, run_isolated_case(319, isolated_handoff));
    return (1);
}

// TQ-L20
FT_TEST(test_threading_tq_l20)
{
    FT_ASSERT_EQ(0, run_isolated_case(320, isolated_handoff));
    return (1);
}

// TQ-O07
FT_TEST(test_threading_tq_o07)
{
    FT_ASSERT_EQ(0, run_isolated_case(307, isolated_handoff));
    return (1);
}

// TQ-O08
FT_TEST(test_threading_tq_o08)
{
    FT_ASSERT_EQ(0, run_isolated_case(308, isolated_handoff));
    return (1);
}

// TQ-O09
FT_TEST(test_threading_tq_o09)
{
    FT_ASSERT_EQ(0, run_isolated_case(309, isolated_handoff));
    return (1);
}

// TCB-06
FT_TEST(test_threading_tcb_06)
{
    FT_ASSERT_EQ(0, run_isolated_case(406, isolated_handoff));
    return (1);
}

// TCB-07
FT_TEST(test_threading_tcb_07)
{
    FT_ASSERT_EQ(0, run_isolated_case(407, isolated_handoff));
    return (1);
}

// TCB-08
FT_TEST(test_threading_tcb_08)
{
    FT_ASSERT_EQ(0, run_isolated_case(408, isolated_handoff));
    return (1);
}

// TCB-11
FT_TEST(test_threading_tcb_11)
{
    FT_ASSERT_EQ(0, run_isolated_case(411, isolated_handoff));
    return (1);
}

// TCB-01
FT_TEST(test_threading_tcb_01)
{
    ft_barrier owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_barrier::arrive_and_wait",
        "ft_barrier::arrive_and_wait", [&]() { (void)owner.arrive_and_wait(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TCB-02
FT_TEST(test_threading_tcb_02)
{
    ft_barrier owner;
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_barrier::arrive_and_wait",
        "ft_barrier::arrive_and_wait", [&]() { (void)owner.arrive_and_wait(token); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TCB-03
FT_TEST(test_threading_tcb_03)
{
    ft_barrier owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_barrier::arrive_and_wait",
        "ft_barrier::arrive_and_wait", [&]() { (void)owner.arrive_and_wait(token); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// TCB-04
FT_TEST(test_threading_tcb_04)
{
    ft_barrier owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_barrier::initialize",
        "ft_barrier::initialize", [&]() { (void)owner.initialize(4U); },
        [&]() { return (concurrency_probe::participants(owner) == 2U); }));
    return (1);
}

// TCB-05
FT_TEST(test_threading_tcb_05)
{
    ft_barrier owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, concurrency_probe::state(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.arrive_and_wait());
    return (1);
}

// TCB-09
FT_TEST(test_threading_tcb_09)
{
    ft_barrier owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    ft_cancellation_token invalid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.arrive_and_wait(invalid));
    FT_ASSERT_EQ(1U, concurrency_probe::generation(owner));
    return (1);
}

// TCB-10
FT_TEST(test_threading_tcb_10)
{
    ft_barrier owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.arrive_and_wait());
    FT_ASSERT_EQ(1U, concurrency_probe::generation(owner));
    return (1);
}
