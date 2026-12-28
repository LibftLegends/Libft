#include "thread.hpp"
#include <cerrno>
#include "../PThread/mutex.hpp"
#include "../PThread/pthread_internal.hpp"
#include <new>
#include "../../Core/Template/move.hpp"
#include "../PThread/recursive_mutex.hpp"

ft_thread::start_payload::start_payload()
    : function()
{
    return ;
}

ft_thread::start_payload::~start_payload()
{
#ifdef LIBFT_TEST_BUILD
    if (thread_probe::current)
        ++thread_probe::current->payloads_freed;
#endif
    return ;
}

void *ft_thread::start_routine(void *data)
{
    std::shared_ptr<start_payload> *payload_capsule;
    payload_capsule = static_cast<std::shared_ptr<start_payload> *>(data);
    if (payload_capsule == ft_nullptr)
        return (ft_nullptr);
    std::shared_ptr<start_payload> payload(ft_move(*payload_capsule));
    delete payload_capsule;
    if (!payload)
        return (ft_nullptr);
    payload->function();
    return (ft_nullptr);
}

ft_thread::ft_thread()
    : _thread(), _joinable(false), _start_payload(),
      _state_mutex(ft_nullptr), _thread_safe_enabled(false)
{
    return ;
}

ft_thread::~ft_thread()
{
    (void)this->destroy();
}

int32_t ft_thread::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_thread::initialize", "already initialised");
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_thread::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    bool acquired = false;
    int32_t status = this->lock_internal(&acquired);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = this->detach_locked();
    this->unlock_internal(acquired);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = this->disable_thread_safety();
    if (status == FT_ERR_SUCCESS)
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (status);
}

ft_thread::ft_thread(ft_thread &&other) : ft_thread()
{
    (void)this->move(other);
}

ft_thread &ft_thread::operator=(ft_thread &&other)
{
    (void)this->move(other);
    return (*this);
}

int32_t ft_thread::move(ft_thread &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_thread::move", "source is uninitialised");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    bool acquired = false;
    bool incoming = false;
    int32_t status = this->lock_internal(&acquired);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = other.lock_internal(&incoming);
    if (status == FT_ERR_SUCCESS)
        status = this->detach_locked();
    if (status != FT_ERR_SUCCESS)
    {
        other.unlock_internal(incoming);
        this->unlock_internal(acquired);
        return (status);
    }
    pt_mutex *old_mutex = this->_state_mutex;
    this->_thread = other._thread;
    this->_joinable = other._joinable;
    this->_start_payload = ft_move(other._start_payload);
    this->_initialised_state = other._initialised_state;
    this->_state_mutex = other._state_mutex;
    this->_thread_safe_enabled = other._thread_safe_enabled;
    other._thread = pthread_t{};
    other._joinable = false;
    other._state_mutex = ft_nullptr;
    other._thread_safe_enabled = false;
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    this->unlock_internal(incoming);
    if (acquired)
        (void)old_mutex->unlock();
    if (old_mutex)
    {
        status = old_mutex->destroy();
        delete old_mutex;
    }
    return (status);
}

bool ft_thread::joinable() const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_thread::joinable");
    bool lock_acquired;
    bool joinable_state;

    lock_acquired = false;
    int lock_error = this->lock_internal(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return (false);
    joinable_state = this->_joinable;
    this->unlock_internal(lock_acquired);
    return (joinable_state);
}

void ft_thread::join()
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_thread::join");
    bool lock_acquired;

    lock_acquired = false;
    int lock_error = this->lock_internal(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return ;
    if (!this->_joinable)
    {
        this->_start_payload.reset();
        this->unlock_internal(lock_acquired);
        return ;
    }
    int join_result;
#ifdef LIBFT_TEST_BUILD
    auto *probe = thread_probe::current;
    if (probe && (probe->target == this || probe->all_joins))
        ++probe->joins;
    if (probe && probe->target == this && probe->fail_join)
    {
        probe->fail_join = FT_FALSE;
        join_result = EBUSY;
    }
    else
#endif
        join_result = pt_thread_join(this->_thread, ft_nullptr);
#ifdef LIBFT_TEST_BUILD
    if (!join_result && probe && (probe->target == this || probe->all_joins))
        ++probe->joined;
#endif
    if (join_result != 0)
    {
        if (join_result == ESRCH || join_result == EINVAL)
        {
            this->_joinable = false;
            this->_start_payload.reset();
        }
        this->unlock_internal(lock_acquired);
        return ;
    }
    this->_joinable = false;
    this->_start_payload.reset();
    this->unlock_internal(lock_acquired);
    return ;
}

