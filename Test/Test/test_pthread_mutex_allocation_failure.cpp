#include "../test_internal.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef LIBFT_TEST_BUILD
template <typename MutexType>
static int32_t check_native_mutex_allocation_failure(bool &fail_next_allocation)
{
    MutexType mutex;
    fail_next_allocation = true;
    const int32_t status = mutex.initialize();
    const bool allocation_attempted = !fail_next_allocation;
    fail_next_allocation = false;
    const uint8_t state_after_failure = mutex._initialised_state;
    const bool valid_after_failure = mutex._valid_state.load();
    const bool has_native_mutex = mutex._native_mutex != ft_nullptr;
    const int32_t cleanup_status = mutex.destroy();
    const int32_t retry_status = mutex.initialize();

    FT_ASSERT(allocation_attempted);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, state_after_failure);
    FT_ASSERT(!valid_after_failure);
    FT_ASSERT(!has_native_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_mutex_native_allocation_failure_allows_retry)
{
    return (check_native_mutex_allocation_failure<pt_mutex>(
        pt_mutex_fail_native_allocation_for_test));
}

FT_TEST(test_pthread_recursive_mutex_native_allocation_failure_allows_retry)
{
    return (check_native_mutex_allocation_failure<pt_recursive_mutex>(
        pt_recursive_mutex_fail_native_allocation_for_test));
}

template <typename MutexType>
static int32_t check_lock_state_clears_failed_acquisition(std::atomic<int> &lock_override)
{
    MutexType mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    bool lock_acquired = true;
    lock_override.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t status = mutex.lock_state(&lock_acquired);
    lock_override.store(FT_ERR_SUCCESS);
    const bool owned = mutex.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)mutex.unlock();
    const int32_t cleanup = mutex.destroy();

    FT_ASSERT_EQ(-1, status);
    FT_ASSERT(!lock_acquired);
    FT_ASSERT(!owned);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    return (1);
}

FT_TEST(test_pthread_mutex_lock_state_clears_failed_acquisition)
{
    return (check_lock_state_clears_failed_acquisition<pt_mutex>(
        pt_mutex_lock_override_error_code));
}

FT_TEST(test_pthread_recursive_mutex_lock_state_clears_failed_acquisition)
{
    return (check_lock_state_clears_failed_acquisition<pt_recursive_mutex>(
        pt_recursive_mutex_lock_override_error_code));
}
#endif
