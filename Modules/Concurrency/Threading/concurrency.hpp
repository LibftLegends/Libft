#ifndef THREADING_CONCURRENCY_HPP
# define THREADING_CONCURRENCY_HPP

#include "../PThread/pthread.hpp"
#include "thread.hpp"
#include "cancellation.hpp"
#include "../../Core/Template/function.hpp"
#include "../../Core/Template/promise.hpp"
#include "../../Core/Template/move.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <optional>
#include <mutex>

#ifdef LIBFT_TEST_BUILD
namespace concurrency_wait
{
    inline thread_local void (*observe)(std::unique_lock<std::mutex> &, bool) = ft_nullptr;
    inline void boundary(std::unique_lock<std::mutex> &lock, bool waking)
    {
        if (observe)
            observe(lock, waking);
    }
}
#endif

class ft_once
{
    private:
#ifdef LIBFT_TEST_BUILD
        friend struct concurrency_probe;
#endif
        mutable std::mutex _mutex;
        ft_bool _called;
        uint8_t _initialised_state;

    public:
        ft_once() noexcept;
        ft_once(const ft_once &other) noexcept = delete;
        ft_once(ft_once &&other) noexcept = delete;
        ~ft_once() noexcept;

        ft_once &operator=(const ft_once &other) noexcept = delete;
        ft_once &operator=(ft_once &&other) noexcept = delete;

        int32_t initialize() noexcept;
        int32_t destroy() noexcept;
        int32_t call(const ft_function<int32_t()> &function) noexcept;
        int32_t call_void(const ft_function<void()> &function) noexcept;
        ft_bool has_run() const noexcept;
};

class ft_countdown_latch
{
    private:
#ifdef LIBFT_TEST_BUILD
        friend struct concurrency_probe;
#endif
        mutable std::mutex _mutex;
        std::condition_variable _condition;
        uint32_t _count;
        uint8_t _initialised_state;
        uint64_t _lifetime = 0;

    public:
        ft_countdown_latch() noexcept;
        ft_countdown_latch(const ft_countdown_latch &other) noexcept = delete;
        ft_countdown_latch(ft_countdown_latch &&other) noexcept = delete;
        ~ft_countdown_latch() noexcept;

        ft_countdown_latch &operator=(const ft_countdown_latch &other) noexcept = delete;
        ft_countdown_latch &operator=(ft_countdown_latch &&other) noexcept = delete;

        int32_t initialize(uint32_t count) noexcept;
        int32_t destroy() noexcept;
        int32_t count_down() noexcept;
        int32_t wait() noexcept;
        int32_t wait_for(uint32_t timeout_milliseconds) noexcept;
        int32_t wait(const ft_cancellation_token &token) noexcept;
        uint32_t get_count() const noexcept;
};

class ft_barrier
{
    private:
#ifdef LIBFT_TEST_BUILD
        friend struct concurrency_probe;
#endif
        mutable std::mutex _mutex;
        std::condition_variable _condition;
        uint32_t _participant_count;
        uint32_t _waiting_count;
        uint32_t _generation;
        uint8_t _initialised_state;
        uint64_t _lifetime = 0;

    public:
        ft_barrier() noexcept;
        ft_barrier(const ft_barrier &other) noexcept = delete;
        ft_barrier(ft_barrier &&other) noexcept = delete;
        ~ft_barrier() noexcept;

        ft_barrier &operator=(const ft_barrier &other) noexcept = delete;
        ft_barrier &operator=(ft_barrier &&other) noexcept = delete;

        int32_t initialize(uint32_t participant_count) noexcept;
        int32_t destroy() noexcept;
        int32_t arrive_and_wait() noexcept;
        int32_t arrive_and_wait(const ft_cancellation_token &token) noexcept;
};

template <typename Type>
class ft_thread_safe_queue
{
    private:
#ifdef LIBFT_TEST_BUILD
        friend struct concurrency_probe;
#endif
        mutable std::mutex _mutex;
        std::condition_variable _condition;
        std::optional<std::deque<Type>> _queue;
        int32_t pop_unlocked(Type *output) noexcept;
        uint8_t _initialised_state;
        uint64_t _lifetime = 0;

    public:
        ft_thread_safe_queue() noexcept;
        ft_thread_safe_queue(const ft_thread_safe_queue<Type> &other) noexcept = delete;
        ft_thread_safe_queue(ft_thread_safe_queue<Type> &&other) noexcept = delete;
        ~ft_thread_safe_queue() noexcept;

        ft_thread_safe_queue<Type> &operator=(const ft_thread_safe_queue<Type> &other) noexcept = delete;
        ft_thread_safe_queue<Type> &operator=(ft_thread_safe_queue<Type> &&other) noexcept = delete;

        int32_t initialize() noexcept;
        int32_t destroy() noexcept;
        int32_t push(const Type &value) noexcept;
        int32_t push(Type &&value) noexcept;
        int32_t try_pop(Type *output) noexcept;
        int32_t blocking_pop(Type *output) noexcept;
        int32_t blocking_pop_for(Type *output, uint32_t timeout_milliseconds) noexcept;
        int32_t blocking_pop(Type *output, const ft_cancellation_token &token) noexcept;
        ft_bool empty() const noexcept;
        ft_size_t size() const noexcept;
};

template <typename ValueType, typename Function>
int pt_async(ft_promise<ValueType> &promise, const ft_cancellation_token &token,
    Function function)
{
    promise.require_pending_owner("pt_async");
    if (token.is_cancellation_requested() == FT_TRUE)
    {
        promise.set_value(ValueType());
        return (FT_ERR_TERMINATED);
    }
    return (pt_async(promise, [function, token]() mutable
    {
        if (token.is_cancellation_requested() == FT_TRUE)
            return (ValueType());
        return (function());
    }));
}

