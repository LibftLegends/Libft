# Scheduled-task state/handle lifecycle migration inventory

[Threading scheduled handle transfers draft registrations](threading_handle_transfer_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading scheduled state and handle lifecycle draft registrations](threading_scheduled_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

This supplement audits only `ft_scheduled_task_state` and `ft_scheduled_task_handle` under the authoritative lifecycle scope in [`AGENTS.md`](../../AGENTS.md). Both own a heap-allocated `pt_mutex` when thread safety is enabled; the handle also owns a shared pointer and refers to a scheduler. There is no class-name exemption: neither is named `proxy`, and neither is a `nullptr` stand-in. The current immediate-use/value API therefore needs lifecycle migration before the prior checklist can be treated as final.

No source, test, build, or rollup files were changed. The case totals below are a requirements inventory for the post-migration API; they do not claim those methods or behaviors exist yet.

## Migration contract that changes test reachability

1. Both classes need `_initialised_state` and explicit `initialize(...)` and `destroy()` APIs. Keep scheduled state noncopyable and nonmovable, since callers already transfer its shared owner. For the handle, provide default initialization to an initialized-but-empty handle and an explicit fallible initializer for scheduler/state association. The specialized handle constructor becomes a non-fallible default constructor; construction with scheduler/state moves to `initialize(scheduler, state)`.
2. Destructors must call `destroy()` when initialized, remain silent and valid for uninitialized/destroyed objects, and complete resource cleanup. For an initialized object with enabled thread safety, `destroy()` must call `disable_thread_safety()` first, then release/reset all owned state. Fresh and repeated destroy are successful no-ops.
3. Callers must initialize before first public use. `cancel`, `is_cancelled`, `valid`, and `get_state` on uninitialized/destroyed receivers need lifecycle-abort tests. Thread-safety setup and ordinary operations require an initialized receiver. Inactive explicit safety disable remains an idempotent cleanup operation.
4. Lifecycle copy/move constructors are deleted. Copy/move transfers use `initialize(const T&)`, `initialize(T&&)`, and explicit `move(T&)`; copy/move assignment is removed. Copy/move sources must be initialized, self paths succeed as no-ops, a destroyed source propagates destroyed state, and failed setup leaves destination destroyed. The handle copy path must retain shared cancellation identity.
5. To preserve the handle's current scheduler/state constructor behavior, `initialize(scheduler, state)` should return `FT_ERR_INVALID_ARGUMENT` for either null scheduler or empty state and leave the destination destroyed. This converts the current constructor's silent invalid-handle fallback into reportable setup failure.

The contract does not require adding `_last_error` to these classes. If one is added, all `_last_error` requirements in AGENTS become applicable; these cases do not assume one.

## Existing evidence that remains useful after fixture updates

| Existing test body | Evidence retained | Migration action / deduplication |
|---|---|---|
| `test_threading_scheduler_heap_keeps_payloads_ordered_after_removal` (`test_pthread_task_scheduler_cancel.cpp`) | Real `ft_scheduled_task_state` cancellation and `is_cancelled()` true/false outcomes. | Initialize each state before `cancel()` / `is_cancelled()`. This preserves existing heap/cancellation evidence; it does not add a new registration. |
| `test_task_scheduler_cancel_after_handle` and `test_task_scheduler_cancel_periodic_handle` (`test_pthread_task_scheduler_cancel.cpp`) | A scheduled handle cancels its task before dispatch / later periodic dispatch. | Scheduler-produced handle must be initialized by the migrated factory path; update tests to receive/access it without copying a lifecycle handle by value. Same cancellation cases remain covered. |
| `test_task_scheduler_dispatches_timers_during_concurrent_cancellation` (`test_pthread_task_scheduler_cancel.cpp`) | Scheduler's concurrent producer/cancellation outcome. | Replace `result.get_value().cancel()` value-copy use with the approved explicit handle initialization/ownership route. Do not count this rewrite as another handle cancellation case. |
| `test_task_scheduler_schedule_after` (`test_task_scheduler.cpp`) | Scheduling yields a valid handle and future completion; body currently assigns a temporary default handle at cleanup without checking postcondition. | Replace assignment with `handle.destroy()`. Verify the released association and state via a scoped inspection seam, since normal D-state queries abort after migration. Keep the existing body focused on its scheduled-task outcome. |
| `test_ft_scheduled_task_state_thread_safety_resets_errno` and `test_ft_scheduled_task_handle_thread_safety_resets_errno` (`test_pthread_task_scheduler_thread_safety.cpp`) | Normal optional mutex enable/lock/unlock/disable behavior. | Call `initialize()` first. Preserve lock checks and add repeated enable/disable expectations in these tests if they assert the same idempotency path; don't count fixture setup as separate cases. |
| `test_task_scheduler_schedule_after` / `schedule_every` Pair result handling | Current code obtains handles through `Pair::get_value()` and a by-value handle copy constructor. | This transfer path is no longer reachable under lifecycle return-ownership rules. Migrate scheduler result ownership/API (or use an explicitly documented ownership wrapper); no test should preserve handle copy construction as a means of transfer. This is an API integration requirement, not an extra cancellation row. |

The old statement that `Pair::get_value()` covering the valid-handle copy constructor settles copy behavior is retired: that constructor is prohibited for lifecycle classes. The replacement is an explicit lifecycle-copy test below. Likewise, tests cannot call thread-safety or cancellation methods on a default object merely because those methods currently succeed.

## Individually reachable lifecycle cases

Each row below represents one independently registered `FT_TEST`. When a row names abort behavior, use the repository's isolated lifecycle/death-test fixture so the expected `su_abort()` does not terminate the test runner. Ordinary guard operations and initialized-state queries require the shared lifecycle abort. A checked null or empty handle association uses FT_ERR_INVALID_ARGUMENT.

### `ft_scheduled_task_state`

| ID | Reachable assertion after migration | Lineage and count |
|---|---|---|
| TH-SM-ST-01 | Fresh `initialize()` returns `FT_ERR_SUCCESS`; state is initialized-ready and `is_cancelled()==false`. | New lifecycle case. The existing heap test's fresh-state check remains a separate scheduled-task behavior assertion. +1. |
| TH-SM-ST-02 | Second `initialize()` on the same live state aborts. | New lifecycle case. +1. |
| TH-SM-ST-03 | `destroy()` on a never-initialized state returns success and leaves it uninitialized; destructor afterward is silent. | New lifecycle case. +1. |
| TH-SM-ST-04 | With initialized state and enabled safety, `destroy()` returns success, disables/releases the mutex, and leaves destroyed state. | New lifecycle case; destructor-only cleanup remains covered by old ST-10. +1. |
| TH-SM-ST-05 | Destroyed state can be initialized again and then cancel/query works. | New lifecycle case; keep its single case separate from destroy. +1. |
| TH-SM-ST-06 | `cancel()` on uninitialized state aborts. | New reachable guard case. +1. |
| TH-SM-ST-07 | `is_cancelled()` on uninitialized state aborts. | New reachable guard case. +1. |
| TH-SM-ST-08 | `cancel()` on destroyed state aborts. | New reachable guard case. +1. |
| TH-SM-ST-09 | `is_cancelled()` on destroyed state aborts. | New reachable guard case. +1. |
| TH-SM-ST-10 | `enable_thread_safety()` on uninitialized state requires lifecycle abort before trying to allocate a mutex. | New lifecycle error case. +1. |
| TH-SM-ST-11 | `enable_thread_safety()` on destroyed state requires lifecycle abort before trying to allocate a mutex. | Separate destroyed-state outcome. +1. |
| TH-SM-ST-12 | Outer `pt_mutex` wrapper allocation failure leaves initialized state usable/unsafe with no owned mutex; retry succeeds. | Existing ST-08 retained. Ensure `initialize()` precedes the injected failure. No count change. |
| TH-SM-ST-13 | Nested native `pt_mutex::initialize()` failure frees partial wrapper, leaves initialized state unsafe, restores baseline, and retry succeeds. | Existing ST-09 retained. Ensure `initialize()` precedes the hook. No count change. |
| TH-SM-ST-14 | Scope exit with safety enabled releases mutex allocation and returns live-block count to owner baseline. | Existing ST-10 retained; it verifies destructor calls `destroy()`. Do not add a second destructor-release case. No count change. |
| TH-SM-ST-15 | Repeated state cancellation remains cancelled; initialize first, then call `cancel()` twice and assert `is_cancelled()` after each. | Existing ST-03 retained with fixture initialization. No count change. |
| TH-SM-ST-16 | Cancellation and query operate correctly while optional safety is enabled. | Existing ST-04 retained with fixture initialization. No count change. |
| TH-SM-ST-17 | Repeated safety enable is idempotent; initialize first. | Existing ST-05 retained with fixture initialization. No count change. |
| TH-SM-ST-18 | Repeated safety disable succeeds; initialize first. | Existing ST-06 retained with fixture initialization. No count change. |
| TH-SM-ST-19 | `unlock(false)` preserves a same-thread acquired lock; initialize first. | Existing ST-07 retained with fixture initialization. No count change. |

State rows ST-01–ST-11 add **11** cases. Rows ST-12–ST-19 map to the existing checklist's eight MISSING rows and add zero cases.

### `ft_scheduled_task_handle`

| ID | Reachable assertion after migration | Lineage and count |
|---|---|---|
| TH-SM-HD-01 | Default `initialize()` succeeds; initialized-empty handle is invalid. | Reframes existing HD-01; `valid()` is no longer called on a default uninitialized object. No count change. |
| TH-SM-HD-02 | Second `initialize()` on live handle aborts. | New lifecycle case. +1. |
| TH-SM-HD-03 | `destroy()` on fresh handle returns success and stays uninitialized; destructor is silent. | New lifecycle case. +1. |
| TH-SM-HD-04 | `cancel()` on an initialized-empty handle returns false and keeps it invalid. | Reframes old HD-02; initialized empty handle is the valid receiver state. No count change. |
| TH-SM-HD-05 | `get_state()` on initialized-empty handle returns null. | Reframes old HD-03. No count change. |
| TH-SM-HD-06 | `initialize(scheduler, valid_state)` returns success; handle is valid and `get_state()` exposes the associated cancellation state. | Reframes the old HD-06 observation target around explicit initialization. Retains one missing case. |
| TH-SM-HD-07 | `initialize(scheduler, empty_state)` returns `FT_ERR_INVALID_ARGUMENT`, destination ends destroyed, and `get_state()` is not callable until reinitialized. | Replaces old constructor-empty-state row HD-05 with explicit failure/rollback contract. Same one case. |
| TH-SM-HD-08 | `initialize(nullptr, valid_state)` returns `FT_ERR_INVALID_ARGUMENT` and leaves destination destroyed. | Replaces old HD-04's constructor-null-scheduler invalid-handle case with explicit initializer error/rollback. Retains one case. |
| TH-SM-HD-09 | Existing live-handle scope test: initialized handle with enabled mutex exits scope; live-block baseline is restored. | Existing HD-23 retained; destructor cleanup through `destroy()`. No count change. |
| TH-SM-HD-10 | Destroy an initialized scheduled handle with safety enabled; success, mutex disabled and the association released, checked through scoped state inspection. | Strengthen existing HD-12 schedule-after body to exercise explicit `destroy()`. Strengthen-existing only; not a new registration. |
| TH-SM-HD-11 | Destroyed handle reinitializes with live scheduler/state and becomes valid. | New lifecycle case. +1. |
| TH-SM-HD-12 | `cancel()` on uninitialized handle aborts. | New reachable guard case. +1. |
| TH-SM-HD-13 | `valid()` on uninitialized handle aborts. | New reachable guard case. +1. |
| TH-SM-HD-14 | `get_state()` on uninitialized handle aborts. | New reachable guard case. +1. |
| TH-SM-HD-15 | `cancel()` on destroyed handle aborts. | New reachable guard case. +1. |
| TH-SM-HD-16 | `valid()` on destroyed handle aborts. | New reachable guard case. +1. |
| TH-SM-HD-17 | `get_state()` on destroyed handle aborts. | New reachable guard case. +1. |
| TH-SM-HD-18 | `enable_thread_safety()` before initialization requires lifecycle abort before trying to allocate a mutex. | New lifecycle error case. +1. |
| TH-SM-HD-19 | `enable_thread_safety()` after destruction requires lifecycle abort before trying to allocate a mutex. | New lifecycle error case. +1. |
| TH-SM-HD-20 | Explicit `initialize(const handle&)` from a live valid source succeeds; destination observes same state and cancellation identity. | Replaces old HD-07 constructor-copy evidence; former COVERED becomes one MISSING test for the required lifecycle copy API. +1. |
| TH-SM-HD-21 | Explicit copy initialization from an initialized-empty source succeeds and destination is initialized-empty/invalid. | Reframes old HD-08 (copying default uninitialized handle is no longer allowed); same one missing case. |
| TH-SM-HD-22 | Copy initialization from destroyed source propagates destroyed state. | New lifecycle case. +1. |
| TH-SM-HD-23 | Copy initialization from distinct uninitialized source aborts. | New lifecycle misuse case. +1. |
| TH-SM-HD-24 | `initialize(self)` is a no-op success that preserves valid state identity. | New lifecycle self-copy case. +1. |
| TH-SM-HD-25 | `initialize(std::move(source))` transfers live handle state, leaves source destroyed, destination valid. | New lifecycle move-initialize case. +1. |
| TH-SM-HD-26 | `move(source)` transfers live handle state, leaves source destroyed, destination valid. | Separate public entry point per lifecycle contract. +1. |
| TH-SM-HD-27 | `initialize(std::move(uninitialized_source))` aborts. | New source-state guard for the move-initialize entry point. +1. |
| TH-SM-HD-28 | `move(uninitialized_source)` aborts. | Separate public explicit move entry point. +1. |
| TH-SM-HD-29 | Move initialization from destroyed source leaves destination destroyed. | New state propagation case. +1. |
| TH-SM-HD-30 | Explicit `move()` from destroyed source leaves destination destroyed. | Separate public explicit move entry point. +1. |
| TH-SM-HD-31 | `initialize(std::move(self))` succeeds without changing handle/state identity. | New self-move case for this public entry point. +1. |
| TH-SM-HD-32 | `move(self)` succeeds without changing handle/state identity. | Separate public explicit move helper. +1. |
| TH-SM-HD-33 | Repeated handle `enable_thread_safety()` is idempotent; initialize first. | Existing HD-14 retained. No count change. |
| TH-SM-HD-34 | Repeated handle `disable_thread_safety()` is idempotent; initialize first. | Existing HD-15 retained. No count change. |
| TH-SM-HD-35 | `unlock(false)` does not release a same-thread acquired lock; initialize first. | Existing HD-16 retained. No count change. |
| TH-SM-HD-36 | Outer mutex allocation failure during enable leaves initialized handle with null mutex, unchanged shared state, and retry succeeds. | Existing HD-17 retained; initialize handle before injecting. No count change. |
| TH-SM-HD-37 | Nested `pt_mutex::initialize()` failure during enable frees wrapper, leaves initialized handle with null mutex/shared state intact, and retry succeeds. | Existing HD-18 retained; initialize handle before hook. No count change. |
| TH-SM-HD-38 | Valid one-shot handle cancels before dispatch. | Existing HD-19 retained; scheduler-produced handle must be initialized through approved path. No count change. |
| TH-SM-HD-39 | Valid periodic handle cancels before later dispatch. | Existing HD-20 retained; same ownership/API update. No count change. |
| TH-SM-HD-40 | Repeated cancel of a still-valid scheduled handle succeeds after first queue removal; state remains cancelled. | Existing HD-21 retained. No count change. |
| TH-SM-HD-41 | Explicit `initialize(const handle&)` from a live safety-enabled source copies the safety setting; destination remains valid/safe and cancellation through it reaches the same scheduled state. | Existing HD-09 retained via lifecycle copy initialization; do not rely on the deleted copy constructor. No count change. |

HD-07/HD-08 above replace the old constructor-only HD-05/HD-04 gaps. Do not count them again as generic initialization failure rows. HD-10 strengthens old HD-12 and replaces its assignment-to-default postcondition. HD-41 reimplements old HD-09 safety-transfer behavior with explicit `initialize(source)` and remains one case.

## Additional owner and argument cases

| ID | Independent case and expected result |
|---|---|
| TH-SM-X01 | Destroy a scheduled state already D. Require success and no second release. |
| TH-SM-X02 | Destroy a scheduled handle already D. Require success and no second release. |
| TH-SM-X03 | Leave scope while the scheduled state is U. Require no abort and no optional mutex operation. |
| TH-SM-X04 | Leave scope while the scheduled state is D. Require no abort or repeated resource release. |
| TH-SM-X05 | Leave scope while the scheduled handle is U. Require no abort or optional mutex operation. |
| TH-SM-X06 | Leave scope while the scheduled handle is D. Require no abort or repeated release of its previous shared association. |
| TH-SM-X07 | Call the public lock with a valid result pointer on a scheduled state in U. Require lifecycle abort. |
| TH-SM-X08 | Call the public lock with a valid result pointer on a scheduled state in D. Require lifecycle abort. |
| TH-SM-X09 | Call the public unlock with a false acquisition flag on a scheduled state in U. Require lifecycle abort. |
| TH-SM-X10 | Call the public unlock with a false acquisition flag on a scheduled state in D. Require lifecycle abort. |
| TH-SM-X11 | Call the public query of thread safety on a scheduled state in U. Require lifecycle abort. |
| TH-SM-X12 | Call the public query of thread safety on a scheduled state in D. Require lifecycle abort. |
| TH-SM-X13 | Disable thread safety on a scheduled state in U. Require success and unchanged inactive state. |
| TH-SM-X14 | Disable thread safety on a scheduled state in D. Require success and unchanged inactive state. |
| TH-SM-X15 | Call the public lock with a valid result pointer on a scheduled handle in U. Require lifecycle abort. |
| TH-SM-X16 | Call the public lock with a valid result pointer on a scheduled handle in D. Require lifecycle abort. |
| TH-SM-X17 | Call the public unlock with a false acquisition flag on a scheduled handle in U. Require lifecycle abort. |
| TH-SM-X18 | Call the public unlock with a false acquisition flag on a scheduled handle in D. Require lifecycle abort. |
| TH-SM-X19 | Call the public query of thread safety on a scheduled handle in U. Require lifecycle abort. |
| TH-SM-X20 | Call the public query of thread safety on a scheduled handle in D. Require lifecycle abort. |
| TH-SM-X21 | Disable thread safety on a scheduled handle in U. Require success and unchanged inactive state. |
| TH-SM-X22 | Disable thread safety on a scheduled handle in D. Require success and unchanged inactive state. |
| TH-SM-X23 | Initialize an I scheduled handle through the scheduler/state association overload using valid live arguments. Require duplicate-initialize abort before mutation. |
| TH-SM-X24 | Initialize a handle with a live U scheduler argument and independently initialized nonempty shared state. Require scheduler-argument abort. |
| TH-SM-X25 | Initialize a handle with a live D scheduler argument and independently initialized nonempty shared state. Require scheduler-argument abort. |
| TH-SM-X26 | Initialize a handle with an initialized scheduler and a U shared-state wrapper. Require argument abort before changing association. |
| TH-SM-X27 | Initialize a handle with an initialized scheduler and a D shared-state wrapper. Require argument abort before changing association. |
| TH-SM-X28 | Initialize a handle with an initialized scheduler and an initialized wrapper around a live U scheduled state. Require state-argument abort before making the handle valid. |
| TH-SM-X29 | Initialize a handle with an initialized scheduler and an initialized wrapper around a live D scheduled state. Require state-argument abort before making the handle valid. |
| TH-SM-X30 | Copy-initialize a handle over a distinct I destination with a real prior association. Require old association release, unchanged source, and equivalent new association. |
| TH-SM-X31 | Move-initialize a handle over a distinct I destination with a real prior association. Require old association release, transferred ownership and D in the source. |
| TH-SM-X32 | Explicitly move a handle over a distinct I destination with a real prior association. Require old association release and transferred association. |
| TH-SM-X33 | Fail optional mutex-wrapper allocation while copy-initializing from a safety-enabled handle. Require FT_ERR_NO_MEMORY, cleanup and D destination, and unchanged usable source. |
| TH-SM-X34 | Fail native optional mutex backing allocation while copy-initializing from a safety-enabled handle. Require FT_ERR_NO_MEMORY and immediate cleanup of the newly allocated mutex wrapper, with D destination and unchanged source. |
| TH-SM-X35 | Start explicit state destruction with optional safety enabled, complete real mutex release, then report a synthetic release status through the scoped seam. Verify destruction propagates the first status and reaches D. |
| TH-SM-X36 | Start explicit handle destruction with optional safety enabled, complete real mutex release, then report a failure from that step. Verify the shared state reference is released and the first status survives. |

## Retired behavior and hold resolution

| Old checklist item | Post-migration disposition |
|---|---|
| HD-07 `Pair::get_value()` copy-constructor coverage marked COVERED | Retire the constructor coverage. Its explicit lifecycle copy test is HD-20 (+1). Scheduler integration must no longer return/consume a handle by value. |
| HD-10 valid copy assignment | Retire; lifecycle copy assignment is deleted. Explicit copy initialization is HD-20. Do not retain both counts. |
| HD-11 self-copy assignment | Retire; explicit `initialize(self)` no-op is HD-24 (+1). |
| HD-12 assignment from default handle | Remove assignment. Strengthen the existing schedule-after test to call `destroy()` and verify the association was released, as HD-10; it is not an extra missing test. |
| HD-13a/b source/destination thread-safety mismatch assignment holds | Retire with copy assignment. If explicit copy initialization preserves safety, HD-09 covers successful transfer; failures during enable remain covered by HD-17/18. Do not preserve incidental broken lock behavior as a target. |
| HD-22 cancel after dispatch hold | Remains HOLD. It is a scheduler cancellation contract question, not a lifecycle transition; do not include in lifecycle count. |
| ST-08/09 and HD-17/18 allocation failure rows | Retain once per owning class and fault layer. Their fixture must first initialize the owner, and rollback must leave the initialized owner safe/usable with no mutex. No extra generic `initialize()` failure case applies to the no-argument state initializer. |
| ST-10 / HD-23 destructor cleanup rows | Retain once per owner, verifying enabled mutex cleanup. Do not count destroy cleanup again when the destructor delegates to destroy; explicit initialized destroy is still a separate public call/transition. |

## Reconciled case counts

- Previous stable checklist: **25 MISSING**, **1 STRENGTHEN**, **5 COVERED**, **3 HOLD**. These figures are copied from `scheduled_task_state_handle.md` before applying this migration.
- After migration, the previous 25 MISSING rows reconcile as follows: retain 23 behaviors (including old HD-04/05 argument branches reframed as explicit initializer error cases); retire HD-10 and HD-11 because assignment is deleted; convert the previous HD-07 COVERED value-copy behavior to one explicit lifecycle-copy MISSING case (+1); keep schedule-after cleanup as one strengthen-existing row.
- New lifecycle rows: state ST-01–ST-11 add **11**; handle HD-02, HD-03, HD-11–HD-19, and HD-22–HD-32 add **22**. HD-08 replaces old HD-04, so it remains in the retained base rather than being added again. Existing candidates ST-08/09/10, HD-09, HD-33–HD-37 and HD-41 remain in the reconciled base and are not added again. (IDs in the tables are local to this supplement; the lineage notes name old checklist IDs where they differ.)
- Proposed stable post-migration inventory: **93 MISSING** (= 25 - 2 retired assignments + 1 explicit lifecycle-copy case + 11 new state lifecycle cases + 22 new handle lifecycle cases + 36 owner/argument cases); **1 STRENGTHEN**; **4 existing outcomes COVERED** (old ST-01/02 and HD-19/20; constructor-copy evidence is retired); **1 HOLD** (post-dispatch cancellation). The migration path is specified here, but implementation and final ledger merge remain pending. Covered count is descriptive and does not affect stable missing count.
- Net +68 MISSING and +72 lifecycle. The two retired assignment rows were ordinary, the two argument-failure cases move to lifecycle, and all 70 added cases concern lifecycle or resource ownership. The single existing body correction replaces the already-counted HD-12 strengthening item.

## Sources checked

- `Libft/AGENTS.md`, lifecycle scope, state, initialize/destroy/destructor, copy/move, and lifecycle return-ownership rules.
- `Libft/Modules/Threading/task_scheduler.hpp` and `threading_task_scheduler.cpp` declarations/implementations for state, handle, scheduler results, and ownership paths.
- Direct bodies in `test_pthread_task_scheduler_thread_safety.cpp`, `test_pthread_task_scheduler_cancel.cpp`, and `test_task_scheduler.cpp`; the previous cross-test evidence and held cases in [`scheduled_task_state_handle.md`](scheduled_task_state_handle.md).
