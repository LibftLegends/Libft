# Filesystem walk, temporary path, and atomic wrapper follow-up

[Verified Filesystem cases and current results](filesystem_implementation_batch.md) are recorded separately from this audit.

## Scope and ownership

The [precise failure follow-up](filesystem_walk_temp_failure_cases.md) resolves the earlier provisional FSAPI-P02 and FSAPI-M08 and adds public cleanup and output-adoption cases.

This source/body audit covers `filesystem_walk.cpp`, `filesystem_temp.cpp`, and `filesystem_atomic_write.cpp`, using direct `FT_TEST` bodies in `test_filesystem.cpp` and `test_filesystem_temp.cpp`. The existing scenario owners remain authoritative: walk and temp IDs are in [`filesystem_api_coverage.md`](filesystem_api_coverage.md), and atomic replacement/wrapper IDs are in [`file_atomic_replace.md`](file_atomic_replace.md). This document adds no IDs and does not add counts for aliases in the File module or historical grouped ledgers. No tests or builds were run.

## Walk: exact evidence and residual cases

`test_filesystem_walk_recursive_visits_children` creates a root, a child directory, and a file in that child. It asserts that a file and directory were observed, but does not assert the exact paths, count, or pairing of each path with its type. This is the existing strengthening target **FSAPI-S01**; strengthen that body rather than registering another test.

`test_filesystem_walk_recursive_propagates_callback_error` has exactly one root-level file. It establishes propagation of `FT_ERR_TERMINATED` and one callback invocation, but does not prove sibling short-circuiting or propagation from recursive depth. Keep those as separate existing IDs:

| Existing ID | Runnable case/assertion | Exact source behavior |
|---|---|---|
| FSAPI-M05 | Null `root_path` returns `FT_ERR_INVALID_POINTER` before opening a stream; assert callback count remains zero. | Public preflight in `filesystem_walk_recursive`. The existing null case covers only callback. |
| FSAPI-M06 | Existing regular file supplied as the root returns `FT_ERR_FILE_OPEN_FAILED`; assert zero callbacks. | `file_opendir` failure maps to the wrapper's open-failed result. Existing open-failure coverage uses a missing root. |
| FSAPI-M07 | Use root/child/file; have the callback return a distinctive error only for the nested file; assert that exact error. | `filesystem_walk_entries` passes recursive errors back through each parent's `error_code`, then each opened stream is closed before return. |
| FSAPI-M10 | Use at least two direct children and return a distinctive error on the first callback; assert exactly one callback. | The entry loop returns immediately on callback error. This avoids depending on native enumeration order. |

Null callback (`FSAPI-C08`), missing root (`FSAPI-C07`), first-level callback propagation (`FSAPI-C06`), and the basic nested traversal (`FSAPI-C05`) are already directly asserted; they are not new test cases. The root-null and regular-file-root rows are separate from the missing-root case because they exercise distinct preflight/native setup paths.

### Walk ownership and failure path

The function acquires `file_dir *stream` first. It then obtains an owned `ft_string *prefix` using `file_path_join(root_path, "")`. On success, `filesystem_walk_entries` owns only its stack `child_path`; each directory entry's joined path is passed to the callback and, when marked as a directory, recursively opened. The recursive invocation closes its own stream before returning; the parent closes its stream after `filesystem_walk_entries` returns, including callback and child-walk failures. The heap prefix is deleted after enumeration. If prefix construction returns null, the initialized result remains `FT_ERR_INVALID_STATE`, and the already-open stream is still closed. There is no deterministic post-open allocation-failure seam established here; do not turn this into an ordinary allocation-failure test without proving the allocator ordinal and expected error. This is the existing **FSAPI-P02** provisional boundary in the coverage map.

## Temporary path: exact evidence and residual cases

`test_filesystem_temp_path_uses_prefix_and_extension` checks a successful custom prefix indirectly through its setup and checks `.tmp` extension, but it does not assert the exact basename prefix. Parallel uniqueness (**FSAPI-C02**), prefix/output aliasing (**FSAPI-C03**), and null output (**FSAPI-C04**) have dedicated assertions in existing bodies.

