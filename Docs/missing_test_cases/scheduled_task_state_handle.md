# Scheduled-task state and handle API coverage

Count-only audit of public `ft_scheduled_task_state` and `ft_scheduled_task_handle` methods declared in `Modules/Threading/task_scheduler.hpp`. Evidence was checked in direct scheduled-task tests and scheduler integration bodies. This ledger keeps wrapper allocator/native-mutex failures separate from the shared PThread wrapper ledger and does not add state-machine failures already counted in the scheduler or queue sheets.

## Contract scope and source observations

The README describes the state as shared scheduled-task completion state and the handle as a cancellation/inspection handle. `ft_scheduled_task_state` is immediately usable after its default constructor: `cancel()` sets an atomic flag, `is_cancelled()` reads it, and optional safety allocates a `pt_mutex`. `ft_scheduled_task_handle` is default-invalid; scheduling builds a valid handle from a scheduler pointer and shared state. `cancel()`, `valid()`, and `get_state()` fail softly on an empty handle. Neither class has `_initialised_state`, `initialize()`, or `destroy()`; each owns or tears down a heap mutex, and the handle owns a shared pointer plus raw scheduler pointer.

This raises **two lifecycle-contract review items**, not direct test gaps: both classes meet AGENTS' resource-owning lifecycle definition through optional mutex ownership, and neither has an explicit lifecycle API/state. The handle also crosses function boundaries by value through the Pair API and its copy constructor; whether this value-handle is an approved ownership-wrapper exception is not documented in the module README. Keep these as source/API review items pending explicit classification; do not infer tests can resolve the API contract.

Evidence inspected:

- `test_ft_scheduled_task_state_thread_safety_resets_errno` and `test_ft_scheduled_task_handle_thread_safety_resets_errno` cover basic enable/query/lock-true/unlock/disable behavior on default objects.
- `test_threading_scheduler_heap_keeps_payloads_ordered_after_removal` directly calls `ft_scheduled_task_state::cancel()` on one queued state and checks true/false `is_cancelled()` results.
- `test_task_scheduler_cancel_after_handle`, `test_task_scheduler_cancel_periodic_handle`, and `test_task_scheduler_dispatches_timers_during_concurrent_cancellation` cover valid handle creation/use and cancellation through the scheduler. `schedule_after` tests obtain handles with `Pair::get_value()`, which returns by value and invokes the handle copy constructor.
- `test_task_scheduler_schedule_after` assigns a default-invalid handle over a valid handle at scope cleanup but does not assert the resulting `valid()`/`get_state()` state.
- No inspected body calls public `ft_scheduled_task_handle::get_state()`.

## `ft_scheduled_task_state`

| ID | Public behavior | Existing FT_TEST evidence | Proposed assertion | Status |
|---|---|---|---|---|
| ST-01 | Fresh state reports `is_cancelled()==false` | Heap-removal test checks uncancelled task states | Covered through a real scheduled-task state | COVERED |
| ST-02 | `cancel()` changes state to true | Heap-removal test cancels the 70 ms state and checks true | Covered through a real scheduled-task state | COVERED |
| ST-03 | Repeated `cancel()` remains cancelled | No same-state repeat assertion | Call cancel twice and assert true after each | MISSING |
| ST-04 | `cancel()`/`is_cancelled()` work while optional safety is enabled | Safety test tests lock helpers only; heap cancellation uses unprotected state | Enable safety, cancel, assert true, then disable | MISSING |
| ST-05 | Repeated `enable_thread_safety()` keeps one enabled mutex | State safety test enables once | Enable twice; assert success and still safe | MISSING |
| ST-06 | Repeated `disable_thread_safety()` succeeds | State safety test disables once | Disable twice and assert both succeed | MISSING |
| ST-07 | `unlock(false)` preserves a same-caller acquired state mutex | No false-acquisition assertion | Enable, acquire lock, call unlock(false), verify current owner remains the same thread, then unlock(true) | MISSING |
| ST-08 | Outer mutex-object allocation failure in state safety enable rolls back | No state-owner allocation failure body; CMA global nothrow new routes through `cma_malloc` | Capture CMA baseline; fail `new pt_mutex` via allocation limit, restore limit immediately, assert return `-1`, `_state_mutex==nullptr`, unsafe state, unchanged live-block baseline; retry succeeds | MISSING; deterministic CMA seam |
| ST-09 | Nested native `pt_mutex::initialize()` failure in state safety enable rolls back | Exact `pt_mutex_fail_native_allocation_for_test` is used by standalone PThread tests, not this owner | Set hook, call enable, capture consumed flag before resetting it, assert `-1`, null mutex, unsafe state, baseline restored, retry succeeds | MISSING; exact deterministic seam |
| ST-10 | Destructor releases an enabled state mutex without explicit disable | Existing state safety test disables before scope exit | With CMA live-block accounting, enable and leave scope; assert owner wrapper allocation returns to pre-object baseline before controller sweep | MISSING |

