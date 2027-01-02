#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_wait_test_hooks.hpp"
#if !defined(_WIN32) && !defined(_WIN64) && !defined(__linux__)
# include <limits>
# include <chrono>
# include <thread>

namespace
{
struct condition_probe
{
    inline static thread_local condition_probe *active = ft_nullptr;
    cmp_wait_native_calls saved = g_cmp_wait_native;
    std::atomic<uint32_t> words[1025]{};
    std::atomic<uint32_t> ready{0U};
    int32_t id;
    int32_t locks = 0;
    int32_t unlocks = 0;
    int32_t inits = 0;
    int32_t destroys = 0;
    int32_t allocations = 0;
    int32_t frees = 0;
    int32_t signals = 0;
    int32_t broadcasts = 0;
    int32_t waits = 0;
    int32_t nested = FT_ERR_INVALID_STATE;
    ft_bool valid = FT_TRUE;
    pthread_cond_t *first = ft_nullptr;
    void *heap = ft_nullptr;

    static int read_time(clockid_t clock, timespec *out) noexcept
    {
        if (clock != CLOCK_REALTIME)
            active->valid = FT_FALSE;
        if (active->id == 23)
        {
            errno = ENOMEM;
            return (-1);
        }
        if (active->id == 32)
            return (clock_gettime(clock, out));
        out->tv_sec = 10;
        if (active->id == 25)
            out->tv_sec = std::numeric_limits<time_t>::max();
        out->tv_nsec = 900000000L;
        return (0);
    }

    static int lock(pthread_mutex_t *mutex) noexcept
    {
        ++active->locks;
        if (active->id == 26)
            return (ENOMEM);
        if (active->id == 27)
            active->words[0].store(1U);
        return (pthread_mutex_lock(mutex));
    }

    static int unlock(pthread_mutex_t *mutex) noexcept
    {
        ++active->unlocks;
        return (pthread_mutex_unlock(mutex));
    }

    static void *allocate(std::size_t size) noexcept
    {
        ++active->allocations;
        if (active->id == 29)
            return (ft_nullptr);
        active->heap = std::malloc(size);
        return (active->heap);
    }

    static void discard(void *ptr) noexcept
    {
        if (!ptr || ptr != active->heap)
        {
            active->valid = FT_FALSE;
            return ;
        }
        ++active->frees;
        active->heap = ft_nullptr;
        std::free(ptr);
    }

    static int init(pthread_cond_t *cond, const pthread_condattr_t *attr) noexcept
    {
        condition_probe &p = *active;
        ++p.inits;
        if (p.inits == 1)
            p.first = cond;
        else if ((p.id == 30) == (p.first == cond))
            p.valid = FT_FALSE;
        if ((p.id == 28 && p.inits == 1) || (p.id == 30 && p.inits == 2))
            return (ENOMEM);
        return (pthread_cond_init(cond, attr));
    }

    static int destroy(pthread_cond_t *cond) noexcept
    {
        ++active->destroys;
        if (cond != active->first)
            active->valid = FT_FALSE;
        return (pthread_cond_destroy(cond));
    }

    static int signal(pthread_cond_t *cond) noexcept
    {
        ++active->signals;
        if (cond != active->first)
            active->valid = FT_FALSE;
        if (active->id == 37)
            return (ENOMEM);
        return (0);
    }

    static int broadcast(pthread_cond_t *cond) noexcept
    {
        ++active->broadcasts;
        if (cond != active->first)
            active->valid = FT_FALSE;
        return (ENOMEM);
    }

    static uintptr_t bucket(std::atomic<uint32_t> *address)
    {
        const uintptr_t word = reinterpret_cast<uintptr_t>(address) / alignof(std::atomic<uint32_t>);
        return ((word ^ (word >> 5U)) & 31U);
    }

    void during_wait()
    {
        if (id == 37)
            nested = cmp_thread_wake_one_uint32(words);
        else if (id == 38)
            nested = cmp_thread_wake_all_uint32(words);
        else
        {
            uint32_t index = 0;
            if (id != 31)
            {
                ++index;
                while (index < 1025 && bucket(words + index) != bucket(words))
                    ++index;
                if (index == 1025)
                {
                    valid = FT_FALSE;
                    return ;
                }
            }
            nested = cmp_thread_wait_uint32_timed(words + index, 0U, 250U);
            if (destroys || cmp_thread_wake_one_uint32(words) != FT_ERR_SUCCESS)
                valid = FT_FALSE;
        }
    }

