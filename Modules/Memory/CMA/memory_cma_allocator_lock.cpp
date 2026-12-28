#include "../../Core/Errno/errno.hpp"
#include "../../Concurrency/PThread/pthread.hpp"
#include "../../Concurrency/PThread/pthread_internal.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "cma_internal.hpp"
#include "cma_lock_diagnostics.hpp"
#include <atomic>
#include <chrono>
#include <mutex>
#include <pthread.h>
#include <cstdlib>
#include <cstdio>
#include <new>
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
# include <functional>
# include <thread>
#endif

#include "../../Concurrency/PThread/mutex.hpp"
#if defined(LIBFT_ENABLE_ANALYTICS)
# include "../../Diagnostics/Analytics/analytics.hpp"
#endif

static const uint64_t CMA_OPERATION_STATE_TRANSITION =
    static_cast<uint64_t>(1U);
static const uint64_t CMA_OPERATION_STATE_ENABLED =
    static_cast<uint64_t>(2U);
static const uint64_t CMA_OPERATION_STATE_ACTIVE_INCREMENT =
    static_cast<uint64_t>(4U);
static const uint64_t CMA_DEFAULT_TRANSITION_TIMEOUT_MS =
    static_cast<uint64_t>(1000U);

static std::atomic<pt_recursive_mutex *> g_cma_allocator_mutex(nullptr);
static std::atomic<uint64_t> g_cma_operation_state(CMA_OPERATION_STATE_ENABLED);
static std::atomic<uint32_t> g_cma_operation_epoch(0U);
struct s_cma_operation_context
{
    ft_size_t depth;
    ft_size_t metadata_guard_depth;
    pt_recursive_mutex *mutex;
    ft_bool mutex_locked;
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
    uint64_t diagnostic_acquired_at;
    uint32_t diagnostic_thread;
#endif
};

#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
static const uint64_t CMA_SLOW_LOCK_NANOSECONDS = 4000000U;
static const ft_size_t CMA_LOCK_DIAGNOSTIC_CAPACITY = 128U;
static std::atomic<ft_bool> g_cma_diagnostics_enabled(FT_FALSE);
static std::atomic_flag g_cma_diagnostics_guard = ATOMIC_FLAG_INIT;
static cma_lock_diagnostic g_cma_diagnostics[CMA_LOCK_DIAGNOSTIC_CAPACITY];
static ft_size_t g_cma_diagnostics_begin = 0U;
static ft_size_t g_cma_diagnostics_count = 0U;
static thread_local char g_cma_diagnostic_thread_name[CMA_LOCK_DIAGNOSTIC_NAME_CAPACITY] = {};
/* Accessed by the allocator mutex owner only. */
static cma_lock_diagnostic g_cma_last_slow_hold = {};

static uint64_t cma_diagnostic_clock(void) noexcept
{
    return (static_cast<uint64_t>(std::chrono::duration_cast<
        std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count()));
}

static void cma_record_lock_diagnostic(const cma_lock_diagnostic &sample) noexcept
{
    ft_size_t index;

    if (g_cma_diagnostics_guard.test_and_set(std::memory_order_acquire))
        return ;
    index = (g_cma_diagnostics_begin + g_cma_diagnostics_count)
        % CMA_LOCK_DIAGNOSTIC_CAPACITY;
    g_cma_diagnostics[index] = sample;
    if (g_cma_diagnostics_count == CMA_LOCK_DIAGNOSTIC_CAPACITY)
        g_cma_diagnostics_begin = (g_cma_diagnostics_begin + 1U)
            % CMA_LOCK_DIAGNOSTIC_CAPACITY;
    else
        g_cma_diagnostics_count += 1U;
    g_cma_diagnostics_guard.clear(std::memory_order_release);
    return ;
}
#endif

void cma_set_lock_diagnostics(ft_bool enabled) noexcept
{
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
    g_cma_diagnostics_enabled.store(enabled, std::memory_order_relaxed);
#else
    (void)enabled;
#endif
    return ;
}

