#ifndef THREADING_THREAD_HPP
#define THREADING_THREAD_HPP

#include "../../Core/Basic/class_nullptr.hpp"
#include "../PThread/pthread.hpp"
#include <memory>
#include <new>
#include <utility>
#include "../../Core/Template/function.hpp"
#include "../../Core/Template/invoke.hpp"
#include "../../Core/Template/move.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Memory/CMA/cma_internal.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"

#include "thread_test_probe.hpp"

class pt_mutex;

class ft_thread
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        struct start_payload
        {
            ft_function<void()> function;

            start_payload();
            ~start_payload();
        };

        uint8_t _initialised_state = FT_CLASS_STATE_UNINITIALISED;
        pthread_t _thread;
        bool _joinable;
        std::shared_ptr<start_payload> _start_payload;
        mutable pt_mutex *_state_mutex;
        bool _thread_safe_enabled;

        static void *start_routine(void *data);
        int lock_internal(bool *lock_acquired) const;
        void unlock_internal(bool lock_acquired) const;
        void teardown_thread_safety();
        int detach_locked();
        template <typename FunctionType, typename... Args>
        int32_t start(FunctionType function, Args... args);

    public:
        ft_thread();
        template <typename FunctionType, typename... Args>
        ft_thread(FunctionType function, Args... args);
        ~ft_thread();

        ft_thread(const ft_thread &) = delete;
        ft_thread &operator=(const ft_thread &) = delete;
        ft_thread(ft_thread &&other);
        ft_thread &operator=(ft_thread &&other);

        int32_t initialize() noexcept;
        template <typename FunctionType, typename... Args>
        int32_t initialize(FunctionType function, Args... args);
        int32_t destroy() noexcept;
        int32_t move(ft_thread &other) noexcept;
        uint8_t get_lifecycle_state() const noexcept { return (this->_initialised_state); }
        bool joinable() const;
        void join();
        void detach();

        int enable_thread_safety();
        int disable_thread_safety();
        bool is_thread_safe() const;
        int lock(bool *lock_acquired) const;
        void unlock(bool lock_acquired) const;
};

template <typename FunctionType, typename... Args>
ft_thread::ft_thread(FunctionType function, Args... args)
    : ft_thread()
{
    (void)this->start(ft_move(function), ft_move(args)...);
}

template <typename FunctionType, typename... Args>
int32_t ft_thread::initialize(FunctionType function, Args... args)
{
    try
    {
        return (this->start(ft_move(function), ft_move(args)...));
    }
    catch (const std::bad_alloc &)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_NO_MEMORY);
    }
}

template <typename FunctionType, typename... Args>
int32_t ft_thread::start(FunctionType function, Args... args)
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_thread::initialize", "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    start_payload *payload_raw;
    std::shared_ptr<start_payload> payload;
    std::shared_ptr<start_payload> *shared_capsule;

    payload_raw = new (std::nothrow) start_payload();
    if (!payload_raw)
        return (FT_ERR_NO_MEMORY);
    try
    {
#ifdef LIBFT_TEST_BUILD
        if (thread_probe::current && thread_probe::current->fail_control)
            payload = std::shared_ptr<start_payload>(payload_raw,
                std::default_delete<start_payload>(), thread_probe::deny_control<start_payload>());
        else
#endif
            payload = std::shared_ptr<start_payload>(payload_raw);
        this->_start_payload = payload;
        payload->function = ft_function<void()>([function, args...]() mutable
        {
            ft_invoke(function, args...);
            return ;
        });
    }
    catch (const std::bad_alloc &)
    {
        this->_start_payload.reset();
        throw;
    }
    if (!payload->function)
    {
        this->_start_payload.reset();
        return (FT_ERR_NO_MEMORY);
    }
    shared_capsule = new (std::nothrow) std::shared_ptr<start_payload>(ft_move(payload));
    if (!shared_capsule)
    {
        this->_start_payload.reset();
        return (FT_ERR_NO_MEMORY);
    }
    int create_result;

#ifdef LIBFT_TEST_BUILD
    if (thread_probe::current)
    {
        ++thread_probe::current->creates;
        if (thread_probe::current->on_create)
            thread_probe::current->on_create();
    }
    if (thread_probe::current && (thread_probe::current->fail_create
            || thread_probe::current->fail_create_at == thread_probe::current->creates))
        create_result = EAGAIN;
    else
#endif
        create_result = pt_thread_create(&this->_thread, ft_nullptr,
            &ft_thread::start_routine, shared_capsule);
    if (create_result != 0)
    {
        delete shared_capsule;
#ifdef LIBFT_TEST_BUILD
        if (thread_probe::current)
            ++thread_probe::current->capsules_freed;
#endif
        this->_start_payload.reset();
        return (cmp_map_system_error_to_ft(create_result));
    }
    this->_joinable = true;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

#endif
