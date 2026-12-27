#include "../test_internal.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>
#include <chrono>
#include <thread>
#include "../../Modules/Compatebility/compatebility_wait_test_hooks.hpp"

namespace
{
thread_local std::atomic<uint32_t> *observed_count = ft_nullptr;

// One acknowledgement per thread, after a native wake or under the condition lock.
void record_wait(std::atomic<uint32_t> *address)
{
    g_cmp_wait_native.observe = ft_nullptr;
    if (address->load() == 0U)
        observed_count->fetch_add(1U);
}

int32_t observed_wait(std::atomic<uint32_t> &value, std::atomic<uint32_t> &count)
{
    observed_count = &count;
    g_cmp_wait_native.observe = record_wait;
    const int32_t result = pt_thread_wait_uint32_timed(&value, 0U, 4000U);
    g_cmp_wait_native.observe = ft_nullptr;
    observed_count = ft_nullptr;
    return (result);
}

int32_t release_waiters(std::atomic<uint32_t> &value, std::atomic<uint32_t> &count,
    uint32_t target, int32_t (*wake)(std::atomic<uint32_t> *))
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    int32_t status = FT_ERR_SUCCESS;
    while (count.load() < target && std::chrono::steady_clock::now() < deadline)
    {
        status = wake(&value);
        if (status != FT_ERR_SUCCESS)
            break ;
        std::this_thread::yield();
    }
    const uint32_t observed = count.load();
    value.store(1U);
    const int32_t cleanup = wake(&value);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (observed != target)
        return (FT_ERR_TIMEOUT);
    return (cleanup);
}
}

FT_TEST(test_pthread_wait_uint32_fast_paths_and_zero_timeout)
{
    std::atomic<uint32_t> value{7U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_thread_wait_uint32(ft_nullptr, 7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_thread_wait_uint32_timed(ft_nullptr, 7U, 0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_thread_wake_one_uint32(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_thread_wait_uint32(&value, 6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_thread_wait_uint32_timed(&value, 6U, 0U));
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, pt_thread_wait_uint32_timed(&value, 7U, 0U));
    return (1);
}

FT_TEST(test_pthread_wake_one_targets_the_requested_address)
{
    std::atomic<uint32_t> first{0U};
    std::atomic<uint32_t> second{0U};
    std::atomic<uint32_t> first_ready{0U};
    std::atomic<uint32_t> second_ready{0U};
    std::atomic<int32_t> first_result{FT_ERR_INVALID_STATE};
    std::atomic<int32_t> second_result{FT_ERR_INVALID_STATE};
    std::thread first_waiter([&]()
    {
        first_result.store(observed_wait(first, first_ready),
            std::memory_order_release);
        return ;
    });
    std::thread second_waiter([&]()
    {
        second_result.store(observed_wait(second, second_ready),
            std::memory_order_release);
        return ;
    });
    const int32_t second_wake = release_waiters(second, second_ready, 1U, pt_thread_wake_one_uint32);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
    while (second_result.load(std::memory_order_acquire) == FT_ERR_INVALID_STATE
        && std::chrono::steady_clock::now() < deadline)
        std::this_thread::yield();
    const int32_t observed_second = second_result.load(std::memory_order_acquire);
    const int32_t observed_first = first_result.load(std::memory_order_acquire);
    const int32_t first_wake = release_waiters(first, first_ready, 1U, pt_thread_wake_all_uint32);
    first_waiter.join();
    second_waiter.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_wake);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_wake);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observed_second);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, observed_first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_result.load());
    return (1);
}

FT_TEST(test_pthread_wake_all_releases_waiters_on_a_shared_address)
{
    constexpr uint32_t WAITER_COUNT = 4U;
    std::atomic<uint32_t> value{0U};
    std::atomic<uint32_t> acknowledged{0U};
    std::atomic<uint32_t> failures{0U};
    std::thread waiters[WAITER_COUNT];
    uint32_t index = 0;
    while (index < WAITER_COUNT)
    {
        waiters[index] = std::thread([&]()
        {
            if (observed_wait(value, acknowledged) != FT_ERR_SUCCESS)
                failures.fetch_add(1U);
            return ;
        });
        ++index;
    }
    const int32_t wake_status = release_waiters(value, acknowledged, WAITER_COUNT, pt_thread_wake_all_uint32);
    index = 0;
    while (index < WAITER_COUNT)
    {
        waiters[index].join();
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wake_status);
    FT_ASSERT_EQ(0U, failures.load());
    return (1);
}