void cma_set_lock_diagnostic_thread_name(const char *name) noexcept
{
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
    ft_size_t index = 0U;

    if (name != nullptr)
    {
        while (index + 1U < CMA_LOCK_DIAGNOSTIC_NAME_CAPACITY
            && name[index] != '\0')
        {
            const char character = name[index];

            if ((character >= 'a' && character <= 'z')
                || (character >= 'A' && character <= 'Z')
                || (character >= '0' && character <= '9')
                || character == '_' || character == '-')
                g_cma_diagnostic_thread_name[index] = character;
            else
                g_cma_diagnostic_thread_name[index] = '_';
            index += 1U;
        }
    }
    g_cma_diagnostic_thread_name[index] = '\0';
#else
    (void)name;
#endif
    return ;
}

ft_size_t cma_drain_lock_diagnostics(cma_lock_diagnostic *samples,
    ft_size_t capacity) noexcept
{
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
    ft_size_t count;

    if (samples == nullptr || capacity == 0U
        || g_cma_diagnostics_guard.test_and_set(std::memory_order_acquire))
        return (0U);
    count = 0U;
    while (count < capacity && g_cma_diagnostics_count != 0U)
    {
        samples[count] = g_cma_diagnostics[g_cma_diagnostics_begin];
        g_cma_diagnostics_begin = (g_cma_diagnostics_begin + 1U)
            % CMA_LOCK_DIAGNOSTIC_CAPACITY;
        g_cma_diagnostics_count -= 1U;
        count += 1U;
    }
    g_cma_diagnostics_guard.clear(std::memory_order_release);
    return (count);
#else
    (void)samples;
    (void)capacity;
    return (0U);
#endif
}

#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
static void cma_diagnostic_lock_acquired(s_cma_operation_context &context,
    uint64_t wait_started) noexcept
{
    static thread_local const uint32_t thread_id = static_cast<uint32_t>(
        std::hash<std::thread::id>()(std::this_thread::get_id()));
    cma_lock_diagnostic sample = {};

    context.diagnostic_acquired_at = cma_diagnostic_clock();
    context.diagnostic_thread = thread_id;
    sample.timestamp_nanoseconds = context.diagnostic_acquired_at;
    sample.wait_nanoseconds = sample.timestamp_nanoseconds - wait_started;
    if (sample.wait_nanoseconds < CMA_SLOW_LOCK_NANOSECONDS)
        return ;
    sample.waiting_thread = thread_id;
    ft_strlcpy(sample.waiting_name, g_cma_diagnostic_thread_name,
        sizeof(sample.waiting_name));
    /* A waiter may be overtaken by another caller. Match the latest slow
       hold by time, even if a shorter hold followed it. */
    if (g_cma_last_slow_hold.timestamp_nanoseconds > wait_started)
    {
        sample.owner_hold_nanoseconds = g_cma_last_slow_hold.owner_hold_nanoseconds;
        sample.owner_thread = g_cma_last_slow_hold.owner_thread;
        ft_strlcpy(sample.owner_name, g_cma_last_slow_hold.owner_name,
            sizeof(sample.owner_name));
    }
    cma_record_lock_diagnostic(sample);
    return ;
}

static void cma_diagnostic_lock_released(s_cma_operation_context &context) noexcept
{
    cma_lock_diagnostic sample = {};

    if (context.diagnostic_acquired_at == 0U)
        return ;
    sample.timestamp_nanoseconds = cma_diagnostic_clock();
    sample.owner_hold_nanoseconds = sample.timestamp_nanoseconds
        - context.diagnostic_acquired_at;
    context.diagnostic_acquired_at = 0U;
    if (sample.owner_hold_nanoseconds < CMA_SLOW_LOCK_NANOSECONDS)
        return ;
    sample.owner_thread = context.diagnostic_thread;
    ft_strlcpy(sample.owner_name, g_cma_diagnostic_thread_name,
        sizeof(sample.owner_name));
    g_cma_last_slow_hold = sample;
    cma_record_lock_diagnostic(sample);
    return ;
}
#endif

static int32_t cma_unlock_operation(s_cma_operation_context &context);

static pthread_key_t g_cma_operation_exit_key;
static std::atomic<ft_bool> g_cma_operation_exit_key_initialised(FT_FALSE);
static pthread_once_t g_cma_operation_exit_mutex_once = PTHREAD_ONCE_INIT;
static std::mutex *g_cma_operation_exit_mutex = nullptr;

