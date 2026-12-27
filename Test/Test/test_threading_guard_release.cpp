#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/unique_lock.hpp"
#include "../../Modules/Threading/errno_guard.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_math_lock_trace.hpp"
#include <cstdlib>

namespace
{
struct release_log
{
    bool acquired;
    uint32_t digit;
    uint32_t &order;

    bool owns_lock() const { return (acquired); }
    void unlock()
    {
        order = order * 10U + digit;
        acquired = false;
    }
};
}

// EG-O01
FT_TEST(test_threading_eg_o01)
{
    uint32_t order = 0;
    release_log first{true, 1U, order};
    release_log second{true, 2U, order};
    {
        pt_errno_guard<release_log> cleanup(first, second);
    }
    FT_ASSERT_EQ(21U, order);
    FT_ASSERT_EQ(false, first.acquired);
    FT_ASSERT_EQ(false, second.acquired);
    return (1);
}

// EG-O02
FT_TEST(test_threading_eg_o02)
{
    uint32_t order = 0;
    release_log first{true, 1U, order};
    release_log second{false, 2U, order};
    {
        pt_errno_guard<release_log> cleanup(first, second);
    }
    FT_ASSERT_EQ(1U, order);
    FT_ASSERT_EQ(false, first.acquired);
    FT_ASSERT_EQ(false, second.acquired);
    return (1);
}

// EG-O03
FT_TEST(test_threading_eg_o03)
{
    uint32_t order = 0;
    release_log first{false, 1U, order};
    release_log second{true, 2U, order};
    {
        pt_errno_guard<release_log> cleanup(first, second);
    }
    FT_ASSERT_EQ(2U, order);
    FT_ASSERT_EQ(false, first.acquired);
    FT_ASSERT_EQ(false, second.acquired);
    return (1);
}

// EG-O04
FT_TEST(test_threading_eg_o04)
{
    uint32_t order = 0;
    release_log first{false, 1U, order};
    release_log second{false, 2U, order};
    {
        pt_errno_guard<release_log> cleanup(first, second);
    }
    FT_ASSERT_EQ(0U, order);
    FT_ASSERT_EQ(false, first.acquired);
    FT_ASSERT_EQ(false, second.acquired);
    return (1);
}

// EG-O05
FT_TEST(test_threading_eg_o05)
{
    uint32_t order = 0;
    release_log first{true, 1U, order};
    release_log second{true, 2U, order};
    {
        pt_errno_guard<release_log> cleanup(first, second);
        cleanup.dismiss();
    }
    FT_ASSERT_EQ(0U, order);
    FT_ASSERT_EQ(true, first.acquired);
    FT_ASSERT_EQ(true, second.acquired);
    return (1);
}

// EG-O06
FT_TEST(test_threading_eg_o06)
{
    uint32_t order = 0;
    release_log first{true, 1U, order};
    release_log second{true, 2U, order};
    {
        pt_errno_guard<release_log> cleanup(first, second);
        cleanup.dismiss();
        cleanup.dismiss();
    }
    FT_ASSERT_EQ(0U, order);
    FT_ASSERT_EQ(true, first.acquired);
    FT_ASSERT_EQ(true, second.acquired);
    return (1);
}

// TH-GA-01
FT_TEST(test_threading_th_ga_01)
{
    pt_mutex mutex;
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::initialize",
        "pt_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// TH-GA-02
FT_TEST(test_threading_th_ga_02)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_unique_lock::initialize",
        "pt_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// TH-GA-03
FT_TEST(test_threading_th_ga_03)
{
    pt_recursive_mutex mutex;
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// TH-GA-04
FT_TEST(test_threading_th_ga_04)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_unique_lock::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!owner._mutex && !owner._owns_lock); }));
    return (1);
}

// TH-GA-15
FT_TEST(test_threading_th_ga_15)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    ft_unique_lock<pt_mutex> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.lock());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "pt_errno_guard",
        "ft_unique_lock::", [&]() {
            pt_errno_guard<ft_unique_lock<pt_mutex>> cleanup(owner, peer);
            cleanup.dismiss();
        }, [&]() { return (peer._owns_lock && mutex.lockState()); }));
    return (1);
}

// TH-GA-16
FT_TEST(test_threading_th_ga_16)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unique_lock<pt_mutex> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.lock());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "pt_errno_guard",
        "ft_unique_lock::", [&]() {
            pt_errno_guard<ft_unique_lock<pt_mutex>> cleanup(owner, peer);
            cleanup.dismiss();
        }, [&]() { return (peer._owns_lock && mutex.lockState()); }));
    return (1);
}

// TH-GA-17
FT_TEST(test_threading_th_ga_17)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    ft_unique_lock<pt_mutex> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.lock());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "pt_errno_guard",
        "ft_unique_lock::", [&]() {
            pt_errno_guard<ft_unique_lock<pt_mutex>> cleanup(peer, owner);
            cleanup.dismiss();
        }, [&]() { return (peer._owns_lock && mutex.lockState()); }));
    return (1);
}

// TH-GA-18
FT_TEST(test_threading_th_ga_18)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unique_lock<pt_mutex> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.lock());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "pt_errno_guard",
        "ft_unique_lock::", [&]() {
            pt_errno_guard<ft_unique_lock<pt_mutex>> cleanup(peer, owner);
            cleanup.dismiss();
        }, [&]() { return (peer._owns_lock && mutex.lockState()); }));
    return (1);
}

