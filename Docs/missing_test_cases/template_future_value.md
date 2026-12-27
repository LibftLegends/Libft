# Value future test inventory

[Template future value draft registrations](template_future_value_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 14 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_future_value-14) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed the primary `ft_future<T>` in `Modules/Template/future.hpp`, its promise and shared-pointer dependencies, the direct future tests, and scheduler tests that consume futures. U means constructed but not initialized, I initialized, and D explicitly destroyed. Each ID denotes one registration. Borrowed promises must outlive their observers. Shared-binding tests isolate the future's reference from temporary fixture references.

## Receiver guards

| U ID | D ID | Operation that must abort |
|---|---|---|
| VAF-G01U | VAF-G01D | `enable_thread_safety()` |
| VAF-G02U | VAF-G02D | `is_thread_safe()` |
| VAF-G03U | VAF-G03D | `lock(&acquired)` |
| VAF-G04U | VAF-G04D | `unlock(FT_FALSE)` |
| VAF-G05U | — | `get_error()` |
| VAF-G06U | — | `get_error_str()` |

Use scalar payloads, and prepare D by successful initialize followed by explicit destroy. Use the child-process diagnostic where available to attribute the abort to the expected guard.

## Lifecycle and ownership

| ID | Isolated expected result |
|---|---|
| VAF-L01 | A second empty initialize on I aborts. |
| VAF-L02 | Shared-promise initialize on I aborts. Use an initialized shared input so its state cannot confound the guard. |
| VAF-L03 | Destroy on U succeeds and permits later empty initialization. |
| VAF-L04 | Repeated destroy on D succeeds without another release of the mutex or shared owner. |
| VAF-L05 | Same-owner empty initialize after explicit destroy starts unbound. |
| VAF-L06 | Initialization from a populated shared promise keeps the promise alive after the caller drops its reference. |
| VAF-L07 | Copy initialization from a distinct U source aborts. |
| VAF-L08 | U self-copy initialization aborts because the source guard precedes identity handling. |
| VAF-L09 | I self-copy preserves the existing ready binding. |
| VAF-L10 | Copy initialization from D to U makes the destination D. Read diagnostic access immediately. |
| VAF-L11 | Copy initialization from D into I releases the old destination's shared reference and leaves D. |
| VAF-L12 | Move from distinct D to U makes the destination D. |
| VAF-L13 | Move from populated I to D transfers the live borrowed binding and invalidates the source. |
| VAF-L14 | Moving a populated shared binding preserves ownership in the destination after the caller drops its reference. |
| VAF-L15 | Exact mutex-wrapper clone allocation failure during copy returns `FT_ERR_NO_MEMORY`, leaves the destination D and preserves the source's binding and mutex. |
| VAF-L16 | Explicit destroy releases the last shared promise reference once. |
| VAF-L17 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| VAF-L18 | Disable thread safety on D with no mutex succeeds. |

For VAF-L15 use an enabled source with a ready borrowed promise and a fresh destination. Arm the allocation observer after all fixture setup. Borrowed binding avoids an independent shared-control-block allocation. Confirm the mutex wrapper's `nothrow` routing, the single target attempt, and source lock usability after restoring the observer.

## Recoverable errors and observation

| ID | Isolated expected result |
|---|---|
| VAF-O01 | Get on U returns the default scalar and records `FT_ERR_INVALID_STATE` in the same-specialization diagnostic slot. |
| VAF-O02 | Wait on U records `FT_ERR_INVALID_STATE`. |
| VAF-O03 | Get on D returns the default scalar and records `FT_ERR_INVALID_STATE`. |
| VAF-O04 | Wait on D records `FT_ERR_INVALID_STATE`. |
| VAF-O05 | Get on I without a binding returns the default scalar and records `FT_ERR_INVALID_STATE` before any call overwrites the error. |
| VAF-O06 | Wait on I without a binding records `FT_ERR_INVALID_STATE` before any subsequent query. |
| VAF-O07 | Repeated get on the same live ready future returns a copy of the value. Mutating the first returned copy leaves the second unchanged. |
| VAF-O08 | Forced future get lock failure records `FT_ERR_INVALID_STATE` and returns the default payload. Seed a ready binding with a distinct value. |
| VAF-O09 | Forced future wait lock failure records `FT_ERR_INVALID_STATE`. |
| VAF-O10 | Forced future valid lock failure returns false with `FT_ERR_INVALID_STATE`. Seed a live binding. |
| VAF-O11 | Public lock failure reports the injected error and clears the acquired flag. |
| VAF-O12 | Exact mutex wrapper allocation failure leaves thread safety disabled without losing the live binding. |
| VAF-O13 | Repeated enable on an enabled future makes no further mutex allocation. |
| VAF-O14 | Destroyed error-string query returns text for the last invalid-state operation. |

