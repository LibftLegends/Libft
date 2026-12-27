# `ft_blocking_queue` method and lifecycle coverage

[Threading blocking queue parked consumers draft registrations](threading_blocking_waiters_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading blocking queue failure recovery draft registrations](threading_blocking_faults_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading blocking queue lifecycle and dispatch draft registrations](threading_blocking_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

Count-only audit of `ft_blocking_queue<ElementType>` in `Modules/Threading/task_scheduler.hpp`. Direct coverage exists in `Test/Test/test_pthread_blocking_queue_thread_safety.cpp`; earlier drafts incorrectly stated that no direct queue fixture exists. This sheet counts independently assertable queue behaviors, with shared native PThread fault sites deduplicated.

## Source contract and existing evidence

`initialize()` rejects only an already-initialized queue. It initializes `_mutex`, `ft_queue` storage, and the condition variable's optional state mutex, then marks the queue initialized. The storage queue's `initialize()` only resets fields and cannot fail. If queue-mutex or condition state-mutex setup fails, queue initialization marks the queue destroyed; condition setup failure also destroys storage and the queue mutex.

`destroy()` is a no-op success in fresh/destroyed state. For an initialized object it calls `shutdown()`, tears down optional safety, destroys storage, disables condition safety, destroys `_mutex`, then marks destroyed. `shutdown()` on initialized state sets `_shutdown` and broadcasts. `push()` does not check `_shutdown`; it accepts an item while the queue remains initialized. `pop()` checks lifecycle, then returns false for empty storage. `wait_pop()` first checks for an available item, then checks the running flag or `_shutdown`; it wakes on signal/broadcast and returns false on condition-wait error. The optional `_state_mutex` changes `wait_pop()`'s unlock/relock path; both configurations are relevant.

Direct test evidence:

- `test_ft_blocking_queue_enable_thread_safety_controls` covers initialize, unsafe initial state, enable/query, disable/query, and destroy.
- `test_ft_blocking_queue_lock_cycle_resets_errno` covers safety-enabled lock acquisition (`lock_acquired=true`), unlock, push/pop of one value, and destroy.
- `test_threading_blocking_queue_burst_wakes_multiple_waiters` parks two workers using `_waiting_workers`, pushes two values, and asserts both workers complete with sum 42. This covers the safety-enabled wait/pop path and multiple waiter wakeups. The fixture then sets the running flag false, calls shutdown, and joins workers after both have already completed; it does **not** cover shutdown waking a blocked waiter.

Do not test `destroy()` concurrently with a blocked `wait_pop()` using an ungated fixture. The safe direct pattern is to test `shutdown()` waking a known waiter, join it, then destroy after no waiter remains. Concurrent destruction requires a defined waiter-ownership guarantee or a test seam that proves the waiter has exited before condition teardown.

`test_task_scheduler_queue_failure_releases_mutex` is scheduler-level recovery evidence (resource ledger TH-C02), not a direct queue push-error assertion. The PThread synchronization sheet owns wrapper-level mutex/condition behaviors. This sheet includes only the `ft_blocking_queue` owner outcomes where those shared seams are used.

## Independent cases

| ID | Public behavior / state | Existing body evidence | Proposed assertion | Status |
|---|---|---|---|---|
| BQ-01 | `initialize()` from fresh state, then push/pop | The enable-controls and lock-cycle tests initialize; lock-cycle pushes/pops 42 | Existing behavior is covered; no additional case | COVERED |
| BQ-02 | `initialize()` while already initialized | Source returns `FT_ERR_INVALID_STATE`, but AGENTS requires `initialize()` to abort when state is already initialized. No explicit class exemption was found. | **Do not lock in the current return as expected behavior.** Reconcile implementation with lifecycle contract; then add abort-contract coverage. | CONTRACT MISMATCH |
| BQ-03 | `initialize()` after destroy succeeds and resets shutdown state | No reinitialize fixture | Initialize, shutdown, destroy, initialize again; assert test-visible `_shutdown == false`, then push/pop successfully | MISSING |
| BQ-04 | `destroy()` on fresh object is successful no-op | No fresh-destroy assertion | Destroy a fresh queue and assert success | MISSING |
| BQ-05 | `destroy()` on destroyed object is idempotent | No repeated-destroy assertion | Initialize/destroy, call destroy again, assert success | MISSING |
| BQ-06 | `shutdown()` wakes a blocked `wait_pop()` and it returns false | Burst test shuts down only after both waiters completed | Gate until `_waiting_workers==1` with a bounded deadline; on timeout set running false, call shutdown, join, and fail. On success call shutdown, join, assert false; destroy only after join. Follow the existing `parked_by`/`done_by` and fail-safe cleanup pattern. | MISSING |
| BQ-07 | `enable_thread_safety()` enables optional state mutex | `test_ft_blocking_queue_enable_thread_safety_controls` asserts false→enable→true | Covered | COVERED |
| BQ-08 | Repeated `enable_thread_safety()` is successful and remains enabled | No repeated-enable assertion | Enable twice; assert both return 0 and query remains true | MISSING |
| BQ-09 | `disable_thread_safety()` releases optional state mutex | Enable-controls test asserts enabled→disable→false | Covered | COVERED |
| BQ-10 | Repeated `disable_thread_safety()` is successful | No repeated-disable assertion | Disable twice and assert both succeed | MISSING |
| BQ-11 | Public `lock()`/`unlock(true)` acquires and releases optional state mutex | Lock-cycle test asserts return 0 and `lock_acquired=true`, then unlocks | Covered | COVERED |
| BQ-12 | `unlock(false)` is a no-op and preserves the same caller's existing ownership | No false-acquisition assertion | Enable safety; acquire via lock; call `unlock(false)`; assert `_state_mutex->is_owned_by_thread(pt_thread_self())`; then unlock the acquired lock and assert cleanup | MISSING |
| BQ-13 | `push()` on fresh state returns `FT_ERR_INVALID_STATE` | No fresh push assertion | Push into fresh queue and assert exact error | MISSING |
| BQ-14 | `push()` on destroyed state returns `FT_ERR_INVALID_STATE` | No destroyed push assertion | Initialize/destroy, push, assert exact error | MISSING |
| BQ-15 | FIFO order across multiple direct pushes/pops | Burst checks only the sum across concurrent consumers; no order assertion | Push distinct values without concurrent consumers; pop and assert insertion order | MISSING |
| BQ-16 | `pop()` on fresh state returns false | No fresh pop assertion | Assert false on fresh queue | MISSING |
| BQ-17 | `pop()` on destroyed state returns false | No destroyed pop assertion | Initialize/destroy; assert false | MISSING |
| BQ-18 | `pop()` on initialized empty queue returns false | No direct empty-pop assertion | Initialize empty queue and assert false | MISSING |
| BQ-19 | `pop()` on initialized nonempty queue returns and removes front value | Lock-cycle test pushes 42, pops true, asserts 42 | Covered | COVERED |
| BQ-20 | `wait_pop()` returns an already-queued item without entering condition wait | Burst fixture queues only after workers are parked; it does not cover the ready-at-entry branch | Push before calling wait_pop with running true; assert it returns immediately with the item | MISSING |
| BQ-21 | `wait_pop()` on empty queue with running flag false returns false | Existing burst only clears flag after both workers completed | Initialize empty queue; set running false before call; assert false | MISSING |
| BQ-22 | Blocked `wait_pop()` wakes after `push()` and returns an item, safety enabled | Burst fixture gates on `_waiting_workers==2`, pushes twice, and asserts both complete and sum 42 | Covered for enabled state-mutex path | COVERED |
| BQ-23 | Blocked `wait_pop()` wakes after `push()` with optional safety disabled | Existing burst enables safety before starting waiters | Repeat a single-waiter fixture without calling enable. Gate on `_waiting_workers==1` with a bounded deadline; on timeout set running false, call shutdown, join, and fail. On success push, join, and assert returned item. Follow existing `parked_by`/`done_by` and fail-safe cleanup pattern. | MISSING |
| BQ-24 | `shutdown()` on fresh state is harmless | No fresh shutdown assertion | Capture fresh `_initialised_state` and `_shutdown`; call shutdown; assert state remains `FT_CLASS_STATE_UNINITIALISED` and shutdown remains false before initialize/reuse | MISSING |
| BQ-25 | `shutdown()` on destroyed state is harmless | No destroyed shutdown assertion | Initialize/destroy; capture `_initialised_state` and `_shutdown`; call shutdown; assert state remains `FT_CLASS_STATE_DESTROYED` and shutdown remains true before reinitialize/reuse | MISSING |
| BQ-26 | `wait_pop()` after shutdown still returns pending queued work before checking shutdown | No pending-work-after-shutdown assertion | Push item, call shutdown, then call wait_pop with running true and assert the item is returned; this proves shutdown does not bypass queued work | MISSING |
| BQ-27 | `push()` node-allocation failure reports `FT_ERR_NO_MEMORY` without corrupting queue; retry works | Scheduler TH-C02 is not a direct queue push failure test | On fresh initialized queue with no spare node, set CMA limit to 1, push and assert queue error is `FT_ERR_NO_MEMORY`, reset limit, assert empty then successful push/pop | MISSING; deterministic CMA allocation seam |
| BQ-28 | `enable_thread_safety()` state-mutex object allocation failure returns exactly `-1`, remains disabled, and retry succeeds | No queue-owned safety allocation failure assertion | After initialization, set CMA limit below `sizeof(pt_mutex)`, call enable, reset limit immediately; assert exact `-1`, unsafe state, then successful retry | MISSING; deterministic CMA allocation seam |
| BQ-29 | `enable_thread_safety()` optional state-mutex native allocation failure returns exactly `-1`, remains disabled, and retry succeeds | PThread tests consume the exact `pt_mutex_fail_native_allocation_for_test` seam standalone, but no queue-owner rollback body exists | Set exact native-allocation flag before enabling initialized queue; call enable, capture/reset any unconsumed hook immediately, assert exact `-1`, disabled state, then retry succeeds. This targets the queue's first optional mutex initialization. | MISSING; exact deterministic seam |
| BQ-30 | Initial queue `_mutex.initialize()` native allocation failure rolls initialize back to destroyed and retry succeeds | PThread standalone mutex failure does not assert queue-owner rollback | Set exact mutex native-allocation flag before queue initialize; assert `FT_ERR_NO_MEMORY` and `_initialised_state == FT_CLASS_STATE_DESTROYED`, then retry initialization and destroy | MISSING; exact deterministic seam |
| BQ-31 | `wait_pop()` condition initialization error releases queue mutex and returns false; queue remains usable | Condition test covers `pt_cond_init` rollback standalone, not queue wait error handling | Set `pt_cond_init_override_error_for_test`; call empty wait_pop with running true; immediately capture/reset any override, assert false and consumed seam; push a value and call wait_pop again while the item is pending (no blocking), asserting success/value | MISSING; exact deterministic condition seam |
| BQ-32 | Initial `_condition.enable_thread_safety()` allocation failure rolls back storage and queue mutex | No queue initialize rollback assertion; `ft_queue::initialize()` itself is non-fallible | **HOLD** pending a portable way to fail the second same-sized `pt_mutex` allocation inside queue initialization. Do not claim `pt_mutex_fail_native_allocation_for_test` targets this point: it is consumed by the earlier `_mutex.initialize()`. A CMA cutoff is only valid if platform allocation sizes and global-new routing are established. | HOLD; targeting/portability unresolved |
| BQ-33 | Condition safety re-enable failure rolls back newly allocated queue state mutex | No direct owner rollback body | **HOLD**: queue `enable_thread_safety()` creates the queue state mutex first, then enables condition safety. The exact native mutex hook is consumed by the first allocation, so it cannot target the later condition mutex without an nth-allocation seam. | HOLD; no exact later-call seam |
| BQ-34 | `destroy()` while a waiter is concurrently blocked | No direct fixture | **HOLD** pending a safe lifetime contract or deterministic waiter-exit seam; do not recommend ungated concurrent destroy | HOLD; avoid unsafe fixture |
| BQ-35 | `wait_pop()` on fresh state returns false | No fresh-state wait_pop assertion | Call wait_pop on a fresh queue and assert false | MISSING |
| BQ-36 | `wait_pop()` on destroyed state returns false | No destroyed-state wait_pop assertion | Initialize/destroy, call wait_pop with running true, assert false | MISSING |
| BQ-37 | `push()` after shutdown currently succeeds while queue remains initialized | Source does not inspect `_shutdown` in push; no explicit public contract says whether post-shutdown insertion should succeed | Record this behavior for contract triage. If shutdown should reject new work, implementation and return contract need reconciliation before adding an expected-result test. | HOLD; behavior-contract decision |

## Totals and deduplication

- Audited surface: **1** public template class, `ft_blocking_queue<ElementType>`.
- Stable queue-specific test changes: **26 MISSING**: **16 lifecycle** cases (BQ-03/04/05/08/10/13/14/16/17/24/25/28/29/30/35/36) and **10 ordinary behavior** cases (BQ-06/12/15/18/20/21/23/26/27/31). Existing covered IDs are BQ-01, BQ-07, BQ-09, BQ-11, BQ-19, and BQ-22: **6 COVERED**.
- Contract mismatch: **1** (BQ-02, duplicate initialize returns instead of aborting per AGENTS). Hold cases: **3** (BQ-32–34) plus BQ-37 behavior triage; all are excluded from stable MISSING totals. The queue's `ft_queue::initialize()` has no failing operation, so no standalone storage-initialize failure row is counted.
- BQ-27's `cma_malloc` node failure is distinct from scheduler TH-C02, which verifies scheduler-level lock recovery and later submission but does not assert direct queue push error state or queue contents.
- BQ-28 uses the shared CMA allocator seam on the queue-owned mutex object. BQ-29/BQ-30 reuse the exact PThread `pt_mutex` native-allocation seam for distinct owner call sites; the seam itself is not counted twice as a PThread wrapper gap. BQ-31 reuses the exact `pt_cond_init_override_error_for_test` seam and asserts the queue wait-pop error cleanup; do not add another native condition-init gap to PThread totals.
- No source, tests, builds, or runtime executions were performed.

## Native Windows compile-discovery

This is a header-defined template in `Modules/Threading/task_scheduler.hpp`, included by scheduler implementation and tests. Existing scheduler test discovery uses the project test wildcard; the direct queue test file is likewise a `Test/Test/*.cpp` input. The header includes `<pthread.h>` and pthread-backed wrapper headers, so native Windows compilation depends on the configured pthread compatibility toolchain. This records compile-path discovery only; no Windows build or test run is claimed.

## References

- Contract: [AGENTS.md](../../AGENTS.md)
- Class implementation: [task_scheduler.hpp](../../Modules/Threading/task_scheduler.hpp)
- Direct queue tests: [test_pthread_blocking_queue_thread_safety.cpp](../../Test/Test/test_pthread_blocking_queue_thread_safety.cpp)
- Indirect scheduler behavior: [test_task_scheduler.cpp](../../Test/Test/test_task_scheduler.cpp)
- Shared resource ledger: `tmp/libft_perf_review/missing-tests-count-resources.md` (TH-C02)
- PThread wrapper failure coverage: [pthread_synchronization.md](pthread_synchronization.md)