static void cma_initialize_operation_exit_mutex(void)
{
    void *memory_pointer;

    memory_pointer = std::malloc(sizeof(std::mutex));
    if (memory_pointer == nullptr)
        return ;
    g_cma_operation_exit_mutex = new (memory_pointer) std::mutex();
    return ;
}

static std::mutex *cma_get_operation_exit_key_mutex(void)
{
    if (pthread_once(&g_cma_operation_exit_mutex_once,
            cma_initialize_operation_exit_mutex) != 0)
        return (nullptr);
    return (g_cma_operation_exit_mutex);
}

// Use the context supplied by the key so cleanup does not look up exiting TLS.
static void cma_operation_exit_key_cleanup(void *argument)
{
    s_cma_operation_context *context = static_cast<s_cma_operation_context *>(argument);
    while (context->depth != 0U)
        (void)cma_unlock_operation(*context);
    std::free(context);
    return ;
}

static void cma_initialise_operation_exit_key(void)
{
    std::mutex *exit_key_mutex;

    if (g_cma_operation_exit_key_initialised.load(std::memory_order_acquire)
        == FT_TRUE)
        return ;
    exit_key_mutex = cma_get_operation_exit_key_mutex();
    if (exit_key_mutex == nullptr)
        return ;
    exit_key_mutex->lock();
    if (g_cma_operation_exit_key_initialised.load(std::memory_order_relaxed)
        == FT_FALSE
        && pthread_key_create(&g_cma_operation_exit_key,
            cma_operation_exit_key_cleanup) == 0)
        g_cma_operation_exit_key_initialised.store(FT_TRUE,
            std::memory_order_release);
    exit_key_mutex->unlock();
    return ;
}

static s_cma_operation_context *cma_current_operation_context(void)
{
    if (g_cma_operation_exit_key_initialised.load(std::memory_order_acquire) != FT_TRUE)
        return (nullptr);
    return (static_cast<s_cma_operation_context *>(
        pthread_getspecific(g_cma_operation_exit_key)));
}

static s_cma_operation_context *cma_get_operation_context(void)
{
    s_cma_operation_context *existing = cma_current_operation_context();
    if (existing != nullptr)
        return (existing);
    cma_initialise_operation_exit_key();
    if (g_cma_operation_exit_key_initialised.load(std::memory_order_acquire) != FT_TRUE)
        return (nullptr);
    // The global C++ allocation operators can call back into CMA.
    void *storage = std::malloc(sizeof(s_cma_operation_context));
    if (storage == nullptr)
        return (nullptr);
    auto *context = new (storage) s_cma_operation_context{};
    if (pthread_setspecific(g_cma_operation_exit_key, context) != 0)
    {
        std::free(storage);
        return (nullptr);
    }
    return (context);
}

static uint64_t cma_active_operation_count(uint64_t state)
{
    return (state / CMA_OPERATION_STATE_ACTIVE_INCREMENT);
}

static ft_bool cma_transition_is_set(uint64_t state)
{
    if ((state & CMA_OPERATION_STATE_TRANSITION) != 0)
        return (FT_TRUE);
    return (FT_FALSE);
}

static ft_bool cma_thread_safety_is_enabled(uint64_t state)
{
    if ((state & CMA_OPERATION_STATE_ENABLED) != 0)
        return (FT_TRUE);
    return (FT_FALSE);
}

static uint64_t cma_state_without_transition(uint64_t state)
{
    if (cma_thread_safety_is_enabled(state) == FT_TRUE)
        return (CMA_OPERATION_STATE_ENABLED);
    return (static_cast<uint64_t>(0U));
}

static void cma_cancel_transition(void)
{
    (void)g_cma_operation_state.fetch_and(
        ~CMA_OPERATION_STATE_TRANSITION, std::memory_order_release);
    g_cma_operation_epoch.fetch_add(1U, std::memory_order_release);
    (void)pt_thread_wake_all_uint32(&g_cma_operation_epoch);
    return ;
}

