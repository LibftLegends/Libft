#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_pool_probe.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_math_lock_trace.hpp"
#include <thread>
#include <chrono>

#include "test_isolated_case.hpp"
#include "../../Modules/Threading/thread_test_probe.hpp"
#include <cstdlib>

namespace
{
std::atomic<bool> release_task{false};
std::atomic<bool> stopped{false};
std::atomic<bool> exited{false};
std::atomic<bool> attempted{false};
std::atomic<bool> injected{false};
std::atomic<uint32_t> entered{0};
std::atomic<uint32_t> completed{0};
std::atomic<const ft_thread_pool *> observed_pool{ft_nullptr};
std::atomic<const std::atomic<uint32_t> *> selected_epoch{ft_nullptr};
std::atomic<bool> allow_fault{false};

template <typename Predicate>
void await_pool(Predicate predicate)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!predicate())
    {
        if (std::chrono::steady_clock::now() >= deadline)
            std::_Exit(76);
        std::this_thread::yield();
    }
}

void gate_task()
{
    ++entered;
    await_pool([]() { return (release_task.load()); });
    ++completed;
}

void watch_pool(ft_thread_pool &owner)
{
    observed_pool.store(&owner);
    thread_probe::pool_stopping.store([](const void *pool) {
        if (pool == observed_pool.load())
            stopped.store(true);
    });
    thread_probe::pool_worker_exit.store([](const void *pool) {
        if (pool == observed_pool.load())
            exited.store(true);
    });
}

void deny_epoch(ft_thread_pool &owner, bool idle)
{
    selected_epoch.store(pool_probe::epoch(owner, idle));
    thread_probe::pool_wait.store([](const void *address, uint32_t epoch) -> int32_t {
        const auto *selected = selected_epoch.load();
        if (selected != address || selected->load() != epoch || attempted.exchange(true))
            return (FT_ERR_SUCCESS);
        await_pool([]() { return (allow_fault.load()); });
        injected.store(true);
        return (FT_ERR_IO);
    });
}

int32_t drain_case(int32_t id)
{
    std::weak_ptr<int32_t> weak;
    std::thread controller;
    ft_thread_pool source(1U, 0U);
    if (id == 8 && source.initialize() != FT_ERR_SUCCESS)
        return (1);
    {
        ft_thread_pool owner(1U, 0U);
        watch_pool(owner);
        if (owner.initialize() != FT_ERR_SUCCESS)
            return (2);
        auto captured = std::make_shared<int32_t>(73);
        weak = captured;
        owner.submit([captured]() { gate_task(); });
        captured.reset();
        await_pool([]() { return (entered.load() == 1U); });
        if (weak.expired())
            std::_Exit(3);
        if (id == 3)
        {
            owner.submit([]() { ++completed; });
            if (owner.get_error() != FT_ERR_SUCCESS)
                std::_Exit(4);
            int32_t result = FT_ERR_INTERNAL;
            controller = std::thread([&]() { result = owner.destroy(); });
            await_pool([]() { return (stopped.load()); });
            release_task.store(true);
            controller.join();
            if (result != FT_ERR_SUCCESS || completed.load() != 2U || !exited.load() || !weak.expired())
                return (5);
            return (0);
        }
        controller = std::thread([]() {
            await_pool([]() { return (stopped.load()); });
            release_task.store(true);
        });
        if (id == 8)
        {
            const auto result = owner.move(source);
            controller.join();
            if (result != FT_ERR_SUCCESS || !exited.load() || !weak.expired() || completed.load() != 1U)
                return (6);
            owner.submit([]() { ++completed; });
            owner.wait();
            return (completed.load() != 2U || owner.destroy() != FT_ERR_SUCCESS
                || source.destroy() != FT_ERR_SUCCESS);
        }
    }
    controller.join();
    return (!weak.expired() || !exited.load() || completed.load() != 1U);
}

int32_t capacity_case(int32_t id)
{
    ft_thread_pool source;
    ft_thread_pool owner(1U, 1U);
    if (id == 10)
    {
        if (owner.initialize() != FT_ERR_SUCCESS)
            return (7);
    }
    else
    {
        if (id == 71 && source.initialize(2U, 0U) != FT_ERR_SUCCESS)
            return (8);
        if (id == 72 && source.initialize(1U, 1U) != FT_ERR_SUCCESS)
            return (9);
        if (owner.move(source) != FT_ERR_SUCCESS)
            return (10);
    }
    owner.submit([]() { gate_task(); });
    await_pool([]() { return (entered.load() == 1U); });
    if (id == 71)
    {
        owner.submit([]() { gate_task(); });
        await_pool([]() { return (entered.load() == 2U); });
    }
    else
    {
        owner.submit([]() { ++completed; });
        if (owner.get_error() != FT_ERR_SUCCESS)
            std::_Exit(11);
        owner.submit([]() { completed.fetch_add(100U); });
        if (owner.get_error() != FT_ERR_FULL)
            std::_Exit(12);
    }
    release_task.store(true);
    owner.wait();
    if (owner.get_error() != FT_ERR_SUCCESS || completed.load() != 2U)
        return (13);
    if (id == 10)
    {
        owner.submit([]() { ++completed; });
        if (owner.get_error() != FT_ERR_SUCCESS)
            return (14);
        owner.wait();
        if (completed.load() != 3U)
            return (15);
    }
    return (owner.destroy() != FT_ERR_SUCCESS);
}

