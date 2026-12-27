#ifndef THREADING_ERRNO_GUARD_HPP
#define THREADING_ERRNO_GUARD_HPP

#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"

template <typename MutexType>
class ft_unique_lock;

template <typename GuardType>
class pt_errno_guard
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        template <typename Lock>
        static void release(Lock &guard) noexcept
        {
            if (guard.owns_lock())
                guard.unlock();
        }

        template <typename MutexType>
        static void release(ft_unique_lock<MutexType> &guard) noexcept
        {
            const auto prior = guard._last_error;
            if (guard.owns_lock())
                (void)guard.unlock();
            guard._last_error = prior;
        }

        GuardType  *_first_guard;
        GuardType  *_second_guard;

    public:
        pt_errno_guard(GuardType &first_guard, GuardType &second_guard) noexcept;
        ~pt_errno_guard() noexcept;

        void dismiss() noexcept;
};

template <typename GuardType>
pt_errno_guard<GuardType>::pt_errno_guard(GuardType &first_guard,
        GuardType &second_guard) noexcept
    : _first_guard(&first_guard)
    , _second_guard(&second_guard)
{
    (void)first_guard.owns_lock();
    (void)second_guard.owns_lock();
    return ;
}

template <typename GuardType>
pt_errno_guard<GuardType>::~pt_errno_guard() noexcept
{
    if (this->_second_guard)
        release(*this->_second_guard);
    if (this->_first_guard)
        release(*this->_first_guard);
    return ;
}

template <typename GuardType>
void pt_errno_guard<GuardType>::dismiss() noexcept
{
    this->_first_guard = ft_nullptr;
    this->_second_guard = ft_nullptr;
    return ;
}

#endif
