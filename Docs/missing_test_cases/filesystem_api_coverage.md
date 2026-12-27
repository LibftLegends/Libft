# Filesystem API coverage: temporary paths and traversal

[Verified Filesystem cases and current results](filesystem_implementation_batch.md) are recorded separately from this audit.

## Scope and evidence

This audit maps every declaration in `Libft/Modules/Filesystem/filesystem.hpp` to direct test evidence or an existing accepted checklist. It focuses on `filesystem_temp_path` and `filesystem_walk_recursive`, plus path declaration cross-references. Atomic replacement remains counted in [`file_atomic_replace.md`](file_atomic_replace.md); canonical paths and resolved-root ownership remain in [`filesystem_canonicalization_ownership.md`](filesystem_canonicalization_ownership.md); lexical and stdio helpers remain in [`file_stdio_path_helpers.md`](file_stdio_path_helpers.md). Those IDs are aliases, not new cases here.

I inspected the complete relevant bodies in `test_filesystem.cpp`, `test_filesystem_temp.cpp`, `test_filesystem_path_helpers.cpp`, `test_filesystem_glob.cpp`, `test_filesystem_is_safe_relative_path.cpp`, `test_filesystem_safe_join_path.cpp`, `test_filesystem_canonical_path.cpp`, `test_filesystem_validate_inside_root.cpp`, `test_file_list_directory.cpp`, `test_file_list_directory_recursive.cpp`, `test_file_directory.cpp`, and `test_file_directory_filters.cpp`, and read `filesystem.hpp`, the corresponding Filesystem source files, and `Filesystem/README.md`. No tests or builds were run.

`COVERED` means an existing body asserts the behavior. `MISSING` means a deterministic case can be added against the current contract. `STRENGTHEN` means an existing body reaches the path but omits an exact assertion. `PROVISIONAL` means a native failure needs an explicit seam or portable fixture.

## Public declaration map

| Public declaration group | Existing evidence / accepted alias | Remaining work in this audit |
|---|---|---|
| `filesystem_normalize_path`, `filesystem_join_path`, `filesystem_basename`, `filesystem_dirname`, `filesystem_extension`, `filesystem_stem` | FPH-11–15 in `file_stdio_path_helpers.md` | FPH-11/12/14 are STRENGTHEN rows for exact normalized/joined/stem output. |
| `filesystem_safe_join_path`, `filesystem_split_path` | FPH-16–18 and FPH-25–27 | Existing rows remain authoritative, including allocation failure and each split output guard. |
| `filesystem_canonical_path` | FPH-26; FPATH-C01/M01–M03/M08/M12/P01–P03 in canonicalization audit | No duplicate counts here. |
| `filesystem_is_absolute`, `filesystem_is_rooted`, `filesystem_is_relative` | `test_filesystem_canonical_path_returns_absolute_existing_path` directly asserts absolute true; `test_filesystem_hidden_and_rooted_checks` asserts rooted true/false; `test_filesystem_path_wrappers` asserts relative true. | Absolute and relative outcomes are covered; only direct `filesystem_is_absolute(nullptr)` is novel (FSAPI-M09). |
| `filesystem_is_safe_relative_path`, `filesystem_is_inside_root`, `filesystem_validate_inside_root` | FPH-19, FPH-24–25; direct assertions in `test_filesystem_safe_join_path.cpp`, `test_filesystem_is_safe_relative_path.cpp`, and `test_filesystem_validate_inside_root.cpp`. | Resolved filesystem containment is the separate File API in FPATH; lexical tests do not establish canonical symlink behavior. |
| `filesystem_is_hidden`, `filesystem_is_reserved_name`, `filesystem_has_extension`, `filesystem_path_has_wildcards`, `filesystem_match_glob` | FPH-19–23. Bodies cover hidden/ordinary, Windows reserved spellings, extension/null inputs, wildcard/null, globstar/separator/long-match cases. | No distinct branch identified here. |
| `filesystem_temp_path` | `test_filesystem_temp_path_uses_prefix_and_extension`, `test_filesystem_temp_path_keeps_parallel_requests_distinct`, `test_filesystem_temp_path_supports_prefix_aliased_to_output`, `test_filesystem_temp_path_rejects_null_output` | Covered and residual cases below. Calls used only as fixture setup (for example `filesystem_make_test_directory`) do not count for suffix/default-prefix assertions. |
| `filesystem_atomic_write` | FAR-22 and the existing wrapper tests in `file_atomic_replace.md`. | Do not duplicate its create/empty/concurrent/open/replace cases here. |
| `filesystem_walk_recursive` | Three direct bodies in `test_filesystem.cpp`: children, callback error propagation, missing root, plus null callback. | Exact child set/type, null root, regular-file root, and error from a nested callback remain distinct targets. |
| Directory listing | `filesystem.hpp` has no list-directory declaration. File module tests cover `file_list_directory` and `file_list_directory_recursive`; those are not Filesystem wrapper tests. | Preserve File-module ownership; do not treat list-directory assertions as Filesystem walk coverage. |