int32_t safety_case()
{
    ft_thread_pool owner;
    if (owner.initialize() || owner.enable_thread_safety())
        return (16);
    ft_bool held = FT_FALSE;
    if (owner.lock(&held) || !held)
        return (17);
    owner.unlock(FT_FALSE);
    const auto *mutex = pool_probe::safety(owner);
    std::atomic<bool> acquired{false};
    std::thread worker([&]() {
        static thread_local const pt_recursive_mutex *watch;
        watch = mutex;
        pt_recursive_mutex_attempt_for_test = [](const pt_recursive_mutex *candidate) -> int32_t {
            if (candidate == watch)
                attempted.store(true);
            return (FT_ERR_SUCCESS);
        };
        ft_bool other = FT_FALSE;
        const auto status = owner.lock(&other);
        pt_recursive_mutex_attempt_for_test = ft_nullptr;
        if (status == FT_ERR_SUCCESS && other)
            acquired.store(true);
        owner.unlock(other);
    });
    await_pool([]() { return (attempted.load()); });
    const auto blocked = mutex->is_owned_by_thread(pt_thread_self()) && !acquired.load();
    owner.unlock(held);
    worker.join();
    return (!blocked || !acquired.load() || owner.destroy() != FT_ERR_SUCCESS);
}

int32_t worker_fault(int32_t id)
{
    ft_thread_pool owner(1U, 0U);
    watch_pool(owner);
    if (id == 104)
        deny_epoch(owner, false);
    if (owner.initialize() != FT_ERR_SUCCESS)
        return (18);
    if (id == 104)
    {
        await_pool([]() { return (attempted.load()); });
        allow_fault.store(true);
        await_pool([]() { return (exited.load()); });
    }
    else if (id == 105)
    {
        auto captured = std::make_shared<int32_t>(73);
        std::weak_ptr<int32_t> weak = captured;
        owner.submit([captured]() {
            ++completed;
            pt_recursive_mutex_attempt_for_test = [](const pt_recursive_mutex *candidate) -> int32_t {
                if (candidate != pool_probe::work(*observed_pool.load()) || injected.exchange(true))
                    return (FT_ERR_SUCCESS);
                return (FT_ERR_IO);
            };
        });
        captured.reset();
        await_pool([]() { return (exited.load()); });
        if (!weak.expired() || completed.load() != 1U)
            return (19);
    }
    else
    {
        owner.submit([]() { gate_task(); });
        await_pool([]() { return (entered.load() == 1U); });
        deny_epoch(owner, true);
        allow_fault.store(true);
    }
    owner.wait();
    const auto status = owner.get_error();
    if (id == 106)
    {
        release_task.store(true);
        owner.wait();
        if (owner.get_error() != FT_ERR_SUCCESS || completed.load() != 1U)
            return (20);
    }
    const auto active = pool_probe::active(owner);
    const auto destroyed = owner.destroy();
    return (!injected.load() || status != FT_ERR_IO || active != 0U
        || destroyed != FT_ERR_SUCCESS || !pool_probe::released(owner));
}
}

int32_t pool_child(int32_t id)
{
    std::atomic<bool> done{false};
    std::thread watchdog([&]() {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(7);
        while (!done.load())
        {
            if (std::chrono::steady_clock::now() >= limit)
                std::_Exit(77);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    });
    int32_t result = 21;
    if (id == 3 || id == 4 || id == 8)
        result = drain_case(id);
    else if (id == 71 || id == 72 || id == 10)
        result = capacity_case(id);
    else if (id == 13)
        result = safety_case();
    else
        result = worker_fault(id);
    done.store(true);
    watchdog.join();
    return (result);
}

// TP-G03
FT_TEST(test_threading_tp_g03)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_pool));
    return (1);
}

// TP-G04
FT_TEST(test_threading_tp_g04)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_pool));
    return (1);
}

// TP-G07a
FT_TEST(test_threading_tp_g07a)
{
    FT_ASSERT_EQ(0, run_isolated_case(71, isolated_pool));
    return (1);
}

// TP-G07b
FT_TEST(test_threading_tp_g07b)
{
    FT_ASSERT_EQ(0, run_isolated_case(72, isolated_pool));
    return (1);
}

// TP-G08
FT_TEST(test_threading_tp_g08)
{
    FT_ASSERT_EQ(0, run_isolated_case(8, isolated_pool));
    return (1);
}

// TP-G10
FT_TEST(test_threading_tp_g10)
{
    FT_ASSERT_EQ(0, run_isolated_case(10, isolated_pool));
    return (1);
}

// TP-G13a
FT_TEST(test_threading_tp_g13a)
{
    FT_ASSERT_EQ(0, run_isolated_case(13, isolated_pool));
    return (1);
}

// TPO-W04
FT_TEST(test_threading_tpo_w04)
{
    FT_ASSERT_EQ(0, run_isolated_case(104, isolated_pool));
    return (1);
}

// TPO-W05
FT_TEST(test_threading_tpo_w05)
{
    FT_ASSERT_EQ(0, run_isolated_case(105, isolated_pool));
    return (1);
}

// TPO-W06
FT_TEST(test_threading_tpo_w06)
{
    FT_ASSERT_EQ(0, run_isolated_case(106, isolated_pool));
    return (1);
}
