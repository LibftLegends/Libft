#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/PThread/pthread_lock_tracking.hpp"
#include <cerrno>
#include <ctime>
#include <limits>
#include <thread>

namespace
{
struct join_script
{
    int32_t id{};
    int32_t attempts{};
    int32_t waits{};
    int32_t clocks{};
    int32_t cleanups{};
    timespec deadline{};
    static int32_t notify_thread_exit(pt_thread_id_type);
};
thread_local join_script script{};

int32_t join_script::notify_thread_exit(pt_thread_id_type)
{
    ++script.cleanups;
    return (0);
}

int32_t refused_join(pthread_t, void **)
{
    ++script.attempts;
    return (EDEADLK);
}

int32_t refused_detach(pthread_t)
{
    ++script.attempts;
    return (EINVAL);
}

#ifdef __linux__
int32_t join_clock(clockid_t, timespec *out)
{
    ++script.clocks;
    if (script.id == 9)
    {
        errno = EIO;
        return (-1);
    }
    out->tv_sec = 10;
    if (script.id == 10)
        out->tv_sec = std::numeric_limits<time_t>::max();
    out->tv_nsec = 950000000;
    return (0);
}

int32_t join_deadline(pthread_t, void **, const timespec *deadline)
{
    ++script.attempts;
    script.deadline = *deadline;
    return (ETIMEDOUT);
}
#endif

#ifdef _WIN32
HANDLE join_handle(pthread_t)
{
    if (script.id == 15)
        return (ft_nullptr);
    return (GetCurrentThread());
}

int32_t join_try(pthread_t, void **out)
{
    ++script.attempts;
    if (script.id == 12)
    {
        *out = &script;
        return (0);
    }
    if (script.id == 13 || script.attempts == 2)
        return (EINVAL);
    return (EBUSY);
}

DWORD join_wait(HANDLE, DWORD)
{
    ++script.waits;
    if (script.id == 16)
        return (WAIT_FAILED);
    return (WAIT_OBJECT_0);
}
#endif

struct held_worker
{
    std::atomic<ft_bool> release{};
    pthread_t thread{};
    ft_bool started{};

    int32_t start()
    {
        const auto status = pthread_create(&thread, ft_nullptr, [](void *context) -> void *
        {
            auto *worker = static_cast<held_worker *>(context);
            while (!worker->release.load())
                std::this_thread::yield();
            return (context);
        }, this);
        started = status == 0;
        return (status);
    }

    int32_t finish()
    {
        release.store(FT_TRUE);
        void *result = ft_nullptr;
        if (pthread_join(thread, &result))
            return (0);
        started = FT_FALSE;
        return (result == this);
    }

    ~held_worker()
    {
        if (started)
            (void)finish();
    }
};
}

#define pt_thread_join observed_join
#define pt_thread_timed_join observed_timed_join
#define pt_thread_detach observed_detach
#define pthread_join refused_join
#define pthread_detach refused_detach
#define pt_lock_tracking join_script
#ifdef _WIN32
# define pthread_gethandle join_handle
# define _pthread_tryjoin join_try
# define WaitForSingleObject join_wait
#elif defined(__linux__)
# define clock_gettime join_clock
# define pthread_timedjoin_np join_deadline
#endif
#include "../../Modules/Concurrency/PThread/concurrency_pthread_thread_join.cpp"
#include "../../Modules/Concurrency/PThread/concurrency_pthread_thread_detach.cpp"
#undef pthread_timedjoin_np
#undef clock_gettime
#undef WaitForSingleObject
#undef _pthread_tryjoin
#undef pthread_gethandle
#undef pt_lock_tracking
#undef pthread_detach
#undef pthread_join
#undef pt_thread_detach
#undef pt_thread_timed_join
#undef pt_thread_join

// PTP-06
FT_TEST(test_pthread_join_zero_id)
{
    script = {};
    script.id = 6;
    FT_ASSERT_EQ(ESRCH, observed_timed_join(pthread_t{}, ft_nullptr, 10));
    FT_ASSERT_EQ(0, script.clocks);
    FT_ASSERT_EQ(0, script.attempts);
    return (1);
}

// PTP-07
FT_TEST(test_pthread_join_negative)
{
    script = {};
    script.id = 7;
    held_worker worker;
    FT_ASSERT_EQ(0, worker.start());
    FT_ASSERT_EQ(EINVAL, observed_timed_join(worker.thread, ft_nullptr, -1));
    FT_ASSERT_EQ(0, script.attempts);
    FT_ASSERT_EQ(0, script.cleanups);
    FT_ASSERT_EQ(1, worker.finish());
    return (1);
}

