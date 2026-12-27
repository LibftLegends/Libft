# Compatebility thread wait and wake wrappers

See [implementation and verification results](compat_wait_batch.md) for the current status of this original plan.

This review adds **39 ordinary MISSING cases**, **one provisional case**, and **two existing-body corrections**. The implementations are stand-alone helpers with internal wait-registration bookkeeping. No historical MISSING rows are retired.

The [platform implementations](../../Modules/Compatebility/Compatebility_pthread.cpp) were checked against the [PThread wait wrappers](../../Modules/PThread/pthread_thread_wait.cpp), [direct wait tests](../../Test/Test/test_pthread_thread_wait.cpp), and [ordinary thread tests](../../Test/Test/test_pthread_thread.cpp). The direct fast-path tests already reach the platform helper through the public wrappers. They cover null for both waits and wake-one, changed values for both waits, and the unchanged-value zero timeout.

Use narrowly scoped native-call fixtures and verify actual call arguments and order. Coordinate native integration tests using an observed wait registration, and use bounded cleanup if the expected wake fails. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Shared guards and Windows

Use a fresh child for each simulated Windows resolver outcome because address-wait function availability is cached. Use scripted clock readings for deadline and large-budget cases. Give the wait shim a bounded script that fails the fixture on any unexpected extra call.

| ID | Test and assertion |
|---|---|
| CWT-01 | Pass null to wake-all. Assert invalid argument and no native wake call. |
| CWT-02 | Enter an untimed Windows wait with the expected value still present. Assert the native wait receives the correct address, four-byte comparison value, and infinite interval. Finish by changing the fixture value. |
| CWT-03 | Return success from Windows wait while the value is still unchanged. Assert a second wait occurs and the wrapper returns after the value changes. |
| CWT-04 | Return a known non-timeout Windows wait error. Assert the exact mapped status and one wait call. |
| CWT-05 | Return a Windows wait error with zero last error. Assert internal error. |
| CWT-06 | Return Windows final-interval timeout with the atomic still unchanged. Assert timeout. |
| CWT-07 | Change the atomic as the final Windows wait reports timeout. Assert success from the final recheck. |
| CWT-08 | Use a timeout at least as large as the native infinite marker. Assert the first wait uses the largest finite interval and the next interval uses the remaining budget after that slice. |
| CWT-09 | Simulate a missing address-wait DLL and then a value change during polling. Assert polling sleeps and returns success without calling the native wait. |
| CWT-10 | Simulate a resolved module with one missing wake symbol. Assert the module reference is freed and polling is selected. |
| CWT-11 | Keep the atomic unchanged in the Windows polling fallback and advance the scripted clock to the deadline. Assert timeout. |
| CWT-12 | Provide a resolved Windows wake-one symbol. Assert only the one-waiter wake is invoked and it receives the requested address. |
| CWT-13 | Provide a resolved Windows wake-all symbol. Assert only the all-waiters wake is invoked and it receives the requested address. |

## Linux futex path

Record whether each fake syscall is an untimed wait, timed wait, wake-one, or wake-all. Assert address and comparison value for waits and the requested count for wakes. The fixture should use ordinary aligned atomic storage.

| ID | Test and assertion |
|---|---|
| CWT-14 | Report `EAGAIN` from the untimed futex after the user-space value check. Assert success and one futex call. |
| CWT-15 | Report `EINTR` from the untimed futex before successful completion. Assert that the same wait is retried. |
| CWT-16 | Report a terminal native error from the untimed futex. Assert its mapped status. |
| CWT-17 | Issue a timed wait with 1,234 milliseconds and script expiry. Assert the relative deadline fields are 1 second and 234,000,000 nanoseconds and the result is timeout. |
| CWT-18 | Report `EAGAIN` from the timed futex after the user-space check. Assert success. |
| CWT-19 | **Provisional.** Interrupt a timed futex while scripted elapsed time is smaller than the budget. Assert the remaining-time behavior once the timeout contract is confirmed. The current implementation immediately reports timeout on `EINTR`. |
| CWT-20 | Report a terminal error distinct from timeout/interruption on a timed futex. Assert the mapped status. |
| CWT-21 | Fail the native wake-one call. Assert the count was one and the error is propagated. |
| CWT-22 | Fail the native wake-all call. Assert the wake-all count and mapped error. |

