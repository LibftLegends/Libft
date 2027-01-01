#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Scheduler/scheduler.hpp"
#include <thread>

static int32_t task_barrier(void *context, uint64_t, uint64_t) noexcept
{
    std::atomic<uint32_t> &stage = *static_cast<std::atomic<uint32_t> *>(context);
    stage.store(1);
    while (stage.load() == 1)
        std::this_thread::yield();
    return (FT_ERR_IO);
}

FT_TEST(test_engine_scheduler_worker_lifetime)
{
    std::atomic<uint32_t> stage{0};
    ft_scheduled_task task{};
    ft_task_queue queue{&task, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 17, 1, 0, task_barrier, &stage, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 1, 1));
    std::thread worker([&queue, &stage]()
    {
        if (!schedule_work_one(queue))
            stage.store(3);
        return ;
    });
    while (!stage.load())
        std::this_thread::yield();
    int32_t cancelled = schedule_cancel(queue, 17);
    ft_bool duplicate = schedule_work_one(queue);
    int32_t result = schedule_run(queue, 2, 1);
    stage.store(2);
    worker.join();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, cancelled);
    FT_ASSERT_EQ(0, duplicate);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_IO, schedule_run(queue, 2, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_cancel(queue, 17));
    FT_ASSERT_EQ(FT_TASK_FREE, task.phase.load());
    return (1);
}

static int32_t nested_task(void *context, uint64_t id, uint64_t due) noexcept
{
    ft_task_queue &queue = *static_cast<ft_task_queue *>(context);
    if (schedule_cancel(queue, id) != FT_ERR_INVALID_OPERATION
        || schedule_run(queue, due, 1) != FT_ERR_INVALID_OPERATION
        || schedule_task(queue, id, due, 0, nested_task, context, 0) != FT_ERR_INVALID_OPERATION)
        return (FT_ERR_INTERNAL);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_scheduler_worker_reentry)
{
    ft_task_queue queue{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, schedule_run(queue, 0, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, schedule_cancel(queue, 1));
    FT_ASSERT_EQ(0, schedule_work_one(queue));
    ft_scheduled_task slot{};
    queue = {&slot, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 1, 0, 0, nested_task, &queue, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 0, 1));
    FT_ASSERT_EQ(FT_TASK_FREE, slot.phase.load());
    FT_ASSERT_EQ(0, queue.dispatching);
    return (1);
}
