#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Threading/unique_lock.hpp"
#include "../../Modules/Threading/errno_guard.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_math_lock_trace.hpp"
#include "../../Modules/Threading/lock_guard.hpp"

// TH-GA-05
FT_TEST(test_threading_th_ga_05)
{
    pt_mutex mutex;
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_lock_guard::initialize",
        "pt_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!mutex._lock.load()); }));
    return (1);
}

// TH-GA-06
FT_TEST(test_threading_th_ga_06)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    ft_lock_guard<pt_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_lock_guard::initialize",
        "pt_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!mutex._lock.load()); }));
    return (1);
}

// TH-GA-07
FT_TEST(test_threading_th_ga_07)
{
    pt_recursive_mutex mutex;
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_lock_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!mutex._lock.load()); }));
    return (1);
}

// TH-GA-08
FT_TEST(test_threading_th_ga_08)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    ft_lock_guard<pt_recursive_mutex> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_lock_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!mutex._lock.load()); }));
    return (1);
}

// TH-GA-09
FT_TEST(test_threading_th_ga_09)
{
    pt_recursive_mutex mutex;
    ft_recursive_lock_guard owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_recursive_lock_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!mutex._lock.load()); }));
    return (1);
}

// TH-GA-10
FT_TEST(test_threading_th_ga_10)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    ft_recursive_lock_guard owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_recursive_lock_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex); },
        [&]() { return (!mutex._lock.load()); }));
    return (1);
}

// TH-GA-11
FT_TEST(test_threading_th_ga_11)
{
    pt_recursive_mutex mutex;
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    ft_recursive_mutex_pair_guard owner;
    math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_recursive_mutex_pair_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex, second); },
        [&]() { return (!mutex._lock.load() && !second.lockState() && trace.used == 0U); }));
    return (1);
}

// TH-GA-12
FT_TEST(test_threading_th_ga_12)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    ft_recursive_mutex_pair_guard owner;
    math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_recursive_mutex_pair_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(mutex, second); },
        [&]() { return (!mutex._lock.load() && !second.lockState() && trace.used == 0U); }));
    return (1);
}

// TH-GA-13
FT_TEST(test_threading_th_ga_13)
{
    pt_recursive_mutex mutex;
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    ft_recursive_mutex_pair_guard owner;
    math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_recursive_mutex_pair_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(second, mutex); },
        [&]() { return (!mutex._lock.load() && !second.lockState() && trace.used == 0U); }));
    return (1);
}

// TH-GA-14
FT_TEST(test_threading_th_ga_14)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.destroy());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    ft_recursive_mutex_pair_guard owner;
    math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_recursive_mutex_pair_guard::initialize",
        "pt_recursive_mutex::", [&]() { (void)owner.initialize(second, mutex); },
        [&]() { return (!mutex._lock.load() && !second.lockState() && trace.used == 0U); }));
    return (1);
}

// GR-X02
FT_TEST(test_threading_gr_x02)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    {
        ft_lock_guard<pt_mutex> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(true, mutex.lockState());
        FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    }
    FT_ASSERT_EQ(false, mutex.lockState());
    return (1);
}

// GR-X03
FT_TEST(test_threading_gr_x03)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_lock_guard<pt_recursive_mutex> owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(2U, mutex._lock_depth.load());
        FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// GR-X06
FT_TEST(test_threading_gr_x06)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_recursive_lock_guard owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex));
        FT_ASSERT_EQ(2U, mutex._lock_depth.load());
        FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// GR-X04
