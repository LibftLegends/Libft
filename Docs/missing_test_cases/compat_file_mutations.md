# Compatebility file mutations and sync

[Metadata, mutation and rollback results](compat_file_ops_batch.md) are recorded separately from this audit.

This review adds **20 ordinary MISSING cases** and no historical MISSING retirements. The [native adapters](../../Modules/Compatebility/Compatebility_file_ops.cpp) were matched to the [direct file-operation tests](../../Test/Test/test_compatebility_file_ops.cpp), [File move tests](../../Test/Test/test_file_utils.cpp), [atomic replacement audit](file_atomic_replace.md), and [safe replacement tests](../../Test/Test/test_file_replace_safe.cpp).

Use ordinary fixture files, scoped native or standard-library call shims, and exact operation counters. Failed writes and moves should be distinguished from allocation or path errors that stop the operation earlier. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Mutation setup and native rename

| ID | Test and assertion |
|---|---|
| CFM-01 | On Windows, fail path translation allocation for delete after supplying a valid path. Assert no-memory in both status channels and no native attribute or delete call. |
| CFM-02 | Let the Windows attribute query succeed but fail native deletion of a fixture file with a known error. Assert the error is preserved across freeing the translated path and both status channels agree. |
| CFM-03 | Let Windows move allocate one translated path, then fail allocating the destination translation. Assert the first allocation is released and no native rename runs. |
| CFM-04 | Let Windows copy allocate one translated path, then fail allocating the destination translation. Assert ownership is released and no native attribute lookup or copy runs. |
| CFM-05 | On Windows, fail path translation during directory creation. Assert no-memory and no call to native directory creation. |
| CFM-06 | Return a sharing violation followed by a successful Windows atomic move. Assert there is one delay, the same native operation is retried, and copy fallback is absent. |
| CFM-07 | Exhaust the Windows atomic move retry budget with lock violations. Assert the exact attempt and inter-attempt delay counts and the final mapped error. |
| CFM-08 | Fail Windows atomic move immediately with a nonretryable error for an ordinary regular destination. Assert no delays or copy fallback and consistent status after both translated paths are released. |
| CFM-09 | Inject a native cross-device error in the actual atomic rename call. Assert invalid operation and no copy or unlink. The existing public test injects before native rename. |
| CFM-10 | Return a native error removing an ordinary fixture directory that is nonempty. Assert the adapter reports I/O failure and the directory and its child still exist. |

The Windows [mutation tests](../../Test/Test/test_cmp_file_mutation_contracts.cpp)
use a simulated monotonic clock. CFM-07 checks the 10-second budget with
instantaneous native calls and exact sleeps. This yields 85 attempts and
85 sleeps, including a final 17 ms wait. The nine `test_cmp_mutation_move_`
cases also check access denial, recovery after nine seconds, a slow native
call just before, at and past the deadline, scheduler oversleep, completion
of an in-flight call, and directory and read-only destinations. A real
move can make fewer attempts because calls and sleeps consume elapsed time.

CFM-06 through CFM-08 supply native adapter designs for the MoveFileExA portions of FAR-24 through FAR-26. The older public transaction cases additionally ask whether the staged sibling is removed and the prior target bytes survive. Keep those wrapper assertions with the File inventory and avoid a second native adapter registration.

## Cross-device move fallback

The existing public move body has a success case under a forced cross-device result, with payload readback. It does not test a failed copy or a failed source removal after copying.

| ID | Test and assertion |
|---|---|
| CFM-11 | On POSIX, reach fallback after simulated cross-device rename. Make the destination-type check fail with a known error. Assert that result is returned and no copy or unlink runs. |
| CFM-12 | On POSIX, reach fallback with a valid regular destination, then report a known error from the copy operation. Assert the mapped error in both the return value and output. This requires correcting the current return path, which writes the mapped error to the output and returns internal error. |
| CFM-13 | On Windows, reach fallback and fail its native copy. Assert the copy error is returned in both status channels and source deletion is not attempted. |
| CFM-14 | Reach fallback with no existing destination, let the copy succeed, then fail deleting the source. Assert the mapped source-delete error and one attempt to remove the newly created destination. |
| CFM-15 | Make the POSIX fallback throw `std::bad_alloc` at a scoped library call after selecting the copy route. Assert no-memory in both status channels and no source unlink. |

The fallback can overwrite an existing destination before source removal has succeeded. If removal fails, rollback removes the destination copy rather than restoring the prior destination. Confirm the replacement guarantee for ordinary non-atomic move before specifying the prior-target preservation test.

## Native file and directory sync

Existing public safe-write tests force status at the adapter entry. The cases below call through to the intended native operation with the entry overrides cleared.

| ID | Test and assertion |
|---|---|
| CFM-16 | On Windows, give the file-sync adapter an untracked descriptor. Assert invalid handle in both status channels and no flush call. |
| CFM-17 | On Windows, supply a valid tracked handle and fail native flush with a known error. Assert the exact mapping and that file-sync does not take ownership of the handle. |
| CFM-18 | On POSIX, fail `fsync` on an open fixture file. Assert the exact mapped error and that the caller still owns the file descriptor. |
| CFM-19 | On POSIX, open the parent directory and then fail its `fsync`. Assert the sync error survives descriptor cleanup and exactly one close is attempted. |
| CFM-20 | On POSIX, successfully sync the parent directory, then fail directory descriptor close. Assert that the close error reaches both status channels and success is never reported. |

CFM-17 covers the low-level flush mapping required by FAR-19. Its separate transaction assertion is that a staged file's actual native flush failure preserves the old target. Native Windows directory sync is a no-op after its test hook, so it cannot cover that POSIX operation.
