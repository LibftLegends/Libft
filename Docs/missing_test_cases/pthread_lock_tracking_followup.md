# PThread lock-tracking follow-up

[PThread lock tracking draft registrations](pthread_tracking_drafts.md) are awaiting compilation and execution. The original audit follows.

This review adds **22 ordinary MISSING cases** and **one existing-body correction**, with no historical MISSING retirements. The tracker exposes static operations. These cases cover bookkeeping and allocation ownership rather than a class lifecycle state machine.

The [implementation](../../Modules/PThread/pthread_lock_tracking.cpp) and [buffer helper](../../Modules/PThread/pt_buffer.hpp) were matched to the [lock-tracking tests](../../Test/Test/test_pthread_lock_tracking.cpp), [foreign-thread cleanup tests](../../Test/Test/test_pthread_lock_tracking_foreign_cleanup.cpp), and [buffer audit](pthread_rwlock_buffer.md). Existing bodies cover cycle detection, current and remote ownership, owner-index updates, query misses without registry growth, and cleanup after detached or foreign workers exit.

Use ordinary fixture threads or opaque in-memory markers for synthetic ownership records. Do not have a fixture exit with a real mutex locked. For allocation failures, verify the selected native allocation and keep earlier storage large enough to avoid failing a different call. Use a fresh child for process-wide first-use failures. The relevant storage uses `std::malloc` or `std::realloc`, so a CMA limit cannot identify these branches.

## Thread-local and registry setup

| ID | Test and assertion |
|---|---|
| PLT-01 | Fail the native exit-key creation after the exit-key mutex is ready. Assert no-memory and no publication of thread-local state. Allow key creation on a later call and assert setup can then succeed. |
| PLT-02 | Fail the allocation of thread-local state after exit-key initialization succeeds. Assert no-memory, no call to install the state, and successful retry once the allocation succeeds. |
| PLT-03 | Allocate thread-local state, then fail installing it in the native thread-specific key. Assert no-memory, release of the specific allocation, and a later successful setup. |
| PLT-04 | Fail the first allocation of the registry mutex in an isolated process. Assert the query reports no-memory without walking the registry. |
| PLT-05 | Reach a locked registry and fail the first allocation of its thread-info container. Assert the result and ownership outputs reflect the error and a later query can enter the registry after the fault is removed. |
| PLT-06 | Fail the owner-index container allocation after a registry record exists. Assert the caller sees the failure at the owner-index lookup and can release any held registry lock. |
| PLT-07 | Fail allocation of the first owned-mutex buffer cache. Assert a new thread record is not inserted and the public notification returns no-memory. |
| PLT-08 | Let the cache hand its stored buffer to a new record, then fail growth of the thread registry. Assert the cache regains the same buffer and a retry inserts one record. |
| PLT-09 | Use fixture records with the same thread ID and different generations. Assert replacement removes only the old record and its owner-index entries while preserving unrelated ownership. |

Registry-mutex creation stores its first result in a static, and the cache initializer uses a once-only callback. An initial null allocation can therefore leave later callers without either resource. Confirm whether initialization is expected to retry before adding recovery assertions for those two paths.

## Wait and ownership updates

| ID | Test and assertion |
|---|---|
| PLT-10 | Fail the first growth of the current thread's local owned-mutex buffer. Assert no-memory and no new ownership entry. |
| PLT-11 | Record the same marker twice on the local-only path. Assert one ownership entry and no second growth attempt. |
| PLT-12 | Force a waiting thread's local-to-registry ownership copy to fail. Assert no-memory and no new waiting edge is published. |
| PLT-13 | Preallocate the cycle detector's visited-thread storage and fail growth of the visited-mutex vector. Assert no-memory, no reported cycle, and that following the ownership edge was skipped. |
| PLT-14 | Build an ordinary chain through a non-origin owner and preallocate the visited-mutex vector. Fail growth of the visited-thread vector. Assert no-memory and no reported cycle at this later allocation site. |
| PLT-15 | Fail adding an acquired marker to an already published thread record's ownership vector. Assert no-memory, no owner-index insertion, and preservation of the prior wait marker. |
| PLT-16 | Allow the registry ownership append and fail growth of the owner index. Assert the failed acquisition leaves neither an ownership entry nor an owner-index entry. This requires rollback at the later failure site. |
| PLT-17 | Start with an initialized local buffer and a published wait. Fail growth of the local ownership list after the registry and index can be updated. Assert failed acquisition preserves a consistent pre-call state across all three representations. This requires rollback of the published updates. |

**PLT-S01** clarifies and retains the existing cycle-detection override case as an error-propagation test. Its override returns before either visited-vector growth. PCV and PML cases for mutex allocation or native condition behavior do not exercise any tracker allocation. The new PLT-13 and PLT-14 cases require observing the actual selected growth.

## Queries and snapshots

| ID | Test and assertion |
|---|---|
| PLT-18 | Fail the allocation needed by a current-thread ownership list query when the tracker already has an owned entry. Assert no-memory, empty result, and unchanged recorded ownership. |
| PLT-19 | Register ownership on a second fixture thread, then fail allocating the readback list in a remote ownership query. Assert no-memory, empty result, and successful observation of the original record on retry. |
| PLT-20 | Use an existing local record with an owned marker and fail copying it into the state output. Assert no-memory and that no incomplete owned list is reported as successful. |
| PLT-21 | Keep a remote record with known ownership live and fail copying it during a state query. Assert no-memory and verify another query can lock the registry after fault cleanup. |
| PLT-22 | Preallocate the registry and owner index and fail growing the caller's waiter snapshot during enumeration. Assert the specific growth error and a healthy retry. Leave the failure-time output retention contract open until documented. |
