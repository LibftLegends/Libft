#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <cerrno>
#include <limits>
#include <new>
#include <ctime>
#include <mutex>
#include "../../Modules/PThread/condition.hpp"
#undef CONDITION_HPP

namespace
{
struct condition_script
{
    int32_t id{};
    int32_t destroyed{};
    int32_t allocated{};
    int32_t released{};
    int32_t mutex_init{};
    int32_t cond_init{};
    int32_t clocks{};
    int32_t locks{};
    int32_t unlocks{};
    int32_t waits{};
    int32_t signals{};
    int32_t broadcasts{};
    timespec deadline{};
    pthread_mutex_t *target{};
    pt_mutex *caller{};
    ft_bool dropped{};
};
thread_local condition_script cv{};

int32_t cv_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr)
{
    ++cv.mutex_init;
    cv.target = mutex;
    if (cv.id == 6)
        return (ENOMEM);
    return (pthread_mutex_init(mutex, attr));
}

int32_t cv_cond(pthread_cond_t *cond, const pthread_condattr_t *attr)
{
    ++cv.cond_init;
    return (pt_cond_init(cond, attr));
}

int32_t cv_release(pthread_cond_t *cond)
{
    cv.destroyed = cv.destroyed * 10 + 1;
    return (pt_cond_destroy(cond));
}

int32_t cv_destroy(pthread_mutex_t *mutex)
{
    cv.destroyed = cv.destroyed * 10 + 2;
    return (pthread_mutex_destroy(mutex));
}

int32_t cv_lock(pthread_mutex_t *mutex)
{
    ++cv.locks;
    if (cv.id == 12 || cv.id == 13 || cv.id == 20 || cv.id == 21)
        return (EIO);
    return (pthread_mutex_lock(mutex));
}

int32_t cv_unlock(pthread_mutex_t *mutex)
{
    ++cv.unlocks;
    const auto status = pthread_mutex_unlock(mutex);
    if (!status && (cv.id == 18 || cv.id == 19 || cv.id == 24))
        return (EIO);
    return (status);
}

int32_t cv_clock(int32_t, timespec *now)
{
    ++cv.clocks;
    if (cv.id == 9)
    {
        errno = EIO;
        return (-1);
    }
    now->tv_sec = 10;
    now->tv_nsec = 900000000;
    if (cv.id == 11)
        now->tv_sec = std::numeric_limits<time_t>::max();
    return (0);
}

int32_t cv_wait(pthread_cond_t *, pthread_mutex_t *, const timespec *deadline = ft_nullptr)
{
    ++cv.waits;
    cv.dropped = !cv.caller->is_owned_by_thread(pt_thread_self());
    if (deadline)
        cv.deadline = *deadline;
    if (cv.id == 16 || cv.id == 17)
        pt_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    if (cv.id == 17)
        return (ETIMEDOUT);
    if (cv.id == 14 || cv.id == 15)
        return (EIO);
    return (0);
}

int32_t cv_signal(pthread_cond_t *)
{
    ++cv.signals;
    if (cv.id == 22)
        return (EIO);
    return (0);
}

int32_t cv_broadcast(pthread_cond_t *)
{
    ++cv.broadcasts;
    if (cv.id == 23)
        return (EIO);
    return (0);
}
}

class condition_probe_mutex : public pt_mutex
{
    public:
        static void *operator new(std::size_t count, const std::nothrow_t &) noexcept
        {
            ++cv.allocated;
            if (cv.id == 3)
                return (ft_nullptr);
            return (::operator new(count, std::nothrow));
        }

        static void operator delete(void *storage) noexcept
        {
            ++cv.released;
            ::operator delete(storage);
            return ;
        }
};

#define pt_condition_variable observed_condition
#define pt_mutex condition_probe_mutex
#include "../../Modules/PThread/condition.hpp"
#define pthread_mutex_init cv_init
#define pt_cond_init cv_cond
#define pt_cond_destroy cv_release
#define pthread_mutex_destroy cv_destroy
#define pthread_mutex_lock cv_lock
#define pthread_mutex_unlock cv_unlock
#define clock_gettime cv_clock
#define pt_cond_wait cv_wait
#define pthread_cond_timedwait cv_wait
#define pt_cond_signal cv_signal
#define pt_cond_broadcast cv_broadcast
#include "../../Modules/Concurrency/PThread/concurrency_pthread_condition_variable.cpp"
#undef pt_cond_broadcast
#undef pt_cond_signal
#undef pthread_cond_timedwait
#undef pt_cond_wait
#undef clock_gettime
#undef pthread_mutex_unlock
#undef pthread_mutex_lock
#undef pthread_mutex_destroy
#undef pt_cond_destroy
#undef pt_cond_init
#undef pthread_mutex_init
#undef pt_mutex
#undef pt_condition_variable

