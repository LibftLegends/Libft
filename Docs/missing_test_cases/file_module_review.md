# File module review

[Verified resolution cases and File reconciliation](file_resolution_batch.md) are recorded separately from this audit.

[Verified File cases and current results](file_implementation_batch.md) are recorded separately from this audit.

The [build manifest](../../mk/modules/File.mk) lists 22 compiled sources and three public headers. The two remaining File headers supply internal declarations and event types. This pass adds seven temporary-file cases, including two lifecycle cases. The [File Watch worker review](file_watch_worker_failures.md) and [wrapper residuals](file_wrapper_residuals.md) add 12 more cases.

## Temporary-file creation and ownership

Use an ordinary private fixture directory and the existing thread-local entropy callback. Observe open, close and delete at their compatibility boundaries where the result depends on ownership. Clear the callback before assertions or unrelated file operations.

| ID | Independent fixture and required outcome |
|---|---|
| FMR-01 | Make the entropy callback fail before opening a secure-temp candidate. Verify one three-byte entropy request, exact returned error, untouched path and descriptor output sentinels, and no open or created file. |
| FMR-02 | Make the entropy callback fail during atomic sibling-name construction with an existing valid target. Require the exact error, unchanged target bytes, and no staging descriptor or writer invocation. This checks propagation through the separate atomic API. |
| FMR-03 | Use the secure-temp collision fixture with a single repeated suffix and a preexisting file of that name. Require 64 attempts, `FT_ERR_ALREADY_EXISTS`, preserved path and descriptor sentinels, and unchanged colliding contents. FAR-12b checks the independent atomic-sibling retry loop. |
| FMR-04 | Pass an empty directory string to the secure-temp API. Observe that it selects the default temp-directory provider, then creates a usable file in the fixture-provided temporary directory. Verify descriptor and path refer to that file, then close and remove it. The current default-directory test passes a null pointer. |
| FMR-05 | Deny the output string lock after the secure candidate has been opened successfully. Record that exact candidate descriptor and verify the function returns the lock error, closes the candidate, deletes its pathname and never publishes the descriptor. Use a scoped per-mutex injection and verify cleanup independently of any status bookkeeping in the output string. |
| FMR-L01 | Pass a fresh output string and valid descriptor output to secure-temp creation. Require successful adoption of an initialized path, a live descriptor for that file, and normal caller cleanup. The existing successful bodies preinitialize the output. |
| FMR-L02 | Pass a previously destroyed output string and a valid descriptor output. Require initialized output and the same ownership transfer guarantees. This checks the destroyed-to-initialized transition separately. |

FAPI-S03 can assert `FT_ERR_IO` for the isolated absent-parent fixture after observing the native exclusive-open failure. The [compatibility mapping](../../Modules/Compatebility/Compatebility_file_ops.cpp) maps the missing-file and missing-path statuses to that value. Keep the unattempted or failing temp-directory provider branch of FAPI-P02 separate. This refines the existing missing-directory test and adds no new registration.

## Module review cross-reference

| Build source or header | Reviewed behavior |
|---|---|
| `file_opendir.cpp`, `file_check_directory.cpp`, `file_mkdir.cpp`, `file_list_directory.cpp`, `file_recursive.cpp` | [Directory traversal and failures](file_directory_followup.md), [public wrappers](file_public_api_remaining.md), [directory residuals](file_wrapper_residuals.md) |
| `file_copy.cpp`, `file_move.cpp`, `file_exists.cpp`, `file_delete.cpp` | [Public copy and failure fixtures](file_copy_public_failures.md), [public API review](file_public_api_remaining.md), [wrapper residuals](file_wrapper_residuals.md) |
| `file_path_join.cpp`, `file_path_relative.cpp`, `file_path_normalize.cpp`, `file_path_parts.cpp` | [Path behavior](file_stdio_path_helpers.md), [ownership and canonicalization](filesystem_canonicalization_ownership.md), [path follow-up](file_path_followup.md) |
| `file_fopen.cpp`, `file_fclose.cpp`, `file_fgets.cpp`, `file_read_write.cpp` | [Stdio and descriptor failures](file_stdio_failure_followup.md), [atomic stream wrappers](file_atomic_followup.md) |
| `file_hash.cpp`, `file_metadata.cpp`, `file_status.cpp` | [Metadata and output assertions](file_public_api_remaining.md), [residual review](file_wrapper_residuals.md) |
| `file_security.cpp` | [Path validation ownership](filesystem_canonicalization_ownership.md), [atomic replacement](file_atomic_replace.md), [atomic follow-up](file_atomic_followup.md), [temporary-file ownership](#temporary-file-creation-and-ownership) |
| `file_watch.cpp`, `file_watch.hpp`, `file_watch_event.hpp` | [Watcher lifecycle inventory](file_watch_owner.md), [worker failures and dispatch](file_watch_worker_failures.md), [native fixture review](file_watch_followup.md) |
| `open_dir.hpp`, `file_utils.hpp`, `file_internal.hpp` | [Public wrapper and declaration mapping](file_public_api_remaining.md), [internal staging helpers](file_atomic_replace.md), [copy scratch-buffer path](file_copy_public_failures.md), [directory traversal](file_directory_followup.md) |

Platform-level failure injection stays with Compatebility, and `ft_file` lifecycle is under CPP_class. Remaining File questions include symlink filter semantics, active watch copy or move, temporary cleanup failure policy, and native watcher startup/read propagation. Source fixes, test implementation and native Windows verification remain pending.
