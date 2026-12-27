#include "config.hpp"
#include "config_test_hooks.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/pthread_internal.hpp"
#include <new>
#include "../PThread/recursive_mutex.hpp"

int32_t config_entry_prepare_thread_safety(config_entry *entry)
{
    pt_mutex *mutex_pointer;
    int32_t initialize_error;

    if (!entry)
        return (FT_ERR_INVALID_ARGUMENT);
    if (entry->mutex)
        return (FT_ERR_SUCCESS);
#ifdef LIBFT_TEST_BUILD
    if (config_test_hooks::before_entry_mutex)
        config_test_hooks::before_entry_mutex(entry);
#endif
    mutex_pointer = new (std::nothrow) pt_mutex();
    if (!mutex_pointer)
        return (FT_ERR_NO_MEMORY);
#ifdef LIBFT_TEST_BUILD
    if (config_test_hooks::before_entry_initialize)
        config_test_hooks::before_entry_initialize();
#endif
    initialize_error = mutex_pointer->initialize();
    if (initialize_error != FT_ERR_SUCCESS)
    {
        delete mutex_pointer;
        return (initialize_error);
    }
    entry->mutex = mutex_pointer;
    return (FT_ERR_SUCCESS);
}

void config_entry_teardown_thread_safety(config_entry *entry)
{
    if (!entry)
        return ;
    if (entry->mutex)
    {
        entry->mutex->destroy();
        delete entry->mutex;
        entry->mutex = ft_nullptr;
    }
    return ;
}

int32_t config_entry_lock(config_entry *entry, ft_bool *lock_acquired)
{
    int32_t lock_error;

    if (lock_acquired)
        *lock_acquired = FT_FALSE;
    if (!entry)
        return (FT_ERR_INVALID_ARGUMENT);
    lock_error = pt_mutex_lock_if_not_null(entry->mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (lock_acquired && entry->mutex)
        *lock_acquired = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

void config_entry_unlock(config_entry *entry, ft_bool lock_acquired)
{
    if (!entry || lock_acquired == FT_FALSE)
        return ;
    (void)pt_mutex_unlock_if_not_null(entry->mutex);
    return ;
}