// PCV-01
FT_TEST(test_pthread_condition_unused)
{
    cv = {};
    cv.id = 1;
    {
        observed_condition condition;
    }
    FT_ASSERT_EQ(0, cv.destroyed);
    return (1);
}

// PCV-02
FT_TEST(test_pthread_condition_quiescent)
{
    cv = {};
    cv.id = 2;
    {
        observed_condition condition;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.signal());
    }
    FT_ASSERT_EQ(12, cv.destroyed);
    return (1);
}

// PCV-03
FT_TEST(test_pthread_condition_outer_allocation)
{
    cv = {};
    cv.id = 3;
    observed_condition condition;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, condition.enable_thread_safety());
    FT_ASSERT_EQ(1, cv.allocated);
    FT_ASSERT(!condition.is_thread_safe());
    cv.id = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.enable_thread_safety());
    FT_ASSERT(condition.is_thread_safe());
    return (1);
}

// PCV-04
FT_TEST(test_pthread_condition_repeat_enable)
{
    cv = {};
    cv.id = 4;
    observed_condition condition;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.enable_thread_safety());
    const auto *first = condition._state_mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.enable_thread_safety());
    FT_ASSERT(first && first == condition._state_mutex);
    FT_ASSERT_EQ(1, cv.allocated);
    return (1);
}

// PCV-05
FT_TEST(test_pthread_condition_repeat_disable)
{
    cv = {};
    cv.id = 5;
    observed_condition condition;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.disable_thread_safety());
    FT_ASSERT_EQ(1, cv.released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.disable_thread_safety());
    FT_ASSERT_EQ(1, cv.released);
    FT_ASSERT(!condition.is_thread_safe());
    return (1);
}

// PCV-06
FT_TEST(test_pthread_condition_native_init)
{
    cv = {};
    cv.id = 6;
    observed_condition condition;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(ENOMEM), condition.signal());
    FT_ASSERT(cv.target == &condition._mutex);
    FT_ASSERT_EQ(1, cv.mutex_init);
    FT_ASSERT_EQ(0, cv.cond_init);
    FT_ASSERT(!condition._mutex_initialised && !condition._condition_initialised.load());
    cv.id = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, condition.signal());
    FT_ASSERT_EQ(2, cv.mutex_init);
    FT_ASSERT_EQ(1, cv.cond_init);
    FT_ASSERT(condition._mutex_initialised && condition._condition_initialised.load());
    return (1);
}

// PCV-07
FT_TEST(test_pthread_condition_negative_seconds)
{
    cv = {};
    cv.id = 7;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_for(caller, timespec{-1, 0});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(0, cv.waits);
    return (1);
}

// PCV-08
FT_TEST(test_pthread_condition_negative_nanoseconds)
{
    cv = {};
    cv.id = 8;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_for(caller, timespec{0, -1});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(0, cv.waits);
    return (1);
}

// PCV-09
FT_TEST(test_pthread_condition_clock_error)
{
    cv = {};
    cv.id = 9;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_for(caller, timespec{0, 250000000});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(1, cv.clocks);
    FT_ASSERT_EQ(0, cv.waits);
    return (1);
}