| Existing ID | Runnable case/assertion | Exact source behavior |
|---|---|---|
| FSAPI-M01 | Pass null prefix; assert basename starts with `libft_`. | Null prefix selects the default prefix. |
| FSAPI-M02 | Pass an empty prefix; assert basename starts with `libft_`. | Non-null empty prefix takes the same documented default branch. |
| FSAPI-M03 | Pass null extension; assert the generated basename has no extension suffix. | Null extension skips suffix handling. |
| FSAPI-M04 | Pass empty extension; assert the generated basename has no extension suffix. | Non-null empty extension skips suffix handling. |
| FSAPI-M08 | Native temporary-directory discovery failure returns its exact error and leaves a pre-populated output unchanged. | `cmp_get_temp_directory` is the failure seam; no deterministic portable hook/fixture was found, so this stays provisional. |

The temp path builder owns the prefix/suffix `ft_string name`, obtains `native_directory` from `cmp_get_temp_directory`, constructs a heap path, then frees `native_directory` before checking `path`. If joining fails, it reports `FT_ERR_INVALID_STATE` and leaves output untouched. On success it normalizes portable slashes, moves the heap path into caller output, and deletes the heap object. The move result is returned. The suffix uses a process-wide atomic counter and fixed startup timestamp; uniqueness is already tested concurrently, so do not create a duplicate uniqueness case.

## Atomic write wrapper: exact evidence and residual cases

`filesystem_atomic_write` is a one-line public wrapper around `file_replace_contents(path, data, size, FT_FALSE)`. The existing Filesystem tests establish creation with bytes (**`test_filesystem_atomic_write_creates_target_contents`**), empty payload (**`test_filesystem_atomic_write_accepts_empty_payload`**), concurrent complete writes, null data with positive size, and a missing-parent non-success. Those bodies do not establish replacement by a shorter payload or exact missing-parent status. The atomic checklist remains the sole owner of these cases:

| Existing ID | Disposition | Runnable assertion / correction |
|---|---|---|
| FAR-01 | MISSING | Through `filesystem_atomic_write`, replace an existing longer target with shorter bytes; assert exact new contents and length. |
| FAR-05 | MISSING | Call `filesystem_atomic_write(nullptr, valid_data, size)` and assert the wrapper's exact invalid-pointer result. |
| FAR-06a | MISSING | Call `filesystem_atomic_write("", valid_data, size)` and assert `FT_ERR_INVALID_PATH`. |
| FAR-11 | STRENGTHEN existing body | Change `test_filesystem_atomic_write_reports_open_failure_for_missing_parent` from “not already exists” to exact `FT_ERR_IO` for the tested missing parent. This is native temp-open failure; no staged temp exists to clean up. |
| FAR-18a | MISSING | Install the file-sync failure hook, call the Filesystem wrapper on a valid target, and assert success plus new bytes. This checks that the `FT_FALSE` wrapper does not request sync. |
| FAR-22 | STRENGTHEN existing body | Extend the existing shared replacement-failure test with direct `filesystem_atomic_write` assertions against a directory destination, retaining the directory and confirming no staged sibling remains. Keep this in the existing behavior body, not a duplicate shared native-rename case. |

The wrapper itself acquires no resources. Temporary-path creation, staged descriptor ownership, closing, replacement, and rollback belong to the shared File implementation; refer to FAR rows for those paths. The current successful creation test does not assert replacement, and the concurrency test is not evidence for the deterministic shrink-replacement assertion. FAR-18a is distinct from FAR-18 because the public wrapper is part of the behavior being checked; it remains a separate ledger row, not a second shared implementation failure site.

## Cross-ledger count reconciliation

No additional IDs or counts are introduced by this follow-up. The current Filesystem API map contains **21 rows**: **9 COVERED**, **9 MISSING**, **1 STRENGTHEN**, and **2 PROVISIONAL**. Its remaining testable walk/temp rows are FSAPI-M01–M07, FSAPI-M09–M10, and FSAPI-S01; FSAPI-M08 and FSAPI-P02 remain provisional. Atomic wrapper cases stay in the existing **30-row FAR** checklist: **12 MISSING**, **7 STRENGTHEN**, **10 PROVISIONAL**, and **1 COVERED**. The IDs summarized above are selected rows from those ledgers, not newly counted cases. File listing/directory APIs and canonical-path ownership remain outside this audit.
