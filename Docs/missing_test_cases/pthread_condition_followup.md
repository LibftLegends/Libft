# PThread condition-variable follow-up

[PThread condition variable boundaries draft registrations](pthread_condition_drafts.md) are awaiting compilation and execution. The original audit follows.

This review adds **24 MISSING cases** (six lifecycle, 18 ordinary) and **two existing-body corrections**. PS-C05 was provisional and is now specified as PCV-06 with a scoped native-call fixture. The existing condition-variable, timeout, and queue entries keep their counts. No historical MISSING rows are retired.

The [condition owner](../../Modules/PThread/pthread_condition_variable.cpp) and [thin native wrappers](../../Modules/PThread/pthread_condition.cpp) were matched to the [condition-owner tests](../../Test/Test/test_pthread_condition_variable_thread_safety.cpp), [native-wrapper tests](../../Test/Test/test_pthread_condition.cpp), and [prior synchronization audit](pthread_synchronization.md). The class uses lazy native initialization. It does not expose an explicit initialize/destroy state machine.

## Initialization, teardown, and optional state mutex

Use narrowly scoped recording of the class-owned native condition and mutex by address. When injecting a failure, allow all calls before the target to succeed. Clear overrides before retry and teardown.

| ID | Test and assertion |
|---|---|
| PCV-01 | Let an unused condition owner leave scope. Assert neither native destroy call was attempted. |
| PCV-02 | Let a normally used, quiescent condition owner leave scope. Assert the native condition and internal native mutex are destroyed exactly once and in that order. |
| PCV-03 | Fail allocation of the outer optional `pt_mutex` before its initialization, then retry. Assert no-memory and disabled state, and distinguish this site from the nested native storage failure in PS-C10. |
| PCV-04 | Enable optional synchronization twice. Assert the live mutex identity is unchanged and the second enable performs no allocation. |
| PCV-05 | Disable optional synchronization twice on a quiescent owner. Assert the second disable succeeds without any additional release. |
| PCV-06 | Fail the internal native `pthread_mutex_init` during the first signal. Assert condition initialization never runs, neither native flag is published, and retry initializes both objects. Record the call target so this cannot be satisfied by the downstream condition override. |

The existing condition-init test consumes its wrapper override after native mutex initialization. **PCV-S01** adds a pointer-specific observation of native mutex destruction on that rollback. Its existing state flags and retry assertions cannot prove the first native mutex was released. Native destroy failure policy remains open under PS-C07 and PS-C09.

## Deadlines and wait error ordering

Hold the caller's valid mutex at entry unless deliberately checking the ownership guard. For failure paths, inject by object identity and stage. The fixture should preserve actual mutex ownership underneath any scripted result. Observe both the caller guard's final ownership and whether the native wait was called. For the existing long or unbounded wait fixtures, complete unlock and join before reporting an assertion failure.

| ID | Test and assertion |
|---|---|
| PCV-07 | Pass negative relative seconds with otherwise valid input. Assert invalid argument before querying the clock. |
| PCV-08 | Pass negative relative nanoseconds with otherwise valid input. Assert invalid argument before querying the clock. |
| PCV-09 | Fail the realtime clock call with known nonzero errno for a valid relative duration. Assert mapped failure, no native wait, and untouched caller ownership. |
| PCV-10 | Return realtime 10 seconds and 900,000,000 nanoseconds and wait for 250 ms. Assert the native timed wait receives 11 seconds and 150,000,000 nanoseconds. |
| PCV-11 | Make the seconds sum representable but the nanosecond carry overflow it. Assert out-of-range and no native timed wait. The existing maximum-seconds case exercises the other addition. |
| PCV-12 | Fail locking the native internal mutex at the untimed wait entry after lazy setup succeeds. Assert mapped failure, caller mutex still held, and no wait. |
| PCV-13 | Fail locking the internal mutex at the timed wait entry. Assert mapped failure, caller mutex still held, and no timed wait. |
| PCV-14 | Report a terminal error from the native untimed wait after successfully releasing the caller mutex. Assert the returned error and that the caller mutex is reacquired. |
| PCV-15 | Report a non-timeout failure from the native timed wait. Assert exact error mapping and caller mutex reacquisition. |
| PCV-16 | Complete an untimed wait, then fail only caller mutex reacquisition. Assert that error is returned and the caller mutex remains unowned by the waiter. Arm any existing lock override only after the actual wait boundary. |
| PCV-17 | Return native timeout, then fail only caller mutex reacquisition. Assert the reacquisition error takes precedence over timeout. |
| PCV-18 | Report failure from releasing the internal mutex after an untimed wait. Allow caller reacquisition to succeed. Assert the mapped internal-unlock error and restored caller ownership. |
| PCV-19 | Report failure from releasing the internal mutex after a timed wait. Allow caller reacquisition to succeed. Assert the mapped error and restored caller ownership. |

For PCV-18 and PCV-19, the shim can safely release its underlying fixture mutex while returning a synthetic error so cleanup remains deterministic. Record that limitation. PS-C02 and PS-C08 already own successful timed wake and reacquisition, with the direct timeout case already checking caller unlock after return.

## Notification error handling

| ID | Test and assertion |
|---|---|
| PCV-20 | Fail locking the internal native mutex before signal. Assert mapped failure, no notification, and no internal unlock attempt. |
| PCV-21 | Fail locking the internal native mutex before broadcast. Assert mapped failure, no notification, and no internal unlock attempt. |
| PCV-22 | Fail native signal after internal lock succeeds. Assert its mapped error and one attempt to unlock the acquired mutex. |
| PCV-23 | Fail native broadcast after internal lock succeeds. Assert its mapped error and one attempt to unlock the acquired mutex. |
| PCV-24 | Let native broadcast succeed and report an error while releasing the internal mutex. Assert that error is returned and the wake call is not repeated. |

**PCV-S02** hardens the existing optional state-guard contention body. Use an observed lock attempt instead of assuming a sleep put the worker at the lock, and always release and join before any assertion can exit. Split existing compound null-wrapper and wait-ownership registrations into one case per behavior. Their assertions already exist, so the split requires no additional missing-case count.

The condition wait paths assume control returns from the native wait and manually release the private mutex and reacquire the caller's mutex afterward. Review cancellation and exceptional exits against the intended cleanup contract. The fixtures above exercise returned error statuses with ordinary ownership.
