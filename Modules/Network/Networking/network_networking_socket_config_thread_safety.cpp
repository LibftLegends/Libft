#include "networking.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

int32_t socket_config_prepare_thread_safety(SocketConfig *config)
{
    if (config == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    config->require_active();
    return (FT_ERR_SUCCESS);
}

void socket_config_teardown_thread_safety(SocketConfig *config)
{
    if (config == ft_nullptr)
        return ;
    config->require_active();
    return ;
}

int32_t socket_config_lock(const SocketConfig *config, ft_bool *lock_acquired)
{
    if (config == ft_nullptr)
    {
        if (lock_acquired != ft_nullptr)
            *lock_acquired = FT_FALSE;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    config->require_active();
    if (lock_acquired != ft_nullptr)
        *lock_acquired = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

void socket_config_unlock(const SocketConfig *config, ft_bool lock_acquired)
{
    if (config == ft_nullptr)
        return ;
    config->require_active();
    if (lock_acquired == FT_FALSE)
        return ;
    return ;
}
