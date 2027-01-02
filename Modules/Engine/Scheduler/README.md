# Engine/Scheduler

Give ft_task_queue zero-initialized ft_scheduled_task slots. schedule_task assigns a unique nonzero ID. Zero interval runs once. schedule_run collects results and dispatches up to budget in deadline then ID order. A successful recurrence uses its scheduled deadline, retiring at overflow. A failed ft_scheduled_action returns its status and stays due for retry. Earlier successful actions stay committed.

Call `schedule_run(queue, now, 0)` to collect background results without
dispatching work. Each pass collects the successful completions it observes,
including those after a failure in slot order. Completed one-shot slots
become reusable and successful recurrences advance once. The first failed
task returns to waiting and its error is returned to the caller. Additional
failures remain pending for subsequent passes. A pass that reports an error
dispatches no new work.

Only schedule_work_one may run concurrently, on host workers. Signal workers after dispatch. Background completion order is independent of dispatch order. Keep contexts valid until collected or cancelled. schedule_cancel refuses running work and discards uncollected results. Never mutate the queue from callbacks. Stop and join workers before releasing storage.

See [scheduler.hpp](scheduler.hpp) for signatures. Build with `make Engine/Scheduler` and run `make test-Engine-Scheduler`.

The [four-worker check](../../../Test/Reference/test_engine_scheduler.cpp)
runs 128 recurring tasks over 512 deadlines each. Seven tasks fail on
their first attempt. The test verifies retry counts, per-task deadline
order and cancellation after the final collection.
