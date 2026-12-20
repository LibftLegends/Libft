#include "../test_internal.hpp"
#include "../../Modules/PThread/condition.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#ifndef LIBFT_INTERNAL_HEADERS
# define LIBFT_INTERNAL_HEADERS
#endif
#include "../../Modules/PThread/pthread_internal.hpp"

static pt_mutex g_pthread_argument_uninitialised_mutex;
static pt_mutex g_pthread_argument_destroyed_mutex;
static pt_recursive_mutex g_pthread_argument_uninitialised_recursive_mutex;
static pt_recursive_mutex g_pthread_argument_destroyed_recursive_mutex;
static pt_condition_variable g_pthread_argument_condition;

static int32_t pthread_argument_prepare_condition(void)
{
    return (g_pthread_argument_condition.signal());
}

static int32_t pthread_argument_prepare_destroyed_mutex(void)
{
    int32_t error_code;

    error_code = g_pthread_argument_destroyed_mutex.destroy();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    error_code = g_pthread_argument_destroyed_mutex.initialize();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    return (g_pthread_argument_destroyed_mutex.destroy());
}

static int32_t pthread_argument_prepare_destroyed_recursive_mutex(void)
{
    int32_t error_code;

    error_code = g_pthread_argument_destroyed_recursive_mutex.destroy();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    error_code = g_pthread_argument_destroyed_recursive_mutex.initialize();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    return (g_pthread_argument_destroyed_recursive_mutex.destroy());
}

static void pthread_condition_wait_uninitialised_mutex(void)
{
    (void)g_pthread_argument_condition.wait(
        g_pthread_argument_uninitialised_mutex);
    return ;
}

static void pthread_condition_wait_destroyed_mutex(void)
{
    (void)g_pthread_argument_condition.wait(
        g_pthread_argument_destroyed_mutex);
    return ;
}

static void pthread_condition_wait_for_uninitialised_mutex(void)
{
    struct timespec relative_time;

    relative_time.tv_sec = 0;
    relative_time.tv_nsec = 1000000;
    (void)g_pthread_argument_condition.wait_for(
        g_pthread_argument_uninitialised_mutex, relative_time);
    return ;
}

static void pthread_condition_wait_for_destroyed_mutex(void)
{
    struct timespec relative_time;

    relative_time.tv_sec = 0;
    relative_time.tv_nsec = 1000000;
    (void)g_pthread_argument_condition.wait_for(
        g_pthread_argument_destroyed_mutex, relative_time);
    return ;
}

static void pthread_condition_wait_until_uninitialised_mutex(void)
{
    struct timespec absolute_time;

    absolute_time.tv_sec = 1;
    absolute_time.tv_nsec = 0;
    (void)g_pthread_argument_condition.wait_until(
        g_pthread_argument_uninitialised_mutex, absolute_time);
    return ;
}

static void pthread_condition_wait_until_destroyed_mutex(void)
{
    struct timespec absolute_time;

    absolute_time.tv_sec = 1;
    absolute_time.tv_nsec = 0;
    (void)g_pthread_argument_condition.wait_until(
        g_pthread_argument_destroyed_mutex, absolute_time);
    return ;
}

static void pthread_mutex_lock_helper_uninitialised(void)
{
    (void)pt_mutex_lock_if_not_null(&g_pthread_argument_uninitialised_mutex);
    return ;
}

static void pthread_mutex_lock_helper_destroyed(void)
{
    (void)pt_mutex_lock_if_not_null(&g_pthread_argument_destroyed_mutex);
    return ;
}

static void pthread_mutex_unlock_helper_uninitialised(void)
{
    (void)pt_mutex_unlock_if_not_null(&g_pthread_argument_uninitialised_mutex);
    return ;
}

static void pthread_mutex_unlock_helper_destroyed(void)
{
    (void)pt_mutex_unlock_if_not_null(&g_pthread_argument_destroyed_mutex);
    return ;
}

static void pthread_recursive_mutex_lock_helper_uninitialised(void)
{
    (void)pt_recursive_mutex_lock_if_not_null(
        &g_pthread_argument_uninitialised_recursive_mutex);
    return ;
}

