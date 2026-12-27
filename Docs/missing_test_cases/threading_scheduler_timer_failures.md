# Scheduler setup, worker and timer errors

[Threading scheduler timers draft registrations](threading_scheduler_timers_drafts.md) are awaiting compilation and execution. The original audit follows.

The [scheduler implementation](../../Modules/Threading/threading_task_scheduler.cpp) starts workers and a timer after native synchronization and storage setup. Its worker and timer loops have early returns that lack a caller-visible error result. The [runtime operation cases](threading_scheduler_operations_followup.md) cover specific native startup, cancellation and nested scheduling outcomes. The cases below narrow later fault stages. Each fault is selected at one owner and thread through a scoped test-build observer, with all unrelated operations allowed to complete.

Use real scheduled work and explicit gates at the named operation. The owner remains alive until the affected worker has acknowledged exit, and each scheduled handle and future remains owned until its publication outcome is observed. A fatal background failure must surface to the scheduler owner and resolve or cancel affected work before its ownership is released. Use bounded checks and an ordinary retry or real shutdown rather than waiting indefinitely for a failed timer.

| ID | Independent case and expected result |
|---|---|
| TH-STF-01 | Fail the queue-metrics mutex's native backing allocation during scheduled initialization while the earlier scheduled mutex succeeds. Verify rollback of that earlier mutex, D state and a clean retry. |
| TH-STF-02 | Fail the worker-metrics mutex's native backing allocation after the scheduled and queue-metrics mutexes initialized. Verify both releases, D state and retry. |
| TH-STF-03 | Fail the ready queue's mandatory native mutex backing initialization after all scheduler-level mutexes succeeded. Verify ready queue rollback and release of the three previously created scheduler-level mutexes. |
| TH-STF-04 | Let all preceding resource owners initialize, then fail the actual worker vector reserve at its measured request. Verify no thread starts and all partial ownership is released before retry. |
| TH-STF-05 | Permit ready queue acceptance of an ordinary task and fail only the worker's active/idle metric update after dequeue. Require the task to finish once and its future to become ready while the metric error is handled separately. |
| TH-STF-06 | Permit that initial worker metric transition, then fail only its queue-count decrement after dequeue. Require one completion, not a silently dropped accepted task. |
| TH-STF-07 | Allow the worker task and capture cleanup to finish, then fail only the final idle metric update. Verify no repeated task execution, and the next accepted task can still complete on the worker. |
| TH-STF-08 | With the timer initialized and idle, fail its initial scheduled-mutex acquisition on one loop iteration. Require a caller-visible timer failure, queued timer work cancelled or resolved, and successful bounded cleanup. |
| TH-STF-09 | Park the timer on an empty scheduled heap. Fail only the condition wait on that path, then require a reported timer failure and native mutex release during cleanup. |
| TH-STF-10 | Park a far-future one-shot entry at the timer's native timed wait. Return a failure distinct from the ordinary timeout and verify the timer reports it and retires the scheduled entry. |
| TH-STF-11 | Use a far-future task and fail the realtime clock lookup that constructs the timer wait deadline. Require error reporting and completed timer cleanup without waiting for the nominal task deadline. |
| TH-STF-12 | Allow the timer to select a ready entry, then report a fatal heap-pop failure after confirming the item is still owned by the heap. Require the entry to reach terminal cancellation and verify no callback dispatch and complete release. |
| TH-STF-13 | Permit normal one-shot handoff, then fail the timer's queue-count metric update. Verify the accepted task still completes and the timer can process a second independent entry. |
| TH-STF-14 | Report a scheduled mutex lock failure once during public destroy. Require first-error propagation and actual timer wake and join even though the usual locked broadcast path failed. |
| TH-STF-15 | Report a failure from the timer wake operation during destroy after the real wake succeeds. Require the wake error to be reported and all joins and owner releases completed. |
| TH-STF-16 | Complete worker and timer joins, then report a synthetic error after an actual scheduled mutex release. Require exact first error and completion of the remaining storage teardown. |
| TH-STF-17 | Destroy with an admitted one-shot entry still in the timer heap. Require its future to reach an observable terminal cancellation and release the callable once. Do not call an unbounded get on a pending result. |
| TH-STF-18 | Explicitly cancel an admitted one-shot before dispatch. Verify its retained future reaches terminal cancellation; existing cancellation tests only assert callback nonexecution or capture release. |
| TH-STF-19 | Destroy with a submitted task still in the ready queue and a separate worker kept occupied by a gate. Require terminal cancellation for the queued task, no queued callback invocation and one release of its callable. |

TH-STF-12 addresses the fatal heap-pop branch. TH-STF-17–19 cover distinct retirement boundaries. The [scheduled state and handle migration](threading_scheduler_owner_lifecycle_migration.md) tracks ownership interfaces independently from the future's cancellation result.

**Count.** 19 cases (13 lifecycle or ownership, six ordinary). Classify TH-STF-05–07 and TH-STF-11–13 as ordinary failure operations. Run the new fault selectors and their cleanup assertions on native Windows after implementation.