## Scenario ledger

| ID | Owner/API | Status | One independently assertable case | Evidence / exact branch |
|---|---|---|---|---|
| FSAPI-C01 | Filesystem: `filesystem_temp_path` | COVERED | A nonempty prefix and extension produce a path ending in `.tmp`. | `test_filesystem_temp_path_uses_prefix_and_extension` checks success/state and extension. |
| FSAPI-C02 | Filesystem: `filesystem_temp_path` | COVERED | Parallel path requests produce distinct names. | `test_filesystem_temp_path_keeps_parallel_requests_distinct` collects 256 outputs, sorts them, and asserts no adjacent duplicate. |
| FSAPI-C03 | Filesystem: `filesystem_temp_path` | COVERED | Prefix may alias the output string's current buffer. | `test_filesystem_temp_path_supports_prefix_aliased_to_output` initializes output to `aliased`, passes `path.c_str()` as prefix and `&path` as output, then checks prefix marker and extension. |
| FSAPI-C04 | Filesystem: `filesystem_temp_path` | COVERED | Null output returns `FT_ERR_INVALID_POINTER`. | `test_filesystem_temp_path_rejects_null_output`. |
| FSAPI-C05 | Filesystem: `filesystem_walk_recursive` | COVERED | Walk reports a nested directory and a file below it. | `test_filesystem_walk_recursive_visits_children` creates root/child/entry and sees both type flags. Exact set is a STRENGTHEN row below. |
| FSAPI-C06 | Filesystem: `filesystem_walk_recursive` | COVERED | A first-level callback error is returned unchanged. | `test_filesystem_walk_recursive_propagates_callback_error` uses one file, returns `FT_ERR_TERMINATED`, and asserts that return value and one callback. Its one-child fixture cannot prove that later siblings stop. |
| FSAPI-C07 | Filesystem: `filesystem_walk_recursive` | COVERED | Missing root returns `FT_ERR_FILE_OPEN_FAILED` and invokes no callbacks. | `test_filesystem_walk_recursive_reports_open_failure_for_missing_root` asserts both. |
| FSAPI-C08 | Filesystem: `filesystem_walk_recursive` | COVERED | Null callback returns `FT_ERR_INVALID_POINTER`. | `test_filesystem_walk_recursive_rejects_null_callback` creates a real root and passes a null callback. |
| FSAPI-C09 | Filesystem: `filesystem_is_absolute` | COVERED | Absolute path returns true; a relative path returns false through the rooted alias. | `test_filesystem_canonical_path_returns_absolute_existing_path` directly asserts absolute true for the canonical current directory. `test_filesystem_hidden_and_rooted_checks` calls `filesystem_is_rooted("relative/path")`, whose implementation delegates to `filesystem_is_absolute`, and asserts false. |
| FSAPI-S01 | Filesystem: `filesystem_walk_recursive` | STRENGTHEN | Assert exactly the expected child paths, count, and directory flags for the nested fixture. | `test_filesystem_walk_recursive_visits_children` does not assert `context.entries` or exact callback paths/types per item; it only proves at least one file and directory were observed. |
| FSAPI-M01 | Filesystem: `filesystem_temp_path` | MISSING | Null prefix selects the documented default prefix `libft`. | Source substitutes `libft` when `prefix == nullptr`; no body asserts the output basename begins with the default. Keep path uniqueness separate. |
| FSAPI-M02 | Filesystem: `filesystem_temp_path` | MISSING | Empty prefix selects the documented default prefix `libft`. | Distinct `prefix[0] == '\0'` input branch; no direct assertion. |
| FSAPI-M03 | Filesystem: `filesystem_temp_path` | MISSING | Null extension adds no suffix. | Source skips extension handling for null; helper setup calls use null extension but do not assert the final basename has no extension. |
| FSAPI-M04 | Filesystem: `filesystem_temp_path` | MISSING | Empty extension adds no suffix. | Distinct nonnull-but-empty extension branch; no direct assertion. |
| FSAPI-M05 | Filesystem: `filesystem_walk_recursive` | MISSING | Null root returns `FT_ERR_INVALID_POINTER` before opening a directory. | Source preflight checks null root; existing null test only covers callback. |
| FSAPI-M06 | Filesystem: `filesystem_walk_recursive` | MISSING | An existing regular file supplied as root returns `FT_ERR_FILE_OPEN_FAILED` and invokes no callbacks. | Existing error case uses a missing path; source handles any `file_opendir` failure through the same public error, but a regular-file path proves the non-missing native not-directory setup. |
| FSAPI-M07 | Filesystem: `filesystem_walk_recursive` | MISSING | A callback failure inside a recursively visited child propagates unchanged through the parent walk. | Existing callback-error body has one root-level file, so it returns before recursion. Add root/child/file and return a unique error only for the nested file; assert that exact error and observed paths. |
| FSAPI-M08 | Filesystem: `filesystem_temp_path` | PROVISIONAL | Native temporary-directory discovery failure returns its exact error and leaves caller output unchanged. | `cmp_get_temp_directory` is the native error site; no test hook or portable environment fixture was found. Do not infer this from null-output preflight. |
| FSAPI-M09 | Filesystem: `filesystem_is_absolute` | MISSING | Direct call with null returns the public boolean result. | Absolute true is asserted directly by `test_filesystem_canonical_path_returns_absolute_existing_path`; rooted false for a relative input is asserted by `test_filesystem_hidden_and_rooted_checks` through the direct alias wrapper. No direct null call to `filesystem_is_absolute` was found. |
| FSAPI-M10 | Filesystem: `filesystem_walk_recursive` | MISSING | With at least two direct children, an error returned for the first callback stops enumeration before a later sibling callback. | Current callback-error test has one child and proves only error propagation. Use a two-child fixture and make the first callback return a distinctive error; assert one callback. Filesystem enumeration order need not be fixed because the first callback always fails. |
| FSAPI-P02 | Filesystem: `filesystem_walk_recursive` | PROVISIONAL | Failure to allocate the joined path prefix after directory open returns the intended error and closes the opened directory stream. | The wrapper opens the stream first, then calls `file_path_join(root_path, "")`; when this fails, `error_code` remains initialized as `FT_ERR_INVALID_STATE`, and the stream is still passed to `file_closedir`. A CMA controller can target a post-open allocation, but `cmp_dir_open` allocation count differs by platform (for example Linux stream/buffer allocations versus Windows search-path/stream allocations). Pin a platform-specific ordinal and intended error contract before counting as a concrete MISSING registration. |