## `ft_scheduled_task_handle`

| ID | Public behavior | Existing FT_TEST evidence | Proposed assertion | Status |
|---|---|---|---|---|
| HD-01 | Default handle is invalid | Default handle appears in safety test, but no validity assertion | Assert `valid()==false` | MISSING |
| HD-02 | `cancel()` on default handle returns false | No empty-handle cancel call | Assert false and object remains invalid | MISSING |
| HD-03 | `get_state()` on default handle returns null | No public get-state call in inspected tests | Assert null | MISSING |
| HD-04 | Constructor with null scheduler produces invalid handle | No direct constructor-null-scheduler body | Supply an initialized state shared pointer with null scheduler; assert invalid and null state pointer result | MISSING |
| HD-05 | Constructor with empty/uninitialized state produces invalid handle | No direct empty-state constructor body | Supply live scheduler pointer and empty state shared pointer; assert invalid and get_state null | MISSING |
| HD-06 | Constructed valid handle exposes its shared state through `get_state()` | Tests check valid and cancel but never get_state | Schedule one-shot task; assert handle get_state is nonnull and observes the same cancellation state | MISSING |
| HD-07 | Copy constructor of a valid handle preserves cancellation identity | `Pair::get_value()` returns by value and exercises copying; existing cancel-after test proves the copied handle cancels the scheduled task | Covered for valid copy and cancellation identity; no separate gap | COVERED |
| HD-08 | Copy constructor from invalid handle yields invalid handle | No direct invalid-copy body | Copy default handle; assert invalid and get_state null | MISSING |
| HD-09 | Copying a safety-enabled handle transfers enabled safety | No source safety transfer body; handle safety test starts from an unsafe default | Enable safety on a valid handle, copy it, assert copy remains valid and safe; cancel through copy | MISSING |
| HD-10 | Copy assignment from valid handle replaces state and scheduler association | No direct valid-source assignment assertion | Assign valid handle to default destination; assert destination valid, get_state nonnull, and cancellation affects same scheduled entry | MISSING |
| HD-11 | Self-copy-assignment preserves valid handle state | No self-assignment body | Assign handle to itself; assert valid and state identity preserved | MISSING |
| HD-12 | Assignment from default handle invalidates prior handle | Schedule-after test assigns default handle but makes no postcondition assertion | Strengthen existing body: after assignment assert `valid()==false` and `get_state()==nullptr` | STRENGTHEN |
| HD-13a | Assigning an unsafe source to a safe destination | Assignment locks the destination before `teardown_thread_safety()`. Teardown ignores `pt_mutex::destroy()` returning busy and then deletes the wrapper. | **HOLD**: source-only unsafe/mismatched path; do not promote to a behavior assertion or provide a reproducer until locking/teardown contract is resolved. | HOLD; source concern |
| HD-13b | Assigning a safe source to an unsafe destination | `lock_internal()` reports acquired when the prior `_state_mutex` is null; assignment later creates a mutex, then `unlock_internal(true)` may try to unlock this new, never-locked mutex. | **HOLD**: verify expected semantics and correct lock ownership before specifying an outcome. Do not assert the current incidental unlock result. | HOLD; semantics review |
| HD-14 | Repeated handle `enable_thread_safety()` is idempotent | Handle safety test enables once | Enable twice; assert success and true state | MISSING |
| HD-15 | Repeated handle `disable_thread_safety()` is idempotent | Handle safety test disables once | Disable twice; assert success and false state | MISSING |
| HD-16 | Handle `unlock(false)` does not release a same-caller acquired mutex | No false-acquisition assertion | Enable, acquire lock, unlock(false), check `_state_mutex->is_owned_by_thread(pt_thread_self())`, then release with true | MISSING |
| HD-17 | Outer mutex-object allocation failure in handle safety enable rolls back | No handle-owner allocation failure body | Capture CMA live-block baseline; fail wrapper allocation, restore limit, assert exact `-1`, null mutex/unsafe state and baseline; retry | MISSING; deterministic CMA seam |
| HD-18 | Nested native `pt_mutex::initialize()` failure in handle safety enable rolls back | PThread exact hook only tested outside this owner | Set exact native hook; call enable, capture consumed state before reset; assert `-1`, null pointer, unsafe state and restored baseline; retry succeeds | MISSING; exact deterministic seam |
| HD-19 | Valid one-shot handle cancels before dispatch | `test_task_scheduler_cancel_after_handle` asserts cancel true and zero executions | Covered | COVERED |
| HD-20 | Valid periodic handle cancels before subsequent dispatch | `test_task_scheduler_cancel_periodic_handle` asserts cancel true and zero executions | Covered | COVERED |
| HD-21 | Repeated cancel on the same still-valid scheduled handle succeeds after first removal | Existing tests cancel once; no same-handle repeat assertion | Schedule with a long deadline, cancel once (removing the pending entry), then cancel again. Assert both calls true, scheduled-task count is zero, handle remains valid, and its shared state is cancelled. Do not wait on timing or depend on scheduler lifetime after destroy. | MISSING |
| HD-22 | Cancelling an already-dispatched one-shot handle has defined result/state | No post-dispatch cancellation test | Use completion flag to establish dispatch has finished, then cancel and assert documented result plus handle/state outcome | HOLD; return contract after dispatch not explicit |
| HD-23 | Destructor releases handle-owned safety mutex | Handle safety test disables explicitly before destruction | With CMA live-block accounting, destroy scope while safety remains enabled; assert wrapper baseline restored before controller sweep | MISSING |

