# Threading scheduler typed lifecycle argument follow-up

[Threading scheduled record arguments draft registrations](threading_scheduler_records_drafts.md) are awaiting compilation and execution. The original audit follows.

Static Windows source and test-body reconciliation for `ft_task_scheduler`, its nested `scheduled_task` record, and `ft_scheduled_task_state` / `ft_scheduled_task_handle`. Reviewed `Libft/AGENTS.md`; `task_scheduler_lifecycle_guards.md`, `scheduled_task_state_handle.md`, and all `threading*.md` inventories; the scheduler declarations/implementations; and registered scheduler-related test bodies. No source, test, build, or rollup files were changed; no tests or builds were run.

## Newly accepted cases

The focused scheduler suite has **15 registered `FT_TEST` bodies across 5 files**: `test_task_scheduler.cpp` (4), `test_pthread_task_scheduler_cancel.cpp` (4), `test_pthread_task_scheduler_metrics.cpp` (1), `test_pthread_task_scheduler_thread_safety.cpp` (3), and `test_pthread_task_scheduler_tracing.cpp` (3). Existing bodies cover scheduled-task heap payload transfer and cancellation-state observation, but none directly calls the nested record's typed `initialize(const scheduled_task&)` or `initialize_move(scheduled_task&)` overloads.

`scheduled_task` is a lifecycle record: it has `_initialised_state`, `initialize`/`destroy`, and owns an `ft_sharedptr`. The authoritative lifecycle contract allows a destroyed source to propagate destroyed state and allows a live destination to be destroyed before replacement. The current methods instead abort on a destroyed source and call `initialize()` on the destination, which aborts if that destination is already initialized. These four rows are missing contract cases; the source currently does not satisfy the proposed outcomes.

| ID | Typed entry point and state | One-test assertion | Current source and body evidence |
|---|---|---|---|
| TS-ARG-01 | `scheduled_task::initialize(const scheduled_task&)`, destroyed source | Destroy the source, copy-initialize a distinct destination, and assert success with destination in destroyed state. | `initialize(copy)` aborts for every source state except initialized. No registered body calls this overload with a destroyed source. |
| TS-ARG-02 | `scheduled_task::initialize_move(scheduled_task&)`, destroyed source | Destroy the source, move-initialize a distinct destination, and assert success with destination and source in destroyed state. | `initialize_move` has the same initialized-only source guard. No registered body calls this overload with a destroyed source. |
| TS-ARG-03 | `scheduled_task::initialize(const scheduled_task&)`, initialized destination | Give source and destination different payload/state values; copy-initialize over the active destination; assert the old destination state is released and the destination reflects the source while the source remains unchanged. | The overload calls `this->initialize()` without first destroying an initialized destination; that call reaches the duplicate-initialize abort. No body exercises active-destination copy initialization. |
| TS-ARG-04 | `scheduled_task::initialize_move(scheduled_task&)`, initialized destination | Give source and destination different payload/state values; move-initialize over the active destination; assert old destination state is released, source payload transfers, and source becomes destroyed. | The overload also calls `this->initialize()` on the active destination. Existing heap tests move through `scheduled_heap_push` and check order, but do not call this typed overload on an active destination or assert the source state transition. |

**New accepted total: 4 MISSING; 0 PROVISIONAL.** These rows are internal-record initialization transitions, separate from the public `ft_task_scheduler` lifecycle and `ft_scheduled_task_handle` value semantics.

## Reconciled existing inventories

