# Void future test inventory

[Template future void draft registrations](template_future_void_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 14 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_future_void-14) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `ft_future<void>` in `Modules/Template/future.hpp`, its void promise wait call sites, shared-pointer binding operations, and direct future test registrations. U means default-constructed or constructed with a binding but not initialized, I initialized, and D explicitly destroyed. Each ID denotes one registration.

Use ready, live promises for successful observations. Borrowed promise objects must outlive the related future tests. Keep shared ownership until it is transferred or released through documented operations.

## Receiver guards

| U ID | D ID | Operation that must abort |
|---|---|---|
| VFU-G01U | VFU-G01D | `enable_thread_safety()` |
| VFU-G02U | VFU-G02D | `is_thread_safe()` |
| VFU-G03U | VFU-G03D | `lock(&acquired)` |
| VFU-G04U | VFU-G04D | `unlock(FT_FALSE)` |
| VFU-G05U | — | `get_error()` |
| VFU-G06U | — | `get_error_str()` |

Prepare D by calling destroy after successful initialization. Where the Windows child runner captures diagnostics, verify attribution to the chosen lifecycle method. Recoverable errors for get, wait and valid are listed separately below.

## Lifecycle and binding transitions

| ID | Isolated expected result |
|---|---|
| VFU-L01 | A second empty initialize on I aborts. |
| VFU-L02 | Shared-promise initialize on I aborts. Supply a valid shared promise so argument state does not confound the guard. |
| VFU-L03 | Destroy on U succeeds and permits later empty initialization. |
| VFU-L04 | Repeated destroy on D succeeds without another mutex release. |
| VFU-L05 | Same-owner empty initialize after destroy starts unbound. |
| VFU-L06 | Initializing from a populated shared promise keeps the promise alive after the caller drops its reference, and a ready get succeeds. |
| VFU-L07 | Copy initialization from a distinct U future aborts. |
| VFU-L08 | U self-copy initialization aborts because the source guard precedes identity handling. |
| VFU-L09 | I self-copy initialization preserves the promise binding. |
| VFU-L10 | I self-move preserves the binding and mutex. |
| VFU-L11 | Copy initialization from D to U makes the destination D. Observe valid diagnostic access immediately. |
| VFU-L12 | Copy initialization from D into an I owner releases the old binding and leaves the destination unbound and destroyed. |
| VFU-L13 | Move from distinct D to U makes the destination D. Observe diagnostic access immediately. |
| VFU-L14 | Move from D into populated I releases the old owned promise reference. |
| VFU-L15 | Move from I to D transfers the live borrowed binding and leaves the source inactive. |
| VFU-L16 | Move from an I owner with populated shared binding preserves ownership in the destination after the caller drops its reference. |
| VFU-L17 | Explicit destroy releases the last shared promise reference exactly once. |
| VFU-L18 | Destructor on I releases the owned mutex and shared promise reference. |
| VFU-L19 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| VFU-L20 | Disable thread safety on D with no mutex succeeds. |

## Recoverable errors and observation

| ID | Isolated expected result |
|---|---|
| VFU-O01 | Get on U records `FT_ERR_INVALID_STATE`. Read the diagnostic through a valid same-type peer on the same thread. |
| VFU-O02 | Wait on U records `FT_ERR_INVALID_STATE` through the same diagnostic slot. |
| VFU-O03 | Valid on U returns false and records `FT_ERR_INVALID_STATE`. |
| VFU-O04 | Get on D records `FT_ERR_INVALID_STATE`. |
| VFU-O05 | Wait on D records `FT_ERR_INVALID_STATE`. |
| VFU-O06 | Get on I without a binding returns with `FT_ERR_INVALID_STATE`. |
| VFU-O07 | Wait on I without a binding returns with `FT_ERR_INVALID_STATE`. |
| VFU-O08 | Repeated successful get observes the same still-ready promise. |
| VFU-O09 | Forced get lock failure on a bound, ready future records `FT_ERR_INVALID_STATE`. |
| VFU-O10 | Forced wait lock failure on a bound, ready future records `FT_ERR_INVALID_STATE`. |
| VFU-O11 | Forced valid lock failure returns false with `FT_ERR_INVALID_STATE`. Seed a live binding. |
| VFU-O12 | Public lock failure reports the injected error and clears the acquired flag. |
| VFU-O13 | Exact mutex-wrapper allocation failure leaves thread safety disabled. |
| VFU-O14 | Repeated enable on an enabled future makes no further mutex allocation. |

Install the future mutex before injecting failures and take status snapshots before any other operation. Confirm the test build routes global `nothrow` wrapper allocation through the selected observer. For release tests observe the shared control block and payload lifetime independently from temporary fixture references. Do not query a borrowed promise after its lifetime ends.

## Existing evidence and fixture improvements

- The void lifecycle tests cover borrowed initialization, copy from an unlocked live source, move through the rvalue initializer and explicit move, and source invalidation. The worker publication body proves status success for get and wait with a live binding.
- VFU-S01 strengthens the borrowed copy and move initialization body, which invokes both getters without reading their diagnostics. Check each outcome before the next get can overwrite the shared diagnostic.
- VFU-S02 strengthens the rvalue initializer mutex test. It enables thread safety on the destination again before checking ownership, which can create a new mutex and hide a failed transfer. Observe transfer before the extra enable. The existing explicit move body already checks ordinary mutex transfer.

## Source decisions and fixture needs

- VFU-H01 tracks the shared-pointer constructor, which discards its supplied binding. Establish the compatibility contract with subsequent initialize.
- VFU-H02 tracks failure assigning the shared owner during initialization. The function reads the cached pointer and returns success without propagating assignment diagnostics.
- VFU-H03 tracks copying from an enabled source. The copy path transfers its mutex pointer and clears the source pointer before attempting unlock. Define copy ownership and correct locking before a regression for that path.
- VFU-H04 tracks invalid move from a distinct U source and VFU-H05 tracks U self-move. They currently follow the status-return path; reconcile with lifecycle abort ordering.
- VFU-H06 and VFU-H07 track copy and move lock failures after destination setup. Determine the required D postcondition and safe retry. Selective second-lock injection needs separate evidence if both lock targets can own mutexes on entry.
- VFU-H08 tracks ownership failure when copy assigns the internal shared pointer. VFU-H09 tracks that failure during move, before source ownership is released.
- VFU-H10 tracks native mutex setup failure after successful wrapper allocation. Establish a separate failure fixture.
- VFU-H11 tracks busy disable deleting the mutex wrapper after unsuccessful destruction. Establish safe ownership and cleanup.
- VFU-H12 tracks old-destination destroy failure during copy and VFU-H13 tracks the corresponding move case after busy cleanup is corrected.
- VFU-H14 tracks null acquisition output to public lock with an installed mutex. Define the ownership reporting contract.
- VFU-H15 and VFU-H16 track native wait errors through get and wait respectively. They share the void promise readiness helper but their public error propagation needs separate evidence.
- VFU-H17 tracks broken-promise semantics. A safe owner-loss contract is pending with the promise review. Cancellation and callbacks have no independent API here and should only be attributed to their actual integration.

The 44 accepted cases comprise 30 lifecycle and 14 ordinary. Two strengthening tasks and 17 source or fixture decisions are tracked separately. TPL-L25 was provisional. This review expands it without subtracting a historical missing entry. TPL-O23 retains the remaining cross-owner and value-future questions.