// PCV-10
FT_TEST(test_pthread_condition_carry)
{
    cv = {};
    cv.id = 10;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_for(caller, timespec{0, 250000000});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(1, cv.clocks);
    FT_ASSERT_EQ(1, cv.waits);
    FT_ASSERT_EQ(11, cv.deadline.tv_sec);
    FT_ASSERT_EQ(150000000L, cv.deadline.tv_nsec);
    FT_ASSERT(cv.dropped);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-11
FT_TEST(test_pthread_condition_carry_overflow)
{
    cv = {};
    cv.id = 11;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_for(caller, timespec{0, 250000000});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(1, cv.clocks);
    FT_ASSERT_EQ(0, cv.waits);
    return (1);
}

// PCV-12
FT_TEST(test_pthread_condition_wait_lock)
{
    cv = {};
    cv.id = 12;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait(caller);
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(0, cv.waits);
    FT_ASSERT_EQ(1, cv.locks);
    FT_ASSERT_EQ(0, cv.unlocks);
    return (1);
}

// PCV-13
FT_TEST(test_pthread_condition_timed_lock)
{
    cv = {};
    cv.id = 13;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_until(caller, timespec{11, 0});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(0, cv.waits);
    FT_ASSERT_EQ(1, cv.locks);
    FT_ASSERT_EQ(0, cv.unlocks);
    return (1);
}

// PCV-14
FT_TEST(test_pthread_condition_wait_error)
{
    cv = {};
    cv.id = 14;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait(caller);
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(1, cv.waits);
    FT_ASSERT(cv.dropped);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-15
FT_TEST(test_pthread_condition_timed_error)
{
    cv = {};
    cv.id = 15;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_until(caller, timespec{11, 0});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(1, cv.waits);
    FT_ASSERT(cv.dropped);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-16
FT_TEST(test_pthread_condition_relock)
{
    cv = {};
    cv.id = 16;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait(caller);
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(1, cv.waits);
    FT_ASSERT(cv.dropped);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-17
FT_TEST(test_pthread_condition_timeout_relock)
{
    cv = {};
    cv.id = 17;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_until(caller, timespec{11, 0});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_FALSE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(1, cv.waits);
    FT_ASSERT(cv.dropped);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-18
FT_TEST(test_pthread_condition_wait_unlock)
{
    cv = {};
    cv.id = 18;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait(caller);
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(1, cv.waits);
    FT_ASSERT(cv.dropped);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-19
FT_TEST(test_pthread_condition_timed_unlock)
{
    cv = {};
    cv.id = 19;
    observed_condition condition;
    condition_probe_mutex caller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, caller.lock());
    cv.caller = &caller;
    const auto prior = pt_mutex_lock_override_error_code.load();
    const auto status = condition.wait_until(caller, timespec{11, 0});
    pt_mutex_lock_override_error_code.store(prior);
    const auto owned = caller.is_owned_by_thread(pt_thread_self());
    if (owned)
        (void)caller.unlock();
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
    FT_ASSERT_EQ(FT_TRUE, owned);
    FT_ASSERT_EQ(0, cv.clocks);
    FT_ASSERT_EQ(1, cv.waits);
    FT_ASSERT(cv.dropped);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-20
FT_TEST(test_pthread_condition_signal_lock)
{
    cv = {};
    cv.id = 20;
    observed_condition condition;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), condition.signal());
    FT_ASSERT_EQ(1, cv.locks);
    FT_ASSERT_EQ(0, cv.signals);
    FT_ASSERT_EQ(0, cv.broadcasts);
    FT_ASSERT_EQ(0, cv.unlocks);
    return (1);
}

// PCV-21
FT_TEST(test_pthread_condition_broadcast_lock)
{
    cv = {};
    cv.id = 21;
    observed_condition condition;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), condition.broadcast());
    FT_ASSERT_EQ(1, cv.locks);
    FT_ASSERT_EQ(0, cv.signals);
    FT_ASSERT_EQ(0, cv.broadcasts);
    FT_ASSERT_EQ(0, cv.unlocks);
    return (1);
}

// PCV-22
FT_TEST(test_pthread_condition_signal_failure)
{
    cv = {};
    cv.id = 22;
    observed_condition condition;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), condition.signal());
    FT_ASSERT_EQ(1, cv.locks);
    FT_ASSERT_EQ(1, cv.signals);
    FT_ASSERT_EQ(0, cv.broadcasts);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-23
FT_TEST(test_pthread_condition_broadcast_failure)
{
    cv = {};
    cv.id = 23;
    observed_condition condition;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), condition.broadcast());
    FT_ASSERT_EQ(1, cv.locks);
    FT_ASSERT_EQ(0, cv.signals);
    FT_ASSERT_EQ(1, cv.broadcasts);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}

// PCV-24
FT_TEST(test_pthread_condition_broadcast_unlock)
{
    cv = {};
    cv.id = 24;
    observed_condition condition;
    FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), condition.broadcast());
    FT_ASSERT_EQ(1, cv.locks);
    FT_ASSERT_EQ(0, cv.signals);
    FT_ASSERT_EQ(1, cv.broadcasts);
    FT_ASSERT_EQ(1, cv.unlocks);
    return (1);
}
