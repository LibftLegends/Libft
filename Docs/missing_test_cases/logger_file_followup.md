# Logger file configuration, write and rotation cases

[Logger files draft registrations](logger_file_drafts.md) are awaiting compilation and execution. The original audit follows.

The [file sink setup and write path](../../Modules/Logger/logger_log_set_file.cpp), [rotation configuration](../../Modules/Logger/logger_log_set_rotation.cpp), [rotation implementation](../../Modules/Logger/logger_log_rotate.cpp) and [actual Logger file tests](../../Test/Test/test_logger_file.cpp) establish the distinct cases. Existing bodies already exercise successful partial writes, one pre-append size rotation threshold, age, retention and rename-failure behavior. The original LOG-O3a remains the initial hard-write failure regression.

Use private regular files. Keep test status checks on the object API where it exposes the exact FT_ERR value. The free setup/rotation wrappers map non-success to -1. Use descriptor-scoped write hooks, an object-scoped allocator controller, the existing plain-mutex overrides and narrow test-build seams for native open, report-only close and metadata. Observe the actual native calls and exact allocations before normal cleanup. Cover the positive control with no injection.

| ID | Independent case | Expected outcome |
|---|---|---|
| LOG-FILE-01 | File sink null user data | Invoke the callback with valid text and null sink data. Require FT_ERR_INVALID_ARGUMENT and no write. |
| LOG-FILE-02 | File sink null message | Use a valid sink and null text. Require FT_ERR_INVALID_ARGUMENT and no write. |
| LOG-FILE-03 | File sink empty text | Use a valid sink with empty text. Require FT_ERR_SUCCESS and zero writes. |
| LOG-FILE-04 | File sink lock failure | Enable only the file sink's plain mutex, force acquisition failure and require FT_ERR_INTERNAL at the callback boundary with no write. |
| LOG-FILE-05 | File sink stopped write | Use the System_utils hook to report zero progress for nonempty text. Require FT_ERR_IO and confirm the attempted bytes. |
| LOG-FILE-06 | File sink hard error after progress | Use a short real prefix followed by an injected hard error. Verify exact remaining byte count, FT_ERR_IO for emission and preserved file prefix. |
| LOG-FILE-07 | File sink configuration object allocation fails | Allow native open and deny only the sink object's allocation. Require FT_ERR_NO_MEMORY at the instance API and one close of the opened descriptor. |
| LOG-FILE-08 | File sink configuration path allocation fails | Let sink object creation succeed, then deny the path-string backing allocation. Require descriptor and sink-object release and the untouched previous runtime. |
| LOG-FILE-09 | File sink configuration outer mutex fails | After open and path capture, deny the file sink's plain mutex wrapper allocation. Require exact error and complete close/cleanup. |
| LOG-FILE-10 | File sink configuration inner mutex fails | After open and path capture, permit the object wrapper and use the exact native plain-mutex failure hook. Require full ownership rollback and retry. |
| LOG-FILE-11 | File sink configuration registry insertion fails | Prepare the descriptor, path and mutex, then force only the registration object allocation to fail. Require these staged resources to be released and prior sinks still usable. |
| LOG-FILE-12 | Configured file sink append semantics | Start with an existing private file containing known bytes. Configure an instance, emit one short message and verify the original prefix remains and the new message is appended. |
| LOG-FILE-13 | Rotation query null maximum output | Pass null maximum-size output with valid retention and age outputs. Require FT_ERR_INVALID_ARGUMENT at the object API and preserve both valid outputs. |
| LOG-FILE-14 | Rotation query null retention output | Pass null retention output and verify the two remaining outputs are untouched. |
| LOG-FILE-15 | Rotation query null age output | Pass null age output and verify the two remaining outputs are untouched. |
| LOG-FILE-16 | Rotation query with no registered file | Keep a valid non-file sink only. Query with all outputs valid, require FT_ERR_NOT_FOUND and unchanged outputs. |
| LOG-FILE-17 | Rotation setter file mutex failure | Enable only one registered file sink's mutex and inject its lock error. Require the exact status and unchanged old settings. |
| LOG-FILE-18 | Rotation getter file mutex failure | Inject the file sink lock error before setting any output. Require exact status and unchanged seeded outputs. |
| LOG-FILE-19 | Rotation disabled by zero size and age | Use a nonempty regular file and both disabled thresholds. Verify no metadata lookup/rotation and unchanged active file identity after normal write. |
| LOG-FILE-20 | Rotation retention zero normalizes | With a size threshold reached and a valid regular file, set zero retention. Require a single retained archive and completed reopen. |
| LOG-FILE-21 | Rotation retention above allowed limit normalizes | Use the same bounded fixture with retention 1025. Require normalization to a single retained archive, without iterating 1025 synthetic file paths. |
| LOG-FILE-22 | Rotating writer metadata failure before write | Inject failure at the first metadata lookup. Require FT_ERR_INVALID_OPERATION, no output write, and retained descriptor ownership. |
| LOG-FILE-23 | Rotating writer metadata failure after a successful write | Use a file below the threshold so the writer checks metadata again after appending. Allow the first lookup and inject failure on the second. Require FT_ERR_INVALID_OPERATION and preserved bytes from the real successful write. |
| LOG-FILE-24 | Rotating file reopen failure | Allow rotation rename and real close, then inject failure solely at reopen. Verify that archive bytes remain readable, the invalid active descriptor is recorded and the initialized logger reports the synchronous sink error. The current rotating writer can leave descriptor -1 while returning its earlier successful write status. |

**LOG-FILE-S01.** The current `test_logger_rotate_fstat_failure_sets_errno` body sets errno and invokes the void rotation entry point without asserting the failure result or observing the metadata lookup. Give that body a native test-owned path and a targeted metadata seam, then assert the active descriptor and archive state stay unchanged when the lookup fails. The two status-returning rotating-writer cases above are separate entry-point outcomes.

**Count.** 24 cases, including five file-sink ownership/rollback cases (LOG-FILE-07–11) and 19 ordinary cases. One existing body needs strengthening.
