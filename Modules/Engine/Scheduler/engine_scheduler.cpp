#include "scheduler.hpp"

int32_t schedule_task(ft_task_queue &queue, uint64_t id, uint64_t due,
    uint64_t interval, ft_scheduled_action action, void *context, ft_bool background) noexcept
{
    if (!queue.tasks || !queue.capacity || !id || !action || background > 1)
        return (FT_ERR_INVALID_ARGUMENT);
    if (queue.dispatching)
        return (FT_ERR_INVALID_OPERATION);
    ft_scheduled_task *available = nullptr;
    ft_size_t index = 0;
    while (index < queue.capacity)
    {
        ft_scheduled_task &task = queue.tasks[index++];
        if (task.phase.load() == FT_TASK_FREE)
            available = &task;
        else if (task.id == id)
            return (FT_ERR_ALREADY_EXISTS);
    }
    if (!available)
        return (FT_ERR_FULL);
    available->id = id;
    available->due = due;
    available->interval = interval;
    available->action = action;
    available->context = context;
    available->background = background;
    available->phase.store(FT_TASK_WAITING);
    return (FT_ERR_SUCCESS);
}

int32_t schedule_cancel(ft_task_queue &queue, uint64_t id) noexcept
{
    if (!queue.tasks || !queue.capacity || !id)
        return (FT_ERR_INVALID_ARGUMENT);
    if (queue.dispatching)
        return (FT_ERR_INVALID_OPERATION);
    ft_size_t index = 0;
    while (index < queue.capacity)
    {
        ft_scheduled_task &task = queue.tasks[index++];
        uint32_t phase = task.phase.load();
        if (phase != FT_TASK_FREE && task.id == id)
        {
            if (phase == FT_TASK_RUNNING || !task.phase.compare_exchange_strong(phase, FT_TASK_FREE))
                return (FT_ERR_INVALID_OPERATION);
            return (FT_ERR_SUCCESS);
        }
    }
    return (FT_ERR_NOT_FOUND);
}

ft_bool schedule_work_one(ft_task_queue &queue) noexcept
{
    if (!queue.tasks)
        return (FT_FALSE);
    ft_size_t index = 0;
    while (index < queue.capacity)
    {
        ft_scheduled_task &task = queue.tasks[index++];
        // Avoid a contended write on every idle slot. The claim still synchronizes.
        if (task.phase.load(std::memory_order_relaxed) != FT_TASK_READY)
            continue ;
        uint32_t expected = FT_TASK_READY;
        if (task.phase.compare_exchange_strong(expected, FT_TASK_RUNNING))
        {
            task.result = task.action(task.context, task.id, task.due);
            task.phase.store(FT_TASK_DONE);
            return (FT_TRUE);
        }
    }
    return (FT_FALSE);
}

static int32_t finish_task(ft_scheduled_task &task) noexcept
{
    if (task.result != FT_ERR_SUCCESS)
    {
        task.phase.store(FT_TASK_WAITING);
        return (task.result);
    }
    if (!task.interval || task.interval > UINT64_MAX - task.due)
        task.phase.store(FT_TASK_FREE);
    else
    {
        task.due += task.interval;
        task.phase.store(FT_TASK_WAITING);
    }
    return (FT_ERR_SUCCESS);
}

int32_t schedule_run(ft_task_queue &queue, uint64_t now, ft_size_t budget) noexcept
{
    if (!queue.tasks || !queue.capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    if (queue.dispatching)
        return (FT_ERR_INVALID_OPERATION);
    queue.dispatching = FT_TRUE;
    int32_t status = FT_ERR_SUCCESS;
    ft_size_t index = 0;
    while (index < queue.capacity)
    {
        ft_scheduled_task &task = queue.tasks[index++];
        if (task.phase.load() != FT_TASK_DONE)
            continue ;
        // Collect every success, but leave later failures pending for the caller.
        if (status != FT_ERR_SUCCESS && task.result != FT_ERR_SUCCESS)
            continue ;
        const int32_t result = finish_task(task);
        if (result != FT_ERR_SUCCESS)
            status = result;
    }
    while (budget && status == FT_ERR_SUCCESS)
    {
        ft_scheduled_task *next = nullptr;
        index = 0;
        while (index < queue.capacity)
        {
            ft_scheduled_task &task = queue.tasks[index++];
            if (task.phase.load() == FT_TASK_WAITING && task.due <= now
                && (!next || task.due < next->due || (task.due == next->due && task.id < next->id)))
                next = &task;
        }
        if (!next)
            break ;
        budget--;
        if (next->background)
            next->phase.store(FT_TASK_READY);
        else
        {
            next->result = next->action(next->context, next->id, next->due);
            status = finish_task(*next);
        }
    }
    queue.dispatching = FT_FALSE;
    return (status);
}