FT_TEST(test_threading_gr_x04)
{
    pt_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_lock_guard<pt_mutex> owner;
        const auto previous = pt_mutex_fail_lock_for_test;
        pt_mutex_fail_lock_for_test = &mutex;
        const auto status = owner.initialize(mutex);
        const auto consumed = !pt_mutex_fail_lock_for_test;
        pt_mutex_fail_lock_for_test = previous;
        FT_ASSERT(consumed);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    }
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(true, mutex.lockState());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// GR-X05
FT_TEST(test_threading_gr_x05)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_lock_guard<pt_recursive_mutex> owner;
        math_lock_trace trace(&mutex, ft_nullptr, &mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.initialize(mutex);
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    }
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// GR-X07
FT_TEST(test_threading_gr_x07)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_recursive_lock_guard owner;
        math_lock_trace trace(&mutex, ft_nullptr, &mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const auto status = owner.initialize(mutex);
        trace.stop();
        FT_ASSERT(trace.matches("a"));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    }
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// GR-X08
FT_TEST(test_threading_gr_x08)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    char order[16] = {};
    {
        math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
        {
            ft_recursive_mutex_pair_guard owner;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
            FT_ASSERT_EQ(2U, mutex._lock_depth.load());
            FT_ASSERT_EQ(2U, second._lock_depth.load());
        }
        trace.stop();
        FT_ASSERT(trace.matches("aAbB21") || trace.matches("bBaA12"));
        std::memcpy(order, trace.events, 7U);
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    {
        math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
        {
            ft_recursive_mutex_pair_guard owner;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(second, mutex));
            FT_ASSERT_EQ(2U, mutex._lock_depth.load());
            FT_ASSERT_EQ(2U, second._lock_depth.load());
        }
        trace.stop();
        FT_ASSERT(trace.matches("aAbB21") || trace.matches("bBaA12"));
        FT_ASSERT_EQ(0, std::strcmp(order, trace.events));
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// GR-X09
FT_TEST(test_threading_gr_x09)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    char order[16] = {};
    {
        math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
        {
            ft_recursive_mutex_pair_guard owner;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(second, mutex));
            FT_ASSERT_EQ(2U, mutex._lock_depth.load());
            FT_ASSERT_EQ(2U, second._lock_depth.load());
        }
        trace.stop();
        FT_ASSERT(trace.matches("aAbB21") || trace.matches("bBaA12"));
        std::memcpy(order, trace.events, 7U);
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    {
        math_lock_trace trace(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
        {
            ft_recursive_mutex_pair_guard owner;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, second));
            FT_ASSERT_EQ(2U, mutex._lock_depth.load());
            FT_ASSERT_EQ(2U, second._lock_depth.load());
        }
        trace.stop();
        FT_ASSERT(trace.matches("aAbB21") || trace.matches("bBaA12"));
        FT_ASSERT_EQ(0, std::strcmp(order, trace.events));
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// GR-X10
FT_TEST(test_threading_gr_x10)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    {
        ft_recursive_mutex_pair_guard owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mutex, mutex));
        FT_ASSERT_EQ(2U, mutex._lock_depth.load());
    }
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT(mutex.is_owned_by_thread(pt_thread_self()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    return (1);
}

// GR-X11
FT_TEST(test_threading_gr_x11)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    const pt_recursive_mutex *first = ft_nullptr;
    {
        math_lock_trace order(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
        {
            ft_recursive_mutex_pair_guard initial;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, initial.initialize(mutex, second));
        }
        order.stop();
        FT_ASSERT(order.matches("aAbB21") || order.matches("bBaA12"));
        first = &mutex;
        if (order.events[0] == 'b')
            first = &second;
    }
    const auto *last = &second;
    if (first == &second)
        last = &mutex;
    math_lock_trace trace(first, last, first, FT_ERR_IO);
    {
        ft_recursive_mutex_pair_guard owner;
        FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(mutex, second));
        FT_ASSERT_EQ(1U, mutex._lock_depth.load());
        FT_ASSERT_EQ(1U, second._lock_depth.load());
    }
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}

// GR-X12
FT_TEST(test_threading_gr_x12)
{
    pt_recursive_mutex mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.initialize());
    pt_recursive_mutex second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.lock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.lock());
    const pt_recursive_mutex *first = ft_nullptr;
    {
        math_lock_trace order(&mutex, &second, ft_nullptr, FT_ERR_INTERNAL, 0U);
        {
            ft_recursive_mutex_pair_guard initial;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, initial.initialize(mutex, second));
        }
        order.stop();
        FT_ASSERT(order.matches("aAbB21") || order.matches("bBaA12"));
        first = &mutex;
        if (order.events[0] == 'b')
            first = &second;
    }
    const auto *last = &second;
    if (first == &second)
        last = &mutex;
    math_lock_trace trace(first, last, last, FT_ERR_IO);
    {
        ft_recursive_mutex_pair_guard owner;
        FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(mutex, second));
        FT_ASSERT_EQ(1U, mutex._lock_depth.load());
        FT_ASSERT_EQ(1U, second._lock_depth.load());
    }
    trace.stop();
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(1U, mutex._lock_depth.load());
    FT_ASSERT_EQ(1U, second._lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mutex.unlock());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.unlock());
    return (1);
}
