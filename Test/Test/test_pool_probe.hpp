#pragma once
#include "../../Modules/Threading/thread_pool.hpp"

struct pool_probe
{
    static uint8_t state(const ft_thread_pool &pool) { return (pool._initialised_state); }
    static pt_recursive_mutex *safety(const ft_thread_pool &pool) { return (pool._thread_safe_mutex); }
    static pt_recursive_mutex *work(const ft_thread_pool &pool) { return (pool._work_mutex); }
    static ft_size_t active(const ft_thread_pool &pool) { return (pool._active); }
    static ft_size_t pending(const ft_thread_pool &pool) { return (pool._tasks.size()); }
    static bool stopped(const ft_thread_pool &pool) { return (pool._stop.load()); }
    static const std::atomic<uint32_t> *epoch(const ft_thread_pool &pool, bool idle)
    {
        if (idle)
            return (&pool._idle_epoch);
        return (&pool._work_epoch);
    }
    static bool prepared(const ft_thread_pool &pool)
    {
        return (pool._work_mutex
            && pool._tasks._initialised_state == FT_CLASS_STATE_INITIALISED
            && pool._workers.is_initialised() == FT_CLASS_STATE_INITIALISED
            && pool._workers.capacity() >= pool._configured_thread_count);
    }

    static bool released(const ft_thread_pool &pool)
    {
        return (!pool._work_mutex && !pool._thread_safe_mutex
            && pool._tasks._initialised_state == FT_CLASS_STATE_DESTROYED
            && pool._workers.is_initialised() == FT_CLASS_STATE_DESTROYED);
    }

    static bool config(const ft_thread_pool &pool, ft_size_t count, ft_size_t limit)
    {
        return (pool._configured_thread_count == count && pool._max_tasks == limit);
    }
};
