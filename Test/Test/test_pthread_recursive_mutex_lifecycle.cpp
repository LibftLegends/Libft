#include "../test_internal.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <csignal>
#include <cstring>
#include <thread>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

static pt_recursive_mutex g_pt_recursive_mutex_abort_object;
static pt_recursive_mutex g_pt_recursive_mutex_uninitialised_object;

static int pt_recursive_mutex_expect_sigabrt(void (*operation)())
{
    int result;

    result = test_expect_sigabrt_signal(operation);
    (void)g_pt_recursive_mutex_abort_object.destroy();
    return (result);
}

static void pt_recursive_mutex_initialize_twice_aborts_operation()
{
    (void)g_pt_recursive_mutex_abort_object.initialize();
    return ;
}

static void pt_recursive_mutex_lock_uninitialised_aborts_operation()
{
    (void)g_pt_recursive_mutex_uninitialised_object.lock();
    return ;
}

static void pt_recursive_mutex_lock_destroyed_aborts_operation()
{
    (void)g_pt_recursive_mutex_abort_object.lock();
    return ;
}

static void pt_recursive_mutex_unlock_destroyed_aborts_operation()
{
    (void)g_pt_recursive_mutex_abort_object.unlock();
    return ;
}

static void pt_recursive_mutex_try_lock_destroyed_aborts_operation()
{
    (void)g_pt_recursive_mutex_abort_object.try_lock(pt_thread_self());
    return ;
}

static void pt_recursive_mutex_lock_state_destroyed_aborts_operation()
{
    bool lock_acquired;

    lock_acquired = false;
    (void)g_pt_recursive_mutex_abort_object.lock_state(&lock_acquired);
    return ;
}

static void pt_recursive_mutex_lock_state_query_destroyed_aborts_operation()
{
    (void)g_pt_recursive_mutex_abort_object.lockState();
    return ;
}

static void pt_recursive_mutex_is_owned_destroyed_aborts_operation()
{
    (void)g_pt_recursive_mutex_abort_object.is_owned_by_thread(pt_thread_self());
    return ;
}

static void pt_recursive_mutex_uninitialised_destructor_operation()
{
    pt_recursive_mutex mutex_object;

    (void)mutex_object;
    return ;
}

FT_TEST(test_pt_recursive_mutex_initialize_destroy_reinitialize_success)
{
    pt_recursive_mutex mutex_object;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    return (1);
}

FT_TEST(test_pt_recursive_mutex_recursive_lock_then_destroy_busy)
{
    pt_recursive_mutex mutex_object;
    pt_thread_id_type current_thread_id;

    current_thread_id = pt_thread_self();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.try_lock(current_thread_id));
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, mutex_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.unlock());
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, mutex_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.unlock());
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, mutex_object.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex_object.destroy());
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_try_lock_requires_the_calling_thread)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    const pt_thread_id_type owner = pt_thread_self();
    int32_t result = FT_ERR_SUCCESS;
    std::thread worker([&]()
    {
        result = mutex.try_lock(owner);
        return ;
    });
    worker.join();
    const int32_t unlock = mutex.unlock();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unlock);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    return (1);
}

FT_TEST(test_pt_recursive_mutex_initialize_twice_aborts)
{
    int initialize_error;
    int abort_result;

    (void)g_pt_recursive_mutex_abort_object.destroy();
    initialize_error = g_pt_recursive_mutex_abort_object.initialize();
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
        abort_result = pt_recursive_mutex_expect_sigabrt(
            pt_recursive_mutex_initialize_twice_aborts_operation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_lock_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, pt_recursive_mutex_expect_sigabrt(
        pt_recursive_mutex_lock_uninitialised_aborts_operation));
    return (1);
}

FT_TEST(test_pt_recursive_mutex_uninitialised_destructor_succeeds)
{
    FT_ASSERT_EQ(0, test_expect_sigabrt_signal(
        pt_recursive_mutex_uninitialised_destructor_operation));
    return (1);
}

