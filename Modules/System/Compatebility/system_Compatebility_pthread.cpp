#include "compatebility_internal.hpp"
#ifdef LIBFT_TEST_BUILD
# include "compatebility_wait_test_hooks.hpp"
# define CMP_WAIT_CALL(field, native) g_cmp_wait_native.field
static void cmp_observe_wait(std::atomic<uint32_t> *address)
{
    if (g_cmp_wait_native.observe != ft_nullptr)
        g_cmp_wait_native.observe(address);
}
#else
# define CMP_WAIT_CALL(field, native) native
# define cmp_observe_wait(address) ((void)0)
#endif
#include <cerrno>
#include <atomic>
#include <cstdlib>
#include "../../Concurrency/PThread/pthread.hpp"

#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#if defined(_WIN32) || defined(_WIN64)
# include <windows.h>
# include <chrono>


static int32_t cmp_thread_map_windows_error(DWORD error_code)
{
    if (error_code == 0)
        return (FT_ERR_INTERNAL);
    return (cmp_map_system_error_to_ft(static_cast<int32_t>(error_code)));
}

int32_t cmp_thread_equal(pthread_t thread1, pthread_t thread2)
{
    return (thread1 == thread2);
}

int32_t cmp_thread_cancel(pthread_t thread)
{
    if (CMP_WAIT_CALL(terminate, TerminateThread)(reinterpret_cast<HANDLE>(thread), 0) == 0)
    {
        return (cmp_thread_map_windows_error(GetLastError()));
    }
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_yield()
{
    SwitchToThread();
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_sleep(uint32_t milliseconds)
{
    Sleep(milliseconds);
    return (FT_ERR_SUCCESS);
}

using cmp_windows_wait_function = BOOL (WINAPI *)(volatile VOID *, PVOID, SIZE_T, DWORD);
using cmp_windows_wake_function = VOID (WINAPI *)(PVOID);

struct cmp_windows_address_wait_api
{
    cmp_windows_wait_function wait;
    cmp_windows_wake_function wake_one;
    cmp_windows_wake_function wake_all;
};

static const cmp_windows_address_wait_api &cmp_get_address_wait_api()
{
    static const cmp_windows_address_wait_api api = []()
    {
        // Resolve at run time so older Windows versions can still use polling.
        const HMODULE module = CMP_WAIT_CALL(load, LoadLibraryExW)(L"api-ms-win-core-synch-l1-2-0.dll",
                ft_nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        cmp_windows_address_wait_api functions{};
        if (module == ft_nullptr)
            return (functions);
        functions.wait = reinterpret_cast<cmp_windows_wait_function>(
                reinterpret_cast<void *>(CMP_WAIT_CALL(resolve, GetProcAddress)(module, "WaitOnAddress")));
        functions.wake_one = reinterpret_cast<cmp_windows_wake_function>(
                reinterpret_cast<void *>(CMP_WAIT_CALL(resolve, GetProcAddress)(module, "WakeByAddressSingle")));
        functions.wake_all = reinterpret_cast<cmp_windows_wake_function>(
                reinterpret_cast<void *>(CMP_WAIT_CALL(resolve, GetProcAddress)(module, "WakeByAddressAll")));
        if (functions.wait == ft_nullptr || functions.wake_one == ft_nullptr
            || functions.wake_all == ft_nullptr)
        {
            CMP_WAIT_CALL(release, FreeLibrary)(module);
            return (cmp_windows_address_wait_api{});
        }
        return (functions);
    }();
    return (api);
}

static int32_t cmp_wait_for_uint32(std::atomic<uint32_t> *address,
    uint32_t expected_value, ft_bool timed, uint64_t timeout_ms)
{
    static_assert(std::atomic<uint32_t>::is_always_lock_free
        && sizeof(std::atomic<uint32_t>) == sizeof(uint32_t),
        "The Windows address wait requires a lock-free four-byte atomic");
    using clock = std::chrono::steady_clock;
    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (address->load() != expected_value)
        return (FT_ERR_SUCCESS);
    if (timed == FT_TRUE && timeout_ms == 0U)
        return (FT_ERR_TIMEOUT);
    const cmp_windows_address_wait_api &api = cmp_get_address_wait_api();
    clock::time_point started;
    if (timed == FT_TRUE)
        started = CMP_WAIT_CALL(now, clock::now)();
    while (address->load() == expected_value)
    {
        DWORD interval = INFINITE;
        bool final_wait = false;
        if (timed == FT_TRUE)
        {
            const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                    CMP_WAIT_CALL(now, clock::now)() - started).count();
            const uint64_t elapsed_ms = static_cast<uint64_t>(elapsed);
            if (elapsed_ms >= timeout_ms)
                return (FT_ERR_TIMEOUT);
            const uint64_t remaining = timeout_ms - elapsed_ms;
            final_wait = (remaining < INFINITE);
            interval = INFINITE - 1U;
            if (final_wait)
                interval = static_cast<DWORD>(remaining);
        }
        if (api.wait == ft_nullptr)
        {
            CMP_WAIT_CALL(sleep, Sleep)(1U);
            cmp_observe_wait(address);
            continue ;
        }
        if (!api.wait(address, &expected_value, sizeof(expected_value), interval))
        {
            const DWORD error = GetLastError();
            if (error != ERROR_TIMEOUT)
                return (cmp_thread_map_windows_error(error));
            if (final_wait)
            {
                if (address->load() == expected_value)
                    return (FT_ERR_TIMEOUT);
                return (FT_ERR_SUCCESS);
            }
        }
        else
            cmp_observe_wait(address);
    }
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_wait_uint32(std::atomic<uint32_t> *address, uint32_t expected_value)
{
    return (cmp_wait_for_uint32(address, expected_value, FT_FALSE, 0U));
}

int32_t cmp_thread_wake_one_uint32(std::atomic<uint32_t> *address)
{
    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const cmp_windows_address_wait_api &api = cmp_get_address_wait_api();
    if (api.wake_one != ft_nullptr)
        api.wake_one(address);
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_wake_all_uint32(std::atomic<uint32_t> *address)
{
    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    const cmp_windows_address_wait_api &api = cmp_get_address_wait_api();
    if (api.wake_all != ft_nullptr)
        api.wake_all(address);
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_wait_uint32_timed(std::atomic<uint32_t> *address,
    uint32_t expected_value, uint64_t timeout_ms)
{
    return (cmp_wait_for_uint32(address, expected_value, FT_TRUE, timeout_ms));
}

#else
# include <sched.h>
# include <unistd.h>
# include <errno.h>
# include <time.h>
# if defined(__linux__)
#  include <linux/futex.h>
#  include <sys/syscall.h>

static int64_t cmp_wait_futex(uint32_t *address, int32_t operation,
    uint32_t value, const timespec *timeout)
{
#  ifdef LIBFT_TEST_BUILD
    if (g_cmp_wait_native.futex != ft_nullptr)
        return (g_cmp_wait_native.futex(address, operation, value, timeout));
#  endif
    return (syscall(SYS_futex, address, operation, value, timeout, NULL, 0));
}

# else
#  include <limits>
#  include "../../Core/Basic/class_nullptr.hpp"

struct cmp_wait_entry
{
    std::atomic<uint32_t> *address;
    pthread_cond_t condition;
    ft_size_t waiter_count;
    cmp_wait_entry **previous_link;
    cmp_wait_entry *next;
};

struct cmp_wait_bucket
{
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    cmp_wait_entry *head = ft_nullptr;
    cmp_wait_entry inline_entry{};
};

struct cmp_wait_registration
{
    cmp_wait_bucket *bucket;
    cmp_wait_entry *entry;
};

static cmp_wait_bucket &cmp_bucket_for_address(const std::atomic<uint32_t> *address) noexcept
{
    constexpr ft_size_t BUCKET_COUNT = 32U;
    static cmp_wait_bucket buckets[BUCKET_COUNT];
    const uintptr_t word = reinterpret_cast<uintptr_t>(address) / alignof(std::atomic<uint32_t>);
    return (buckets[(word ^ (word >> 5U)) & (BUCKET_COUNT - 1U)]);
}

static cmp_wait_entry *cmp_wait_find(const cmp_wait_bucket &bucket,
    const std::atomic<uint32_t> *address) noexcept
{
    cmp_wait_entry *entry = bucket.head;
    while (entry != ft_nullptr && entry->address != address)
        entry = entry->next;
    return (entry);
}

static int32_t cmp_wait_register(cmp_wait_bucket &bucket,
    std::atomic<uint32_t> *address, cmp_wait_entry *&entry) noexcept
{
    entry = cmp_wait_find(bucket, address);
    if (entry != ft_nullptr)
    {
        ++entry->waiter_count;
        return (FT_ERR_SUCCESS);
    }

    entry = &bucket.inline_entry;
    if (entry->address != ft_nullptr)
    {
        entry = static_cast<cmp_wait_entry *>(CMP_WAIT_CALL(malloc, std::malloc)(sizeof(cmp_wait_entry)));
        if (entry == ft_nullptr)
            return (FT_ERR_NO_MEMORY);
    }
    const int32_t init_result = CMP_WAIT_CALL(cond_init, pthread_cond_init)(&entry->condition, ft_nullptr);
    if (init_result != 0)
    {
        if (entry != &bucket.inline_entry)
            CMP_WAIT_CALL(free, std::free)(entry);
        return (cmp_map_system_error_to_ft(init_result));
    }
    entry->address = address;
    entry->waiter_count = 1U;
    entry->previous_link = &bucket.head;
    entry->next = bucket.head;
    if (bucket.head != ft_nullptr)
        bucket.head->previous_link = &entry->next;
    bucket.head = entry;
    return (FT_ERR_SUCCESS);
}

static int32_t cmp_finish_wait(cmp_wait_registration &registration) noexcept
{
    cmp_wait_bucket &bucket = *registration.bucket;
    cmp_wait_entry *entry = registration.entry;
    int32_t destroy_result = 0;
    if (--entry->waiter_count == 0U)
    {
        destroy_result = CMP_WAIT_CALL(cond_destroy, pthread_cond_destroy)(&entry->condition);
        if (destroy_result == 0)
        {
            *entry->previous_link = entry->next;
            if (entry->next != ft_nullptr)
                entry->next->previous_link = entry->previous_link;
            if (entry == &bucket.inline_entry)
                entry->address = ft_nullptr;
            else
                CMP_WAIT_CALL(free, std::free)(entry);
        }
    }
    const int32_t unlock_result = CMP_WAIT_CALL(mutex_unlock, pthread_mutex_unlock)(&bucket.mutex);
    if (destroy_result != 0)
        return (cmp_map_system_error_to_ft(destroy_result));
    return (cmp_map_system_error_to_ft(unlock_result));
}

static void cmp_cancel_registered_wait(void *context) noexcept
{
    auto *registration = static_cast<cmp_wait_registration *>(context);
    (void)cmp_finish_wait(*registration);
    return ;
}

static int32_t cmp_wait_with_condition(std::atomic<uint32_t> *address,
    uint32_t expected_value, const timespec *deadline)
{
    cmp_wait_bucket &bucket = cmp_bucket_for_address(address);
    const int32_t lock_result = CMP_WAIT_CALL(mutex_lock, pthread_mutex_lock)(&bucket.mutex);
    if (lock_result != 0)
        return (cmp_map_system_error_to_ft(lock_result));
    if (address->load() != expected_value)
        return (cmp_map_system_error_to_ft(CMP_WAIT_CALL(mutex_unlock, pthread_mutex_unlock)(&bucket.mutex)));

    cmp_wait_registration registration{&bucket, ft_nullptr};
    const int32_t register_result = cmp_wait_register(bucket, address, registration.entry);
    if (register_result != FT_ERR_SUCCESS)
    {
        (void)CMP_WAIT_CALL(mutex_unlock, pthread_mutex_unlock)(&bucket.mutex);
        return (register_result);
    }

    int32_t wait_result = 0;
    // A cancelled condition wait reacquires the bucket mutex before cleanup.
    pthread_cleanup_push(cmp_cancel_registered_wait, &registration);
    while (address->load() == expected_value)
    {
        if (deadline == ft_nullptr)
            wait_result = pthread_cond_wait(&registration.entry->condition, &bucket.mutex);
        else
        {
            cmp_observe_wait(address);
            wait_result = CMP_WAIT_CALL(cond_timedwait, pthread_cond_timedwait)(&registration.entry->condition, &bucket.mutex, deadline);
        }
        if (wait_result != 0)
            break ;
    }
    pthread_cleanup_pop(0);
    const ft_bool value_changed = address->load() != expected_value;
    const int32_t finish_result = cmp_finish_wait(registration);
    if (finish_result != FT_ERR_SUCCESS)
        return (finish_result);
    if (wait_result == ETIMEDOUT)
    {
        if (value_changed == FT_TRUE)
            return (FT_ERR_SUCCESS);
        return (FT_ERR_TIMEOUT);
    }
    return (cmp_map_system_error_to_ft(wait_result));
}

static int32_t cmp_wake_condition_waiters(std::atomic<uint32_t> *address, ft_bool wake_all)
{
    cmp_wait_bucket &bucket = cmp_bucket_for_address(address);
    const int32_t lock_result = CMP_WAIT_CALL(mutex_lock, pthread_mutex_lock)(&bucket.mutex);
    if (lock_result != 0)
        return (cmp_map_system_error_to_ft(lock_result));
    cmp_wait_entry *entry = cmp_wait_find(bucket, address);
    int32_t signal_result = 0;
    if (entry != ft_nullptr)
    {
        if (wake_all == FT_TRUE)
            signal_result = CMP_WAIT_CALL(cond_broadcast, pthread_cond_broadcast)(&entry->condition);
        else
            signal_result = CMP_WAIT_CALL(cond_signal, pthread_cond_signal)(&entry->condition);
    }
    const int32_t unlock_result = CMP_WAIT_CALL(mutex_unlock, pthread_mutex_unlock)(&bucket.mutex);
    if (signal_result != 0)
        return (cmp_map_system_error_to_ft(signal_result));
    return (cmp_map_system_error_to_ft(unlock_result));
}

# endif

int32_t cmp_thread_equal(pthread_t thread1, pthread_t thread2)
{
    return (pthread_equal(thread1, thread2));
}

int32_t cmp_thread_cancel(pthread_t thread)
{
    int32_t return_value;

    return_value = CMP_WAIT_CALL(cancel, pthread_cancel)(thread);
    if (return_value != 0)
    {
        return (cmp_map_system_error_to_ft(return_value));
    }
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_yield()
{
    if (CMP_WAIT_CALL(yield, sched_yield)() != 0)
    {
        return (cmp_map_system_error_to_ft(errno));
    }
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_sleep(uint32_t milliseconds)
{
    const timespec duration = {static_cast<time_t>(milliseconds / 1000U),
        static_cast<long>((milliseconds % 1000U) * 1000000U)};
    if (CMP_WAIT_CALL(sleep, nanosleep)(&duration, ft_nullptr) == -1)
    {
        return (cmp_map_system_error_to_ft(errno));
    }
    return (FT_ERR_SUCCESS);
}

int32_t cmp_thread_wait_uint32(std::atomic<uint32_t> *address, uint32_t expected_value)
{
    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (address->load() != expected_value)
        return (FT_ERR_SUCCESS);
# if defined(__linux__)
    int64_t syscall_result;

    while (1)
    {
        syscall_result = cmp_wait_futex(reinterpret_cast<uint32_t *>(address),
#  ifdef FUTEX_WAIT_PRIVATE
                FUTEX_WAIT_PRIVATE,
#  else
                FUTEX_WAIT,
#  endif
                expected_value, ft_nullptr);
        if (syscall_result == 0)
        {
            return (FT_ERR_SUCCESS);
        }
        if (errno == EAGAIN)
        {
            return (FT_ERR_SUCCESS);
        }
        if (errno == EINTR)
            continue;
        return (cmp_map_system_error_to_ft(errno));
    }
# else
    return (cmp_wait_with_condition(address, expected_value, ft_nullptr));
# endif
}

int32_t cmp_thread_wait_uint32_timed(std::atomic<uint32_t> *address,
    uint32_t expected_value, uint64_t timeout_ms)
{
    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (address->load() != expected_value)
        return (FT_ERR_SUCCESS);
    if (timeout_ms == 0U)
        return (FT_ERR_TIMEOUT);
# if defined(__linux__)
    int64_t syscall_result;
    struct timespec timeout;

    timeout.tv_sec = static_cast<time_t>(timeout_ms / 1000U);
    timeout.tv_nsec = static_cast<long>((timeout_ms % 1000U) * 1000000U);
    syscall_result = cmp_wait_futex(reinterpret_cast<uint32_t *>(address),
#  ifdef FUTEX_WAIT_PRIVATE
            FUTEX_WAIT_PRIVATE,
#  else
            FUTEX_WAIT,
#  endif
            expected_value, &timeout);
    if (syscall_result == 0)
        cmp_observe_wait(address);
    if (syscall_result == 0 || errno == EAGAIN)
        return (FT_ERR_SUCCESS);
    if (errno == ETIMEDOUT)
        return (FT_ERR_TIMEOUT);
    if (errno == EINTR)
        return (FT_ERR_TIMEOUT);
    return (cmp_map_system_error_to_ft(errno));
# else
    timespec deadline;
    if (CMP_WAIT_CALL(clock_gettime, clock_gettime)(CLOCK_REALTIME, &deadline) != 0)
        return (cmp_map_system_error_to_ft(errno));
    deadline.tv_nsec += static_cast<decltype(deadline.tv_nsec)>((timeout_ms % 1000U) * 1000000U);
    uint64_t seconds = timeout_ms / 1000U;
    if (deadline.tv_nsec >= 1000000000L)
    {
        ++seconds;
        deadline.tv_nsec -= 1000000000L;
    }
    constexpr time_t MAX_SECONDS = std::numeric_limits<time_t>::max();
    if (seconds > static_cast<uint64_t>(MAX_SECONDS)
        || deadline.tv_sec > MAX_SECONDS - static_cast<time_t>(seconds))
        return (FT_ERR_OUT_OF_RANGE);
    deadline.tv_sec += static_cast<time_t>(seconds);
    return (cmp_wait_with_condition(address, expected_value, &deadline));
# endif
}

int32_t cmp_thread_wake_one_uint32(std::atomic<uint32_t> *address)
{
# if defined(__linux__)
    int64_t syscall_result;

    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    syscall_result = cmp_wait_futex(reinterpret_cast<uint32_t *>(address),
#  ifdef FUTEX_WAKE_PRIVATE
            FUTEX_WAKE_PRIVATE,
#  else
            FUTEX_WAKE,
#  endif
            1, ft_nullptr);
    if (syscall_result == -1)
    {
        return (cmp_map_system_error_to_ft(errno));
    }
    return (FT_ERR_SUCCESS);
# else
    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    return (cmp_wake_condition_waiters(address, FT_FALSE));
# endif
}

int32_t cmp_thread_wake_all_uint32(std::atomic<uint32_t> *address)
{
# if defined(__linux__)
    int64_t syscall_result;

    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    syscall_result = cmp_wait_futex(reinterpret_cast<uint32_t *>(address),
#  ifdef FUTEX_WAKE_PRIVATE
            FUTEX_WAKE_PRIVATE,
#  else
            FUTEX_WAKE,
#  endif
            0x7FFFFFFF, ft_nullptr);
    if (syscall_result == -1)
        return (cmp_map_system_error_to_ft(errno));
    return (FT_ERR_SUCCESS);
# else
    if (address == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    return (cmp_wake_condition_waiters(address, FT_TRUE));
# endif
}
#endif
