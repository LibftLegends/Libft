# Geometry lock helper case list

[Geometry lock tracker draft registrations](geometry_tracker_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source review](geometry_lock_tracker_followup.md) distinguishes the exported tracker from the active inline helper. The rows below are the canonical test count. Use initialized, uncontended recursive mutexes. Check ownership or lock state before and after each scheduled unlock, since a second same-thread recursive acquisition could otherwise pass while ownership leaked.

| ID | Independent test |
|---|---|
| GPL-07 | Tracker with an identical object address and mutex in both positions succeeds and acquires that mutex once. |
| GPL-08a | Tracker succeeds with two distinct objects supplied in ascending address order. Observe ownership of both mutexes and release both. |
| GPL-08b | Tracker succeeds with the same two object positions supplied in descending address order. |
| GPL-09 | In a dedicated child with no prior tracker call, initialize and warm the two recursive mutexes, then arm the thread-local native `pt_mutex` allocation failure. Call the distinct-object tracker path and require `FT_ERR_NO_MEMORY`, hook consumption, and released ownership of the first recursive mutex. The child's cached tracker initialization result is confined to that process. |
| GPL-10 | Inject `std::bad_alloc` inside the guarded wait-record insertion after the tracker mutex is acquired. Require `FT_ERR_NO_MEMORY` and verify release of the first recursive mutex. Clear the one-shot stage hook and require a successful tracker call, which also verifies availability of the tracker mutex. Use a scoped test-build seam or prove the exact allocator request inside `push_back`. |
| GPL-11 | Pass two null mutex pointers to the active helper. Require success and safe paired release. |
| GPL-12a | Pass a null lower and a nonnull upper to the active helper. Require normalization and ownership of the nonnull mutex until paired release. |
| GPL-12b | Pass a nonnull lower and a null upper to the active helper. Require ownership of the nonnull mutex until paired release. |
| GPL-13 | Pass one nonnull mutex in both positions to the active helper. Require one acquisition and complete release. |
| GPL-14a | Pass two distinct mutexes with their pointers already in ascending order to the active helper. Require both acquired and released. |
| GPL-14b | Pass two distinct mutexes in descending order. Require normalization to ascending order and acquisition and release of both. |
| GPL-15 | Pass one nonnull mutex in both positions to the active helper with the recursive lock error override active. Require the exact injected error and unchanged ownership after the hook is cleared. |

Use the [Errno child-process fixture](errno_diagnostic_cases.md) as the process boundary for GPL-09 and give it an explicit ordinary child completion result. GPL-10 requires stage evidence because a cap applied outside the call could instead fail the tracker initialization or unrelated lock bookkeeping. No real contention or retry-exhaustion fixture is required by these cases. The tracker computes a cycle flag that it currently ignores. Its unused cycle handling needs an intended behavior before a meaningful regression can be specified.

**Count.** 12 ordinary cases. GPL-08, GPL-12 and GPL-14 are family labels in the original review. GPL-09 and GPL-10 have independent, scoped fixture requirements.
