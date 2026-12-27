# Scheduler blocking queue failure and lifecycle cases

[Threading blocking queue parked consumers draft registrations](threading_blocking_waiters_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading blocking queue failure recovery draft registrations](threading_blocking_faults_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading blocking queue lifecycle and dispatch draft registrations](threading_blocking_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [blocking queue](../../Modules/Threading/task_scheduler.hpp) owns a mandatory queue mutex, optional public state mutex, condition helper and node-backed storage. The existing [three registered cases](../../Test/Test/test_pthread_blocking_queue_thread_safety.cpp) prove basic push/pop, optional safety and a two-waiter burst. The [earlier ledger](blocking_queue.md) records the first native mutex-init failure, node allocation failure, shutdown wakeup and a condition-init failure. The later-stage cases below target different operations.

Use the [native lifecycle fixture](errno_diagnostic_cases.md) for abort cases. For owner failures select either a CMA allocation request or the exact native call through a test-build seam. Observe its object identity, call ordinal and consumed failure before checking cleanup. A bounded parked-waiter gate must establish both admission and completion. Keep the queue alive until all participants have left it.

| ID | Independent case and expected result |
|---|---|
| BQ-02 | Initialize an already initialized queue with a pending item in an isolated child. Require the duplicate-initialize lifecycle abort. |
| BQ-32 | Permit mandatory mutex initialization and storage setup, then deny the condition's optional mutex-wrapper allocation during queue initialization. Require exact allocation error, destroyed state, cleanup of mandatory mutex and storage and a successful retry. |
| BQ-33 | Begin with an initialized queue whose optional safety has been disabled. Permit allocation and initialization of the new queue state mutex, then fail the condition's optional mutex-wrapper allocation. Require -1, no published queue state mutex and a successful retry. |
| TH-BQ-01 | Permit the condition mutex wrapper to allocate during queue initialization, then deny only its native backing allocation. Require destroyed state, cleanup of mandatory mutex, released wrapper and successful reinitialization. |
| TH-BQ-02 | Permit both optional wrappers to allocate during safety re-enable, then deny the condition wrapper's native backing allocation. Require -1 and no residual safety mutex ownership. |
| TH-BQ-03 | Pass valid output storage to public `lock()` on U. Require lifecycle abort before trying to acquire the optional mutex. |
| TH-BQ-04 | Pass valid output storage to public `lock()` on D. Require lifecycle abort. |
| TH-BQ-05 | Call public `unlock(false)` on U. Require lifecycle abort before the acquisition-flag bypass. |
| TH-BQ-06 | Call public `unlock(false)` on D. Require lifecycle abort. |
| TH-BQ-07 | Try to enable optional safety on U. Require abort before allocating either optional mutex. |
| TH-BQ-08 | Try to enable optional safety on D. Require abort before allocating either optional mutex. |
| TH-BQ-09 | Disable optional safety on U. Require success as an inactive cleanup no-op, preserving the U state. |
| TH-BQ-10 | Disable optional safety on D. Require success as an inactive cleanup no-op, preserving the D state. |
| TH-BQ-11 | Install a recoverable lock error for only the optional state mutex during push. Require the exact status, untouched input and no queued item. |
| TH-BQ-12 | Disable optional safety, then deny the mandatory queue lock during push. Require the exact status, untouched input and no queued item. |
| TH-BQ-13 | Populate the queue and deny the optional state mutex in pop. Require false, unchanged output and successful retry for the same item. |
| TH-BQ-14 | Populate the queue without optional safety and deny the mandatory mutex in pop. Require false, unchanged output and successful retry for the same item. |
| TH-BQ-15 | Populate the queue and deny the optional mutex at entry to wait_pop. Require false, unchanged output and successful retry for the same item. |
| TH-BQ-16 | Populate the queue without optional safety and deny the mandatory queue mutex at entry to wait_pop. Require false, unchanged output and successful retry for the same item. |
| TH-BQ-17 | With optional safety enabled, park a waiter in the actual condition wait and let a producer signal it with a valid item. Fail only the waiter's subsequent optional-state-mutex reacquisition. Require false, unchanged result, and item still available to the next consumer. |
| TH-BQ-18 | Use the same handoff but let the waiter reacquire the optional state mutex, then deny its mandatory queue-mutex reacquisition. Require false and verification that the optional lock is released before retry. |
| TH-BQ-19 | Shut down an initialized queue while a waiter is parked and waiting on a real condition. After it exits, push a new item and require a terminated status without accepting it. Shutdown must stop admission so work cannot accumulate after consumers have been released. BQ-26 separately covers draining work admitted before shutdown. |
| TH-BQ-20 | Use distinct queued records, shut down, and drain through repeated wait_pop calls. The final call after the last admitted record must return false without entering the condition wait, even when the external running flag is still true. |
| TH-BQ-21 | Start with optional safety enabled and real storage populated. During destroy run real optional state-mutex cleanup, then have the scoped seam report one failure. All other owner resources must still be released and destroy must return that first error. |
| TH-BQ-22 | Have the condition optional-state cleanup report the first error after actually performing cleanup, then have the mandatory queue mutex report a different later error after cleanup. Require both sites observed and only the condition error returned from destroy. |
| TH-BQ-23 | Call `is_thread_safe()` on U. Require lifecycle abort. |
| TH-BQ-24 | Call `is_thread_safe()` on D. Require lifecycle abort. |

BQ-32/33 and TH-BQ-01/02 must select the later condition-owned call explicitly. The existing one-shot native hook triggers on the first mutex initialization, and a global byte ceiling cannot prove which of two same-sized objects was denied. Count an exact stage only after observation confirms the earlier path succeeded.

TH-BQ-19 chooses shutdown as an admission boundary while preserving delivery of records already accepted. Update the caller-facing contract alongside that implementation. The BQ-34 fixture for direct destruction while waiting and error semantics after successful enqueue followed by failed notification remain held pending a documented lifetime and publication contract.

**Count.** 27 cases (17 lifecycle, 10 ordinary). BQ-02, BQ-32 and BQ-33 replace held rows with exact expected outcomes. Native execution is pending.
