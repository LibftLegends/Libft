# Storage worker and mutex failure cases

[Storage worker transitions draft registrations](storage_workers_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage mutex setup draft registrations](storage_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

These cases exercise Storage's public contract with an initialized store and a private fixture. Receiver states are tracked separately. Each MISSING row is one test registration. For failure rows, record the selected operation, keep prior stages successful, and clear the fault before checking recovery. Compare resource ownership before the fixture leaves scope.

## Thread-safety setup

The store publishes its three mutex pointers only after all three candidates initialize. Use an exact allocation selector for the later object allocations and a scoped occurrence selector for native initialization. The existing native mutex allocation flag always reaches the first candidate when set before the call. A broad CMA ceiling is suitable for the first object allocation if the fixture also confirms the attempted site.

| ID | Status | Test case |
|---|---|---|
| STO-W01 | MISSING | Fail allocation of the store mutex object in `enable_thread_safety`. Assert `FT_ERR_NO_MEMORY`, no published mutex and successful retry. |
| STO-W02 | MISSING | Fail native initialization of the store mutex after object allocation. Assert the native error, release of the candidate, no published mutex and successful retry. |
| STO-W03 | MISSING | Fail allocation of the background mutex object after the store mutex initialized. Assert `FT_ERR_NO_MEMORY`, release of the first mutex and successful retry. |
| STO-W04 | MISSING | Fail native initialization of the background mutex. Assert the native error, release of both candidates and successful retry. |
| STO-W05 | MISSING | Fail allocation of the replication mutex object after the first two mutexes initialized. Assert `FT_ERR_NO_MEMORY`, release of both prior mutexes and successful retry. |
| STO-W06 | MISSING | Fail native initialization of the replication mutex. Assert the native error, release of all three candidates and successful retry. |
| STO-W07 | MISSING | Enable thread safety twice on an initialized store. Observe zero new mutex setup calls on the second enable and verify the store still reads and writes normally. |

## Compaction start and shutdown

Use a startup or wait checkpoint instead of a fixed sleep when asserting worker behavior. Drive clock or timeout inputs through a scoped test seam and retain a bounded watchdog for teardown. For native join-failure cases, keep a real joinable fixture worker and decline the first join without consuming its handle. Use a recoverable join error because `ft_thread::join` clears joinability for some native error results. The `disable_thread_safety`, `destroy`, and destructor cases must follow the teardown requirements in [AGENTS.md](../../AGENTS.md).

| ID | Status | Test case |
|---|---|---|
| STO-W08 | MISSING | Start compaction at zero seconds on a thread-safe store. Assert `FT_ERR_INVALID_OPERATION` and no worker startup. |
| STO-W09 | MISSING | Start compaction at a negative interval on a thread-safe store. Assert `FT_ERR_INVALID_OPERATION` and no worker startup. |
| STO-W10 | MISSING | Start compaction with an interval above `UINT32_MAX / 1000`. Observe the worker's first timeout input at `UINT32_MAX` milliseconds, then stop promptly. |
| STO-W11 | MISSING | Start compaction, then start again with a different positive interval while that worker is waiting. Release the first wait and confirm the same worker's next wait uses the new interval with no second startup. |
| STO-W12 | MISSING | Fail acquisition of the background mutex in `start_background_compaction`. Assert the exact lock error and no startup before retry. Use the existing recursive-mutex lock override only around the call before any worker is running. |
| STO-W13 | MISSING | Fail allocation of the wake latch in `start_background_compaction` after the background lock succeeds. Assert `FT_ERR_NO_MEMORY`, no worker startup and successful retry. |
| STO-W14 | MISSING | Fail the native create call after the thread payload and capsule are prepared. Assert `FT_ERR_INVALID_OPERATION`, release of both thread startup storage and the wake latch, and successful retry on the same store. |
| STO-W15 | MISSING | Fail the shared payload control-block allocation so the thread constructor throws `std::bad_alloc`. Prove the constructor got past raw payload allocation. Assert `FT_ERR_NO_MEMORY`, release of wake and startup storage, and successful retry. |
| STO-W16 | MISSING | Fail a native join once during `stop_background_compaction`. Assert `FT_ERR_INVALID_OPERATION`, retained ownership, and a successful second stop joining the same worker exactly once. |
| STO-W17 | MISSING | Fail a native join once during `disable_thread_safety`. Assert first-error reporting, safe worker termination before releasing all mutex candidates, and successful re-enable. |
| STO-W18 | MISSING | Fail a native join once during `destroy`. Assert first-error reporting, safe worker termination and release of all store resources before returning. Verify destroyed state and successful same-object initialization. |
| STO-W19 | MISSING | Destroy an initialized store while its worker is waiting. Assert the worker is woken and joined before data teardown, then reinitialize the same store. |
| STO-W20 | MISSING | Move a source store with an active worker. Assert the worker is woken and joined before the source becomes destroyed and the destination owns the live values. |
| STO-W21 | MISSING | Fail the source worker join during a move. Assert the source still owns its values and thread handle, the destination ends destroyed, and a retry transfers the values. |
| STO-W22 | STRENGTHEN | Replace the fixed 50 ms startup sleep in `test_storage_kv_store_background_stop_wakes_waiting_worker` with an observed worker-wait checkpoint. The current elapsed-time assertion can pass even if the worker has yet to reach its wait. |

## Source evidence and boundaries

- The three-mutex setup, stop-before-disable rule, and source stop-before-move are explicit in [the Storage constructor implementation](../../Modules/Storage/storage_kv_store_constructor.cpp). The documented worker ownership and cleanup rules are in [the Storage README](../../Modules/Storage/README.md).
- The worker preserves its outstanding wait when the interval changes. It loads the new interval on the next loop. Cap, lock, latch allocation, exception, native-create failure and stop cleanup are distinct branches in [Storage operations](../../Modules/Storage/storage_kv_store_operations.cpp). The raw payload, shared ownership and native creation order is in [the thread constructor](../../Modules/Threading/thread.hpp).
- The fresh latch's `initialize(1)` cannot return an error through its current implementation, and `count_down()` on that owned initialized latch succeeds. Direct latch lifecycle or wait faults remain with [Threading](threading_module_review.md).
- A public `destroy` can return while the wake latch and worker are still owned. The destructor discards that error, and the thread member can detach while the worker still references the store. Keep repeated join failure and destructor coverage pending the safe termination design. The one-shot public teardown cases exercise the cleanup contract using a worker the fixture can join.
- Existing bodies cover refusal without thread safety, stop/restart, scheduled pruning, and successful disable after pruning. [Compaction tests](../../Test/Test/test_storage_kv_store_background_compaction.cpp)

**Count.** 21 missing cases and one existing-body correction. Cases STO-W01–W21 exercise ordinary lifecycle-valid calls, including the operational errors that determine whether ownership is retained for retry. Native execution is pending.
