# Compatebility file metadata and permissions

[Metadata, mutation and rollback results](compat_file_ops_batch.md) are recorded separately from this audit.

This review adds **18 ordinary MISSING cases** and **two existing-body corrections**. No historical MISSING rows are retired.

The [native file-operation adapters](../../Modules/Compatebility/Compatebility_file_ops.cpp) were matched to the [direct file-operation tests](../../Test/Test/test_compatebility_file_ops.cpp), [file type tests](../../Test/Test/test_file_get_type.cpp), [metadata comparison tests](../../Test/Test/test_file_hash_metadata.cpp), and the [File metadata adapter](../../Modules/File/file_metadata.cpp). Use ordinary fixture files or narrowly scoped native-call shims. Seed output before calling the adapter. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Type and detailed metadata

The public type body verifies regular, directory, and missing results. The metadata comparison tests verify changes in size, type, presence, and permissions through two distinct metadata reads. The cases below exercise failure sites and return channels those bodies do not reach or observe.

| ID | Test and assertion |
|---|---|
| CFMETA-01 | Pass null type output directly to the type adapter. Assert invalid argument in both status channels and no lookup. |
| CFMETA-02 | Fail the native type lookup with a known non-missing error. Assert that error in both status channels and reset the type output to unknown. |
| CFMETA-03 | Report a Windows directory reparse point through the native attribute shim. Assert the type adapter returns symlink. The existing reparse-point test uses directory enumeration, a different path. |
| CFMETA-04 | Return a POSIX native mode that is neither regular, directory, nor symlink. Assert the type adapter returns success with unknown type. |
| CFMETA-05 | On Windows, succeed in classifying an ordinary regular file, then fail the native details query with nonzero errno. Assert the type is retained, the outer result is success, and the details error is exact. |
| CFMETA-06 | On Windows, classify a file and fail the details query with zero errno. Assert the details status is invalid argument. |
| CFMETA-07 | On POSIX, fail the initial metadata lookup with a known non-missing error. Assert that error reaches the caller and the follow-up detail operation does not run. |
| CFMETA-08 | On POSIX, report a symbolic link and succeed in querying its target. Assert the type still identifies a link and the size and permission fields describe the target. |
| CFMETA-09 | On POSIX, report a symbolic link and fail the target lookup. Assert a successful outer result, retained link type, and mapped details error. |
| CFMETA-10 | Return a known success from the combined size/time query. Assert exact size and mtime and verify both result fields came from one native call. |
| CFMETA-11 | Return nonzero errno on combined size/time query failure for an ordinary accessible fixture path. Assert both values are reset and both status channels match the error. Use an error distinct from the missing path in CMF-16. |

CFMETA-08 and CFMETA-09 can use a scoped lookup shim instead of requiring symlink privileges. Keep the existing size-query guards with the [memory and file-size audit](compat_memory_and_file_size.md). Review whether the metadata adapter should clear stale details on a missing-path result. The public comparator initializes its two metadata objects and checks missing and unknown states before reading the details. Windows still uses `_stat` for several path-based sizes. Confirm the selected CRT's field width when implementing the large-file checks.

## Permission changes

The current tests exercise success with owner read and write settings through the metadata comparison and verify get-permissions failures for invalid arguments and a missing path. The setter has independent validation and native failure paths. These cases should assert that the native setter was or was not invoked as expected.

| ID | Test and assertion |
|---|---|
| CFMETA-12 | Pass an invalid owner value with valid group and other values. Assert invalid argument before the native setter. |
| CFMETA-13 | Pass an invalid group value with valid owner and other values. Assert invalid argument before the native setter. |
| CFMETA-14 | Pass an invalid other value with valid owner and group values. Assert invalid argument before the native setter. |
| CFMETA-15 | Give Windows read permission only in one group and write only in another. Assert the native mode has both CRT read and write bits. |
| CFMETA-16 | Give POSIX distinct owner, group, and other settings. Assert the exact native mode with the three fields in their proper positions. |
| CFMETA-17 | On Windows, fail the native permission setter with zero errno after it receives a valid mode. Assert invalid argument in both status channels. |
| CFMETA-18 | Fail the native permission setter with a known nonzero permission error. Assert that mapping in both status channels. |

**CFMETA-S01** adds expected permission bits to the current direct get-permissions success body. Use the independent native setting or query as the expected mode and verify file type bits separately. **CFMETA-S02** seeds get-permissions output before the existing missing-path call and asserts it remains unchanged on error. Keep File wrapper coverage with the [File public API review](file_public_api_remaining.md).

## Module review cross-reference

The compile source list and conditionals are in the [module build graph](../../mk/modules/Compatebility.mk). The source and test-body review for the compiled families is recorded in these companion inventories.

| Source families | Review evidence |
|---|---|
| File descriptors, directories, paths, metadata, mutations and watch | [Descriptor I/O](compat_file_io.md), [directories](compat_directory.md), [canonicalization](compat_path_canonicalization.md), [path follow-up](compat_path_followup.md), this metadata review, [mutations and sync](compat_file_mutations.md), [watch](compat_file_watch.md), [terminal write adapter](compat_terminal_io.md) |
| CMA platform, mapped I/O, and cross-process mapping | [Memory and size](compat_memory_and_file_size.md), [mapped storage](compat_mapped_storage_io.md), [cross-process](compat_cross_process.md) |
| System, time, services and diagnostics | [System queries](compat_system_queries.md), [environment](compat_environment_shims.md), [time and service](compat_time_and_service.md), [stack and syslog](compat_diagnostics.md) |
| Entropy, thread waits, sockets and terminal modes | [Entropy](compat_entropy.md), [thread waits](compat_thread_wait.md), [socket adapters](compat_socket_adapters.md), [terminal modes](compat_terminal_io.md) |
| Platform audio, controls, and rendering | [Sound devices](compat_sound_devices.md), [native controls](compat_controls.md), [native render windows](compat_render_windows.md) |

The [SQLite support header](../../Modules/Compatebility/sqlite_support.hpp) selects availability through a supplied build define or header detection. Both dependency states need build verification in the modules using SQLite. The header has no runtime operation to register here. Module-level source and test-body review is recorded with unresolved contracts and platform fixtures still open for implementation and verification.
