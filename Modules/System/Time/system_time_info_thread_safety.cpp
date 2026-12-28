#include <cstdlib>
#include <new>

#include "time.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/pthread_internal.hpp"
#include "../../Concurrency/PThread/pthread.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

static void time_info_disable_thread_safety_internal(t_time_info *time_info)
{
    if (!time_info)
        return ;
    if (time_info->mutex)
    {
        time_info->mutex->~pt_mutex();
        std::free(time_info->mutex);
        time_info->mutex = ft_nullptr;
    }
    time_info->thread_safe_enabled = FT_FALSE;
    return ;
}

int32_t time_info_enable_thread_safety(t_time_info *time_info)
{
    pt_mutex    *mutex_pointer;
    void        *memory;
    int32_t         error_code;

    if (!time_info)
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_ERR_INVALID_ARGUMENT);
    }
    if (time_info->thread_safe_enabled && time_info->mutex)
    {
        (void)(FT_ERR_SUCCESS);
        return (FT_ERR_SUCCESS);
    }
    memory = std::malloc(sizeof(pt_mutex));
    if (!memory)
    {
        (void)(FT_ERR_NO_MEMORY);
        return (FT_ERR_NO_MEMORY);
    }
    mutex_pointer = new(memory) pt_mutex();
    {
        int32_t mutex_error;

        if (mutex_pointer == ft_nullptr)
            mutex_error = FT_ERR_NO_MEMORY;
        else
            mutex_error = mutex_pointer->initialize();

        if (mutex_error != FT_ERR_SUCCESS)
        {
            mutex_pointer->~pt_mutex();
            std::free(memory);
            (void)(mutex_error);
            return (mutex_error);
        }
    }
    time_info->mutex = mutex_pointer;
    time_info->thread_safe_enabled = FT_TRUE;
    error_code = FT_ERR_SUCCESS;
    (void)(error_code);
    return (FT_ERR_SUCCESS);
}

void    time_info_disable_thread_safety(t_time_info *time_info)
{
    if (!time_info)
        return ;
    time_info_disable_thread_safety_internal(time_info);
    return ;
}

int32_t time_info_lock(const t_time_info *time_info, ft_bool *lock_acquired)
{
    t_time_info *mutable_info;

    if (lock_acquired)
        *lock_acquired = FT_FALSE;
    if (!time_info)
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_ERR_INVALID_ARGUMENT);
    }
    mutable_info = const_cast<t_time_info *>(time_info);
    if (!mutable_info->thread_safe_enabled || !mutable_info->mutex)
    {
        (void)(FT_ERR_SUCCESS);
        return (FT_ERR_SUCCESS);
    }
    {
        int32_t lock_error;

        lock_error = pt_mutex_lock_if_not_null(mutable_info->mutex);
        if (lock_error != FT_ERR_SUCCESS)
        {
            (void)(lock_error);
            return (lock_error);
        }
    }
    if (lock_acquired)
        *lock_acquired = FT_TRUE;
    (void)(FT_ERR_SUCCESS);
    return (FT_ERR_SUCCESS);
}

void    time_info_unlock(const t_time_info *time_info, ft_bool lock_acquired)
{
    t_time_info *mutable_info;

    if (!time_info)
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return ;
    }
    if (!lock_acquired)
    {
        (void)(FT_ERR_SUCCESS);
        return ;
    }
    mutable_info = const_cast<t_time_info *>(time_info);
    if (!mutable_info->mutex)
    {
        (void)(FT_ERR_SUCCESS);
        return ;
    }
    {
        int32_t unlock_error;

        unlock_error = pt_mutex_unlock_if_not_null(mutable_info->mutex);
        if (unlock_error != FT_ERR_SUCCESS)
        {
            (void)(unlock_error);
            return ;
        }
    }
    (void)(FT_ERR_SUCCESS);
    return ;
}

ft_bool    time_info_is_thread_safe(const t_time_info *time_info)
{
    if (!time_info)
        return (FT_FALSE);
    if (!time_info->thread_safe_enabled || !time_info->mutex)
        return (FT_FALSE);
    return (FT_TRUE);
}
