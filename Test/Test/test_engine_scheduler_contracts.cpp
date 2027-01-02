#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Scheduler/scheduler.hpp"

struct task_log
{
    uint64_t values[8];
    uint32_t count;
    int32_t failure;
};

static int32_t record_task(void *context, uint64_t id, uint64_t due) noexcept
{
    task_log &log = *static_cast<task_log *>(context);
    if (log.failure)
        return (log.failure);
    if (log.count == 8)
        return (FT_ERR_FULL);
    log.values[log.count++] = due * 10 + id;
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_scheduler_deadlines)
{
    ft_scheduled_task tasks[2]{};
    ft_task_queue queue{tasks, 2, FT_FALSE};
    task_log log{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, schedule_task(queue, 0, 0, 0, nullptr, nullptr, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 2, 2, 2, record_task, &log, 0));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, schedule_task(queue, 2, 1, 0, record_task, &log, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 1, 4, 0, record_task, &log, 0));
    FT_ASSERT_EQ(FT_ERR_FULL, schedule_task(queue, 3, 5, 0, record_task, &log, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 1, 2));
    FT_ASSERT_EQ(0U, log.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 6, 2));
    FT_ASSERT_EQ(22U, log.values[0]);
    FT_ASSERT_EQ(41U, log.values[1]);
    log.failure = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, schedule_run(queue, 6, 2));
    log.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 6, 3));
    FT_ASSERT_EQ(42U, log.values[2]);
    FT_ASSERT_EQ(62U, log.values[3]);
    FT_ASSERT_EQ(4U, log.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_cancel(queue, 2));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, schedule_cancel(queue, 1));
    return (1);
}

FT_TEST(test_engine_scheduler_worker_retry_recycle)
{
    ft_scheduled_task task{};
    ft_task_queue queue{&task, 1, FT_FALSE};
    task_log log{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 1, 0, 1, record_task, &log, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 3, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_cancel(queue, 1));
    FT_ASSERT_EQ(0, schedule_work_one(queue));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 1, UINT64_MAX, 1, record_task, &log, 1));
    log.failure = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, UINT64_MAX, 1));
    FT_ASSERT_EQ(1, schedule_work_one(queue));
    FT_ASSERT_EQ(FT_ERR_IO, schedule_run(queue, UINT64_MAX, 0));
    log.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, UINT64_MAX, 1));
    FT_ASSERT_EQ(1, schedule_work_one(queue));
    FT_ASSERT_EQ(0, schedule_work_one(queue));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, UINT64_MAX, 0));
    FT_ASSERT_EQ(1U, log.count);
    FT_ASSERT_EQ(FT_TASK_FREE, task.phase.load());
    return (1);
}

FT_TEST(test_engine_scheduler_collect_mixed_results)
{
    ft_scheduled_task tasks[4]{};
    ft_task_queue queue{tasks, 4, FT_FALSE};
    task_log log{};
    task_log first{{}, 0, FT_ERR_IO};
    task_log second{{}, 0, FT_ERR_INVALID_STATE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 1, 5, 0, record_task, &log, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 2, 5, 3, record_task, &log, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 3, 5, 0, record_task, &second, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 4, 5, 0, record_task, &first, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 5, 4));
    uint32_t index = 0;
    while (index < 4)
    {
        FT_ASSERT(schedule_work_one(queue));
        ++index;
    }
    FT_ASSERT_EQ(2U, log.count);
    FT_ASSERT_EQ(FT_ERR_IO, schedule_run(queue, 5, 0));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, schedule_cancel(queue, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_task(queue, 5, 5, 0, record_task, &log, 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, schedule_run(queue, 5, 4));
    FT_ASSERT_EQ(2U, log.count);
    first.failure = 0;
    second.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 5, 4));
    FT_ASSERT_EQ(3U, log.count);
    FT_ASSERT(schedule_work_one(queue));
    FT_ASSERT(schedule_work_one(queue));
    FT_ASSERT(!schedule_work_one(queue));
    FT_ASSERT_EQ(1U, first.count);
    FT_ASSERT_EQ(1U, second.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, schedule_run(queue, 8, 1));
    FT_ASSERT(schedule_work_one(queue));
    FT_ASSERT_EQ(4U, log.count);
    FT_ASSERT_EQ(82U, log.values[3]);
    return (1);
}