// TH-GA-19
FT_TEST(test_threading_th_ga_19)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_recursive_mutex> owner;
    ft_unique_lock<pt_recursive_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    math_lock_trace trace(&mutex, ft_nullptr, ft_nullptr, FT_ERR_INTERNAL, 0U);
    owner.move_from(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(trace.matches(""));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._owns_lock);
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// TH-GA-20
FT_TEST(test_threading_th_ga_20)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unique_lock<pt_recursive_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    math_lock_trace trace(&mutex, ft_nullptr, ft_nullptr, FT_ERR_INTERNAL, 0U);
    owner.move_from(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(trace.matches(""));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !source._owns_lock);
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// TH-GA-21
FT_TEST(test_threading_th_ga_21)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    math_lock_trace trace(&mutex, ft_nullptr, ft_nullptr, FT_ERR_INTERNAL, 0U);
    owner.move_from(owner);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(trace.matches(""));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner._owns_lock);
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// GR-X16
FT_TEST(test_threading_gr_x16)
{
    ft_unique_lock<pt_mutex> owner;
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::move",
        "ft_unique_lock::operator=", [&]() { owner.move_from(source); },
        [&]() { return (!owner._mutex && !owner._owns_lock && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// GR-X17
FT_TEST(test_threading_gr_x17)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::move",
        "ft_unique_lock::operator=", [&]() { owner.move_from(source); },
        [&]() { return (owner._owns_lock && owner._mutex == &mutex && mutex.lockState()); }));
    return (1);
}

// GR-X18
FT_TEST(test_threading_gr_x18)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::move",
        "ft_unique_lock::operator=", [&]() { owner.move_from(source); },
        [&]() { return (!owner._mutex && !owner._owns_lock && owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// GR-X19
FT_TEST(test_threading_gr_x19)
{
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_unique_lock::move",
        "ft_unique_lock::operator=", [&]() { owner.move_from(owner); },
        [&]() { return (!owner._mutex && !owner._owns_lock && owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// GR-X21
FT_TEST(test_threading_gr_x21)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    const auto previous = pt_mutex_fail_unlock_for_test;
    pt_mutex_fail_unlock_for_test = &mutex;
    const auto status = owner.unlock();
    const auto consumed = pt_mutex_fail_unlock_for_test == ft_nullptr;
    const auto retained = owner._mutex == &mutex && owner._owns_lock
        && owner._initialised_state == FT_CLASS_STATE_INITIALISED
        && mutex.is_owned_by_thread(pt_thread_self());
    pt_mutex_fail_unlock_for_test = previous;
    if (!retained && mutex.is_owned_by_thread(pt_thread_self()))
        (void)mutex.unlock();
    FT_ASSERT(consumed && retained);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// GR-X22
FT_TEST(test_threading_gr_x22)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    const auto previous = pt_mutex_fail_unlock_for_test;
    pt_mutex_fail_unlock_for_test = &mutex;
    const auto status = owner.destroy();
    const auto consumed = pt_mutex_fail_unlock_for_test == ft_nullptr;
    const auto retained = owner._mutex == &mutex && owner._owns_lock
        && owner._initialised_state == FT_CLASS_STATE_INITIALISED
        && mutex.is_owned_by_thread(pt_thread_self());
    pt_mutex_fail_unlock_for_test = previous;
    if (!retained && mutex.is_owned_by_thread(pt_thread_self()))
        (void)mutex.unlock();
    FT_ASSERT(consumed && retained);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// GR-X23
FT_TEST(test_threading_gr_x23)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    ft_unique_lock<pt_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    pt_mutex other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize());
    ft_unique_lock<pt_mutex> source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.lock());
    const auto previous = pt_mutex_fail_unlock_for_test;
    pt_mutex_fail_unlock_for_test = &mutex;
    owner.move_from(source);
    const auto status = owner.get_error();
    const auto consumed = pt_mutex_fail_unlock_for_test == ft_nullptr;
    const auto retained = owner._mutex == &mutex && owner._owns_lock
        && owner._initialised_state == FT_CLASS_STATE_INITIALISED
        && mutex.is_owned_by_thread(pt_thread_self());
    const auto intact = source._mutex == &other && source._owns_lock
        && other.is_owned_by_thread(pt_thread_self());
    pt_mutex_fail_unlock_for_test = previous;
    if (!retained && mutex.is_owned_by_thread(pt_thread_self()))
        (void)mutex.unlock();
    FT_ASSERT(consumed && retained);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_UNLOCK_FAILED, status);
    FT_ASSERT(intact);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock());
    FT_ASSERT(!mutex.lockState());
    return (1);
}

// GR-X24
FT_TEST(test_threading_gr_x24)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    ft_unique_lock<pt_recursive_mutex> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock());
    ft_unique_lock<pt_recursive_mutex> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.lock());
    math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
    {
        pt_errno_guard<ft_unique_lock<pt_recursive_mutex>> cleanup(owner, peer);
        FT_ASSERT_EQ(FT_ERR_MUTEX_ALREADY_LOCKED, owner.lock());
    }
    const auto status = owner.get_error();
    trace.stop();
    FT_ASSERT(trace.matches("21"));
    FT_ASSERT_EQ(FT_ERR_MUTEX_ALREADY_LOCKED, status);
    FT_ASSERT(!owner.owns_lock() && !peer.owns_lock());
    FT_ASSERT(!mutex.lockState() && !second.lockState());
    return (1);
}
