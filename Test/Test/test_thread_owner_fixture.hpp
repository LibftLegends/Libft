#pragma once
#include "../../Modules/Threading/thread.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include <atomic>
#include <chrono>
#include <memory>
#include <thread>

namespace
{
struct native_thread_log : thread_probe::events
{
    thread_probe::events *prior = thread_probe::current;
    native_thread_log()
    {
        all_joins = FT_TRUE;
        thread_probe::current = this;
    }
    ~native_thread_log() { thread_probe::current = prior; }
};

struct thread_job
{
    struct counters
    {
        std::atomic<uint32_t> entered{0};
        std::atomic<uint32_t> done{0};
        std::atomic<uint32_t> released{0};
        std::atomic<bool> go{false};
        std::atomic<bool> expired{false};
    };

    struct capture
    {
        std::shared_ptr<counters> data;
        explicit capture(const std::shared_ptr<counters> &value) : data(value) {}
        ~capture() { ++data->released; }
    };

    std::shared_ptr<counters> data = std::make_shared<counters>();
    std::weak_ptr<ft_thread::start_payload> payload;

    int32_t start(ft_thread &owner)
    {
        auto tracked = std::make_shared<capture>(data);
        const auto status = owner.initialize([tracked]() {
            auto &state = *tracked->data;
            ++state.entered;
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(6);
            while (!state.go.load())
            {
                if (std::chrono::steady_clock::now() >= deadline)
                {
                    state.expired.store(true);
                    return ;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            ++state.done;
        });
        payload = owner._start_payload;
        return (status);
    }

    bool await(const std::atomic<uint32_t> &counter) const
    {
        const auto stop = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (!counter.load() && std::chrono::steady_clock::now() < stop)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        return (counter.load() == 1U && !data->expired.load());
    }

    bool started() const { return (await(data->entered) && !payload.expired()); }
    bool retired() const { return (await(data->released) && payload.expired()); }
    void release() { data->go.store(true); }
    ~thread_job() { release(); }
};
}
