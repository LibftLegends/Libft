# PThread thread primitives

[PThread cancel forwarding draft registrations](pthread_cancel_drafts.md) are awaiting compilation and execution. The original audit follows.

[PThread thread start draft registrations](pthread_start_drafts.md) are awaiting compilation and execution. The original audit follows.

[PThread join and detach draft registrations](pthread_joins_drafts.md) are awaiting compilation and execution. The original audit follows.

This review adds **20 ordinary MISSING cases** and **two existing-body corrections**, with no historical MISSING retirements. The cases target the low-level public thread functions. The [Threading owner cases](thread_owner_barrier_cancel.md) cover separate `ft_thread` object state and token behavior.

The [create](../../Modules/PThread/pthread_thread_create.cpp), [join](../../Modules/PThread/pthread_thread_join.cpp), [detach](../../Modules/PThread/pthread_thread_detach.cpp), and [cancel](../../Modules/PThread/pthread_thread_cancel.cpp) wrappers were matched to the [direct PThread bodies](../../Test/Test/test_pthread_thread.cpp) and [lock-tracking integration](../../Test/Test/test_pthread_lock_tracking.cpp). Scope any native override to the specific thread operation and verify call order and resource identity. Failure shims should avoid terminating live runtime workers. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Thread start and payload ownership

The current create guard body checks a null callback, and several integration tests start valid workers through this wrapper. The missing cases isolate the distinct validation, allocation, and native start outcomes.

| ID | Test and assertion |
|---|---|
| PTP-01 | Pass null thread output with a valid callback and context. Assert native invalid argument and no payload allocation or thread creation. |
| PTP-02 | Permit valid create inputs and fail the exact nothrow start-payload allocation. Assert native no-memory, unchanged output thread sentinel, and no create call. |
| PTP-03 | Allocate a start payload and fail the native create call with a known status. Assert the error is forwarded, the payload is released once, and the callback does not run. |
| PTP-04 | Supply initialized native thread attributes with a distinct identity. Assert the same attributes reach native create with the generated trampoline. Complete an ordinary callback start and join in the fixture. |
| PTP-05 | Start an ordinary worker, let its callback return, and assert its start payload is released exactly once by the trampoline. Observe the actual allocation identity from before native creation. |

Use the allocation of the start payload as the trigger for PTP-02. Unrelated allocations by native thread creation and lock-tracking registration occur later. A successful allocation-failure status alone cannot show where the failure occurred.

## Join, timed join, and detach

The existing timed-join body holds the worker behind a gate, expects a positive-duration timeout, releases the worker, then verifies a successful retry and the exact callback result. Preserve that live integration behavior while using scripted native outcomes for the individual failure paths below.

| ID | Test and assertion |
|---|---|
| PTP-06 | Pass a zero thread ID to timed join with a nonnegative timeout. Assert native no-such-thread and no clock or join call. |
| PTP-07 | Pass a valid held worker with a negative timed-join duration. Assert invalid argument and that the caller can still release and join the same worker. |
| PTP-08 | Intercept ordinary native join on a valid fixture worker and report a known failure. Assert the result is forwarded and the wrapper does not run exit-tracking cleanup for that failure. |
| PTP-09 | Fail Linux realtime clock lookup before timed join. Assert the native errno is returned and no timed join is attempted. |
| PTP-10 | Return a Linux current time whose seconds plus the requested positive wait exceed the representable range. Assert invalid argument before native timed join. |
| PTP-11 | Return Linux realtime 10 seconds and 950,000,000 nanoseconds and request a 125 ms timeout. Assert the absolute timeout passed to native join is 11 seconds and 75,000,000 nanoseconds. |
| PTP-12 | On Windows, make the first try-join succeed. Assert the exact callback result is forwarded and there is no handle wait. |
| PTP-13 | On Windows, make the first try-join return a known terminal status distinct from busy. Assert that result is forwarded without a handle wait. |
| PTP-14 | On Windows, return busy at first try-join with a zero timeout. Assert immediate timeout and no handle wait or second try-join. |
| PTP-15 | On Windows, return busy at first try-join and supply no usable native handle. Assert no-such-thread with no native handle wait. |
| PTP-16 | On Windows, report a wait failure after a busy first try. Assert no-such-thread and no second try-join. |
| PTP-17 | On Windows, report a signaled handle and a distinct failure on the second try-join. Assert the second status is returned. |
| PTP-18 | Report a known error from native detach of a valid fixture worker. Assert the status is forwarded and the tester can still join the worker after restoring the native call. |

**PTP-S01** strengthens the existing ordinary invalid-join body with the exact native no-such-thread result. **PTP-S02** makes the existing detach test's worker completion bounded, guarantees the callback context outlives the detached worker, and separates the already covered invalid-ID result from the live detach assertion.

The timed-join fallback on neither Linux nor Windows ignores the timeout and performs an ordinary join. Establish the intended timed API contract for that target before planning its runtime regression. Ordinary join forwards exit-tracking cleanup status after successfully joining the native worker. Consumers should distinguish a post-join tracking error from a native join failure that still permits retry. On Windows, timed join also converts the duration to the native wait-width directly. Confirm the maximum finite timeout contract for the configured compiler and runtime.

## Native cancel error forwarding

| ID | Test and assertion |
|---|---|
| PTP-19 | On Windows, have the native termination shim report failure with a known last error. Assert the compatibility mapping reaches the public PThread wrapper. |
| PTP-20 | On POSIX, have the native cancellation shim report a known return code with a distinct ambient errno. Assert the mapping uses the returned code. |

Windows cancellation passes the thread value directly as a native handle, while Windows join gets the native handle through the pthread runtime. Confirm handle representation and cancellation cleanup guarantees before specifying a successful termination test. The tests above only verify error forwarding with controlled call results.
