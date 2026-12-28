#include "pthread.hpp"
#include "../../Core/Basic/limits.hpp"
#include "mutex.hpp"
#include "recursive_mutex.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno.hpp"

int pt_thread_equal(pthread_t thread1, pthread_t thread2)
{
    int equal_result;

    equal_result = cmp_thread_equal(thread1, thread2);
    return (equal_result);
}
