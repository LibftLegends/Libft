# File copy and DataBuffer failure cases

[CPP_class data buffer ownership draft registrations](cpp_class_data_ownership_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class file stream copy draft registrations](cpp_class_stream_copy_drafts.md) are awaiting compilation and execution. The original audit follows.

## File copy between initialized owners

The current [file stream header](../../Modules/CPP_class/class_file_stream.hpp) declares three free functions. It has no `ft_file_stream` class or constructor, move, or destructor to audit. CPP-L19's class lifecycle premise is obsolete. The `ft_file` owners and path-opening wrappers already have separate lifecycle and open-failure scope. The tests below cover the actual [copy functions](../../Modules/CPP_class/cpp_class_file_stream.cpp) and use small temporary files, normally initialized `ft_file` owners, and the project's native binary-open flags. [Existing File tests](../../Test/Test/test_file_copy.cpp) cover native copy success and path failures. A direct-body search found no calls to the two copy helpers from a test.

| ID | Independent failure and expected assertions |
|---|---|
| CFC-01 | Reject the explicit small scratch allocation in `ft_file_stream_copy` with the CMA cap and record. Assert `-1`, exact requested size and allocation-limit reason, source position and destination bytes unchanged. Restore the cap and retry on the same owners. |
| CFC-02 | Pass size zero to the owning copy helper. Cap below `ft_file_default_buffer_size()` and assert the fresh failure record shows that nonzero default request, `-1`, and no endpoint I/O. Restore the cap before retry. |
| CFC-03 | Pass a null caller buffer with a nonzero capacity to `ft_file_stream_copy_into_buffer`. Expect `-1` before either file is touched. Use an initialized readable source and writable destination and confirm their starting positions are preserved. |
| CFC-04 | Pass a valid buffer pointer with zero capacity to the caller-buffer helper. Expect `-1`, unchanged caller byte, and unchanged file positions. |
| CFC-05 | With the source opened write-only and the destination open normally, call the caller-buffer helper using writable storage. Assert `-1`, the mapped invalid-handle error captured before other file calls, and no bytes written to the destination. The [System_utils fixture](../../Test/Test/test_system_utils_file_io.cpp) confirms the native wrong-access read route for this setup. |
| CFC-06 | Call the caller-buffer helper on a three-byte source. The write callback acknowledges one byte, then sets `errno = EIO` and returns `-1`. Assert copy returns `-1` after two hook calls requesting 3 and 2 bytes. The source has already read its chunk. Reset the callback, restore source position explicitly, and retry with native I/O. |
| CFC-07 | Repeat with an independent fixture that returns zero on the first write callback. Assert copy returns `-1` after exactly one call and leaves the owners available for cleanup. |

The copy helpers borrow already opened owners. They do not promise rollback of positions or stored bytes after a successful read or write. The fake write callback establishes control flow and call counts. It cannot prove bytes were stored. The [path-level copy follow-up](file_copy_public_failures.md) specifies the public status, partial progress and later source-read failure under the FS-O-04 successor cases. These helper cases add seven ordinary registrations. CPP-L19's obsolete class entry is removed from historical arithmetic.

## `DataBuffer` nested storage failures

[DataBuffer](../../Modules/CPP_class/cpp_class_data_buffer.cpp) stores records in an `ft_vector<uint8_t>` and optionally owns a separate recursive mutex. The [existing lifecycle checklist](cpp_data_buffer.md) already includes first actual owner-lock failures DB-L18/29. The cases below verify two distinct deeper stages. First fill a source with more bytes than a fresh nested vector's capacity using normal record operations, read an initial record to set a nonzero cursor, and snapshot the remaining records and diagnostic state before arming a hook.

| ID | Independent failure and expected assertions |
|---|---|
| CDB-01 | Copy I into U and fail the first ordinary CMA allocation after setup. Fresh nested vector initialization is allocation-free. The first request is the heap growth in `append`; verify the fresh backend-allocation record and exact attempt delta. Assert `FT_ERR_NO_MEMORY`, receiver D, nested vector destroyed, original source bytes and cursor, and successful retry. |
| CDB-02 | Copy I into D and fail the same nested allocation. Verify exact error and one attempt, receiver stays D, source preserved, no extra live slots after the failed operation and successful retry. |
| CDB-03 | Copy I into I with a different old payload using a heap buffer. Allocate both owners under the controller before injection. Fail the new nested vector allocation. Assert the destination's prior storage was released, its state is D and no new allocation survives. Assert the original source and cursor, then retry normally. |
| CDB-04 | Move I into U while only the source nested vector has thread safety enabled. Set the global recursive lock override. The two outer lock helpers bypass null pointers. The source vector's actual lock returns the injected error after destination vector initialization. Assert exact error, receiver and nested vector state D, unchanged source payload, cursor, buffer identity and nested mutex. Clear the override and retry. |
| CDB-05 | Move I into I with distinct heap payloads and the same nested-only source lock setup. Inject the nested vector lock failure after the destination's previous storage is destroyed. Verify the old allocation was released, receiver D, source unchanged, and retry works. |

In CDB-01–03 the expected ordinary allocation size is the greater of the source byte count and twice the fresh receiver vector capacity. `uint8_t` elements need no nested allocation. In CDB-04/05, enable thread safety on `source._buffer` through test-build access. Restore the lock override before querying or destroying either object. These cases overlap neither DB-L18/29's outer lock failures nor record-write allocation failures.

The two owner-lock positions cannot both acquire a mutex in a normal copy or move: an initialized receiver is destroyed before those locks, and destroy clears its owner mutex. U and D receivers already lack one. Treat DB-L19/30's second actual acquisition premise as unsupported for valid receiver state. The cleanup-error branch remains unresolved. It should not be exercised by deliberately destroying a locked native mutex. A separate static concern is that the copy code ignores diagnostic failures from the source vector's `begin` and `size` queries before calling `append`. The [DataBuffer ownership follow-up](cpp_data_buffer_ownership_recovery.md) specifies the deferred source-read and cleanup cases independently and replaces the residual CPP-L24 row.

This adds five lifecycle cases alongside the seven ordinary file-copy cases. Excluding the obsolete CPP-L19 entry gives **+11 overall and +4 lifecycle**. No production code, tests, or builds were changed or executed.
