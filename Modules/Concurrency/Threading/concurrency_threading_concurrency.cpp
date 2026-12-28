#include "concurrency.hpp"
#include "../../Core/Errno/errno.hpp"
#include <chrono>
#include "../../Core/Basic/limits.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"

ft_once::ft_once() noexcept
    : _mutex(), _called(FT_FALSE), _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

ft_once::~ft_once() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_once::initialize() noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);

    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        lock.unlock();
        errno_abort_lifecycle(FT_CLASS_STATE_INITIALISED,
            "ft_once::initialize", "already initialised");
    }
    this->_called = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_once::destroy() noexcept
{
    std::lock_guard<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    this->_called = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_once::call(const ft_function<int32_t()> &function) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_once::call", "uninitialised or destroyed");
    }
    int32_t error_code;

    if (this->_called == FT_TRUE)
        return (FT_ERR_SUCCESS);
    if (!function)
        return (FT_ERR_INVALID_ARGUMENT);
    error_code = function();
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    this->_called = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_once::call_void(const ft_function<void()> &function) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_once::call_void", "uninitialised or destroyed");
    }

    if (this->_called == FT_TRUE)
        return (FT_ERR_SUCCESS);
    if (!function)
        return (FT_ERR_INVALID_ARGUMENT);
    function();
    this->_called = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

ft_bool ft_once::has_run() const noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_once::has_run", "uninitialised or destroyed");
    }

    return (this->_called);
}

ft_countdown_latch::ft_countdown_latch() noexcept
    : _mutex(), _condition(), _count(0), _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

ft_countdown_latch::~ft_countdown_latch() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_countdown_latch::initialize(uint32_t count) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);

    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        lock.unlock();
        errno_abort_lifecycle(FT_CLASS_STATE_INITIALISED,
            "ft_countdown_latch::initialize", "already initialised");
    }
    this->_count = count;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    if (this->_count == 0)
        this->_condition.notify_all();
    return (FT_ERR_SUCCESS);
}

int32_t ft_countdown_latch::destroy() noexcept
{
    std::lock_guard<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    ++this->_lifetime;
    this->_count = 0;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_condition.notify_all();
    return (FT_ERR_SUCCESS);
}

int32_t ft_countdown_latch::count_down() noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_countdown_latch::count_down", "uninitialised or destroyed");
    }

    if (this->_count == 0)
        return (FT_ERR_SUCCESS);
    --this->_count;
    if (this->_count == 0)
        this->_condition.notify_all();
    return (FT_ERR_SUCCESS);
}

int32_t ft_countdown_latch::wait() noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_countdown_latch::wait", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;

    while (this->_count != 0 && this->_lifetime == lifetime)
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
    return (FT_ERR_SUCCESS);
}

#include "thread_test_probe.hpp"

int32_t ft_countdown_latch::wait_for(uint32_t timeout_milliseconds) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_countdown_latch::wait_for", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;
#ifdef LIBFT_TEST_BUILD
    if (thread_probe::watched_latch.load() == this && this->_count != 0U)
    {
        thread_probe::last_timeout.store(timeout_milliseconds);
        ++thread_probe::wait_count;
    }
#endif
    std::chrono::milliseconds timeout(timeout_milliseconds);

#ifdef LIBFT_TEST_BUILD
    if (this->_count != 0U)
        concurrency_wait::boundary(lock, false);
#endif
    if (this->_count != 0U && this->_condition.wait_for(lock, timeout, [this, lifetime]()
            { return (this->_count == 0
                    || this->_lifetime != lifetime); }) == false)
        return (FT_ERR_TIMEOUT);
#ifdef LIBFT_TEST_BUILD
    concurrency_wait::boundary(lock, true);
#endif
    if (this->_lifetime != lifetime)
        return (FT_ERR_TERMINATED);
    return (FT_ERR_SUCCESS);
}

int32_t ft_countdown_latch::wait(const ft_cancellation_token &token) noexcept
{
    if (token.is_valid() == FT_FALSE)
        return (this->wait());
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_countdown_latch::wait", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;

    while (this->_count != 0 && this->_lifetime == lifetime)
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
    return (FT_ERR_SUCCESS);
}

uint32_t ft_countdown_latch::get_count() const noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_countdown_latch::get_count", "uninitialised or destroyed");
    }

    return (this->_count);
}

ft_barrier::ft_barrier() noexcept
    : _mutex(), _condition(), _participant_count(0), _waiting_count(0),
    _generation(0), _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

ft_barrier::~ft_barrier() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_barrier::initialize(uint32_t participant_count) noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);

    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        lock.unlock();
        errno_abort_lifecycle(FT_CLASS_STATE_INITIALISED,
            "ft_barrier::initialize", "already initialised");
    }
    if (participant_count == 0)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_participant_count = participant_count;
    this->_waiting_count = 0;
    this->_generation = 0;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_barrier::destroy() noexcept
{
    std::lock_guard<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    ++this->_lifetime;
    this->_participant_count = 0;
    this->_waiting_count = 0;
    ++this->_generation;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_condition.notify_all();
    return (FT_ERR_SUCCESS);
}

int32_t ft_barrier::arrive_and_wait() noexcept
{
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_barrier::arrive_and_wait", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;
    uint32_t generation;

    generation = this->_generation;
    ++this->_waiting_count;
    if (this->_waiting_count == this->_participant_count)
    {
        this->_waiting_count = 0;
        ++this->_generation;
        this->_condition.notify_all();
        return (FT_ERR_SUCCESS);
    }
    while (generation == this->_generation
        && this->_lifetime == lifetime)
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
    return (FT_ERR_SUCCESS);
}

int32_t ft_barrier::arrive_and_wait(const ft_cancellation_token &token) noexcept
{
    if (token.is_valid() == FT_FALSE)
        return (this->arrive_and_wait());
    std::unique_lock<std::mutex> lock(this->_mutex);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        const uint8_t state = this->_initialised_state;

        lock.unlock();
        errno_abort_lifecycle(state, "ft_barrier::arrive_and_wait", "uninitialised or destroyed");
    }
    const uint64_t lifetime = this->_lifetime;
    uint32_t generation;

    if (token.is_cancellation_requested())
        return (FT_ERR_TERMINATED);
    generation = this->_generation;
    ++this->_waiting_count;
    if (this->_waiting_count == this->_participant_count)
    {
        this->_waiting_count = 0;
        ++this->_generation;
        this->_condition.notify_all();
        return (FT_ERR_SUCCESS);
    }
    while (generation == this->_generation
        && this->_lifetime == lifetime)
    {
        if (token.is_cancellation_requested() == FT_TRUE)
        {
            --this->_waiting_count;
            this->_condition.notify_all();
            return (FT_ERR_TERMINATED);
        }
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
    return (FT_ERR_SUCCESS);
}
