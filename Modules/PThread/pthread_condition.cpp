#include <pthread.h>
#include <cerrno>
#include "condition.hpp"
#include "../Basic/class_nullptr.hpp"
#include "pthread_internal.hpp"

#ifdef LIBFT_TEST_BUILD
thread_local int32_t pt_cond_init_override_error_for_test = 0;
#endif

int pt_cond_init(pthread_cond_t *condition, const pthread_condattr_t *attributes)
{
    if (condition == ft_nullptr)
        return (EINVAL);
#ifdef LIBFT_TEST_BUILD
    if (pt_cond_init_override_error_for_test != 0)
    {
        const int32_t error_code = pt_cond_init_override_error_for_test;
        pt_cond_init_override_error_for_test = 0;
        return (error_code);
    }
#endif
    return (pthread_cond_init(condition, attributes));
}

int pt_cond_destroy(pthread_cond_t *condition)
{
    if (condition == ft_nullptr)
        return (EINVAL);
    return (pthread_cond_destroy(condition));
}

int pt_cond_wait(pthread_cond_t *condition, pthread_mutex_t *mutex)
{
    if (condition == ft_nullptr || mutex == ft_nullptr)
        return (-1);
    return (pthread_cond_wait(condition, mutex));
}

int pt_cond_signal(pthread_cond_t *condition)
{
    if (condition == ft_nullptr)
        return (EINVAL);
    return (pthread_cond_signal(condition));
}

int pt_cond_broadcast(pthread_cond_t *condition)
{
    if (condition == ft_nullptr)
        return (EINVAL);
    return (pthread_cond_broadcast(condition));
}
