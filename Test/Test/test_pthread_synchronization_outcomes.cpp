#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/condition.hpp"
#include "../../Modules/Time/time.hpp"
#include <thread>
#include <ctime>

namespace
{
int32_t wake_waiters(ft_bool relative, ft_bool broadcast)
{
    pt_condition_variable condition;
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    std::atomic<int32_t> ready{};
    std::atomic<int32_t> restored{};
    int32_t count = 1;
    if (broadcast)
        count = 2;
    const auto wait = [&]()
    {
        if (mutex.lock() != FT_ERR_SUCCESS)
            return ;
        timespec deadline{5, 0};
        if (!relative)
        {
            if (clock_gettime(CLOCK_REALTIME, &deadline))
            {
                (void)mutex.unlock();
                return ;
            }
            deadline.tv_sec += 5;
        }
        ++ready;
        int32_t status;
        if (relative)
            status = condition.wait_for(mutex, deadline);
        else
            status = condition.wait_until(mutex, deadline);
        if (mutex.is_owned_by_thread(pt_thread_self()))
        {
            if (!mutex.unlock() && !status)
                ++restored;
        }
        return ;
    };
    std::thread first(wait);
    std::thread second;
    if (broadcast)
        second = std::thread(wait);
    const auto limit = time_monotonic() + 2500;
    while (ready.load() < count && time_monotonic() < limit)
        std::this_thread::yield();
    int32_t result = mutex.lock();
    if (result == FT_ERR_SUCCESS)
    {
        if (broadcast)
            result = condition.broadcast();
        else
            result = condition.signal();
        (void)mutex.unlock();
    }
    first.join();
    if (second.joinable())
        second.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(count, restored.load());
    return (1);
}
}

// PS-C02
FT_TEST(test_pthread_wake_relative)
{
    FT_ASSERT_EQ(1, wake_waiters(FT_TRUE, FT_FALSE));
    return (1);
}

// PS-C04
FT_TEST(test_pthread_wake_broadcast)
{
    FT_ASSERT_EQ(1, wake_waiters(FT_FALSE, FT_TRUE));
    return (1);
}

// PS-C08
FT_TEST(test_pthread_wake_absolute)
{
    FT_ASSERT_EQ(1, wake_waiters(FT_FALSE, FT_FALSE));
    return (1);
}

// PS-C10
FT_TEST(test_pthread_nested_mutex_failure)
{
    pt_condition_variable condition;
    const auto prior = pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = true;
    const auto status = condition.enable_thread_safety();
    const auto consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(!condition._state_mutex && !condition.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.enable_thread_safety());
    FT_ASSERT(condition.is_thread_safe());
    return (1);
}

// PS-C11
FT_TEST(test_pthread_busy_disable)
{
    pt_condition_variable condition;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.enable_thread_safety());
    bool acquired = false;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.lock_state(&acquired));
    FT_ASSERT(acquired);
    const auto status = condition.disable_thread_safety();
    if (condition.is_thread_safe())
    {
        condition.unlock_state(acquired);
        (void)condition.disable_thread_safety();
    }
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, status);
    return (1);
}

// PS-M01
FT_TEST(test_pthread_plain_acquired)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    bool acquired = false;
    FT_ASSERT_EQ(0, mutex.lock_state(&acquired));
    FT_ASSERT(acquired);
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// PS-M02c
FT_TEST(test_pthread_plain_after_release)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT(!mutex.is_owned_by_thread(pt_thread_self()));
    return (1);
}

// PS-M05a
FT_TEST(test_pthread_plain_release_state)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    bool acquired = false;
    FT_ASSERT_EQ(0, mutex.lock_state(&acquired));
    FT_ASSERT(acquired);
    mutex.unlock_state(acquired);
    FT_ASSERT(!mutex.is_owned_by_thread(pt_thread_self()));
    return (1);
}

// PS-M05b
FT_TEST(test_pthread_plain_skip_release)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    mutex.unlock_state(FT_FALSE);
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// PS-R07b
FT_TEST(test_pthread_recursive_skip_release)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    mutex.unlock_state(FT_FALSE);
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// PS-R01
FT_TEST(test_pthread_foreign_unlock)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    int32_t result = FT_ERR_SUCCESS;
    std::thread other([&]()
    {
        result = mutex.unlock();
        return ;
    });
    other.join();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT(!mutex.is_owned_by_thread(pt_thread_self()));
    return (1);
}

// PS-R04b
FT_TEST(test_pthread_foreign_owner)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_bool foreign = FT_TRUE;
    std::thread other([&]()
    {
        foreign = mutex.is_owned_by_thread(pt_thread_self());
        return ;
    });
    other.join();
    FT_ASSERT(!foreign);
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}