## Failure and contract notes

- The state and handle safety-enable functions use the same two fault layers: global nothrow allocation of the owner `pt_mutex` wrapper (CMA-backed) followed by `pt_mutex::initialize()` (deterministic PThread one-shot hook). Count the owner rollback once per class; do not add another wrapper-level PThread mutex gap.
- `ft_scheduled_task_handle` stores a raw `ft_task_scheduler *`. Source tests use the handle while its scheduler object is alive. Lifetime behavior for handles used after the scheduler object itself is destroyed is not specified here and should not be probed as a reproduction; keep owner-lifetime contract review separate from this missing-test list.
- Copy construction/assignment try to propagate the source handle's optional thread-safety state. If allocation fails during this propagation, the code has no status-return channel; add a contract/API review before asserting an expected result. The ordinary success transfer cases HD-09/13 remain independent.
- `valid()` tests only scheduler pointer plus nonempty shared state, not whether the task has been cancelled or already dispatched. HD-22 remains on hold until the intended post-dispatch cancel result is specified.
- Two lifecycle/API contract reviews (ST/H lifecycle shape and HD lifecycle/value-return semantics) are separate from test gaps; no state/handle abort rows are proposed because these APIs have no lifecycle-state guard in source and the shared state is intentionally immediately usable after construction.

## Counts and references

- Audited surface: **2** public owner/value APIs.
- Stable missing: **25 MISSING** plus **1 STRENGTHEN**. Of the missing cases, **13 concern lifecycle/resource/mutex behavior** (ST-05–10, HD-09, HD-14–18, HD-23) and **12 cover cancellation, observation, or handle value behavior** (ST-03/04, HD-01–06, HD-08/10/11/21). The covered rows are ST-01, ST-02, HD-07, HD-19, and HD-20 (**5 COVERED**). Holds are HD-13a, HD-13b, and HD-22 (**3 HOLD**), excluded from stable missing. Lifecycle/API reviews are **2**, excluded from test totals.
- No source, tests, builds, or runtime executions were performed.
- Contract: [AGENTS.md](../../AGENTS.md); API descriptions: [Threading README](../../Modules/Threading/README.md).
- Declarations: [task_scheduler.hpp](../../Modules/Threading/task_scheduler.hpp); implementation: [threading_task_scheduler.cpp](../../Modules/Threading/threading_task_scheduler.cpp).
- Direct state/handle safety evidence: [test_pthread_task_scheduler_thread_safety.cpp](../../Test/Test/test_pthread_task_scheduler_thread_safety.cpp); cancellation and copy evidence: [test_pthread_task_scheduler_cancel.cpp](../../Test/Test/test_pthread_task_scheduler_cancel.cpp), [test_task_scheduler.cpp](../../Test/Test/test_task_scheduler.cpp), and [test_pthread_task_scheduler_metrics.cpp](../../Test/Test/test_pthread_task_scheduler_metrics.cpp).