CWT-19 is a regression slot for the observed early-timeout behavior. Confirm that the public timeout value represents elapsed budget before writing the exact interruption assertion. Positive spurious-wake behavior also needs a public contract check, since the Windows and condition-variable paths recheck the atomic while Linux returns success immediately after a successful futex wait.

## Non-Linux POSIX condition-variable path

Keep the occupied entry alive while testing an allocation for a distinct address mapped to the same bucket. A CMA limit is insufficient because the overflow entry uses `std::malloc`. If a shim stands in for a condition wait, obey the native mutex ownership contract so a failure in the test fixture cannot masquerade as an implementation error.

| ID | Test and assertion |
|---|---|
| CWT-23 | Fail the timed wait's realtime clock read. Assert the mapped error and no bucket registration. |
| CWT-24 | Supply a realtime reading of 10 seconds and 900,000,000 nanoseconds and a 250 ms budget. Assert the absolute deadline is 11 seconds and 150,000,000 nanoseconds. |
| CWT-25 | Supply a realtime reading too close to the `time_t` maximum to add the requested budget. Assert out-of-range and no condition entry. |
| CWT-26 | Fail native bucket mutex lock on entry to wait. Assert mapped failure and no attempt to register or unlock. |
| CWT-27 | Change the value after the initial check but before the check under the bucket lock. Assert success, unlocking, and no condition registration. |
| CWT-28 | Fail condition initialization for the inline entry. Assert no entry is published, the bucket is unlocked, and a later registration can reuse the inline entry. |
| CWT-29 | Keep a distinct inline registration active and fail allocation of a colliding entry. Assert no-memory, unchanged first registration, and bucket unlock. |
| CWT-30 | Let the colliding entry allocation succeed, then fail its condition initialization. Assert the allocation is freed once and the original registration stays usable. |
| CWT-31 | Put two waiters on one address and let the first finish. Assert the condition is still live for the other. The last waiter should destroy it once. |
| CWT-32 | Cancel the sole waiter after entering the native condition wait in an isolated fixture. Assert cancellation cleanup removes the registration and releases the bucket so another wait can register. |
| CWT-33 | Script condition timeout while the value is unchanged. Assert timeout and removal of the final registration. |
| CWT-34 | Change the atomic as the condition wait reports timeout. Assert success and registration cleanup. |
| CWT-35 | Script a condition wait failure other than timeout. Assert the mapped error after cleanup. |
| CWT-36 | Under the bucket lock, wake an address with no registered waiter. Assert success, no signal call, and bucket unlock. |
| CWT-37 | Fail condition signal for a registered address. Assert mapped error and that the bucket is unlocked. |
| CWT-38 | Fail condition broadcast for a registered address. Assert mapped error and that the bucket is unlocked. |

Failed condition destruction currently leaves the entry linked with zero waiters. Confirm whether the intended recovery is to retry destruction or retain the entry for reuse. Record the cleanup contract before adding a regression assertion.

## Other thread shims

| ID | Test and assertion |
|---|---|
| CWT-39 | Fail POSIX `sched_yield` through a native-call shim. Assert the wrapper propagates the mapped errno. |
| CWT-40 | Fail POSIX `nanosleep` with `EINTR` for a 1,234 ms request. Assert the one call receives the exact seconds and nanoseconds and that the interruption status is forwarded. |

**CWT-S01** and **CWT-S02** strengthen the existing wake-one and wake-all integration bodies respectively. Replace their delay-based assumptions with evidence that the relevant wait is armed before the value change. A delayed waiter can observe the new value and return from the fast path, allowing the existing test to pass without demonstrating native wake behavior. Keep the public thread cancellation and equality inventory in PThread. Its cases should distinguish a real native cancel result from the PThread cooperative token handling.
