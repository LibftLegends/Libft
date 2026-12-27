#pragma once
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/PThread/pthread.hpp"

struct storage_worker_probe : thread_probe::events
{
    explicit storage_worker_probe(kv_store &store)
    {
        target = &store._background_thread;
        thread_probe::wait_count.store(0);
        thread_probe::last_timeout.store(0);
        thread_probe::current = this;
    }

    ft_bool waiting(uint32_t count) const
    {
        const auto deadline = time_monotonic() + 3500;
        while (thread_probe::wait_count.load() < count && time_monotonic() < deadline)
            pt_thread_sleep(1U);
        return (thread_probe::wait_count.load() >= count);
    }

    ~storage_worker_probe()
    {
        thread_probe::current = ft_nullptr;
        thread_probe::watched_latch.store(ft_nullptr);
    }
};