template <typename Function>
int pt_async(ft_promise<void> &promise, const ft_cancellation_token &token,
    Function function)
{
    promise.require_pending_owner("pt_async");
    if (token.is_cancellation_requested() == FT_TRUE)
    {
        promise.set_value();
        return (FT_ERR_TERMINATED);
    }
    return (pt_async(promise, [function, token]() mutable
    {
        if (token.is_cancellation_requested() == FT_FALSE)
            function();
        return ;
    }));
}

template <typename Type>
ft_thread_safe_queue<Type>::ft_thread_safe_queue() noexcept
    : _mutex(), _condition(), _queue(), _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

template <typename Type>
ft_thread_safe_queue<Type>::~ft_thread_safe_queue() noexcept
{
    (void)this->destroy();
    return ;
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::initialize() noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);

    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        lock.unlock();
        errno_abort_lifecycle(FT_CLASS_STATE_INITIALISED,
            "ft_thread_safe_queue::initialize", "already initialised");
    }
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    try
    {
        this->_queue.emplace();
    }
    catch (const std::bad_alloc &)
    {
        return (FT_ERR_NO_MEMORY);
    }
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::destroy() noexcept
{
    std::lock_guard<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    ++this->_lifetime;
    this->_queue.reset();
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_condition.notify_all();
    return (FT_ERR_SUCCESS);
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::push(const Type &value) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::push", "uninitialised or destroyed");
    }

    try
    {
        this->_queue->push_back(value);
    }
    catch (...)
    {
        return (FT_ERR_NO_MEMORY);
    }
    this->_condition.notify_one();
    return (FT_ERR_SUCCESS);
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::push(Type &&value) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::push", "uninitialised or destroyed");
    }

    try
    {
        this->_queue->push_back(ft_move(value));
    }
    catch (...)
    {
        return (FT_ERR_NO_MEMORY);
    }
    this->_condition.notify_one();
    return (FT_ERR_SUCCESS);
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::pop_unlocked(Type *output) noexcept
{
    try
    {
        *output = ft_move(this->_queue->front());
    }
    catch (const std::bad_alloc &)
    {
        return (FT_ERR_NO_MEMORY);
    }
    catch (...)
    {
        return (FT_ERR_INTERNAL);
    }
    this->_queue->pop_front();
    return (FT_ERR_SUCCESS);
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::try_pop(Type *output) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::try_pop", "uninitialised or destroyed");
    }

    if (output == ft_nullptr)
        return (FT_ERR_INVALID_POINTER);
    if (this->_queue->empty())
        return (FT_ERR_EMPTY);
    return (this->pop_unlocked(output));
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::blocking_pop(Type *output) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::blocking_pop", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;

    if (output == ft_nullptr)
        return (FT_ERR_INVALID_POINTER);
    while (this->_lifetime == lifetime && this->_queue->empty())
    {
#ifdef LIBFT_TEST_BUILD
        concurrency_wait::boundary(lock, false);
#endif
        this->_condition.wait(lock);
#ifdef LIBFT_TEST_BUILD
        concurrency_wait::boundary(lock, true);
#endif
    }
    if (this->_lifetime != lifetime)
        return (FT_ERR_TERMINATED);
    return (this->pop_unlocked(output));
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::blocking_pop_for(Type *output,
    uint32_t timeout_milliseconds) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::blocking_pop_for", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;
    std::chrono::milliseconds timeout(timeout_milliseconds);

    if (output == ft_nullptr)
        return (FT_ERR_INVALID_POINTER);
#ifdef LIBFT_TEST_BUILD
    if (this->_queue->empty())
        concurrency_wait::boundary(lock, false);
#endif
    if (this->_queue->empty() && this->_condition.wait_for(lock, timeout, [this, lifetime]()
            { return (this->_lifetime != lifetime
                    || !this->_queue->empty()); }) == false)
        return (FT_ERR_TIMEOUT);
#ifdef LIBFT_TEST_BUILD
    concurrency_wait::boundary(lock, true);
#endif
    if (this->_lifetime != lifetime)
        return (FT_ERR_TERMINATED);
    return (this->pop_unlocked(output));
}

template <typename Type>
int32_t ft_thread_safe_queue<Type>::blocking_pop(Type *output,
    const ft_cancellation_token &token) noexcept
{
    if (token.is_valid() == FT_FALSE)
        return (this->blocking_pop(output));
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::blocking_pop", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;

    if (output == ft_nullptr)
        return (FT_ERR_INVALID_POINTER);
    while (this->_lifetime == lifetime && this->_queue->empty())
    {
        if (token.is_cancellation_requested() == FT_TRUE)
            return (FT_ERR_TERMINATED);
#ifdef LIBFT_TEST_BUILD
        concurrency_wait::boundary(lock, false);
#endif
        this->_condition.wait_for(lock, std::chrono::milliseconds(10));
#ifdef LIBFT_TEST_BUILD
        concurrency_wait::boundary(lock, true);
#endif
    }
    if (this->_lifetime != lifetime)
        return (FT_ERR_TERMINATED);
    return (this->pop_unlocked(output));
}

template <typename Type>
ft_bool ft_thread_safe_queue<Type>::empty() const noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::empty", "uninitialised or destroyed");
    }

    if (this->_queue->empty())
        return (FT_TRUE);
    return (FT_FALSE);
}

template <typename Type>
ft_size_t ft_thread_safe_queue<Type>::size() const noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_thread_safe_queue::size", "uninitialised or destroyed");
    }

    return (static_cast<ft_size_t>(this->_queue->size()));
}

#endif
