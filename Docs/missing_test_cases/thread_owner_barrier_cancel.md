# Thread owner, barrier and delayed cancellation cases

[Threading scheduler lifecycle draft registrations](threading_scheduler_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading thread start and transfer draft registrations](threading_thread_transfer_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading waiter handoff and barrier draft registrations](threading_handoff_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed [thread.hpp](../../Modules/Threading/thread.hpp), [threading_thread.cpp](../../Modules/Threading/threading_thread.cpp), [threading_concurrency.cpp](../../Modules/Threading/threading_concurrency.cpp), [barrier test bodies](../../Test/Test/test_pthread_barrier.cpp), [direct thread bodies](../../Test/Test/test_pthread_thread_thread_safety.cpp), and [scheduler cancellation bodies](../../Test/Test/test_pthread_task_scheduler_cancel.cpp). Each ID names one registration. The thread owner currently exposes constructors and joinability. The [explicit lifecycle migration](threading_thread_lifecycle_migration.md) tracks required API changes and guard cases. Test observable state through that API and use existing test-build fields for exact ownership postconditions.

## Barrier

The existing tests cover zero count with retry, plain completion, cancellation before waiting, repeat destroy and reuse, and plain arrival after destroy. For parked-waiter cases, a flag set before invoking the method cannot establish that the waiter has parked. Add test-build-only inspection of the waiting count under the barrier's own mutex. Confirm the intended arrival before the trigger and use bounded cleanup that explicitly destroys the barrier and joins every participant. The owner remains alive until each participant exits. A destructor racing with an active waiter is excluded because owner lifetime would no longer be valid.

| Case | Action | Expected outcome |
| --- | --- | --- |
| TCB-01 | Fresh plain arrival | Require lifecycle abort. |
| TCB-02 | Fresh arrival with a real valid token | Require lifecycle abort on the token overload. |
| TCB-03 | Arrival with a valid token after destroy | Require lifecycle abort. |
| TCB-04 | Duplicate initialize while I | Require lifecycle abort before overwriting the original participant count. |
| TCB-05 | Destroy before initialization | Returns success and preserves U; later initialization works. |
| TCB-06 | Destroy with a plain waiter parked | Explicit destroy returns success and the confirmed parked waiter returns FT_ERR_TERMINATED before the fixture leaves scope. |
| TCB-07 | Destroy with a token waiter parked | Use a valid uncancelled token. Explicit destroy returns success and the waiter returns FT_ERR_TERMINATED without requesting token cancellation. |
| TCB-08 | Cancel a token waiter after it parks | The waiter returns FT_ERR_TERMINATED. A single replacement arrival cannot finish alone, and a second arrival completes the generation. Verify participant accounting before either replacement can time out. |
| TCB-09 | Invalid token falls back to plain wait | Use a default invalid token on an initialized one-participant barrier and assert success. |
| TCB-10 | One-participant plain wait | The sole participant passes immediately. |
| TCB-11 | Two generations on a single initialization | Use two participants across two generations without destruction or reinitialization. Assert all four arrivals succeed. |

## Thread ownership and startup

All worker state and capture probes outlive the wrapper. For exact capture release, keep a weak reference to a shared tracked object and release the external strong reference before testing the ownership transition. Use a gate and bounded completion observation. Detached worker cleanup must not depend on a reference into the destroyed wrapper. On injected lock failures, restore `pt_mutex_lock_override_error_code` before querying or joining. The direct bodies currently verify successful enable, lock and join. Primitive `pt_thread_*` cases do not assert these wrapper transitions.

| Case | Action | Expected outcome |
| --- | --- | --- |
| TCO-L01 | Default wrapper | Superseded by TH-MIG-01 in the [explicit lifecycle migration](threading_thread_lifecycle_migration.md). |
| TCO-L02 | Callable construction with argument | A worker records one invocation and the exact copied argument. After join the wrapper is inert. |
| TCO-L03 | Move-construct from live unsynchronized source | Gated worker transfers to the receiver. Source is inert and the receiver can join the original worker. |
| TCO-L04 | Move-construct from idle unsynchronized source | Receiver and source both stay nonjoinable. |
| TCO-L05 | Move-assign over live unsynchronized receiver | Old work continues in the detached worker and releases its capture exactly once. Receiver joins the source job, source is inert, and both completion probes finish. |
| TCO-L06 | Move-assign into previously joined receiver | An already joined receiver acquires the distinct live source worker and joins it once. |
| TCO-L07 | Move-assign live wrapper to itself | Self assignment preserves joinability and original payload identity until controlled join. |
| TCO-L08 | Join explicitly initialized empty wrapper | Returns immediately and remains nonjoinable. |
| TCO-L09 | Join again after successful join | Leaves the wrapper nonjoinable and has no second callable invocation. |
| TCO-L10 | Join moved-from wrapper | Superseded by TH-MIG-15 after explicit move leaves the source in D. |
| TCO-L11 | Detach live wrapper | Makes the wrapper nonjoinable while a gated worker still owns its capture. Release the worker and observe one completion and one capture destruction. |
| TCO-L12 | Detach explicitly initialized empty wrapper | No-op and stays nonjoinable. |
| TCO-L13 | Detach again after successful detach | Remains inert. The first detached worker retains its capture until completion. |
| TCO-L14 | Destructor on live unsynchronized wrapper | Scope exit returns with the independent worker still gated. After releasing it, observe one completion and exact capture release without accessing the destroyed wrapper. |
| TCO-L15 | Move construction source lock error | Enable source safety and inject the exact pt_mutex lock error. New wrapper is inert and source remains joinable with same mutex and payload. |
| TCO-L16 | Move assignment receiver lock error | Enable only receiver safety and inject failure. Neither live worker or owner changes; both can be joined after resetting the hook. |
| TCO-L17 | Move assignment source lock error | Enable only source safety. Receiver bypasses locking and the injected failure targets the source; neither worker transfers. |
| TCO-L18 | Join lock error | A live synchronized wrapper remains joinable with its payload when lock acquisition fails. Reset the hook before observing joinability and perform normal join. |
| TCO-L19 | Detach lock error | A live synchronized wrapper retains joinability and payload on lock failure. Restore the hook and join for cleanup. |
| TCO-L20 | Enable safety after outer mutex storage denial | Apply a zero-excluding CMA size cap below sizeof(pt_mutex) only during the call. Verify the CMA denial record and that the native failure flag, if separately armed, was never consumed. Returns -1, with no published mutex and successful retry. |
| TCO-L21 | Enable safety after native backing-storage denial | Arm pt_mutex_fail_native_allocation_for_test after construction. Verify it was consumed, the method returns FT_ERR_NO_MEMORY and no mutex remains. Enable successfully after restoring the flag. |
| TCO-L22 | Enable safety twice | Second call retains the existing mutex identity. |
| TCO-L23 | Disable safety twice | After one successful disable, repeated disable succeeds with mutex absent. |
| TCO-L24 | Initial start-payload allocation denial | Use a trivial nonallocating callable and a one-byte CMA cap during construction. Capture the rejected size and FT_ERR_NO_MEMORY from the first nothrow allocation. The wrapper is inert, owns no payload and the callable did not run. |

## Ordinary wrapper operations

| Case | Action | Expected outcome |
| --- | --- | --- |
| TCO-O01 | Lock with safety disabled | Success clears a previously true acquired flag and requires no unlock. |
| TCO-O02 | Lock with null output while safety disabled | Returns success through the disabled bypass. |
| TCO-O03 | Lock with native mutex override error | With safety enabled, returns the injected error and clears a true acquired sentinel. Restore the hook and prove retry can acquire and release. |
| TCO-O04 | Lock while current caller already owns mutex | The second call returns success with false acquired, so the first acquisition remains owned until its explicit unlock. |
| TCO-O05 | Unlock with false acquired | After a successful lock, calling unlock(false) keeps ownership. Verify through the test-build mutex pointer before cleanup. |
| TCO-O06 | Joinable query with mutex lock error | Returns false while hook is armed. Once restored, the same live wrapper reports true and can join. |

## Historical delayed cancellation entry

| Case | Action | Expected outcome |
| --- | --- | --- |
| TCS-L01 | Cancel a single accepted far-future one-shot task with an owned resource. | The handle is valid, the scheduled count is one before cancellation, and a weak pointer confirms the registered callable owns the probe after external release. A successful cancellation removes the entry and destroys the tracked probe exactly once without running the callable. Keep the handle and future alive until after checking capture release so their destruction cannot supply the asserted cleanup. |

[The scheduler](../../Modules/Threading/threading_task_scheduler.cpp) removes the entry synchronously by popping or replacing it under `_scheduled_mutex`. The capture probe therefore checks the distinct residual of TH-G02. The existing pre-dispatch cancellation test already asserts nonexecution. The future owns the promise independently and the cancellation branch does not publish a terminal promise value. Keep the future's cancellation contract open and do not call its unbounded wait in the fixture. The existing scheduler lifecycle cases already track general destroy and reinitialize.

## Cases awaiting implementation or contract decisions

- A synchronized move transfers the state mutex pointer before the source's final unlock. The assignment also tears down the old receiver safety state before its final unlock. Resolve mutex ownership and the unlock ordering before adding synchronized-success cases. The unsynchronized success and pre-transfer failure tests above exercise distinct safe paths.
- Native worker creation, native join/detach return, callable allocation and capsule allocation need independent failure seams. The single CMA cap is sufficient only for the first allocation. The standalone shared-pointer control block may throw and needs its own failure policy review. The barrier's fresh destroy state, already-cancelled final arrival semantics, and exact destructor accounting for internal mutex resources remain open.
- `ft_thread::disable_thread_safety` returns early on a busy mutex and retains its ownership to permit a later retry. Reconcile this with the generic mutex teardown rule before requiring one outcome as a lifecycle test.

## Count

42 individual missing cases, comprising 36 lifecycle and six ordinary cases. TCS-L01 replaces the historical lifecycle entry TH-G02. The cases awaiting an implementation or contract decision add no registrations to this total.
