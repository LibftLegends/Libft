#pragma once
#ifdef LIBFT_TEST_BUILD
#include "../../Concurrency/PThread/pthread_internal.hpp"
#include <new>

namespace storage_mutex_test
{
inline thread_local int32_t attempts = 0;
inline thread_local int32_t rejected = 0;
inline thread_local int32_t native = 0;
inline thread_local int32_t released = 0;
inline thread_local ft_bool enabled = FT_FALSE;

inline pt_recursive_mutex *allocate()
{
    if (enabled)
    {
        ++attempts;
        if (attempts == rejected)
            return (ft_nullptr);
        if (attempts == native)
            pt_recursive_mutex_fail_native_allocation_for_test = true;
    }
    return (new (std::nothrow) pt_recursive_mutex());
}

inline void discard(pt_recursive_mutex *candidate)
{
    delete candidate;
    if (enabled)
        ++released;
    return ;
}
}
#endif