static int32_t cma_create_allocator_mutex(pt_recursive_mutex **mutex_out)
{
    void *memory;
    pt_recursive_mutex *created_mutex;
    int32_t result;

    if (mutex_out == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *mutex_out = nullptr;
#ifdef LIBFT_TEST_BUILD
    if (cma_fail_native_for_test(CMA_NATIVE_MUTEX))
        return (FT_ERR_NO_MEMORY);
#endif
    memory = std::malloc(sizeof(pt_recursive_mutex));
    if (memory == nullptr)
        return (FT_ERR_NO_MEMORY);
    created_mutex = new (memory) pt_recursive_mutex();
    result = created_mutex->initialize();
    if (result != FT_ERR_SUCCESS)
    {
        created_mutex->~pt_recursive_mutex();
        std::free(memory);
        return (result);
    }
    *mutex_out = created_mutex;
    return (FT_ERR_SUCCESS);
}

static int32_t cma_prepare_allocator_mutex(void)
{
    pt_recursive_mutex *current_mutex;
    pt_recursive_mutex *created_mutex;
    int32_t result;

    current_mutex = g_cma_allocator_mutex.load(std::memory_order_acquire);
    if (current_mutex != nullptr)
        return (FT_ERR_SUCCESS);
    result = cma_create_allocator_mutex(&created_mutex);
    if (result != FT_ERR_SUCCESS)
        return (result);
    current_mutex = nullptr;
    if (!g_cma_allocator_mutex.compare_exchange_strong(current_mutex,
            created_mutex, std::memory_order_release,
            std::memory_order_acquire))
    {
        (void)created_mutex->destroy();
        created_mutex->~pt_recursive_mutex();
        std::free(static_cast<void *>(created_mutex));
    }
    return (FT_ERR_SUCCESS);
}

static int32_t cma_destroy_allocator_mutex(void)
{
    pt_recursive_mutex *mutex_pointer;
    int32_t result;

    mutex_pointer = g_cma_allocator_mutex.load(std::memory_order_acquire);
    if (mutex_pointer == nullptr)
        return (FT_ERR_SUCCESS);
    result = mutex_pointer->destroy();
    if (result != FT_ERR_SUCCESS)
        return (result);
    g_cma_allocator_mutex.store(nullptr, std::memory_order_release);
    mutex_pointer->~pt_recursive_mutex();
    std::free(static_cast<void *>(mutex_pointer));
    return (FT_ERR_SUCCESS);
}

static void cma_finish_operation(void)
{
    const uint64_t previous_state = g_cma_operation_state.fetch_sub(
        CMA_OPERATION_STATE_ACTIVE_INCREMENT, std::memory_order_release);
    if (cma_transition_is_set(previous_state) == FT_TRUE
        && cma_active_operation_count(previous_state) == 1U)
    {
        /* The transition and arriving operations share the epoch. Wake
         * every waiter so an arriving allocation cannot consume the signal. */
        g_cma_operation_epoch.fetch_add(1U, std::memory_order_release);
        (void)pt_thread_wake_all_uint32(&g_cma_operation_epoch);
    }
    return ;
}

#ifdef LIBFT_TEST_BUILD
thread_local int32_t g_cma_last_arena_mutex_error_for_test = FT_ERR_SUCCESS;

ft_bool cma_has_allocator_mutex_for_test(void)
{
    return (g_cma_allocator_mutex.load(std::memory_order_acquire) != nullptr);
}

ft_bool cma_allocator_transition_pending_for_test(void)
{
    return (cma_transition_is_set(
        g_cma_operation_state.load(std::memory_order_acquire)));
}
#endif

static int32_t cma_begin_transition(ft_bool enable, uint64_t timeout_ms)
{
    uint64_t state;
    uint64_t transitioned_state;
    int32_t result;
    int32_t wait_result;
    uint32_t operation_epoch;
    uint64_t remaining_timeout_ms;
    std::chrono::steady_clock::time_point transition_deadline;
    std::chrono::milliseconds remaining_duration;

    state = g_cma_operation_state.load(std::memory_order_acquire);
    while (true)
    {
        if (cma_transition_is_set(state) == FT_TRUE)
            return (FT_ERR_THREAD_BUSY);
        transitioned_state = state | CMA_OPERATION_STATE_TRANSITION;
        if (g_cma_operation_state.compare_exchange_weak(state,
                transitioned_state, std::memory_order_acq_rel,
                std::memory_order_acquire))
            break ;
    }
    transition_deadline = std::chrono::steady_clock::now()
        + std::chrono::milliseconds(timeout_ms);
    while (cma_active_operation_count(transitioned_state) != 0)
    {
        /* Read the epoch before rechecking the condition to cover a finish
         * that occurs between announcing the transition and parking. */
        operation_epoch = g_cma_operation_epoch.load(std::memory_order_acquire);
        transitioned_state = g_cma_operation_state.load(std::memory_order_acquire);
        if (cma_active_operation_count(transitioned_state) == 0)
            break ;
        remaining_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            transition_deadline - std::chrono::steady_clock::now());
        if (remaining_duration.count() <= 0)
        {
            cma_cancel_transition();
            return (FT_ERR_TIMEOUT);
        }
        remaining_timeout_ms = static_cast<uint64_t>(remaining_duration.count());
        wait_result = pt_thread_wait_uint32_timed(&g_cma_operation_epoch,
            operation_epoch, remaining_timeout_ms);
        transitioned_state = g_cma_operation_state.load(std::memory_order_acquire);
        if (wait_result == FT_ERR_TIMEOUT
            && cma_active_operation_count(transitioned_state) == 0)
            break ;
        if (wait_result != FT_ERR_SUCCESS)
        {
            cma_cancel_transition();
            return (wait_result);
        }
    }
    if (enable == FT_TRUE)
    {
        result = cma_prepare_allocator_mutex();
        if (result == FT_ERR_SUCCESS)
            g_cma_operation_state.store(CMA_OPERATION_STATE_ENABLED,
                std::memory_order_release);
        else
            g_cma_operation_state.store(
                cma_state_without_transition(transitioned_state),
                std::memory_order_release);
        g_cma_operation_epoch.fetch_add(1U, std::memory_order_release);
        (void)pt_thread_wake_all_uint32(&g_cma_operation_epoch);
        return (result);
    }
    result = cma_destroy_allocator_mutex();
    if (result == FT_ERR_SUCCESS)
        g_cma_operation_state.store(0, std::memory_order_release);
    else
        g_cma_operation_state.store(
            cma_state_without_transition(transitioned_state),
            std::memory_order_release);
    g_cma_operation_epoch.fetch_add(1U, std::memory_order_release);
    (void)pt_thread_wake_all_uint32(&g_cma_operation_epoch);
    return (result);
}