// PTP-08
FT_TEST(test_pthread_join_native_error)
{
    script = {};
    script.id = 8;
    held_worker worker;
    FT_ASSERT_EQ(0, worker.start());
    FT_ASSERT_EQ(EDEADLK, observed_join(worker.thread, ft_nullptr));
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(0, script.cleanups);
    FT_ASSERT_EQ(1, worker.finish());
    return (1);
}

// PTP-18
FT_TEST(test_pthread_join_detach_error)
{
    script = {};
    script.id = 18;
    held_worker worker;
    FT_ASSERT_EQ(0, worker.start());
    FT_ASSERT_EQ(EINVAL, observed_detach(worker.thread));
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(0, script.cleanups);
    FT_ASSERT_EQ(1, worker.finish());
    return (1);
}

#ifdef __linux__

// PTP-09
FT_TEST(test_pthread_join_clock_error)
{
    script = {};
    script.id = 9;
    FT_ASSERT_EQ(EIO, observed_timed_join(pthread_self(), ft_nullptr, 50));
    FT_ASSERT_EQ(1, script.clocks);
    FT_ASSERT_EQ(0, script.attempts);
    return (1);
}

// PTP-10
FT_TEST(test_pthread_join_clock_overflow)
{
    script = {};
    script.id = 10;
    FT_ASSERT_EQ(EINVAL, observed_timed_join(pthread_self(), ft_nullptr, 1000));
    FT_ASSERT_EQ(1, script.clocks);
    FT_ASSERT_EQ(0, script.attempts);
    return (1);
}

// PTP-11
FT_TEST(test_pthread_join_carry)
{
    script = {};
    script.id = 11;
    FT_ASSERT_EQ(ETIMEDOUT, observed_timed_join(pthread_self(), ft_nullptr, 125));
    FT_ASSERT_EQ(1, script.clocks);
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(11, script.deadline.tv_sec);
    FT_ASSERT_EQ(75000000L, script.deadline.tv_nsec);
    return (1);
}
#endif
#ifdef _WIN32

// PTP-12
FT_TEST(test_pthread_join_immediate)
{
    script = {};
    script.id = 12;
    void *out = ft_nullptr;
    FT_ASSERT_EQ(0, observed_timed_join(pthread_self(), &out, 100));
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(0, script.waits);
    FT_ASSERT_EQ(1, script.cleanups);
    FT_ASSERT(out == &script);
    return (1);
}

// PTP-13
FT_TEST(test_pthread_join_terminal)
{
    script = {};
    script.id = 13;
    void *out = ft_nullptr;
    FT_ASSERT_EQ(EINVAL, observed_timed_join(pthread_self(), &out, 100));
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(0, script.waits);
    FT_ASSERT_EQ(0, script.cleanups);
    return (1);
}

// PTP-14
FT_TEST(test_pthread_join_poll)
{
    script = {};
    script.id = 14;
    void *out = ft_nullptr;
    FT_ASSERT_EQ(ETIMEDOUT, observed_timed_join(pthread_self(), &out, 0));
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(0, script.waits);
    FT_ASSERT_EQ(0, script.cleanups);
    return (1);
}

// PTP-15
FT_TEST(test_pthread_join_missing_handle)
{
    script = {};
    script.id = 15;
    void *out = ft_nullptr;
    FT_ASSERT_EQ(ESRCH, observed_timed_join(pthread_self(), &out, 100));
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(0, script.waits);
    FT_ASSERT_EQ(0, script.cleanups);
    return (1);
}

// PTP-16
FT_TEST(test_pthread_join_wait_error)
{
    script = {};
    script.id = 16;
    void *out = ft_nullptr;
    FT_ASSERT_EQ(ESRCH, observed_timed_join(pthread_self(), &out, 100));
    FT_ASSERT_EQ(1, script.attempts);
    FT_ASSERT_EQ(1, script.waits);
    FT_ASSERT_EQ(0, script.cleanups);
    return (1);
}

// PTP-17
FT_TEST(test_pthread_join_retry_error)
{
    script = {};
    script.id = 17;
    void *out = ft_nullptr;
    FT_ASSERT_EQ(EINVAL, observed_timed_join(pthread_self(), &out, 100));
    FT_ASSERT_EQ(2, script.attempts);
    FT_ASSERT_EQ(1, script.waits);
    FT_ASSERT_EQ(0, script.cleanups);
    return (1);
}
#endif
