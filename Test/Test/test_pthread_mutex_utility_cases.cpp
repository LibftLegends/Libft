#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

// PML-14
FT_TEST(test_pthread_recursive_native_release)
{
    static thread_local uintptr_t expected;
    static thread_local int32_t releases;
    releases = 0;
    const auto previous = pt_recursive_mutex_released_for_test;
    {
        pt_recursive_mutex mutex;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
        expected = reinterpret_cast<uintptr_t>(mutex._native_mutex);
        FT_ASSERT(expected != 0);
        pt_recursive_mutex_released_for_test = [](uintptr_t address)
        {
            if (address == expected)
                ++releases;
            return ;
        };
    }
    pt_recursive_mutex_released_for_test = previous;
    FT_ASSERT_EQ(1, releases);
    return (1);
}

// PML-15
FT_TEST(test_pthread_pt_mutex_null_state_output)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(0, mutex.lock_state(ft_nullptr));
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT(!mutex.is_owned_by_thread(pt_thread_self()));
    return (1);
}

// PML-17
FT_TEST(test_pthread_pt_mutex_null_lock)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_mutex_lock_if_not_null(ft_nullptr));
    return (1);
}

// PML-18
FT_TEST(test_pthread_pt_mutex_null_unlock)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_mutex_unlock_if_not_null(ft_nullptr));
    return (1);
}

// PML-16
FT_TEST(test_pthread_pt_recursive_mutex_null_state_output)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(0, mutex.lock_state(ft_nullptr));
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT(!mutex.is_owned_by_thread(pt_thread_self()));
    return (1);
}

// PML-19
FT_TEST(test_pthread_pt_recursive_mutex_null_lock)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_recursive_mutex_lock_if_not_null(ft_nullptr));
    return (1);
}

// PML-20
FT_TEST(test_pthread_pt_recursive_mutex_null_unlock)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_recursive_mutex_unlock_if_not_null(ft_nullptr));
    return (1);
}
