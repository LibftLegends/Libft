#include "../test_internal.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <csignal>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static pt_mutex g_pt_mutex_abort_object;
static pt_mutex g_pt_mutex_uninitialised_object;

static int pt_mutex_expect_sigabrt(void (*operation)())
{
    return (test_expect_sigabrt_signal(operation));
}

static void pt_mutex_initialize_twice_aborts_operation()
{
    (void)g_pt_mutex_abort_object.initialize();
    return ;
}

static void pt_mutex_lock_uninitialised_aborts_operation()
{
    (void)g_pt_mutex_uninitialised_object.lock();
    return ;
}

static void pt_mutex_uninitialised_destructor_operation()
{
    pt_mutex mutex_object;

    return ;
}

static void pt_mutex_destroyed_lock_aborts_operation()
{
    (void)g_pt_mutex_abort_object.lock();
    return ;
}

static void pt_mutex_destroyed_unlock_aborts_operation()
{
    (void)g_pt_mutex_abort_object.unlock();
    return ;
}

static void pt_mutex_destroyed_try_lock_aborts_operation()
{
    (void)g_pt_mutex_abort_object.try_lock();
    return ;
}

static void pt_mutex_destroyed_lock_state_aborts_operation()
{
    (void)g_pt_mutex_abort_object.lockState();
    return ;
}

static void pt_mutex_destroyed_lock_state_helper_aborts_operation()
{
    bool lock_acquired;
    lock_acquired = false;
    (void)g_pt_mutex_abort_object.lock_state(&lock_acquired);
    return ;
}

static void pt_mutex_destroyed_unlock_state_helper_aborts_operation()
{
    g_pt_mutex_abort_object.unlock_state(false);
    return ;
}

static void pt_mutex_destroyed_ownership_query_aborts_operation()
{
    (void)g_pt_mutex_abort_object.is_owned_by_thread(pt_thread_self());
    return ;
}

FT_TEST(test_pt_mutex_initialize_destroy_reinitialize_success)
{
    pt_mutex mutex_object;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    return (1);
}

FT_TEST(test_pt_mutex_destroy_busy_then_unlock)
{
    pt_mutex mutex_object;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.lock());
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, mutex_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    return (1);
}

FT_TEST(test_pt_mutex_destroy_is_successful_before_and_after_lifecycle)
{
    pt_mutex mutex_object;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED,
        mutex_object._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    return (1);
}

FT_TEST(test_pt_mutex_initialize_twice_aborts)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pt_mutex_abort_object.initialize());
    const int32_t aborted = pt_mutex_expect_sigabrt(pt_mutex_initialize_twice_aborts_operation);
    const int32_t cleanup = g_pt_mutex_abort_object.destroy();
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    return (1);
}

FT_TEST(test_pt_mutex_lock_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(pt_mutex_lock_uninitialised_aborts_operation));
    return (1);
}

FT_TEST(test_pt_mutex_uninitialised_destructor_succeeds)
{
    FT_ASSERT_EQ(0, pt_mutex_expect_sigabrt(
        pt_mutex_uninitialised_destructor_operation));
    return (1);
}

FT_TEST(test_pt_mutex_destroyed_and_initialised_destructors_succeed)
{
    static thread_local uintptr_t expected;
    static thread_local int32_t releases;
    releases = 0;
    const auto prior = pt_mutex_released_for_test;
    int32_t initialised_initialize_status;
    int32_t destroyed_initialize_status;
    int32_t destroyed_destroy_status;

    initialised_initialize_status = FT_ERR_INVALID_STATE;
    destroyed_initialize_status = FT_ERR_INVALID_STATE;
    destroyed_destroy_status = FT_ERR_INVALID_STATE;
    {
        pt_mutex mutex_object;

        initialised_initialize_status = mutex_object.initialize();
        expected = reinterpret_cast<uintptr_t>(mutex_object._native_mutex);
        pt_mutex_released_for_test = [](uintptr_t address)
        {
            if (address == expected)
                ++releases;
            return ;
        };
    }
    pt_mutex_released_for_test = prior;
    FT_ASSERT(expected && releases == 1);
    {
        pt_mutex mutex_object;

        destroyed_initialize_status = mutex_object.initialize();
        if (destroyed_initialize_status == FT_ERR_SUCCESS)
            destroyed_destroy_status = mutex_object.destroy();
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialised_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed_initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed_destroy_status);
    return (1);
}

FT_TEST(test_pt_mutex_destroyed_operations_abort)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pt_mutex_abort_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pt_mutex_abort_object.destroy());
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(
        pt_mutex_destroyed_lock_aborts_operation));
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(
        pt_mutex_destroyed_unlock_aborts_operation));
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(
        pt_mutex_destroyed_try_lock_aborts_operation));
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(
        pt_mutex_destroyed_lock_state_aborts_operation));
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(
        pt_mutex_destroyed_lock_state_helper_aborts_operation));
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(
        pt_mutex_destroyed_unlock_state_helper_aborts_operation));
    FT_ASSERT_EQ(1, pt_mutex_expect_sigabrt(
        pt_mutex_destroyed_ownership_query_aborts_operation));
    return (1);
}
