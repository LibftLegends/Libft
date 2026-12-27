#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/task_scheduler.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cerrno>

#include "test_isolated_case.hpp"
#include <thread>
#include <cstdlib>

namespace
{
thread_local ft_blocking_queue<int32_t> *watched_queue;
thread_local int32_t fail_step;
thread_local uint32_t observed;

void after_queue_wait(const void *queue)
{
    if (queue != watched_queue || watched_queue->_storage.empty())
        return ;
    ++observed;
    if (fail_step == 17)
        pt_mutex_fail_lock_for_test = watched_queue->_state_mutex;
    if (fail_step == 18)
        pt_mutex_fail_lock_for_test = &watched_queue->_mutex;
}

int32_t blocked_consumer(int32_t id)
{
    ft_blocking_queue<int32_t> owner;
    if (owner.initialize() != FT_ERR_SUCCESS)
        return (1);
    if ((id == 17 || id == 18) && owner.enable_thread_safety() != 0)
        return (2);
    if (id == 23 && owner.is_thread_safe())
        return (3);
    std::atomic<bool> running{true};
    int32_t output = -9;
    bool popped = false;
    bool consumed = false;
    std::thread waiter([&]() {
        watched_queue = &owner;
        fail_step = id;
        pt_after_queue_wait_for_test = after_queue_wait;
        popped = owner.wait_pop(output, running);
        consumed = observed == 1U && !pt_mutex_fail_lock_for_test;
        pt_after_queue_wait_for_test = ft_nullptr;
        pt_mutex_fail_lock_for_test = ft_nullptr;
    });
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (owner._waiting_workers.load() != 1U && std::chrono::steady_clock::now() < deadline)
        std::this_thread::yield();
    bool parked = false;
    if (owner._waiting_workers.load() == 1U && owner._mutex.lock() == FT_ERR_SUCCESS)
    {
        parked = owner._waiting_workers.load() == 1U
            && owner._condition._condition_initialised.load();
        if (owner._mutex.unlock() != FT_ERR_SUCCESS)
            std::_Exit(4);
    }
    int32_t status = FT_ERR_SUCCESS;
    if (parked && id != 6 && id != 19)
        status = owner.push(73);
    else
        owner.shutdown();
    if (!parked || status != FT_ERR_SUCCESS)
    {
        running.store(false);
        owner.shutdown();
    }
    waiter.join();
    if (!parked || status != FT_ERR_SUCCESS || owner._waiting_workers.load() || owner._mutex.lockState())
        return (5);
    if (id == 23)
        return (!popped || output != 73 || !owner._storage.empty());
    if (popped || output != -9)
        return (6);
    if (id == 6)
        return (!owner._shutdown);
    if (id == 19)
        return (owner.push(73) != FT_ERR_TERMINATED || !owner._storage.empty());
    if (!consumed || owner._state_mutex->lockState() || owner._storage.size() != 1U)
        return (7);
    if (!owner.wait_pop(output, running) || output != 73 || !owner._storage.empty())
        return (8);
    return (0);
}
}

int32_t blocking_child(int32_t id)
{
    std::atomic<bool> done{false};
    std::thread watchdog([&]() {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(7);
        while (!done.load())
        {
            if (std::chrono::steady_clock::now() >= limit)
                std::_Exit(71);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    });
    const auto status = blocked_consumer(id);
    done.store(true);
    watchdog.join();
    return (status);
}

// BQ-06
FT_TEST(test_threading_bq_06)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_blocking));
    return (1);
}

// BQ-23
FT_TEST(test_threading_bq_23)
{
    FT_ASSERT_EQ(0, run_isolated_case(23, isolated_blocking));
    return (1);
}

// TH-BQ-17
FT_TEST(test_threading_th_bq_17)
{
    FT_ASSERT_EQ(0, run_isolated_case(17, isolated_blocking));
    return (1);
}

// TH-BQ-18
FT_TEST(test_threading_th_bq_18)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_blocking));
    return (1);
}

// TH-BQ-19
FT_TEST(test_threading_th_bq_19)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_blocking));
    return (1);
}
