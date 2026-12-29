#ifndef FT_RECURSIVE_MUTEX_HELPERS_HPP
# define FT_RECURSIVE_MUTEX_HELPERS_HPP

#include "../../Core/Errno/errno.hpp"
#include "recursive_mutex.hpp"

static inline int32_t pt_recursive_mutex_lock_if_not_null(
    const pt_recursive_mutex *mutex_pointer)
{
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (mutex_pointer->lock());
}

static inline int32_t pt_recursive_mutex_unlock_if_not_null(
    const pt_recursive_mutex *mutex_pointer)
{
    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    return (mutex_pointer->unlock());
}

#endif