| Inventory | Existing count retained | Exact state/body cross-check |
|---|---:|---|
| `task_scheduler_lifecycle_guards.md` | 61 stable MISSING; TS-R12 provisional reused from TH-G03; TS-R13 held | Public scheduler starts U, reaches I after successful initialize, and reaches D after destroy or partial setup failure. `submit`, scheduling, metrics, and public safety operations guard both U and D. Constructor/configured count is distinct from `initialize(thread_count)`; TS-L06 already records the untested override. Null output arguments preceding the state guard are already split into the ten TS-A rows. |
| `scheduled_task_state_handle.md` | 25 stable MISSING; 1 STRENGTHEN; 5 COVERED; 3 HOLD; 2 contract reviews | State and handle have no U/I/D lifecycle state and their default objects are immediately usable. The two sheets already flag this as lifecycle/API classification work. Handle `get_state()` remains uncalled in the inspected bodies; handle invalidation by default assignment is only proposed as a strengthen-existing assertion. |
| `threading_cancellation.md` | 68 MISSING; 17 source/fixture follow-ups | Its U/I/D state and source-transition matrices are separate cancellation state/source APIs. Its later source note records the destroyed-source contract mismatch; do not merge those IDs with the scheduler record rows above. |
| `threading_lock_guards.md` | 46 MISSING; 24 source/build items separate | Unique-lock and cleanup-adapter ownership is separate from task scheduler owner state. |
| `threading_once_latch_queue.md` | 78 MISSING; 2 STRENGTHEN | Once, countdown latch, and `ft_thread_safe_queue` transitions are distinct from `ft_blocking_queue` owned by the scheduler. |
| `threading_trace_followup.md` | 19 ordinary production-path cases and two test-support cases | Registry and span behaviors are distinct; existing trace tests assert event sequences but do not exercise nested `scheduled_task` typed initialization. |
| `threading_core.md` | Superseded draft; no current additive count | Its barrier, queue, and thread checklists defer to `thread_owner_barrier_cancel.md` and `threading_once_latch_queue.md`; do not count the draft a second time. |

The scheduler sheet's **61** total concerns the public `ft_task_scheduler`. The scheduled-state/handle sheet's **25** total concerns two separate APIs. Add the four `TS-ARG` registrations only to a reconciled total once; do not add `threading_core.md`'s superseded draft cases again.

## Scope boundary

No additional accepted case was found for the public task-count parameter, pointer-output guard order, or state/handle default values: those are already individually listed in the existing scheduler and state/handle sheets. The nested record's U-source abort guards are present in source, but its default constructor immediately initializes it, so a fresh U source is not naturally obtainable through its ordinary constructor; this follow-up does not prescribe manufacturing an inconsistent record state for that check. The four accepted rows above use reachable states and expected behavior directly stated by the lifecycle contract.

## Required explicit lifecycle for the nested record

The default record constructor currently initializes its shared state member. It must leave the record and member uninitialized under AGENTS. These additional cases specify the reachable lifecycle after replacing constructor-based copy and move paths. Exercise actual scheduler heap insertion and relocation through the existing registered body using the migrated initialization API.

| ID | Independent case and expected result |
|---|---|
| TS-ARG-05 | Default construct a record and verify both record and shared owner remain U, with zero callable and shared-owner allocation. |
| TS-ARG-06 | Initialize a U record explicitly and verify I with a valid empty shared owner and zeroed scheduling fields. |
| TS-ARG-07 | Initialize an already I record explicitly and require duplicate-initialize abort. |
| TS-ARG-08 | Destroy a U record and verify success with record and member states unchanged. |
| TS-ARG-09 | Destroy a populated I record, verify its final capture and shared-owner reference retire, then verify the record is D. |
| TS-ARG-10 | Destroy a record that is already D. Require success without a second member release. |
| TS-ARG-11 | Use explicit copy initialization with a distinct real U source. Require source-state abort before the destination is mutated. |
| TS-ARG-12 | Use explicit move initialization with a distinct real U source. Require source-state abort before the destination is mutated. |
| TS-ARG-13 | Self-copy initialize a live I record. Require unchanged shared owner, callable and scheduling fields. |
| TS-ARG-14 | Self-move initialize a live I record. Require unchanged shared owner, callable and scheduling fields. |
| TS-ARG-15 | In copy initialization let destination preparation succeed and fail allocation during callable copy. Require FT_ERR_NO_MEMORY, D destination with no owned reference and unchanged source. |
| TS-ARG-16 | Explicitly initialize a D record after real cleanup. Require success and valid empty member state without aborting on stale prior initialization. |

**Count.** 12 further lifecycle cases beyond the four TS-ARG-01–04 cases counted in the previous checkpoint.
