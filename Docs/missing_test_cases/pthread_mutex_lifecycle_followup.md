# PThread mutex lifecycle follow-up

[PThread mutex utilities draft registrations](pthread_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

**Implementation update (2026-12-10):** PML-01–PML-12 and the destroyed recursive `unlock_state(false)` case PML-13 have individual registrations in [`test_pthread_mutex_lifecycle_followup.cpp`](../../Test/Test/test_pthread_mutex_lifecycle_followup.cpp), and all passed the native Windows full suite (**7,918/7,918**). Other cases in this follow-up remain open; see the [implementation batch log](lifecycle_implementation_batch_2026-12.md).

This review adds **20 MISSING cases** (14 lifecycle, 6 ordinary), **three existing-body corrections**, and a split of an existing grouped registration with no missing-case delta. No historical MISSING rows are retired.

The [plain mutex](../../Modules/PThread/pthread_mutex.cpp), [recursive mutex](../../Modules/PThread/pthread_recursive_mutex.cpp), and [nullable helpers](../../Modules/PThread/pthread_internal.hpp) were matched to the [plain lifecycle](../../Test/Test/test_pthread_mutex_lifecycle.cpp), [recursive lifecycle](../../Test/Test/test_pthread_recursive_mutex_lifecycle.cpp), and [allocation-failure](../../Test/Test/test_pthread_mutex_allocation_failure.cpp) bodies. Keep the existing PS-M and PS-R helper behavior cases in the [PThread synchronization ledger](pthread_synchronization.md).

## Lifecycle guards and destructor cleanup

Each abort case uses one operation in the expected-abort callback, with fixture setup verified outside it. Use a valid thread ID and ordinary output arguments. The method under test should be the only source of the expected lifecycle abort. For cleanup cases, take a pointer-specific allocation or release observation after successful initialization and compare it after scope exit. Never use a locked fixture for ordinary destructor cleanup.

| ID | Test and assertion |
|---|---|
| PML-01 | Call plain mutex `unlock()` on a default-constructed object and assert lifecycle abort. |
| PML-02 | Call plain mutex `try_lock()` on a default-constructed object and assert lifecycle abort. |
| PML-03 | Call plain mutex `lockState()` on a default-constructed object and assert lifecycle abort. |
| PML-04 | Call plain mutex `lock_state(&acquired)` on a default-constructed object and assert lifecycle abort. |
| PML-05 | Call plain mutex `unlock_state(false)` on a default-constructed object and assert lifecycle abort before the false-flag early return. |
| PML-06 | Query plain mutex ownership for the current thread on a default-constructed object and assert lifecycle abort. |
| PML-07 | Call recursive mutex `unlock()` on a default-constructed object and assert lifecycle abort. |
| PML-08 | Call recursive mutex `try_lock()` with the current thread ID on a default-constructed object and assert lifecycle abort. |
| PML-09 | Call recursive mutex `lockState()` on a default-constructed object and assert lifecycle abort. |
| PML-10 | Call recursive mutex `lock_state(&acquired)` on a default-constructed object and assert lifecycle abort. |
| PML-11 | Call recursive mutex `unlock_state(false)` on a default-constructed object and assert lifecycle abort before the false-flag early return. |
| PML-12 | Query recursive mutex ownership for the current thread on a default-constructed object and assert lifecycle abort. |
| PML-13 | Successfully initialize and destroy a recursive mutex, then call `unlock_state(false)` and assert lifecycle abort. The destroyed helper body currently exercises only `lock_state`. |
| PML-S03 | **Strengthen existing.** Independently verify the initialized, unlocked plain mutex releases native storage at scope exit. The current destructor body asserts only normal return. |
| PML-14 | Let an initialized unlocked recursive mutex go out of scope without an explicit destroy. Assert the native storage from its `std::malloc` path is freed exactly once using a scoped storage observer. |

The current grouped plain-mutex destroyed test invokes seven operations with individually asserted abort outcomes. Split that body into one registration per method during lifecycle implementation. Those seven covered outcomes, the current lock-uninitialized bodies, and the existing recursive destroyed-state bodies remain covered.

Destroying either mutex while it is owned returns busy, and both destructors discard that status. Clarify the expected policy for busy object destruction and resource ownership before adding regression coverage for that case.

## Optional state and nullable helpers

| ID | Test and assertion |
|---|---|
| PML-15 | On an initialized plain mutex, call `lock_state(nullptr)`; assert acquisition still succeeds and release the lock explicitly. |
| PML-16 | On an initialized recursive mutex, call `lock_state(nullptr)`; assert acquisition still succeeds and release the lock explicitly. |
| PML-17 | Call the plain nullable lock helper with null and assert success. |
| PML-18 | Call the plain nullable unlock helper with null and assert success. |
| PML-19 | Call the recursive nullable lock helper with null and assert success. |
| PML-20 | Call the recursive nullable unlock helper with null and assert success. |

Owners frequently call the nullable helpers, but their tests typically assert a higher-level result without proving which helper was reached. Direct guards should use only the one named helper in each body.

## Allocation failure evidence

**PML-S01** and **PML-S02** apply to the existing plain and recursive allocation-failure bodies. Their one-shot switches are consumed at the intended branch and bypass the allocation expression. Keep the exact destroyed-state, null-storage, and retry assertions. If adding a scoped allocator fixture, drive the actual nothrow allocation for the plain mutex and the actual `std::malloc` for the recursive mutex, and assert only the selected allocation failed. A general CMA cap cannot prove that the recursive allocation took the intended path. These are storage allocation failures before constructing the native mutex. Construction errors and the lock override that returns before native lock are separate evidence boundaries.