    static int wait(pthread_cond_t *cond, pthread_mutex_t *mutex, const timespec *deadline)
    {
        condition_probe &p = *active;
        ++p.waits;
        if (cond != p.first)
            p.valid = FT_FALSE;
        if (p.id == 32)
        {
            p.ready.store(1U);
            return (pthread_cond_timedwait(cond, mutex, deadline));
        }
        if (deadline->tv_sec != 11 || deadline->tv_nsec != 150000000L)
            p.valid = FT_FALSE;
        if (p.waits == 1 && ((p.id >= 29 && p.id <= 31) || p.id >= 37))
        {
            // Model the mutex release during a wait while retaining the registration.
            pthread_mutex_unlock(mutex);
            p.during_wait();
            pthread_mutex_lock(mutex);
        }
        if (p.id == 34)
            p.words[0].store(1U);
        if (p.id == 35)
            return (ENOMEM);
        return (ETIMEDOUT);
    }

    void install()
    {
        active = this;
        g_cmp_wait_native.clock_gettime = read_time;
        g_cmp_wait_native.mutex_lock = lock;
        g_cmp_wait_native.mutex_unlock = unlock;
        g_cmp_wait_native.cond_init = init;
        g_cmp_wait_native.cond_destroy = destroy;
        g_cmp_wait_native.cond_timedwait = wait;
        g_cmp_wait_native.cond_signal = signal;
        g_cmp_wait_native.cond_broadcast = broadcast;
        g_cmp_wait_native.malloc = allocate;
        g_cmp_wait_native.free = discard;
    }

    static void *worker(void *data)
    {
        condition_probe *p = static_cast<condition_probe *>(data);
        p->install();
        (void)cmp_thread_wait_uint32_timed(p->words, 0U, 3000U);
        return (ft_nullptr);
    }

    explicit condition_probe(int32_t script) : id(script)
    {
        install();
    }

    ~condition_probe()
    {
        g_cmp_wait_native = saved;
        active = ft_nullptr;
    }
};
}