int32_t cma_enable_thread_safety(void)
{
    return (cma_enable_thread_safety_timed(
        CMA_DEFAULT_TRANSITION_TIMEOUT_MS));
}

int32_t cma_enable_thread_safety_timed(uint64_t timeout_ms)
{
    uint64_t state;

    const s_cma_operation_context *context = cma_current_operation_context();
    if (context != nullptr && context->depth != 0U)
        return (FT_ERR_THREAD_BUSY);
    state = g_cma_operation_state.load(std::memory_order_acquire);
    if (cma_thread_safety_is_enabled(state) == FT_TRUE
        && cma_transition_is_set(state) == FT_FALSE)
        return (cma_prepare_allocator_mutex());
    return (cma_begin_transition(FT_TRUE, timeout_ms));
}

int32_t cma_disable_thread_safety(void)
{
    return (cma_disable_thread_safety_timed(
        CMA_DEFAULT_TRANSITION_TIMEOUT_MS));
}

int32_t cma_disable_thread_safety_timed(uint64_t timeout_ms)
{
    const s_cma_operation_context *context = cma_current_operation_context();
    if (context != nullptr && context->depth != 0U)
        return (FT_ERR_THREAD_BUSY);
    return (cma_begin_transition(FT_FALSE, timeout_ms));
}

int32_t cma_set_thread_safety_timed(ft_bool enable, uint64_t timeout_ms)
{
    if (enable == FT_TRUE)
        return (cma_enable_thread_safety_timed(timeout_ms));
    return (cma_disable_thread_safety_timed(timeout_ms));
}

ft_bool cma_is_thread_safe_enabled(void)
{
    uint64_t state;

    state = g_cma_operation_state.load(std::memory_order_acquire);
    if ((state & CMA_OPERATION_STATE_ENABLED) != 0)
        return (FT_TRUE);
    return (FT_FALSE);
}

