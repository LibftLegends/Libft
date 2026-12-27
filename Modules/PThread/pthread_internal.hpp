#ifndef PTHREAD_INTERNAL_HPP
# define PTHREAD_INTERNAL_HPP


#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif
#include <cstdint>
#include "../Errno/errno.hpp"
#include "mutex.hpp"
#include "recursive_mutex.hpp"

#ifdef LIBFT_TEST_BUILD
extern thread_local int32_t pt_cond_init_override_error_for_test;
extern thread_local bool pt_mutex_fail_native_allocation_for_test;
inline thread_local void (*pt_before_mutex_native_for_test)(const void *) = ft_nullptr;
inline thread_local int32_t (*pt_after_mutex_destroy_for_test)(const void *) = ft_nullptr;
inline thread_local const void *pt_fail_after_broadcast_for_test = ft_nullptr;
inline thread_local int32_t (*pt_after_condition_disable_for_test)(const void *) = ft_nullptr;
inline thread_local void (*pt_after_queue_wait_for_test)(const void *) = ft_nullptr;
inline thread_local void (*pt_mutex_released_for_test)(uintptr_t) = ft_nullptr;
extern thread_local bool pt_recursive_mutex_fail_native_allocation_for_test;
inline thread_local void (*pt_recursive_mutex_released_for_test)(uintptr_t) = ft_nullptr;
#endif

static inline int    pt_mutex_lock_if_not_null(const pt_mutex *mutex_pointer)
{
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (mutex_pointer->lock());
}

static inline int    pt_mutex_unlock_if_not_null(const pt_mutex *mutex_pointer)
{
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (mutex_pointer->unlock());
}

static inline int    pt_recursive_mutex_lock_if_not_null(
    const pt_recursive_mutex *mutex_pointer)
{
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (mutex_pointer->lock());
}

static inline int    pt_recursive_mutex_try_lock_if_not_null(
    const pt_recursive_mutex *mutex_pointer)
{
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (mutex_pointer->try_lock(pt_thread_self()));
}

static inline int    pt_recursive_mutex_unlock_if_not_null(
    const pt_recursive_mutex *mutex_pointer)
{
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (mutex_pointer->unlock());
}

static inline int32_t pt_rwlock_rdlock_if_not_null(t_pt_rwlock *rwlock)
{
    if (rwlock == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (pt_rwlock_strategy_rdlock(rwlock));
}

static inline int32_t pt_rwlock_rdunlock_if_not_null(t_pt_rwlock *rwlock)
{
    if (rwlock == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (pt_rwlock_strategy_rdunlock(rwlock));
}

static inline int32_t pt_rwlock_wrlock_if_not_null(t_pt_rwlock *rwlock)
{
    if (rwlock == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (pt_rwlock_strategy_wrlock(rwlock));
}

static inline int32_t pt_rwlock_wrunlock_if_not_null(t_pt_rwlock *rwlock)
{
    if (rwlock == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (pt_rwlock_strategy_wrunlock(rwlock));
}

#endif
