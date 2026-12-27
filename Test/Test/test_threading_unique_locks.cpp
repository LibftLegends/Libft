#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/unique_lock.hpp"
#include "../../Modules/Threading/errno_guard.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_math_lock_trace.hpp"

// UL-L01
FT_TEST(test_threading_ul_l01)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    return (1);
}

// UL-L02
FT_TEST(test_threading_ul_l02)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L03
FT_TEST(test_threading_ul_l03)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L08
FT_TEST(test_threading_ul_l08)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_unique_lock::initialize",
        "ft_unique_lock::initialize", [&]() { (void)owner.initialize(next); },
        [&]() { return (owner._mutex == &mutex && !next.lockState() && !owner._owns_lock && !mutex.lockState()); }));
    return (1);
}

// UL-L09
FT_TEST(test_threading_ul_l09)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "ft_unique_lock::initialize",
        "ft_unique_lock::initialize", [&]() { (void)owner.initialize(next); },
        [&]() { return (owner._mutex == &mutex && !next.lockState() && owner._owns_lock && mutex.lockState()); }));
    return (1);
}

// UL-L10
FT_TEST(test_threading_ul_l10)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    return (1);
}

// UL-L11
FT_TEST(test_threading_ul_l11)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L12
FT_TEST(test_threading_ul_l12)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// UL-L13
FT_TEST(test_threading_ul_l13)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L14
FT_TEST(test_threading_ul_l14)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// UL-L15
FT_TEST(test_threading_ul_l15)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_mutex next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &next && !owner.owns_lock());
    FT_ASSERT(!mutex.lockState() && !next.lockState());
    return (1);
}

// UL-L16
FT_TEST(test_threading_ul_l16)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock());
    ft_unique_lock<pt_mutex> owner;
    owner = ft_move(source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._owns_lock);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L17
FT_TEST(test_threading_ul_l17)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_mutex prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(prior));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    owner = ft_move(source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._owns_lock);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(!prior.lockState());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L18
FT_TEST(test_threading_ul_l18)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mutex));
    ft_unique_lock<pt_mutex> owner;
    owner = ft_move(source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._owns_lock);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L19
FT_TEST(test_threading_ul_l19)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_mutex prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(prior));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    owner = ft_move(source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._owns_lock);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT(!prior.lockState());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L21
FT_TEST(test_threading_ul_l21)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock());
    ft_unique_lock<pt_mutex> owner;
    owner.move_from(source);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._owns_lock);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L20
FT_TEST(test_threading_ul_l20)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    auto &alias = owner;
    owner = ft_move(alias);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-L22
FT_TEST(test_threading_ul_l22)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    {
        ft_unique_lock<pt_mutex> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
        FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    }
    FT_ASSERT(!mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// UL-L23
FT_TEST(test_threading_ul_l23)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_unique_lock<pt_recursive_mutex> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
        FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// UL-L24
FT_TEST(test_threading_ul_l24)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::get_error",
        "ft_unique_lock::get_error", [&]() { (void)owner.get_error(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UL-L25
FT_TEST(test_threading_ul_l25)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::get_error_str",
        "ft_unique_lock::get_error", [&]() { (void)owner.get_error_str(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UL-L26
FT_TEST(test_threading_ul_l26)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::last_operation_error",
        "ft_unique_lock::get_error", [&]() { (void)owner.last_operation_error(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// UL-O01
FT_TEST(test_threading_ul_o01)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::lock",
        "ft_unique_lock::lock", [&]() { (void)owner.lock(); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// UL-O02
FT_TEST(test_threading_ul_o02)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_unique_lock::lock",
        "ft_unique_lock::lock", [&]() { (void)owner.lock(); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// UL-O03
FT_TEST(test_threading_ul_o03)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::unlock",
        "ft_unique_lock::unlock", [&]() { (void)owner.unlock(); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// UL-O04
FT_TEST(test_threading_ul_o04)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_unique_lock::unlock",
        "ft_unique_lock::unlock", [&]() { (void)owner.unlock(); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// UL-O05
FT_TEST(test_threading_ul_o05)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-O06
FT_TEST(test_threading_ul_o06)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-O07
FT_TEST(test_threading_ul_o07)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_MUTEX_ALREADY_LOCKED, owner.lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-O08
FT_TEST(test_threading_ul_o08)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_MUTEX_ALREADY_LOCKED, owner.lock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && owner.owns_lock());
    FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-O09
FT_TEST(test_threading_ul_o09)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.unlock());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// UL-O10
FT_TEST(test_threading_ul_o10)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    const auto previous = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = &mutex;
    const auto result = owner.lock();
    pt_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// UL-O11
FT_TEST(test_threading_ul_o11)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    const auto previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = &mutex;
    const auto result = owner.lock();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner.mutex() == &mutex && !owner.owns_lock());
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// UL-O12
FT_TEST(test_threading_ul_o12)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.unlock());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

// GR-X13
FT_TEST(test_threading_gr_x13)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> inactive;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.destroy());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.unlock());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, inactive.get_error());
    return (1);
}

// UL-O13
FT_TEST(test_threading_ul_o13)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.unlock());
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_INVALID_ARGUMENT), owner.get_error_str());
    return (1);
}

// GR-X14
FT_TEST(test_threading_gr_x14)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> inactive;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.destroy());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.unlock());
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_INVALID_ARGUMENT), inactive.get_error_str());
    return (1);
}

// UL-O14
FT_TEST(test_threading_ul_o14)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.unlock());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.last_operation_error());
    return (1);
}

// GR-X15
FT_TEST(test_threading_gr_x15)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> inactive;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inactive.destroy());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.unlock());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, inactive.last_operation_error());
    return (1);
}
