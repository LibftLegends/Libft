#ifndef FT_ENGINE_SCHEDULER_HPP
# define FT_ENGINE_SCHEDULER_HPP

#include "../../Core/Errno/errno.hpp"


#include <atomic>

typedef int32_t (*ft_scheduled_action)(void *, uint64_t, uint64_t) noexcept;

enum ft_task_phase : uint32_t
{
    FT_TASK_FREE, FT_TASK_WAITING, FT_TASK_READY, FT_TASK_RUNNING, FT_TASK_DONE
};

struct ft_scheduled_task
{
    std::atomic<uint32_t> phase{FT_TASK_FREE};
    uint64_t id{};
    uint64_t due{};
    uint64_t interval{};
    ft_scheduled_action action{};
    void *context{};
    ft_bool background{};
    int32_t result{};
};

struct ft_task_queue
{
    ft_scheduled_task *tasks;
    ft_size_t capacity;
    ft_bool dispatching;
};

int32_t schedule_task(ft_task_queue &queue, uint64_t id, uint64_t due,
    uint64_t interval, ft_scheduled_action action, void *context, ft_bool background) noexcept;
int32_t schedule_cancel(ft_task_queue &queue, uint64_t id) noexcept;
ft_bool schedule_work_one(ft_task_queue &queue) noexcept;
int32_t schedule_run(ft_task_queue &queue, uint64_t now, ft_size_t budget) noexcept;

#endif
