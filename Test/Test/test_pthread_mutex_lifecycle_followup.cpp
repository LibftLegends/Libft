#include "../test_internal.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"

static pt_mutex g_pthread_lifecycle_uninitialised_mutex;
static pt_mutex g_pthread_lifecycle_destroyed_mutex;
static pt_recursive_mutex g_pthread_lifecycle_uninitialised_recursive_mutex;
static pt_recursive_mutex g_pthread_lifecycle_destroyed_recursive_mutex;

static int32_t pthread_lifecycle_prepare_destroyed_recursive_mutex(void)
{
    int32_t error_code;

    error_code = g_pthread_lifecycle_destroyed_recursive_mutex.destroy();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    error_code = g_pthread_lifecycle_destroyed_recursive_mutex.initialize();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    return (g_pthread_lifecycle_destroyed_recursive_mutex.destroy());
}

static void pthread_mutex_uninitialised_unlock(void)
{
    (void)g_pthread_lifecycle_uninitialised_mutex.unlock();
    return ;
}

static void pthread_mutex_uninitialised_try_lock(void)
{
    (void)g_pthread_lifecycle_uninitialised_mutex.try_lock();
    return ;
}

static void pthread_mutex_uninitialised_lock_state_query(void)
{
    (void)g_pthread_lifecycle_uninitialised_mutex.lockState();
    return ;
}

static void pthread_mutex_uninitialised_lock_state_helper(void)
{
    bool lock_acquired;

    lock_acquired = false;
    (void)g_pthread_lifecycle_uninitialised_mutex.lock_state(&lock_acquired);
    return ;
}

static void pthread_mutex_uninitialised_unlock_state_helper(void)
{
    g_pthread_lifecycle_uninitialised_mutex.unlock_state(false);
    return ;
}

static void pthread_mutex_uninitialised_ownership_query(void)
{
    (void)g_pthread_lifecycle_uninitialised_mutex.is_owned_by_thread(
        pt_thread_self());
    return ;
}

static void pthread_recursive_mutex_uninitialised_unlock(void)
{
    (void)g_pthread_lifecycle_uninitialised_recursive_mutex.unlock();
    return ;
}

static void pthread_recursive_mutex_uninitialised_try_lock(void)
{
    (void)g_pthread_lifecycle_uninitialised_recursive_mutex.try_lock(
        pt_thread_self());
    return ;
}

static void pthread_recursive_mutex_uninitialised_lock_state_query(void)
{
    (void)g_pthread_lifecycle_uninitialised_recursive_mutex.lockState();
    return ;
}

static void pthread_recursive_mutex_uninitialised_lock_state_helper(void)
{
    bool lock_acquired;

    lock_acquired = false;
    (void)g_pthread_lifecycle_uninitialised_recursive_mutex.lock_state(
        &lock_acquired);
    return ;
}

static void pthread_recursive_mutex_uninitialised_unlock_state_helper(void)
{
    g_pthread_lifecycle_uninitialised_recursive_mutex.unlock_state(false);
    return ;
}

static void pthread_recursive_mutex_uninitialised_ownership_query(void)
{
    (void)g_pthread_lifecycle_uninitialised_recursive_mutex.is_owned_by_thread(
        pt_thread_self());
    return ;
}

static void pthread_recursive_mutex_destroyed_unlock_state_helper(void)
{
    g_pthread_lifecycle_destroyed_recursive_mutex.unlock_state(false);
    return ;
}

FT_TEST(test_pthread_mutex_uninitialised_unlock_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(pthread_mutex_uninitialised_unlock));
    return (1);
}

FT_TEST(test_pthread_mutex_uninitialised_try_lock_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(pthread_mutex_uninitialised_try_lock));
    return (1);
}

FT_TEST(test_pthread_mutex_uninitialised_lock_state_query_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_uninitialised_lock_state_query));
    return (1);
}

FT_TEST(test_pthread_mutex_uninitialised_lock_state_helper_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_uninitialised_lock_state_helper));
    return (1);
}

FT_TEST(test_pthread_mutex_uninitialised_unlock_state_false_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_uninitialised_unlock_state_helper));
    return (1);
}

FT_TEST(test_pthread_mutex_uninitialised_ownership_query_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_uninitialised_ownership_query));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_uninitialised_unlock_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_uninitialised_unlock));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_uninitialised_try_lock_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_uninitialised_try_lock));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_uninitialised_lock_state_query_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_uninitialised_lock_state_query));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_uninitialised_lock_state_helper_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_uninitialised_lock_state_helper));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_uninitialised_unlock_state_false_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_uninitialised_unlock_state_helper));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_uninitialised_ownership_query_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_uninitialised_ownership_query));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_destroyed_unlock_state_false_aborts)
{
    int32_t destroy_error;
    int32_t abort_result;

    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        pthread_lifecycle_prepare_destroyed_recursive_mutex());
    abort_result = test_expect_sigabrt_signal(
        pthread_recursive_mutex_destroyed_unlock_state_helper);
    destroy_error = g_pthread_lifecycle_destroyed_recursive_mutex.destroy();
    FT_ASSERT_EQ(1, abort_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    return (1);
}
