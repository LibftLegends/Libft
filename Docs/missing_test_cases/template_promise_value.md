# Value-bearing promise test inventory

[Template promise value draft registrations](template_promise_value_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 8 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_promise_value-8) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed the primary `ft_promise<T>` in `Modules/Template/promise.hpp`, its compile fixture, the registered direct promise tests, and its future and API promise callers. Each ID denotes one registration. The default constructor currently calls initialize and makes the promise pending. D means explicitly destroyed. Use the separate void promise inventory for `ft_promise<void>`.

## Destroyed receiver guards

Prepare D by explicitly destroying a normally constructed scalar promise. Leave all consumers inactive, select each setter overload explicitly, and check the lifecycle termination path. Capture method attribution where the Windows child runner supports it.

| ID | D operation that must abort |
|---|---|
| VAP-G01 | Lvalue `set_value` |
| VAP-G02 | Rvalue `set_value` |
| VAP-G03 | `get()` |
| VAP-G04 | `is_ready()` |
| VAP-G05 | `enable_thread_safety()` |
| VAP-G06 | `is_thread_safe()` |
| VAP-G07 | `lock(&acquired)` |
| VAP-G08 | `unlock(FT_FALSE)` |

## Lifecycle transitions

| ID | Isolated expected result |
|---|---|
| VAP-L01 | A second initialize on a newly constructed pending promise aborts. |
| VAP-L02 | Initialize after value publication aborts. |
| VAP-L03 | Explicit destroy releases the previous resource-owning value on resetting it to default. Observe payload ownership independently of the promise object's lifetime. |
| VAP-L04 | After destroying a ready promise, same-owner initialization starts pending. |
| VAP-L05 | After destroying a thread-safe promise, same-owner initialization starts without a mutex. |
| VAP-L06 | Repeated destroy returns success without releasing a mutex twice. |
| VAP-L07 | Destructor with a live mutex releases it once. |
| VAP-L08 | Default construction with a nonallocating scalar payload makes no CMA allocation. |
| VAP-L09 | Disable thread safety on D with no mutex succeeds. |

## Publication, data access and failure cases

| ID | Isolated expected result |
|---|---|
| VAP-O01 | A newly constructed promise reports pending through `is_ready()`. |
| VAP-O02 | Pending direct get returns the default scalar without consuming or publishing readiness. |
| VAP-O03 | Lvalue publication copies the payload, so later changes to the caller's payload do not change the stored value. |
| VAP-O04 | Rvalue publication uses move assignment with a nonthrowing move-observable payload that also supports copying for get. |
| VAP-O05 | Repeated direct get returns the published value without consuming it. |
| VAP-O06 | Public lock without an installed mutex succeeds and clears the acquired flag. |
| VAP-O07 | Forced public lock failure returns the injected error and clears the acquired flag. |
| VAP-O08 | Forced lvalue publication lock failure leaves readiness pending and makes no payload copy. |
| VAP-O09 | Forced rvalue publication lock failure leaves readiness pending and the input unmoved. |
| VAP-O10 | Forced lvalue publication lock failure on a ready promise preserves the previously published payload. |
| VAP-O11 | Forced rvalue publication lock failure on a ready promise preserves the previously published payload. |
| VAP-O12 | Retrying publication after removing the lock failure makes the promise ready with the new value. |
| VAP-O13 | Forced ready get lock failure returns the default value, while a later successful get still returns the published value. |
| VAP-O14 | Exact mutex-wrapper allocation failure returns `FT_ERR_NO_MEMORY` and leaves thread safety disabled. |
| VAP-O15 | Repeated enable on an enabled promise makes no new mutex allocation. |

For VAP-O08–11 use the selected public overload and record payload assignment counters. Install the mutex before enabling the recursive lock override. For VAP-O13 seed a non-default ready value so the fallback and real value differ. Reset the override before querying preserved values, retrying or cleaning up. For VAP-O14 verify the `nothrow` wrapper allocation is actually routed through the allocator observer in the native test build.

## Existing evidence

- `test_ft_promise_set_get` covers scalar rvalue publication and a direct successful get. The thread-safety body checks mutex install, publication, ordinary acquisition and disable.
- `test_ft_promise_not_ready` calls get and ignores its outcome. VAP-O02 provides the observable assertion. Calling get once through a future after publication exercises a different method and does not establish repeat direct get behavior.
- The future suites exercise scalar and shared-pointer-bound promise publication. They do not isolate the protected setter status or throwing payload assignment. The API promise wrapper uses the protected `try_set_value` to decide whether to save response metadata. Its caller-level behavior stays in the API audit.
- The final assertions in `test_ft_future_publication_wakes_all_waiters_and_delivers_value` explicitly republish an rvalue and read the replacement. VAP-H03 is therefore a contract question about existing behavior, not an untested branch.
- Both owner copy/move construction and assignment are deleted. No explicit owner move helper is declared. There is no independent error query or cancellation API on this promise. Readiness has pending, waiting and ready states.

## Source decisions and fixture needs

- VAP-H01 tracks constructor initialization and the default-value reset in initialize. The constructor immediately initializes, unlike the general lifecycle convention. Determine whether compatibility needs a documented exception and how the template should behave if default value initialization or assignment can throw.
- VAP-H02 tracks lvalue publication after readiness is already visible. VAP-H03 tracks rvalue publication in the same state. The code overwrites the payload and neither setter reports an error. Decide whether repeat publication is supported before asserting acceptance or rejection.
- VAP-H04 and VAP-H05 track throwing copy and move assignment during publication respectively. Resolve exception guarantees and ensure the mutex is released when assignment fails.
- VAP-H06 tracks throwing payload copy assignment in get while the optional mutex is held.
- VAP-H07 tracks throwing default-value reset in destroy. The destructor calls destroy, so establish the supported teardown guarantee before exercising this failure.
- VAP-H08 tracks broken-promise semantics when a future borrows its promise. Establish a lifetime-safe notification contract before implementing an owner-loss test.
- VAP-H09 tracks explicit teardown with waiting futures. Current destroy resets readiness without publishing an error or notifying a waiter.
- VAP-H10 tracks reuse of the same primary promise while an existing but still-live future remains associated. Define the completion epoch observed by that future.
- VAP-H11 tracks native recursive mutex setup failure after successful wrapper allocation. Establish a separate failure fixture.
- VAP-H12 tracks busy disable deleting the wrapper after unsuccessful mutex destruction. Define safe lock ownership and retry before testing the failure.
- VAP-H13 tracks null acquisition output to public lock when a mutex is enabled. Define how ownership should be reported.
- VAP-H14 tracks native wait errors reached from the associated value future. Select a deterministic wait fault point that leaves the promise and future alive.
- VAP-H15 tracks notifying multiple waiters through real value publication. Prove waiter entry with a bounded fixture before counting this as evidence for wake-all. The shared wait/wake logic and void publication have separate ownership and coverage records.

The 32 accepted cases comprise 17 lifecycle and 15 ordinary. Fifteen source or fixture decisions are tracked separately. TPL-L26 was provisional. This review expands it without subtracting a historical missing entry. TPL-O23 remains open for its repeat publication, future, cancellation, broken-promise and callback contracts.