FT_TEST(test_pt_recursive_mutex_destroy_is_idempotent_in_uninitialised_state)
{
    pt_recursive_mutex mutex_object;
    int first_destroy_error;
    int second_destroy_error;

    first_destroy_error = mutex_object.destroy();
    second_destroy_error = mutex_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_destroy_error);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_destroy_is_idempotent_in_destroyed_state)
{
    pt_recursive_mutex mutex_object;
    int initialize_error;
    int first_destroy_error;
    int second_destroy_error;

    initialize_error = mutex_object.initialize();
    first_destroy_error = mutex_object.destroy();
    second_destroy_error = mutex_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_destroy_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second_destroy_error);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_lock_destroyed_aborts)
{
    int initialize_error;
    int destroy_error;
    int abort_result;

    (void)g_pt_recursive_mutex_abort_object.destroy();
    initialize_error = g_pt_recursive_mutex_abort_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_pt_recursive_mutex_abort_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = pt_recursive_mutex_expect_sigabrt(
                pt_recursive_mutex_lock_destroyed_aborts_operation);
    }
    if (abort_result == 0)
        (void)g_pt_recursive_mutex_abort_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_unlock_destroyed_aborts)
{
    int initialize_error;
    int destroy_error;
    int abort_result;

    (void)g_pt_recursive_mutex_abort_object.destroy();
    initialize_error = g_pt_recursive_mutex_abort_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_pt_recursive_mutex_abort_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = pt_recursive_mutex_expect_sigabrt(
                pt_recursive_mutex_unlock_destroyed_aborts_operation);
    }
    if (abort_result == 0)
        (void)g_pt_recursive_mutex_abort_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_try_lock_destroyed_aborts)
{
    int initialize_error;
    int destroy_error;
    int abort_result;

    (void)g_pt_recursive_mutex_abort_object.destroy();
    initialize_error = g_pt_recursive_mutex_abort_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_pt_recursive_mutex_abort_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = pt_recursive_mutex_expect_sigabrt(
                pt_recursive_mutex_try_lock_destroyed_aborts_operation);
    }
    if (abort_result == 0)
        (void)g_pt_recursive_mutex_abort_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_lock_state_destroyed_aborts)
{
    int initialize_error;
    int destroy_error;
    int abort_result;

    (void)g_pt_recursive_mutex_abort_object.destroy();
    initialize_error = g_pt_recursive_mutex_abort_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_pt_recursive_mutex_abort_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = pt_recursive_mutex_expect_sigabrt(
                pt_recursive_mutex_lock_state_destroyed_aborts_operation);
    }
    if (abort_result == 0)
        (void)g_pt_recursive_mutex_abort_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_lock_state_query_destroyed_aborts)
{
    int initialize_error;
    int destroy_error;
    int abort_result;

    (void)g_pt_recursive_mutex_abort_object.destroy();
    initialize_error = g_pt_recursive_mutex_abort_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_pt_recursive_mutex_abort_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = pt_recursive_mutex_expect_sigabrt(
                pt_recursive_mutex_lock_state_query_destroyed_aborts_operation);
    }
    if (abort_result == 0)
        (void)g_pt_recursive_mutex_abort_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}

FT_TEST(test_pt_recursive_mutex_is_owned_destroyed_aborts)
{
    int initialize_error;
    int destroy_error;
    int abort_result;

    (void)g_pt_recursive_mutex_abort_object.destroy();
    initialize_error = g_pt_recursive_mutex_abort_object.initialize();
    destroy_error = FT_ERR_INTERNAL;
    abort_result = 0;
    if (initialize_error == FT_ERR_SUCCESS)
    {
        destroy_error = g_pt_recursive_mutex_abort_object.destroy();
        if (destroy_error == FT_ERR_SUCCESS)
            abort_result = pt_recursive_mutex_expect_sigabrt(
                pt_recursive_mutex_is_owned_destroyed_aborts_operation);
    }
    if (abort_result == 0)
        (void)g_pt_recursive_mutex_abort_object.destroy();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroy_error);
    FT_ASSERT_EQ(1, abort_result);
    return (1);
}