## File directory/listing lineage

`file_list_directory` is a File-module API. `test_file_list_directory_filters_entries` proves the files-only filter returns a visible file but excludes a child directory and hidden file; `test_file_list_directory_reports_not_directory_for_missing_path` pins missing-path classification. `file_list_directory_recursive` has bodies proving nested child/file and hidden inclusion plus normalized-root/file-only filtering. `test_file_directory.cpp` covers native open/read failures, allocation failure, null stream/path, end-of-directory state, independent entry buffers, and Windows reparse-point classification. Filtered copy/move cases are in `test_file_directory_filters.cpp`.

Those File tests do not exercise `filesystem_walk_recursive`: the walk uses its callback API, reports files and directories through callback parameters, and propagates callback status. Conversely, Filesystem has no direct list-to-vector declaration to audit. Keep the two API families separate in counts.

## Existing aliases and exclusions

- FPH-11/12/14 remain exact-output strengthening tasks; FPH-25–27 remain the accepted safe-join cases.
- FPH-26 and FPATH-C01 refer to the current canonical path behavior; new canonical allocation cases are FPATH-M08 and FPATH-M12.
- FPATH-M04–M11 cover File canonical-root validation, not Filesystem's lexical helper wrappers.
- FAR rows remain the sole count for `filesystem_atomic_write`; this audit does not count it again.
- File listing, directory iteration, copy, and mutation remain File APIs. The tests listed above are lineage/context only, not counted as Filesystem rows.

## Original count

The [module review](filesystem_module_review.md) tracks later cases. The [walk and temp failure follow-up](filesystem_walk_temp_failure_cases.md) specifies accepted fixtures for FSAPI-M08 and FSAPI-P02.

The scenario ledger contains **21 cases**: **9 COVERED**, **9 MISSING**, **1 STRENGTHEN**, and **2 PROVISIONAL**. This count excludes all aliased FPH, FPATH, and FAR rows and all File-module listing/directory tests.
