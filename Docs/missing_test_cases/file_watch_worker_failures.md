# File Watch worker startup and cleanup

[Verified worker checks and fixes](file_watch_worker_batch.md) are recorded separately from this audit.

This static review follows [the watcher owner](../../Modules/File/file_watch.cpp) through [thread construction](../../Modules/Threading/thread.hpp) and [callable allocation](../../Modules/Template/function.hpp). It adds nine ordinary cases and two lifecycle cases. The native backend resource failures remain in the [compatibility watch inventory](compat_file_watch.md).

## Worker startup failures

Set up the watcher and path before fault injection. Use an observer to verify backend startup succeeded before denying the selected operation. For allocations, record the candidate owner/pointer, allocation sequence, and remaining live slots. An allocation cap of one would fail the first payload allocation already covered by WATCH-OWN-M35, before the later sites.

| ID | Independent fixture and required outcome |
|---|---|
| FWW-01 | Allow the `ft_thread::start_payload` allocation and fail construction of its `std::shared_ptr` control block. Require the watch entrypoint to return `FT_ERR_NO_MEMORY`, release the held watcher mutex and stop the backend. Assert no joinable worker, no leaked payload and a successful retry. The current exception path escapes the public call after it has set running flags. |
| FWW-02 | Allow the payload and control block, then fail the heap allocation of the `ft_function` callable. Require non-joinable startup handling, `FT_ERR_INVALID_STATE`, release of payload and control block, and backend stop. Verify native thread creation is never reached. |
| FWW-03 | Let callable construction succeed and fail allocation of the shared capsule passed to the thread entrypoint. Require `FT_ERR_INVALID_STATE`, no native thread creation, release of thread allocations, and backend stop. |
| FWW-04 | Allow payload, control block, callable and capsule allocation, then return a native creation failure through a test seam on `pt_thread_create`. Require `FT_ERR_INVALID_STATE`, release of the unused capsule and payload, no worker join, and stopped backend. Do not start a real worker on the simulated failure. |

Each startup case checks `_running` false, `_stopped` true, balanced locks and no callback invocation. Keep the fixture bounded and restore hooks before any retry or object destruction. The control-block case specifies a cleanup fix. The remaining cases verify the existing non-joinable branch at distinct call sites.

## Destination cleanup

The [Libft lifecycle contract](../../AGENTS.md#lifecycle-contract-authoritative) requires copy and move initialization to honor destination destruction failure. The watcher skips the return value today. Use a scoped simulated destination-destroy failure after releasing fixture resources. Avoid callback re-entry or a live worker in this fixture.

| ID | Independent fixture and required outcome |
|---|---|
| FWW-L01 | Copy-initialize an already initialized watcher and fail its destination cleanup. Require the exact injected cleanup error, no new destination context created, DESTROYED destination and unchanged source configuration. |
| FWW-L02 | Move-initialize an already initialized watcher with the same cleanup failure isolated to its destination. Require the error and DESTROYED destination, preserving the source context and callback data. |

## Callback dispatch and stop

Use a bounded backend seam that supplies well-formed events and records stop requests. Keep callback state alive until after the watcher or join the worker before it leaves scope.

| ID | Independent fixture and required outcome |
|---|---|
| FWW-05 | Dispatch one named event through the typed callback. Assert the exact event name, enum value, and original user-data pointer. The existing real event test accepts either a file name or fallback directory and does not check the event type. |
| FWW-06 | Dispatch one unnamed event through the typed callback. Assert the watched path snapshot, the event type and original user-data pointer. Confirm the snapshot stays alive for the duration of the callback. |
| FWW-07 | Dispatch a named event through the legacy callback. Verify the event name, integer conversion of the enum and user-data pointer. The current legacy success test starts and stops without observing a delivery. |
| FWW-08 | On an initialized, idle watcher, fail precisely the first mutex lock in `stop()`. Observe zero backend stop requests. After clearing the fault, verify a normal stop reaches the backend request. This distinguishes the lock return without involving an active worker. |
| FWW-09 | Arrange a controlled worker that exits in response to a stop request. Let the first lock and join succeed, then fail the final reacquisition in `stop()`. Verify the worker was joined once, and verify subsequent stop or destroy can finish backend cleanup without trying to join again. The current early return can leave the stopped flag false and the backend uncleared even though the thread is no longer joinable. |

FWW-01 through FWW-04 split WATCH-OWN-P04. FWW-L01/L02 resolve WATCH-OWN-P02 for inactive fixtures, and FWW-08 provides an observable test for WATCH-OWN-P06. Active copy/move policy, moved-from state and fallback path allocation error reporting remain open.
