#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/unique_lock.hpp"
#include "../../Modules/Threading/errno_guard.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_math_lock_trace.hpp"
#include "../../Modules/Threading/lock_guard.hpp"

// TH-RG-01
FT_TEST(test_threading_th_rg_01)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(true, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-05
FT_TEST(test_threading_th_rg_05)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_lock_guard::initialize",
        "ft_lock_guard::initialize", [&]() { (void)owner.initialize(next); },
        [&]() { return (mutex.lockState() && !next.lockState()); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(false, mutex.lockState());
    return (1);
}

// TH-RG-09
FT_TEST(test_threading_th_rg_09)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(true, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-13
FT_TEST(test_threading_th_rg_13)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(false, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(true, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-17
FT_TEST(test_threading_th_rg_17)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(false, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next));
    FT_ASSERT_EQ(false, mutex.lockState());
    FT_ASSERT_EQ(true, next.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(false, next.lockState());
    return (1);
}

// TH-RG-21
FT_TEST(test_threading_th_rg_21)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_lock_guard<pt_mutex> owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(true, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-25
FT_TEST(test_threading_th_rg_25)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    {
        ft_lock_guard<pt_mutex> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
        FT_ASSERT_EQ(false, mutex.lockState());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    }
    FT_ASSERT_EQ(true, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-29
FT_TEST(test_threading_th_rg_29)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    const auto previous = pt_mutex_fail_unlock_for_test;
    pt_mutex_fail_unlock_for_test = &mutex;
    const auto result = owner.destroy();
    const auto consumed = !pt_mutex_fail_unlock_for_test;
    pt_mutex_fail_unlock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(true, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(false, mutex.lockState());
    return (1);
}

// TH-RG-02
FT_TEST(test_threading_th_rg_02)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-06
FT_TEST(test_threading_th_rg_06)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_lock_guard::initialize",
        "ft_lock_guard::initialize", [&]() { (void)owner.initialize(next); },
        [&]() { return (mutex._lock_depth.load() == 2U && !next.lockState()); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-10
FT_TEST(test_threading_th_rg_10)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-14
FT_TEST(test_threading_th_rg_14)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-18
FT_TEST(test_threading_th_rg_18)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next));
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(2U, next._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1U, next._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.unlock());
    return (1);
}

// TH-RG-22
FT_TEST(test_threading_th_rg_22)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_lock_guard<pt_recursive_mutex> owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-26
FT_TEST(test_threading_th_rg_26)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_lock_guard<pt_recursive_mutex> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
        FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-30
FT_TEST(test_threading_th_rg_30)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    const auto previous = pt_recursive_mutex_fail_unlock_for_test;
    pt_recursive_mutex_fail_unlock_for_test = &mutex;
    const auto result = owner.destroy();
    const auto consumed = !pt_recursive_mutex_fail_unlock_for_test;
    pt_recursive_mutex_fail_unlock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-03
FT_TEST(test_threading_th_rg_03)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_recursive_lock_guard owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-07
FT_TEST(test_threading_th_rg_07)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_recursive_lock_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_recursive_lock_guard::initialize",
        "ft_recursive_lock_guard::initialize", [&]() { (void)owner.initialize(next); },
        [&]() { return (mutex._lock_depth.load() == 2U && !next.lockState()); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-11
FT_TEST(test_threading_th_rg_11)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_recursive_lock_guard owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-15
FT_TEST(test_threading_th_rg_15)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_recursive_lock_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-19
FT_TEST(test_threading_th_rg_19)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_recursive_lock_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next));
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(2U, next._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1U, next._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.unlock());
    return (1);
}

// TH-RG-23
FT_TEST(test_threading_th_rg_23)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_recursive_lock_guard owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-27
FT_TEST(test_threading_th_rg_27)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_recursive_lock_guard owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
        FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-31
FT_TEST(test_threading_th_rg_31)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_recursive_lock_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    const auto previous = pt_recursive_mutex_fail_unlock_for_test;
    pt_recursive_mutex_fail_unlock_for_test = &mutex;
    const auto result = owner.destroy();
    const auto consumed = !pt_recursive_mutex_fail_unlock_for_test;
    pt_recursive_mutex_fail_unlock_for_test = previous;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// TH-RG-04
FT_TEST(test_threading_th_rg_04)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-08
FT_TEST(test_threading_th_rg_08)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    pt_recursive_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    pt_recursive_mutex last;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, last.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_recursive_mutex_pair_guard::initialize",
        "ft_recursive_mutex_pair_guard::initialize", [&]() { (void)owner.initialize(next, last); },
        [&]() { return (mutex._lock_depth.load() == 2U && !next.lockState() && second._lock_depth.load() == 2U && !last.lockState()); }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-12
FT_TEST(test_threading_th_rg_12)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-16
FT_TEST(test_threading_th_rg_16)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-20
FT_TEST(test_threading_th_rg_20)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    pt_recursive_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    pt_recursive_mutex last;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, last.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, last.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next, last));
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(2U, next._lock_depth.load());
    FT_ASSERT_EQ(2U, last._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1U, next._lock_depth.load());
    FT_ASSERT_EQ(1U, last._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, last.unlock());
    return (1);
}

