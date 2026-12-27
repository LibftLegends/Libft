# PThread rwlock native failures and buffer growth

[PThread native rwlock boundaries draft registrations](pthread_native_drafts.md) are awaiting compilation and execution. The original audit follows.

[PThread rwlock and buffer outcomes draft registrations](pthread_buffers_drafts.md) are awaiting compilation and execution. The original audit follows.

This review adds **20 MISSING cases** (four lifecycle, 16 ordinary) and **two existing-body corrections**, with no historical MISSING retirements. The formerly provisional native destroy and buffer allocation cases in the [original rwlock and buffer audit](pthread_rwlock_buffer.md) are specified here and counted once.

The [rwlock implementation](../../Modules/PThread/pthread_rwlock.cpp) and [buffer storage helper](../../Modules/PThread/pt_buffer.hpp) were matched to the [strategy tests](../../Test/Test/test_pthread_rwlock_writer_queue.cpp), [native wrapper test](../../Test/Test/test_pthread_rwlock.cpp), [reader spill test](../../Test/Test/test_pthread_rwlock_reader_spill.cpp), and [direct buffer test](../../Test/Test/test_pthread_buffer.cpp). Most strategy tests assert ordering and outcomes under valid native operations. The existing failure body injects before native initialization, wait, and wake. Use bounded fixture cleanup and avoid intentionally leaving live waiters or owned resources during teardown.

## Strategy lifecycle and partial teardown

Use scoped native shims keyed by the exact condition or mutex address. Verify which operation was attempted and where error precedence applies. On an injected destroy failure, arrange eventual release of the fixture resource without using a state flag alone as evidence of release.

| ID | Test and assertion |
|---|---|
| PRN-01 | Fail destruction of the reader condition on a quiescent strategy lock. Assert the error is propagated and the writer condition and internal mutex are still offered for cleanup. |
| PRN-02 | Let destruction of the reader condition succeed, then fail destruction of the writer condition. Assert the error is propagated and the mutex is still offered for cleanup. |
| PRN-03 | Let both native condition destroys succeed, then fail native mutex destruction. Assert the mapped error and release of the canceled-ticket buffer. |
| PRN-04 | Fail the native mutex lock at entry to destroy on a quiescent initialized strategy lock. Assert the mapped error, continued initialized state, and no native destroy calls. Clear the override and complete destruction. |

PRN-01 through PRN-03 spell out the independent operations in PRW-P02. The current destroy path marks the object destroyed before releasing its internal mutex. If unlock fails, it returns before destroying the conditions or mutex, and a later destroy sees the destroyed state. Clarify state and retry ownership for incomplete teardown before asserting the desired behavior on such a failure.

## Strategy contention and internal allocation

| ID | Test and assertion |
|---|---|
| PRN-05 | Let an active writer hold admission and fail the exact reader condition wait in a distinct thread. Assert the mapped result, removal from the wait count, and no reader ownership. The existing injected wait body targets a queued writer. |
| PRN-06 | Force growth failure of the writer's canceled-ticket reserve before ticket assignment. Assert the allocation site ran, the error is returned, and the wait count and ticket cursors are unchanged. |
| PRN-07 | Keep all inline reader ownership slots occupied in one worker, then fail the first spill growth while acquiring one more read lock. Assert no-memory, no new ownership, and that every earlier lock remains owned. |
| PRN-08 | Enter blocking read admission with its ticket counter exhausted while an existing reader phase prevents normalization. Assert out-of-range before another ticket or waiter is added. Use a valid quiesced fixture to set the counter under its internal lock. |
| PRN-09 | Enter blocking writer admission at the ticket limit with existing active readers. Assert out-of-range with no ticket allocation and unchanged reader ownership. The current normalization test covers an empty queue. |
| PRN-10 | Acquire the write lock through try-write, then call generic unlock. Verify that writer ownership is released and no queued ticket is consumed. |
| PRN-11 | Use a separate thread to try read-unlock while an ordinary reader owns the lock. Assert not-owner and preserve the reader's ownership. Generic foreign unlock already has coverage. |
| PRN-12 | Use a separate thread to try write-unlock while an ordinary writer owns the lock. Assert not-owner and preserve the writer's ownership. |

The writer queue reserves cancellation storage before admitting each new writer, based on the number of tickets already canceled. A later cancellation can still need growth after multiple writers have queued. Review advancing or preserving tickets correctly if cancellation bookkeeping fails, so a failed waiter does not strand later writers.

## Legacy wrappers and buffer storage

| ID | Test and assertion |
|---|---|
| PRN-13 | Fail native legacy rwlock initialization after entering with a valid output and attributes. Assert the exact native error is returned. |
| PRN-14 | Report a known native read-acquire error on a valid legacy rwlock fixture. Assert the wrapper propagates it. |
| PRN-15 | Report a known native write-acquire error on a valid legacy rwlock fixture. Assert the wrapper propagates it. |
| PRN-16 | Report a known native unlock failure on a valid legacy rwlock fixture. Assert the wrapper propagates it while fixture cleanup remains possible. |
| PRN-17 | Report a known native destroy failure on a valid, quiescent legacy rwlock fixture. Assert the wrapper propagates it, then release the fixture safely. |
| PRN-18 | Fail the actual realloc reached by reserve on a populated buffer. Assert exact no-memory and unchanged data pointer, capacity, size, and bytes. |
| PRN-19 | Fill a buffer to capacity and fail realloc during push of one additional value. Assert unchanged ownership, previous length, and contents. |
| PRN-20 | Use a nonempty destination whose capacity is smaller than the source length. Fail realloc during copy. Assert the destination retains its original data, capacity, and size. |

PRN-18 through PRN-20 implement the designs previously grouped under PTM-P01a/b/c. Use a call-specific realloc shim and prove that the request exceeded the destination capacity. The no-op reserve and non-growing update test cases already belong to the original inventory.

**PRN-S01** splits the existing multi-stage strategy failure body into independent initialization-stage, reader-bookkeeping, writer-wait, and wake cases. Record which override fired before resetting it. The split preserves already asserted behaviors and adds no missing-case count. **PRN-S02** makes the reader spill test verify the retained read ownership when an inline entry is released after spill storage is in use, including the entry that moves from the spill list into the vacated slot.