void ft_thread::detach()
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_thread::detach");
    bool lock_acquired;

    lock_acquired = false;
    int lock_error = this->lock_internal(&lock_acquired);
    if (lock_error != FT_ERR_SUCCESS)
        return ;
    this->detach_locked();
    this->unlock_internal(lock_acquired);
    return ;
}

int ft_thread::enable_thread_safety()
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_thread::enable_thread_safety");
    if (this->_state_mutex != ft_nullptr)
        return (0);
    this->_state_mutex = new (std::nothrow) pt_mutex();
    if (this->_state_mutex == ft_nullptr)
        return (-1);
    int init_error = this->_state_mutex->initialize();
    if (init_error != FT_ERR_SUCCESS)
    {
        delete this->_state_mutex;
        this->_state_mutex = ft_nullptr;
        return (init_error);
    }
    this->_thread_safe_enabled = true;
    return (FT_ERR_SUCCESS);
}

int ft_thread::disable_thread_safety()
{
    int32_t status = FT_ERR_SUCCESS;
    if (this->_state_mutex)
    {
        status = this->_state_mutex->destroy();
        delete this->_state_mutex;
        this->_state_mutex = ft_nullptr;
    }
    this->_thread_safe_enabled = false;
    return (status);
}

bool ft_thread::is_thread_safe() const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_thread::is_thread_safe");
    return (this->_state_mutex != ft_nullptr);
}

int ft_thread::lock(bool *lock_acquired) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_thread::lock");
    return (this->lock_internal(lock_acquired));
}

void ft_thread::unlock(bool lock_acquired) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_thread::unlock");
    this->unlock_internal(lock_acquired);
}

int ft_thread::lock_internal(bool *lock_acquired) const
{
    int mutex_error;

    if (lock_acquired != ft_nullptr)
        *lock_acquired = false;
    if (!this->_thread_safe_enabled)
        return (FT_ERR_SUCCESS);
    mutex_error = pt_mutex_lock_if_not_null(this->_state_mutex);
    if (mutex_error != FT_ERR_SUCCESS)
    {
        if (mutex_error == FT_ERR_MUTEX_ALREADY_LOCKED)
        {
            bool state_lock_acquired;

            state_lock_acquired = false;
            if (this->_state_mutex->lock_state(&state_lock_acquired) == 0)
                this->_state_mutex->unlock_state(state_lock_acquired);
            return (FT_ERR_SUCCESS);
        }
        return (mutex_error);
    }
    if (lock_acquired != ft_nullptr)
        *lock_acquired = true;
    return (FT_ERR_SUCCESS);
}

void ft_thread::unlock_internal(bool lock_acquired) const
{
    if (!lock_acquired || this->_state_mutex == ft_nullptr)
        return ;
    (void)pt_mutex_unlock_if_not_null(this->_state_mutex);
    return ;
}

void ft_thread::teardown_thread_safety()
{
    if (this->_state_mutex != ft_nullptr)
    {
        this->_state_mutex->destroy();
        delete this->_state_mutex;
        this->_state_mutex = ft_nullptr;
    }
    this->_thread_safe_enabled = false;
    return ;
}

int ft_thread::detach_locked()
{
    if (!this->_joinable)
    {
        this->_start_payload.reset();
        return (FT_ERR_SUCCESS);
    }
    int detach_result;
#ifdef LIBFT_TEST_BUILD
    auto *probe = thread_probe::current;
    const bool observe = probe && (probe->target == this || probe->all_joins);
    if (observe)
        ++probe->detaches;
    if (observe && probe->fail_detach)
    {
        probe->fail_detach = FT_FALSE;
        detach_result = EBUSY;
    }
    else
#endif
        detach_result = pt_thread_detach(this->_thread);
#ifdef LIBFT_TEST_BUILD
    if (observe && !detach_result)
        ++probe->detached;
#endif
    if (detach_result != 0)
    {
        if (detach_result == ESRCH || detach_result == EINVAL)
        {
            this->_joinable = false;
            this->_start_payload.reset();
        }
        return (cmp_map_system_error_to_ft(detach_result));
    }
    this->_joinable = false;
    this->_start_payload.reset();
    return (FT_ERR_SUCCESS);
}
