# ft_file operation and ownership follow-up

[CPP_class file operations draft registrations](cpp_class_file_operations_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class file lifecycle draft registrations](cpp_class_file_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [implementation](../../Modules/CPP_class/cpp_class_file.cpp), [existing owner inventory](file_owner.md), and direct [lifecycle](../../Test/Test/test_cpp_class_file_lifecycle.cpp) and [copy/move bodies](../../Test/Test/test_cpp_class_file_copy_move.cpp) were reconciled. The current abort matrix already invokes seek and formatted output on both inactive receiver states. Its mutex methods are separate. The large-position seek, self-move, ordinary descriptor transfer and copy cases also retain their existing evidence or IDs.

## Lifecycle and ownership

Use the native child abort harness with a real object for guard tests. For D cases initialize and destroy in the callback before invoking the target method. For owner failures observe the real descriptor and allocator state before fixture teardown.

| ID | Single call or condition | Required observation |
|---|---|---|
| CFL-01 | Enable thread safety on a default-constructed file. | Abort with the enable method diagnostic. |
| CFL-02 | Enable thread safety on a destroyed file. | Abort with the enable method diagnostic. |
| CFL-03 | Disable thread safety on a default-constructed file. | Abort with the disable method diagnostic. |
| CFL-04 | Disable thread safety on a destroyed file. | Abort with the disable method diagnostic. |
| CFL-05 | Query thread safety on a default-constructed file. | Abort with the query's lifecycle diagnostic. |
| CFL-06 | Query thread safety on a destroyed file. | Abort with the query's lifecycle diagnostic. |
| CFL-07 | Enable thread safety with an owned open descriptor and fail the outer mutex allocation. | Return and store no memory, one ordinary allocation attempt, no mutex published, and descriptor remains usable. |
| CFL-08 | Enable safety with the wrapper allocation allowed and `pt_recursive_mutex_fail_native_allocation_for_test` set. | Native flag consumed, no memory reported, wrapper released before fixture teardown, open file retained and enable retry succeeds. |
| CFL-09 | Enable already enabled safety on an initialized owner. | Same mutex identity, zero new allocations, and live descriptor retained. |
| CFL-10 | Disable safety twice, with the second call as the operation under test. | The second call succeeds without a release attempt and the file remains initialized and readable. |
| CFL-11 | Destroy with both mutex teardown and native close reporting distinct errors. | Teardown happens first, native close is still attempted, the first error is returned and stored, and the owner ends destroyed with cleared handles. Use controlled report-after-release callbacks for both resources. |
| CFL-12 | Destroy with successful mutex teardown but native close reporting failure. | Return and store the close error, with state D and cleared mutex and descriptor. Use a scoped close seam. |
| CFL-13 | Move from a live source into a default destination and reject the source's actual mutex acquisition. | Exact injected error, destination D, source retains its open descriptor and mutex, and the retry succeeds after restoring the hook. |
| CFL-14 | Move from a live source into an open destination and reject the source's mutex acquisition after destination cleanup. | Destination D with its old descriptor closed, source remains open and unchanged. Compare the old descriptor with native close evidence before creating any replacement handle. |
| CFL-15 | Move into an open destination whose close reports failure during cleanup. | Source is never acquired or transferred, destination is destroyed, cleanup failure is returned and stored, and source remains readable after restoring the hook. |
| FILE-OWN-11 | Public `close()` receives a failure report after the scoped native close fixture relinquishes the descriptor. | Exact error through the getter, descriptor invalidated, initialized receiver and no repeated close on destruction. This resolves the earlier provisional wrapper case. |

Use controlled report-after-release seams for mutex or descriptor teardown. Only use the recursive-mutex lock override during the targeted call. Keep held native close ownership semantics separate when the underlying operation may leave the descriptor open.

## Seek, formatting and operation-stage failures

| ID | Single call or failure | Required observation |
|---|---|---|
| CFO-01 | Seek on an initialized owner that has never been opened. | Return and store invalid handle. The native seek is not called. |
| CFO-02 | Script failure at the native seek boundary with a valid open owner and ordinary position. | Return and store the mapped error, record the descriptor and exact seek arguments, and keep the descriptor usable. |
| CFO-03 | Seek with an enabled owner while its first lock fails. | Return and store `FT_ERR_INVALID_STATE` as produced by this wrapper, no native call and unchanged file position. |
| CFO-04 | Format a short trusted string with one integer conversion through `ft_file::printf`. | Return full byte count, publish success, and read back exact bytes. |
| CFO-05 | Format an empty string on an open descriptor. | Return zero with success and no write call. |
| CFO-06 | Pass a null format to an initialized open owner. | Return zero with invalid argument and no writer call. |
| CFO-07 | Format valid text with no open descriptor. | Return zero with invalid handle. |
| CFO-08 | Format a short trusted string and fail the actual writer boundary. | Script `EIO` in the write hook, verify exact descriptor and attempted bytes, then assert minus one with stored I/O error. |
| CFO-09 | Format valid text while the enabled owner lock fails. | Return zero with invalid state and no formatting/write side effects. |
| CFO-10 | Reopen with a valid path while the enabled owner lock fails. | Return and store invalid state before native open. Existing descriptor remains usable, and the second path is not opened. |
| CFO-11 | Query the descriptor of an open enabled owner while its lock fails. | Return minus one with stored invalid state, then verify the same descriptor remains after restoring the hook. |
| CFO-12 | Read with a valid caller buffer on an enabled source while the lock fails. | Return minus one and invalid state, no byte changes, and unchanged cursor after restoring the hook. |
| CFO-13 | Write a valid nonempty span while the enabled owner lock fails. | Return minus one with invalid state and zero write hook calls. |
| CFO-14 | Close an enabled open owner while acquisition fails. | Store the actual injected lock code, keep the same descriptor, and make no native close call. |
| CFO-15 | Call `write_buffer(nullptr, 0)` on an open owner. | Success and zero bytes written. FILE-OWN-18 uses a nonnull buffer. |
| CFO-16 | Write an empty C string to an open owner. | Success, zero write calls and no file change. This public overload delegates zero length. |
| CFO-17 | Reopen successfully at the OS boundary, then report a close failure for the old descriptor during replacement. | Return and store the close error. Record cleanup of the newly opened descriptor, no installed descriptor and an initialized owner. Close both actual fixture handles within the controlled operation. |
| CFO-18 | Request four bytes from a file containing two bytes. | Return two, publish success and preserve the caller bytes beyond those two. Seed a prior diagnostic so the success reset is observable. |
| CFO-19 | Read after consuming the last byte of a nonempty file. | Return zero with success and leave the caller buffer untouched. FILE-OWN-12 observes EOF on an initially empty file. |
| CFO-20 | Seek relative to the current position in a small fixture file. | Verify success and the byte at the new position. The covered large-position test uses `SEEK_SET`. |
| CFO-21 | Seek back one byte from the end of a small fixture file. | Verify success and the exact last byte on read. |
| FILE-OWN-28 | Fail the source read only after destination setup succeeds in `copy_to_with_buffer`. | Read hook records the borrowed source descriptor and returns error. Verify the destination descriptor is closed, no result bytes were written, and the source remains available. Capture the helper's exact error before querying the descriptor. The persistent destination file may remain after the failed operation. |

For FILE-OWN-28 use a scoped read seam at the actual source read call, after the destination is open and its preflight has succeeded. A stale descriptor can stop at destination-preparation logic on some platforms, so it is not evidence that the source-read stage executed.

**38 new specifications**, including 16 lifecycle and 22 ordinary cases. Two former provisional FILE-OWN IDs are now specified. Existing grouped guard bodies can be split when implementing the inventory without counting their already asserted cases as new.
