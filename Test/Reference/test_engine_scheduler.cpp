#include "../../Modules/Engine/Scheduler/scheduler.hpp"
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>

namespace
{
constexpr uint32_t TASKS = 128;
constexpr uint32_t TICKS = 512;
constexpr uint32_t WORKERS = 4;
struct task_progress
{
    std::atomic<uint32_t> calls{0};
    std::atomic<uint32_t> committed{0};
    uint64_t id{};
};

static int32_t advance_task(void *context, uint64_t id, uint64_t due) noexcept
{
    task_progress &progress = *static_cast<task_progress *>(context);
    const uint32_t attempt = ++progress.calls;
    if (id != progress.id || due != progress.committed.load() + 1U || due > TICKS)
        return (FT_ERR_INVALID_STATE);
    if (attempt == 1 && id % 17U == 0)
        return (FT_ERR_IO);
    ++progress.committed;
    return (FT_ERR_SUCCESS);
}
}

int main()
{
    ft_scheduled_task slots[TASKS]{};
    ft_task_queue queue{slots, TASKS, FT_FALSE};
    task_progress progress[TASKS]{};
    uint32_t index = 0;
    while (index < TASKS)
    {
        progress[index].id = index + 1U;
        if (schedule_task(queue, index + 1U, 1, 1, advance_task, &progress[index], FT_TRUE))
            return (1);
        ++index;
    }
    std::atomic<bool> stop{false};
    std::thread workers[WORKERS];
    const auto start = std::chrono::steady_clock::now();
    index = 0;
    while (index < WORKERS)
    {
        workers[index++] = std::thread([&queue, &stop]()
        {
            while (!stop.load())
            {
                if (!schedule_work_one(queue))
                    std::this_thread::yield();
            }
            return ;
        });
    }
    uint32_t failures = 0;
    while (std::chrono::steady_clock::now() - start < std::chrono::seconds(30))
    {
        const int32_t result = schedule_run(queue, TICKS, 31);
        if (result == FT_ERR_IO)
            ++failures;
        else if (result != FT_ERR_SUCCESS)
            break ;
        index = 0;
        while (index < TASKS && slots[index].phase.load() == FT_TASK_WAITING
            && slots[index].due == TICKS + 1U)
            ++index;
        if (index == TASKS)
            break ;
        std::this_thread::yield();
    }
    stop.store(true);
    index = 0;
    while (index < WORKERS)
        workers[index++].join();
    if (failures != TASKS / 17U)
        return (2);
    index = 0;
    while (index < TASKS)
    {
        uint32_t expected = TICKS;
        if (progress[index].id % 17U == 0)
            ++expected;
        if (progress[index].calls != expected || progress[index].committed != TICKS
            || slots[index].phase.load() != FT_TASK_WAITING || slots[index].due != TICKS + 1U
            || schedule_cancel(queue, slots[index].id) != FT_ERR_SUCCESS)
            return (3);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("%u workers, %u committed deadlines, %u retries in %.3f ms\n",
        WORKERS, TASKS * TICKS, failures, std::chrono::duration<double, std::milli>(elapsed).count());
    return (0);
}