// TH-RG-24
FT_TEST(test_threading_th_rg_24)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    {
        ft_recursive_mutex_pair_guard owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-28
FT_TEST(test_threading_th_rg_28)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    {
        ft_recursive_mutex_pair_guard owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
        FT_ASSERT_EQ(1U, mutex._lock_depth.load());
        FT_ASSERT_EQ(1U, second._lock_depth.load());
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-32
FT_TEST(test_threading_th_rg_32)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(2U, second._lock_depth.load());
    static thread_local const pt_recursive_mutex *a;
    static thread_local const pt_recursive_mutex *b;
    static thread_local uint32_t seen;
    static thread_local uint32_t calls;
    a = &mutex;
    b = &second;
    calls = 0;
    seen = 0;
    const auto previous = pt_after_recursive_unlock_for_test;
    pt_after_recursive_unlock_for_test = [](const pt_recursive_mutex *target) -> int32_t {
        if (target == a)
            seen |= 1U;
        else if (target == b)
            seen |= 2U;
        else
            return (FT_ERR_SUCCESS);
        ++calls;
        if (calls == 1U)
            return (FT_ERR_IO);
        return (FT_ERR_SUCCESS);
    };
    const auto result = owner.destroy();
    pt_after_recursive_unlock_for_test = previous;
    FT_ASSERT_EQ(2U, calls);
    FT_ASSERT_EQ(3U, seen);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-33
FT_TEST(test_threading_th_rg_33)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(2U, second._lock_depth.load());
    static thread_local const pt_recursive_mutex *a;
    static thread_local const pt_recursive_mutex *b;
    static thread_local uint32_t seen;
    static thread_local uint32_t calls;
    a = &mutex;
    b = &second;
    calls = 0;
    seen = 0;
    const auto previous = pt_after_recursive_unlock_for_test;
    pt_after_recursive_unlock_for_test = [](const pt_recursive_mutex *target) -> int32_t {
        if (target == a)
            seen |= 1U;
        else if (target == b)
            seen |= 2U;
        else
            return (FT_ERR_SUCCESS);
        ++calls;
        if (calls == 2U)
            return (FT_ERR_INTERNAL);
        return (FT_ERR_SUCCESS);
    };
    const auto result = owner.destroy();
    pt_after_recursive_unlock_for_test = previous;
    FT_ASSERT_EQ(2U, calls);
    FT_ASSERT_EQ(3U, seen);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, result);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// TH-RG-34
FT_TEST(test_threading_th_rg_34)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    ft_recursive_mutex_pair_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(2U, second._lock_depth.load());
    static thread_local const pt_recursive_mutex *a;
    static thread_local const pt_recursive_mutex *b;
    static thread_local uint32_t seen;
    static thread_local uint32_t calls;
    a = &mutex;
    b = &second;
    calls = 0;
    seen = 0;
    const auto previous = pt_after_recursive_unlock_for_test;
    pt_after_recursive_unlock_for_test = [](const pt_recursive_mutex *target) -> int32_t {
        if (target == a)
            seen |= 1U;
        else if (target == b)
            seen |= 2U;
        else
            return (FT_ERR_SUCCESS);
        ++calls;
        if (calls == 1U)
            return (FT_ERR_IO);
        if (calls == 2U)
            return (FT_ERR_INTERNAL);
        return (FT_ERR_SUCCESS);
    };
    const auto result = owner.destroy();
    pt_after_recursive_unlock_for_test = previous;
    FT_ASSERT_EQ(2U, calls);
    FT_ASSERT_EQ(3U, seen);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}
