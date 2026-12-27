#pragma once
#include "../../Modules/Threading/concurrency.hpp"
#include <atomic>
#include <chrono>
#include <thread>

namespace
{
struct wait_acknowledgement
{
    static inline thread_local wait_acknowledgement *active = ft_nullptr;
    std::atomic<bool> entered{false};

    void watch()
    {
        active = this;
        concurrency_wait::observe = [](std::unique_lock<std::mutex> &, bool waking) {
            if (!waking)
                active->entered.store(true);
        };
    }

    void stop()
    {
        concurrency_wait::observe = ft_nullptr;
        active = ft_nullptr;
    }

    bool arrived() const
    {
        const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (!entered.load() && std::chrono::steady_clock::now() < limit)
            std::this_thread::yield();
        return (entered.load());
    }
};
}