// CWT-23
FT_TEST(test_cmp_wait_contract_clock_error)
{
    condition_probe p(23);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(0, p.locks);
    FT_ASSERT_EQ(0, p.unlocks);
    FT_ASSERT_EQ(0, p.inits);
    FT_ASSERT_EQ(0, p.destroys);
    FT_ASSERT_EQ(0, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-24
FT_TEST(test_cmp_wait_contract_deadline_carry)
{
    condition_probe p(24);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(1, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-25
FT_TEST(test_cmp_wait_contract_deadline_overflow)
{
    condition_probe p(25);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(0, p.locks);
    FT_ASSERT_EQ(0, p.unlocks);
    FT_ASSERT_EQ(0, p.inits);
    FT_ASSERT_EQ(0, p.destroys);
    FT_ASSERT_EQ(0, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-26
FT_TEST(test_cmp_wait_contract_lock_error)
{
    condition_probe p(26);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(0, p.unlocks);
    FT_ASSERT_EQ(0, p.inits);
    FT_ASSERT_EQ(0, p.destroys);
    FT_ASSERT_EQ(0, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-27
FT_TEST(test_cmp_wait_contract_locked_recheck)
{
    condition_probe p(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(1, p.unlocks);
    FT_ASSERT_EQ(0, p.inits);
    FT_ASSERT_EQ(0, p.destroys);
    FT_ASSERT_EQ(0, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-28
FT_TEST(test_cmp_wait_contract_inline_reuse)
{
    condition_probe p(28);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(1, p.unlocks);
    FT_ASSERT_EQ(0, p.waits);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(2, p.locks);
    FT_ASSERT_EQ(2, p.unlocks);
    FT_ASSERT_EQ(2, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(0, p.allocations);
    FT_ASSERT_EQ(0, p.frees);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-29
FT_TEST(test_cmp_wait_contract_collision_allocation)
{
    condition_probe p(29);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, p.nested);
    FT_ASSERT_EQ(3, p.locks);
    FT_ASSERT_EQ(3, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(1, p.allocations);
    FT_ASSERT_EQ(0, p.frees);
    FT_ASSERT_EQ(1, p.signals);
    FT_ASSERT_EQ(0, p.broadcasts);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-30
FT_TEST(test_cmp_wait_contract_collision_init)
{
    condition_probe p(30);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, p.nested);
    FT_ASSERT_EQ(3, p.locks);
    FT_ASSERT_EQ(3, p.unlocks);
    FT_ASSERT_EQ(2, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(1, p.allocations);
    FT_ASSERT_EQ(1, p.frees);
    FT_ASSERT_EQ(1, p.signals);
    FT_ASSERT_EQ(0, p.broadcasts);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-31
FT_TEST(test_cmp_wait_contract_shared_lifetime)
{
    condition_probe p(31);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, p.nested);
    FT_ASSERT_EQ(3, p.locks);
    FT_ASSERT_EQ(3, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(2, p.waits);
    FT_ASSERT_EQ(0, p.allocations);
    FT_ASSERT_EQ(0, p.frees);
    FT_ASSERT_EQ(1, p.signals);
    FT_ASSERT_EQ(0, p.broadcasts);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-32
FT_TEST(test_cmp_wait_contract_cancellation)
{
    condition_probe p(32);
    pthread_t thread;
    FT_ASSERT_EQ(0, pthread_create(&thread, ft_nullptr, condition_probe::worker, &p));
    const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    while (!p.ready.load() && std::chrono::steady_clock::now() < limit)
        std::this_thread::yield();
    const int32_t cancelled = pthread_cancel(thread);
    void *result = ft_nullptr;
    FT_ASSERT_EQ(0, pthread_join(thread, &result));
    FT_ASSERT_EQ(0, cancelled);
    FT_ASSERT_EQ(1U, p.ready.load());
    FT_ASSERT(result == PTHREAD_CANCELED);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.unlocks);
    p.id = 33;
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(2, p.locks);
    FT_ASSERT_EQ(2, p.unlocks);
    FT_ASSERT_EQ(2, p.inits);
    FT_ASSERT_EQ(2, p.destroys);
    FT_ASSERT_EQ(2, p.waits);
    FT_ASSERT_EQ(0, p.allocations);
    FT_ASSERT_EQ(0, p.frees);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-33
FT_TEST(test_cmp_wait_contract_timeout_cleanup)
{
    condition_probe p(33);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(1, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-34
FT_TEST(test_cmp_wait_contract_timeout_recheck)
{
    condition_probe p(34);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(1, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-35
FT_TEST(test_cmp_wait_contract_wait_failure)
{
    condition_probe p(35);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(1, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-36
FT_TEST(test_cmp_wait_contract_unused_address)
{
    condition_probe p(36);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_thread_wake_one_uint32(p.words));
    FT_ASSERT_EQ(1, p.locks);
    FT_ASSERT_EQ(1, p.unlocks);
    FT_ASSERT_EQ(0, p.inits);
    FT_ASSERT_EQ(0, p.destroys);
    FT_ASSERT_EQ(0, p.waits);
    FT_ASSERT_EQ(0, p.signals);
    FT_ASSERT_EQ(0, p.broadcasts);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-37
FT_TEST(test_cmp_wait_contract_signal_error)
{
    condition_probe p(37);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, p.nested);
    FT_ASSERT_EQ(2, p.locks);
    FT_ASSERT_EQ(2, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(1, p.signals);
    FT_ASSERT_EQ(0, p.broadcasts);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CWT-38
FT_TEST(test_cmp_wait_contract_broadcast_error)
{
    condition_probe p(38);
    FT_ASSERT_EQ(FT_ERR_TIMEOUT, cmp_thread_wait_uint32_timed(p.words, 0U, 250U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, p.nested);
    FT_ASSERT_EQ(2, p.locks);
    FT_ASSERT_EQ(2, p.unlocks);
    FT_ASSERT_EQ(1, p.inits);
    FT_ASSERT_EQ(1, p.destroys);
    FT_ASSERT_EQ(1, p.waits);
    FT_ASSERT_EQ(0, p.signals);
    FT_ASSERT_EQ(1, p.broadcasts);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif
