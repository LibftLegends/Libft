# PThread workspaces, atomics, and thread utilities

**Writing progress**  All 200 cases have registrations. The [earlier lifecycle batch](lifecycle_implementation_batch_2026-12.md) covers 29. The other 171 are written and await compilation and execution. PML-S03 and PRN-S01/S02 strengthen earlier tests. The five extra registrations splitting the grouped failure test are excluded from the missing-case total.

- [PThread async submission](pthread_async_drafts.md)
- [PThread rwlock and buffer outcomes](pthread_buffers_drafts.md)
- [PThread cancel forwarding](pthread_cancel_drafts.md)
- [PThread condition variable boundaries](pthread_condition_drafts.md)
- [PThread join and detach](pthread_joins_drafts.md)
- [PThread mutex utilities](pthread_mutex_drafts.md)
- [PThread native rwlock boundaries](pthread_native_drafts.md)
- [PThread thread start](pthread_start_drafts.md)
- [PThread synchronization outcomes](pthread_synchronization_drafts.md)
- [PThread lock tracking](pthread_tracking_drafts.md)
- [PThread atomic and current thread utilities](pthread_utilities_drafts.md)
- [PThread workspace lifetime](pthread_workspace_drafts.md)

[PThread async submission draft registrations](pthread_async_drafts.md) are awaiting compilation and execution. The original audit follows.

[PThread workspace lifetime draft registrations](pthread_workspace_drafts.md) are awaiting compilation and execution. The original audit follows.

[PThread atomic and current thread utilities draft registrations](pthread_utilities_drafts.md) are awaiting compilation and execution. The original audit follows.

This review adds **24 MISSING cases** (six workspace lifecycle, 18 ordinary) and no historical MISSING retirements. The [workspace template](../../Modules/PThread/pt_thread_workspace.hpp), [current-thread helpers](../../Modules/PThread/pthread_this_thread.cpp), and [atomic and async declarations](../../Modules/PThread/pthread.hpp) were matched to the [rwlock spill body](../../Test/Test/test_pthread_rwlock_reader_spill.cpp), [thread primitive tests](../../Test/Test/test_pthread_thread.cpp), [promise tests](../../Test/Test/test_promise.cpp), and [cancellation tests](../../Test/Test/test_pthread_async_cancellation.cpp).

## Thread-local workspaces

Use an ordinary workspace type with recorded construction and destruction. Use a distinct test type or fresh process for each first-use key fixture so the once state cannot mask a failure. Verify allocation and release by pointer identity. The rwlock spill body exercises this template through a consumer and checks reader ownership. It does not observe key setup or workspace lifetime.

| ID | Test and assertion |
|---|---|
| PTU-01 | Query existing workspace before the first creation. Assert null with no key creation or allocation. |
| PTU-02 | Create a workspace on a fresh thread. Assert exactly one construction and that the registered pointer is the pointer returned. |
| PTU-03 | Call get-or-create again on the same thread. Assert pointer identity and no additional allocation. |
| PTU-04 | Keep two live threads using the same workspace type. Assert each sees only its own instance and state. |
| PTU-05 | Join a worker that created a workspace. Assert the native key destructor destroyed and released its instance exactly once. |
| PTU-06 | Fail the native once call before key setup. Assert null and no workspace allocation. |
| PTU-07 | Let the once callback run, then fail native key creation. Assert the key does not become ready and no workspace is allocated. |
| PTU-08 | Initialize the key, then fail allocation of the workspace. Assert null and no key association attempt. Restore allocation and verify creation can be retried. |
| PTU-09 | Allocate a workspace and then fail native key association. Assert the constructed object is immediately destroyed and a later attempt can succeed. |

PTU-02 and PTU-05 through PTU-09 are lifecycle cases. A failed key creation inside the once callback leaves the type without a usable key on subsequent calls. Confirm whether initialization is expected to retry. The creation function is also declared `noexcept` and uses nothrow allocation, which handles allocation failure but does not handle a throwing workspace constructor. Define the supported workspace constructor contract before adding a coverage requirement for that path.

## Atomic helpers

No direct registered calls to these four wrappers were found. Existing wait/wake tests use a separate atomic API. These cases check returned values and effects using ordinary in-memory atomics.

| ID | Test and assertion |
|---|---|
| PTU-10 | Load a known negative atomic value. Assert the exact value and no modification. |
| PTU-11 | Store a known replacement value. Assert a direct load sees it. |
| PTU-12 | Fetch-add a known increment. Assert the wrapper returns the old value and the atomic holds the expected sum. |
| PTU-13 | Compare-exchange with matching expected value. Assert success, the new atomic value, and the original expected value. |
| PTU-14 | Compare-exchange with mismatching expected value. Assert failure, unchanged atomic, and expected updated to the observed value. |

## Current-thread utilities and async

Use scripted calls to capture sleep chunks and deadlines without sleeping. Keep all async callback state alive until fixture-owned worker cleanup completes. Threading's cancellation-aware wrappers and PThread's start payload remain covered by their own inventories.

| ID | Test and assertion |
|---|---|
| PTU-15 | Obtain the current thread ID through the convenience wrapper and compare it with the platform-native ID on the same thread. |
| PTU-16 | Pass a negative relative sleep duration. Assert no native sleep call. |
| PTU-17 | Pass zero relative duration. Assert no native sleep call. |
| PTU-18 | Pass a small positive sleep duration. Assert one call with the same millisecond count. |
| PTU-19 | Pass a duration just above the largest finite native sleep interval. Assert the first chunk uses the finite limit and the second uses the remainder. |
| PTU-20 | Use a deadline equal to the scripted monotonic clock. Assert no native sleep. |
| PTU-21 | Use a future deadline and known monotonic reading. Assert the native interval is their difference. |
| PTU-22 | Call the current-thread yield helper. Assert one call to the primitive yield wrapper. |
| PTU-23 | Allocate the async callable payload, then fail native worker creation. Assert the create error is forwarded, the payload and its owned callable are released, and the promise is still pending. |
| PTU-24 | Allow an ordinary async callback to publish its result, then verify its callable payload is released exactly once after publication. The existing promise assertion observes the result only. |

The base async template currently ignores the detach result and uses a value-taking promise assignment in the trampoline. Verify instantiation for void promises separately from runtime tests. The cancellation-aware void overload delegates to this base template, and the registered tests use value promises. Specify detach-error ownership and the callback exception policy before adding tests that require either policy.

## Module review cross-reference

The [PThread build graph](../../mk/modules/PThread.mk) and module headers map to the following source and test-body reviews.

| Source family | Review evidence |
|---|---|
| Plain and recursive mutexes and nullable helpers | [Mutex lifecycles](pthread_mutex_lifecycle_followup.md), [mutex and condition synchronization](pthread_synchronization.md) |
| Condition ownership and native wrappers | [Condition follow-up](pthread_condition_followup.md) and [synchronization](pthread_synchronization.md) |
| Native threads, wait and wake, and current-thread helpers | [Thread primitives](pthread_thread_primitives.md), [platform wait and wake](compat_thread_wait.md), and this utility review |
| Read-write strategy, native rwlock wrappers, and thread-local storage | [Rwlock and buffer](pthread_rwlock_buffer.md), [native failure follow-up](pthread_rwlock_native_followup.md), and this workspace review |
| Lock tracking and atomic operations | [Lock tracker](pthread_lock_tracking_followup.md) and this atomic review |

No caller or build entry was found for [the standalone allocator template definitions](../../Modules/PThread/pthread_lock_tracking.tpp). Count checks for that file only if it is restored to the compiled surface. Higher-level queue, thread object, barrier, and task scheduler source is tracked with Threading. Native Windows compilation and test execution are pending.
