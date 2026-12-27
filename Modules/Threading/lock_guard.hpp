#ifndef THREADING_LOCK_GUARD_HPP
#define THREADING_LOCK_GUARD_HPP

#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include "../PThread/pthread.hpp"
#include "../PThread/pthread_internal.hpp"
#include "../PThread/recursive_mutex.hpp"
#include <cstdint>
#include <functional>
#include "../Errno/errno_internal.hpp"

template <typename MutexType>
class ft_lock_guard
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        MutexType *_mutex = ft_nullptr;
        uint8_t _initialised_state = FT_CLASS_STATE_UNINITIALISED;

    protected:
        int32_t acquire(MutexType &mutex, const char *method)
        {
            if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
                errno_abort_lifecycle(this->_initialised_state, method, "already initialised");
            this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            int32_t error = mutex.lock();
            if (error != FT_ERR_SUCCESS)
                return (error);
            this->_mutex = &mutex;
            this->_initialised_state = FT_CLASS_STATE_INITIALISED;
            return (FT_ERR_SUCCESS);
        }

    public:
        ft_lock_guard() = default;
        explicit ft_lock_guard(MutexType &mutex)
        {
            (void)this->initialize(mutex);
        }

        ~ft_lock_guard()
        {
            (void)this->destroy();
        }

        ft_lock_guard(const ft_lock_guard &) = delete;
        ft_lock_guard &operator=(const ft_lock_guard &) = delete;

        int32_t initialize(MutexType &mutex)
        {
            return (this->acquire(mutex, "ft_lock_guard::initialize"));
        }

        int32_t destroy()
        {
            if (!this->_mutex)
                return (FT_ERR_SUCCESS);
            const int32_t result = this->_mutex->unlock();
            if (result != FT_ERR_SUCCESS)
                return (result);
            this->_mutex = ft_nullptr;
            this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            return (FT_ERR_SUCCESS);
        }
};

class ft_recursive_lock_guard : public ft_lock_guard<pt_recursive_mutex>
{
    public:
        ft_recursive_lock_guard() = default;
        explicit ft_recursive_lock_guard(pt_recursive_mutex &mutex)
        {
            (void)this->initialize(mutex);
        }

        int32_t initialize(pt_recursive_mutex &mutex)
        {
            return (this->acquire(mutex, "ft_recursive_lock_guard::initialize"));
        }
};

class ft_recursive_mutex_pair_guard
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state = FT_CLASS_STATE_UNINITIALISED;
        ft_recursive_lock_guard _first;
        ft_recursive_lock_guard _second;

    public:
        ft_recursive_mutex_pair_guard() = default;
        ft_recursive_mutex_pair_guard(pt_recursive_mutex &first, pt_recursive_mutex &second)
        {
            (void)this->initialize(first, second);
        }

        ~ft_recursive_mutex_pair_guard()
        {
            (void)this->destroy();
        }

        ft_recursive_mutex_pair_guard(const ft_recursive_mutex_pair_guard &) = delete;
        ft_recursive_mutex_pair_guard &operator=(const ft_recursive_mutex_pair_guard &) = delete;

        int32_t initialize(pt_recursive_mutex &first, pt_recursive_mutex &second)
        {
            if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
                errno_abort_lifecycle(this->_initialised_state,
                    "ft_recursive_mutex_pair_guard::initialize", "already initialised");
            this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            (void)first.lockState();
            (void)second.lockState();
            pt_recursive_mutex *lower = &first;
            pt_recursive_mutex *upper = &second;
            if (std::less<pt_recursive_mutex *>()(upper, lower))
            {
                lower = &second;
                upper = &first;
            }
            int32_t error = this->_first.initialize(*lower);
            if (error != FT_ERR_SUCCESS)
                return (error);
            if (lower != upper)
            {
                error = this->_second.initialize(*upper);
                if (error != FT_ERR_SUCCESS)
                {
                    (void)this->_first.destroy();
                    return (error);
                }
            }
            this->_initialised_state = FT_CLASS_STATE_INITIALISED;
            return (FT_ERR_SUCCESS);
        }

        int32_t destroy()
        {
            if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
                return (FT_ERR_SUCCESS);
            int32_t second_error = this->_second.destroy();
            int32_t first_error = this->_first.destroy();
            if (second_error != FT_ERR_SUCCESS)
                return (second_error);
            if (first_error == FT_ERR_SUCCESS)
                this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            return (first_error);
        }
};

#endif