For U diagnostics use a valid same-type peer on the same thread. For lock failures install only the intended future mutex before injecting the override. Read or record status immediately and restore the override before further owner operations.

## Existing evidence and fixture improvements

- The registered bodies explicitly cover the value future's ordinary borrowed copy and move, moving into a populated destination, initialized self-move, invalidity of a default-constructed future, and normal lock operations. The two-worker publication test proves delivery to both workers and explicitly permits repeat rvalue publication in its final assertions. The accepted promise contract question is whether to preserve that existing behavior.
- VAF-S01 strengthens the registered waiter test's evidence for native wake-all. Its worker signals are sent before entering the wait path, and the sleep does not establish that both waiters parked. Use a bounded waiter-entry observation before publication.
- VAF-S02 strengthens the successful copy test into a fresh destination, and VAF-S03 the copy into I. Each re-enables mutex safety before checking the destination. Check ownership before that call and independently verify the source mutex remains usable.
- The invalid-wait test calls `valid()` before checking diagnostics, and that later call reports success when an I owner merely lacks a binding. VAF-O05/06 verify the individual failure calls.

## Source decisions and fixture needs

- VAF-H01 tracks the shared-pointer constructor dropping its incoming binding. Define its intended compatibility behavior.
- VAF-H02 tracks failure assigning the shared owner during initialization. The function reads the cached pointer and returns success without propagating assignment diagnostics.
- VAF-H03 and VAF-H04 track invalid move from distinct U and U self-move respectively. The move method returns a status rather than aborting for these states.
- VAF-H05 and VAF-H06 track copy and move lock-failure postconditions. Early returns after destination initialization need reconciliation with the required D state and safe retry.
- VAF-H07 tracks shared-pointer assignment failure during copy, and VAF-H08 during move before the source ownership is released.
- VAF-H09 tracks native mutex setup failure in copy after successful wrapper allocation. VAF-H10 tracks the corresponding native failure in direct enable.
- VAF-H11 tracks busy disable deleting a wrapper after unsuccessful mutex destruction. VAF-H12 and VAF-H13 track failure cleaning up an old destination before copy and move respectively.
- VAF-H14 tracks null acquisition output to public lock with an installed mutex. Define how ownership should be reported.
- VAF-H15 and VAF-H16 track deterministic native wait error propagation through get and wait respectively.
- VAF-H17 tracks the case where readiness succeeds but reading the payload encounters a promise-side lock error. Future get currently writes success after receiving the promise's default fallback. Distinguish the two stages in the error-reporting design.
- VAF-H18 tracks throwing payload retrieval. Resolve exception behavior and mutex cleanup jointly with the value promise.
- VAF-H19 tracks broken-promise semantics. A safe owner-loss contract is pending in the value and void promise audits. Do not model this with an expired raw binding.

## Historical integration entry

TPL-O23's repeat-get behavior maps to VAF-O07 and VFU-O08. Repeat publication and broken-promise behavior map to the separate [value promise](template_promise_value.md) and [void promise](template_promise_void.md) reviews. The public Template future/promise declarations have no cancellation or callback registration method. Scheduler cancellation races and scheduled callable allocation belong to the [scheduler](task_scheduler_lifecycle_guards.md) and [scheduled handle](scheduled_task_state_handle.md) audits. Those owners' cases are already independently tracked and do not add another registration here.

The 42 accepted cases comprise 28 lifecycle and 14 ordinary, plus three strengthening tasks and 19 separately tracked source or fixture decisions. The new cases cover gaps beyond the ordinary behavior credited by historical TPL-L24. The four promise and future inventories together replace TPL-O23.
