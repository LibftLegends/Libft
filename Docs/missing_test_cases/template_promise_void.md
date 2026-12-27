# Void promise test inventory

[Template promise void draft registrations](template_promise_void_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 7 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_promise_void-7) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed the `ft_promise<void>` specialization in `Modules/Template/promise.hpp`, its shared readiness helper, the `ft_future<void>` public wait call sites, and the promise/future test bodies using this specialization. Each ID denotes one registration. The current default constructor calls initialize and leaves a pending initialized promise. D means explicitly destroyed. Construction does not expose a normal public uninitialized preparation.

## Destroyed receiver guards

Prepare D by calling destroy on a normally constructed promise, with no worker or future still using it. Assert the selected lifecycle abort using the child-process diagnostic where available.

| ID | D operation that must abort |
|---|---|
| VPR-G01 | `set_value()` |
| VPR-G02 | `get()` |
| VPR-G03 | `is_ready()` |
| VPR-G04 | `enable_thread_safety()` |
| VPR-G05 | `is_thread_safe()` |
| VPR-G06 | `lock(&acquired)` |
| VPR-G07 | `unlock(FT_FALSE)` |

## Lifecycle transitions

| ID | Isolated expected result |
|---|---|
| VPR-L01 | A second initialize on a newly constructed pending promise aborts. |
| VPR-L02 | Initialize on a promise that has published readiness aborts. |
| VPR-L03 | Explicit destroy of a pending promise with thread safety enabled releases its wrapper mutex. |
| VPR-L04 | Same-owner initialize after destroying a previously ready promise starts pending. |
| VPR-L05 | Same-owner initialize after destroy starts without an installed mutex. Enable the original mutex before destroy. |
| VPR-L06 | Repeated destroy returns success without releasing a mutex twice. |
| VPR-L07 | Destructor with a live mutex releases it once. |
| VPR-L08 | Disable thread safety on D with no mutex succeeds. |

## Publication, operations and failure cases

| ID | Isolated expected result |
|---|---|
| VPR-O01 | A newly constructed promise reports pending through `is_ready()`. |
| VPR-O02 | Publishing readiness without optional thread safety makes the promise ready. |
| VPR-O03 | A second publication preserves readiness, so a future with a live binding still observes success. The currently exposed setter has no error return. |
| VPR-O04 | Direct pending `get()` returns without changing readiness. Verify completion with a bounded child fixture and no artificial publication. |
| VPR-O05 | Direct ready `get()` returns without consuming readiness. |
| VPR-O06 | Public lock without an installed mutex returns success and sets the acquisition flag false. |
| VPR-O07 | Forced public lock failure returns the injected error and clears the acquisition flag. |
| VPR-O08 | Forced lock failure during publication leaves readiness pending. |
| VPR-O09 | Retrying publication after removing the lock failure makes the promise ready. |
| VPR-O10 | Exact mutex-wrapper allocation failure returns `FT_ERR_NO_MEMORY` and leaves thread safety disabled. |
| VPR-O11 | Repeated enable on an enabled promise makes no new mutex allocation. |

For VPR-O07–09 install a live mutex before injecting the global recursive lock override. Restore it before cleanup or a retry. The void setter reports lock failure through preservation of pending state. For VPR-O10 prove that the linked test binary routes mutex-wrapper `nothrow` allocation through the allocator observer and select the single wrapper allocation, distinct from native mutex setup. For release checks, track wrapper and native resources independently where observable.

## Existing evidence

- `test_template_promise_void_thread_safety_controls` enables the optional mutex, publishes readiness, tests ordinary lock/unlock, and disables the mutex. It does not cover allocation failure or explicit destroy and reuse.
- `test_ft_future_void_completes_when_the_promise_is_published` checks future get in a worker and a subsequent wait from the calling thread. Its signal marks entry before the call and its sleep cannot prove the worker parked in the platform wait. It supports successful publication with a live binding. Positive proof of native wake behavior requires a waiter-entry observation.
- `test_ft_future_wait_timeout_leaves_readiness_available_for_publication` directly exercises the readiness helper with a short timeout and later publication. It does not go through the public void future or establish an injected wait error.
- The void promise has deleted owner copy/move operations, no explicit move helper, and no separate error-code property. The readiness state contains pending, waiting and ready values. Broken-promise semantics require a source contract rather than a test accessing a raw binding after its owner ends.

## Source decisions and fixture needs

- VPR-H01 tracks the default constructor's immediate initialization, which differs from the general default-construction lifecycle rule. Resolve the compatibility requirement before testing a public U state.
- VPR-H02 tracks broken-promise semantics for a future borrowing a promise. Establish a lifetime-safe notification contract before implementing an owner-loss test.
- VPR-H03 tracks explicit teardown with waiting futures. Current destroy resets readiness and does not publish an error or notify the pending waiter. Define the allowed teardown behavior before testing it.
- VPR-H04 tracks readiness reuse with a previously associated but still-live future. Determine whether futures should observe the old or the new completion epoch.
- VPR-H05 tracks native recursive mutex setup failure after successful wrapper allocation. Establish a separate failure fixture for the native allocation.
- VPR-H06 tracks busy disable deleting a mutex wrapper after unsuccessful destruction. Establish safe ownership and retry before testing the failure.
- VPR-H07 tracks destruction when mutex teardown reports failure after safe busy ownership semantics are defined.
- VPR-H08 tracks null acquisition output to public lock when a mutex is installed. Define how ownership should be reported.
- VPR-H09 tracks a native wait error observed through the associated void future. Select a deterministic wait fault point that does not alter the promise's lifetime.
- VPR-H10 tracks waking multiple waiters through real void promise publication. Confirm all waiters have entered the relevant wait path with a bounded synchronization fixture before asserting completion.
- VPR-H11 tracks native wake failure, since the current readiness publisher discards that return status. Define the supported recovery behavior before adding a regression.

The 26 accepted cases comprise 15 lifecycle and 11 ordinary. Eleven source or fixture decisions are tracked separately. TPL-L27 is replaced by this review. TPL-O23 remains open for the broader promise/future cancellation, repeat-get, error and callback contracts.