static void pthread_recursive_mutex_lock_helper_destroyed(void)
{
    (void)pt_recursive_mutex_lock_if_not_null(
        &g_pthread_argument_destroyed_recursive_mutex);
    return ;
}

static void pthread_recursive_mutex_try_lock_helper_uninitialised(void)
{
    (void)pt_recursive_mutex_try_lock_if_not_null(
        &g_pthread_argument_uninitialised_recursive_mutex);
    return ;
}

static void pthread_recursive_mutex_try_lock_helper_destroyed(void)
{
    (void)pt_recursive_mutex_try_lock_if_not_null(
        &g_pthread_argument_destroyed_recursive_mutex);
    return ;
}

static void pthread_recursive_mutex_unlock_helper_uninitialised(void)
{
    (void)pt_recursive_mutex_unlock_if_not_null(
        &g_pthread_argument_uninitialised_recursive_mutex);
    return ;
}

static void pthread_recursive_mutex_unlock_helper_destroyed(void)
{
    (void)pt_recursive_mutex_unlock_if_not_null(
        &g_pthread_argument_destroyed_recursive_mutex);
    return ;
}

FT_TEST(test_pthread_condition_wait_aborts_for_uninitialised_mutex_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_condition());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_condition_wait_uninitialised_mutex));
    return (1);
}

FT_TEST(test_pthread_condition_wait_aborts_for_destroyed_mutex_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_condition());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_destroyed_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_condition_wait_destroyed_mutex));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED,
        g_pthread_argument_destroyed_mutex._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pthread_argument_destroyed_mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_condition_wait_for_aborts_for_uninitialised_mutex_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_condition());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_condition_wait_for_uninitialised_mutex));
    return (1);
}

FT_TEST(test_pthread_condition_wait_for_aborts_for_destroyed_mutex_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_condition());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_destroyed_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_condition_wait_for_destroyed_mutex));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED,
        g_pthread_argument_destroyed_mutex._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pthread_argument_destroyed_mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_condition_wait_until_aborts_for_uninitialised_mutex_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_condition());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_condition_wait_until_uninitialised_mutex));
    return (1);
}

FT_TEST(test_pthread_condition_wait_until_aborts_for_destroyed_mutex_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_condition());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_destroyed_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_condition_wait_until_destroyed_mutex));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED,
        g_pthread_argument_destroyed_mutex._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pthread_argument_destroyed_mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_mutex_lock_if_not_null_aborts_for_uninitialised_argument)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_lock_helper_uninitialised));
    return (1);
}

FT_TEST(test_pthread_mutex_lock_if_not_null_aborts_for_destroyed_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_destroyed_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_lock_helper_destroyed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pthread_argument_destroyed_mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_mutex_unlock_if_not_null_aborts_for_uninitialised_argument)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_unlock_helper_uninitialised));
    return (1);
}

FT_TEST(test_pthread_mutex_unlock_if_not_null_aborts_for_destroyed_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pthread_argument_prepare_destroyed_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_mutex_unlock_helper_destroyed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_pthread_argument_destroyed_mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_lock_if_not_null_aborts_for_uninitialised_argument)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_lock_helper_uninitialised));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_lock_if_not_null_aborts_for_destroyed_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        pthread_argument_prepare_destroyed_recursive_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_lock_helper_destroyed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_pthread_argument_destroyed_recursive_mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_try_lock_if_not_null_aborts_for_uninitialised_argument)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_try_lock_helper_uninitialised));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_try_lock_if_not_null_aborts_for_destroyed_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        pthread_argument_prepare_destroyed_recursive_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_try_lock_helper_destroyed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_pthread_argument_destroyed_recursive_mutex.destroy());
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_unlock_if_not_null_aborts_for_uninitialised_argument)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_unlock_helper_uninitialised));
    return (1);
}

FT_TEST(test_pthread_recursive_mutex_unlock_if_not_null_aborts_for_destroyed_argument)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        pthread_argument_prepare_destroyed_recursive_mutex());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(
        pthread_recursive_mutex_unlock_helper_destroyed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        g_pthread_argument_destroyed_recursive_mutex.destroy());
    return (1);
}