static int32_t cma_begin_metadata_guard(s_cma_operation_context &context, ft_size_t depth)
{
    if (context.metadata_guard_depth != 0U)
        return (FT_ERR_SUCCESS);
    if (cma_metadata_make_writable() != FT_ERR_SUCCESS
        || cma_metadata_guard_increment() == FT_FALSE)
        return (FT_ERR_INVALID_STATE);
    context.metadata_guard_depth = depth;
    return (FT_ERR_SUCCESS);
}

int32_t cma_require_metadata_locked(void)
{
    s_cma_operation_context *context = cma_current_operation_context();
    if (context == nullptr || context->depth == 0U)
        return (FT_ERR_INVALID_STATE);
    return (cma_begin_metadata_guard(*context, context->depth));
}

static int32_t cma_lock_allocator_uninstrumented(ft_bool *lock_acquired,
        ft_bool require_metadata)
{
    pt_recursive_mutex *mutex_pointer;
    ft_bool thread_safety_enabled;
    uint64_t state;
    uint64_t next_state;
    int32_t mutex_error;
    int32_t prepare_result;

    if (lock_acquired == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    *lock_acquired = FT_FALSE;
    s_cma_operation_context *thread_context = cma_get_operation_context();
    if (thread_context == nullptr)
        return (FT_ERR_NO_MEMORY);
    s_cma_operation_context &context = *thread_context;
    if (context.depth != 0)
    {
        if (require_metadata == FT_TRUE
            && cma_begin_metadata_guard(context, context.depth + 1U) != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_STATE);
        context.depth++;
        *lock_acquired = FT_TRUE;
        return (FT_ERR_SUCCESS);
    }
    while (true)
    {
        state = g_cma_operation_state.load(std::memory_order_acquire);
        if ((state & CMA_OPERATION_STATE_TRANSITION) != 0)
        {
            uint32_t operation_epoch;

            operation_epoch = g_cma_operation_epoch.load(
                std::memory_order_acquire);
            if (g_cma_operation_state.load(std::memory_order_acquire)
                    & CMA_OPERATION_STATE_TRANSITION)
                (void)pt_thread_wait_uint32(&g_cma_operation_epoch,
                    operation_epoch);
            continue ;
        }
        if (cma_active_operation_count(state)
                == static_cast<uint64_t>(FT_SYSTEM_SIZE_MAX))
            return (FT_ERR_SYS_MUTEX_LOCK_FAILED);
        next_state = state + CMA_OPERATION_STATE_ACTIVE_INCREMENT;
        if (g_cma_operation_state.compare_exchange_weak(state, next_state,
                std::memory_order_acquire, std::memory_order_relaxed))
            break ;
    }
    thread_safety_enabled = cma_thread_safety_is_enabled(next_state);
    mutex_pointer = nullptr;
    if (thread_safety_enabled == FT_TRUE)
    {
        mutex_pointer = g_cma_allocator_mutex.load(std::memory_order_acquire);
        if (mutex_pointer == nullptr)
        {
            prepare_result = cma_prepare_allocator_mutex();
            if (prepare_result != FT_ERR_SUCCESS)
            {
                cma_finish_operation();
                return (prepare_result);
            }
            mutex_pointer = g_cma_allocator_mutex.load(std::memory_order_acquire);
        }
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
        uint64_t wait_started = 0U;

        if (g_cma_diagnostics_enabled.load(std::memory_order_relaxed) != FT_FALSE)
            wait_started = cma_diagnostic_clock();
#endif
        mutex_error = pt_recursive_mutex_lock_if_not_null(mutex_pointer);
        if (mutex_error != FT_ERR_SUCCESS)
        {
#ifdef LIBFT_TEST_BUILD
            g_cma_last_arena_mutex_error_for_test = mutex_error;
#endif
            cma_finish_operation();
            return (FT_ERR_INVALID_STATE);
        }
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
        if (wait_started != 0U)
            cma_diagnostic_lock_acquired(context, wait_started);
#endif
    }
    if (require_metadata == FT_TRUE
        && cma_begin_metadata_guard(context, 1U) != FT_ERR_SUCCESS)
    {
        if (thread_safety_enabled == FT_TRUE)
        {
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
            cma_diagnostic_lock_released(context);
#endif
            (void)pt_recursive_mutex_unlock_if_not_null(mutex_pointer);
        }
        cma_finish_operation();
        return (FT_ERR_INVALID_STATE);
    }
    context.mutex = mutex_pointer;
    context.mutex_locked = thread_safety_enabled;
    *lock_acquired = FT_TRUE;
    context.depth = 1;
    return (FT_ERR_SUCCESS);
}

static int32_t cma_unlock_operation(s_cma_operation_context &context)
{
    ft_bool guard_decremented;
    int32_t mutex_error;

    guard_decremented = FT_TRUE;
    if (context.metadata_guard_depth != 0U
        && context.metadata_guard_depth == context.depth)
    {
        guard_decremented = cma_metadata_guard_decrement();
        context.metadata_guard_depth = 0U;
    }
    if (context.depth > 1)
    {
        context.depth--;
        if (guard_decremented == FT_FALSE)
            return (FT_ERR_INVALID_STATE);
        return (FT_ERR_SUCCESS);
    }
    mutex_error = FT_ERR_SUCCESS;
    if (context.mutex_locked == FT_TRUE)
    {
#if defined(LIBFT_ENABLE_ANALYTICS) || defined(LIBFT_TEST_BUILD)
        cma_diagnostic_lock_released(context);
#endif
        mutex_error = pt_recursive_mutex_unlock_if_not_null(context.mutex);
    }
    context.mutex = nullptr;
    context.mutex_locked = FT_FALSE;
    cma_finish_operation();
    context.depth = 0;
    if (mutex_error != FT_ERR_SUCCESS)
        return (mutex_error);
    if (guard_decremented == FT_FALSE)
        return (FT_ERR_INVALID_STATE);
    return (FT_ERR_SUCCESS);
}

static int32_t cma_unlock_allocator_uninstrumented(ft_bool lock_acquired)
{
    if (lock_acquired == FT_FALSE)
        return (FT_ERR_SUCCESS);
    s_cma_operation_context *context = cma_current_operation_context();
    if (context == nullptr || context->depth == 0U)
        return (FT_ERR_INVALID_STATE);
    return (cma_unlock_operation(*context));
}

static int32_t cma_lock_allocator_instrumented(ft_bool *lock_acquired,
        ft_bool require_metadata)
{
#if defined(LIBFT_ENABLE_ANALYTICS)
    analytics_runtime_scope_token token;
    int32_t analytics_error;
    int32_t result;

    analytics_error = analytics_runtime_scope_begin(
        analytics_runtime_region::CMA_LOCK, &token);
    if (analytics_error != FT_ERR_SUCCESS)
        return (cma_lock_allocator_uninstrumented(lock_acquired, require_metadata));
    result = cma_lock_allocator_uninstrumented(lock_acquired, require_metadata);
    analytics_error = analytics_runtime_scope_end(&token);
    if (analytics_error != FT_ERR_SUCCESS)
        std::fprintf(stderr, "[LIBFT][Analytics] cma_lock scope failed: %d\n",
            analytics_error);
    return (result);
#else
    return (cma_lock_allocator_uninstrumented(lock_acquired, require_metadata));
#endif
}

int32_t cma_lock_allocator(ft_bool *lock_acquired)
{
    return (cma_lock_allocator_instrumented(lock_acquired, FT_TRUE));
}

int32_t cma_lock_allocator_arena(ft_bool *lock_acquired)
{
    return (cma_lock_allocator_instrumented(lock_acquired, FT_FALSE));
}

int32_t cma_unlock_allocator(ft_bool lock_acquired)
{
#if defined(LIBFT_ENABLE_ANALYTICS)
    analytics_runtime_scope_token token;
    int32_t analytics_error;
    int32_t result;

    analytics_error = analytics_runtime_scope_begin(
        analytics_runtime_region::CMA_UNLOCK, &token);
    if (analytics_error != FT_ERR_SUCCESS)
        return (cma_unlock_allocator_uninstrumented(lock_acquired));
    result = cma_unlock_allocator_uninstrumented(lock_acquired);
    analytics_error = analytics_runtime_scope_end(&token);
    if (analytics_error != FT_ERR_SUCCESS)
        std::fprintf(stderr,
            "[LIBFT][Analytics] cma_unlock scope failed: %d\n",
            analytics_error);
    return (result);
#else
    return (cma_unlock_allocator_uninstrumented(lock_acquired));
#endif
}
