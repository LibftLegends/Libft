# File directory and tree-operation follow-up

[Verified File public API cases and current results](file_public_implementation_batch.md) are recorded separately from this audit.

## Scope and overlap

This follow-up audits `Modules/File` directory existence/creation, listing, recursive deletion and filtered tree transfer, plus status, metadata and hash entry points against current `FT_TEST` bodies. It is additive to [`file_public_api_remaining.md`](file_public_api_remaining.md), [`file_copy_public_failures.md`](file_copy_public_failures.md), [`compat_directory.md`](compat_directory.md), [`compat_file_metadata.md`](compat_file_metadata.md), [`compat_file_mutations.md`](compat_file_mutations.md), and [`filesystem_api_coverage.md`](filesystem_api_coverage.md). Existing IDs in those documents are not repeated. The last three compatibility/filesystem ledgers own native backend details; cases below concern direct File API observations or additional end-to-end seams.

Inspected `file_check_directory.cpp`, `file_mkdir.cpp`, `file_list_directory.cpp`, `file_recursive.cpp`, `file_status.cpp`, `file_metadata.cpp`, `file_hash.cpp`, their compatibility backend branches, and the File tests named by `file_public_api_remaining.md`. No production code or tests were changed or run. This is source/test-body evidence only for the Windows workspace; POSIX-only fixture suggestions are explicitly gated.

`MISSING` means a distinct assertion is absent. `STRENGTHEN` means an existing body reaches the site but its assertion is too weak. `PROVISIONAL` means the contract/native seam needs clarification before a stable expected-result test.

## Residual cases

| ID | Status | Public API / seam | Missing assertion |
|---|---|---|---|
| FDIR-M01 | MISSING | `file_dir_exists` null input | Assert the wrapper's exact `FT_ERR_INVALID_STATE` preflight result. Existing `test_file_dir_exists_matches_file_exists_semantics` covers a directory and an absent directory only. This is the File adapter check; do not duplicate `cmp_directory_exists` null coverage. |
| FDIR-M02 | MISSING | `file_dir_exists` regular-file input | Create a regular file and require `FT_ERR_NOT_FOUND`. Both compatibility backends return success with the directory-exists flag clear for a regular file, which the File wrapper maps to this exact status. |
| FDIR-M03 | MISSING | `file_create_directory` existing-directory result | Create a directory, call the single-level API again, and assert the documented compatibility `FT_ERR_ALREADY_EXISTS`; `create_directories` idempotence does not cover this wrapper. |
| FDIR-S01 | STRENGTHEN | `file_create_directory` missing-parent failure | `test_file_create_directory_reports_missing_parent_failure` asserts only non-success. Pin the mapped status from the selected backend (`cmp_file_create_directory` returns its mapped native error); use an isolated absent parent and confirm it is absent before the call. Do not copy the missing-parent open cases in the atomic replacement ledger. |
| FDIR-M04 | MISSING | `file_create_directories(nullptr, mode)` | Assert `FT_ERR_INVALID_ARGUMENT`; distinct public preflight is not in the File API residual ledger. |
| FDIR-M05 | MISSING | `file_delete_recursive(nullptr)` | Assert `FT_ERR_INVALID_ARGUMENT`; current recursive-delete bodies cover nested and missing paths only. |
| FDIR-M06 | MISSING | `file_delete_recursive` symlink leaf, POSIX-gated | Create a link to a directory containing a sentinel file; recursive delete of the link must remove the link while the target directory and sentinel remain. `file_recursive_delete_native_path` dispatches `FILE_TYPE_SYMLINK` to leaf deletion. Windows may add an equivalent only when its symlink/reparse fixture is available without privilege; the File type test's Windows reparse classification is not a recursive-delete assertion. This is an ordinary correctness fixture, not a security reproduction. |
| FDIR-M07 | MISSING | `file_move_directory_filtered` nested type conflict | Use a source containing one included child directory and a destination whose corresponding child is a regular file. Require `FT_ERR_ALREADY_EXISTS` from destination-directory preparation and verify the source and conflicting file remain intact. A regular-file-to-regular-file collision depends on the platform move semantics. |
| FDIR-M08 | MISSING | `file_copy_directory_filtered` nested type conflict | Use the same one-child type conflict through the separate filtered copy wrapper. Require `FT_ERR_ALREADY_EXISTS`, preserved source and target contents, and no payload copy. The unfiltered case does not detect a change to this wrapper's filter dispatch. |
| FDIR-P01 | PROVISIONAL | `file_create_directories` absolute/drive/UNC roots | Existing tests use relative paths. `file_recursive_create_parents` has root/drive separator special cases and Windows path normalization. Define supported absolute, drive-relative, and UNC forms first; then use a temporary root and test only supported forms. Do not use a system root or mutate outside the fixture. |
| FDIR-P02 | PROVISIONAL | Filtered transfer of symlink entries | `file_recursive_transfer_child` moves symlinks for move mode but returns `FT_ERR_UNSUPPORTED_TYPE` for copy mode; the callback receives only a directory boolean. Decide whether this is the intended public contract before locking it with tests. No symlink traversal experiment is needed to establish this source discrepancy. |

## Existing coverage and non-duplicates

- `test_file_list_directory.cpp` checks files-only listing, hidden filtering, and missing-root `FT_ERR_NOT_DIRECTORY`; recursive-list tests check child inclusion, hidden inclusion, normalized input and files-only filtering. Null-path wrapper cases FAPI-M07/M08 and `FILE_LIST_FOLLOW_SYMLINKS` ambiguity FAPI-P01 already belong to `file_public_api_remaining.md`.
- `test_file_create_directories.cpp` covers nested creation, file-component conflict, and repeated creation with a trailing separator. It does not cover null input or root/drive forms.
- `test_file_delete_recursive.cpp` covers nested tree removal, missing-path success, and POSIX literal-backslash names. It does not cover null or link-leaf preservation.
- `test_file_copy_directory.cpp` covers nested copy, missing source, destination conflict, and nested destination-file preservation. `test_file_directory_filters.cpp` covers successful filtered copy/move and skipped entries. The filtered-failure cases above are additional public-wrapper assertions, not a duplicate claim that shared copy internals are untested.
- Status, size and permission coverage is mapped in FAPI rows; FAPI-M03, M17, M26-M29, FAPI-S02 already cover symlink type, null type, permissions output/nulls, and missing status paths. Hash null/missing cases FAPI-M20-M24a/b and metadata-diff nulls FAPI-M11-M13 are already listed there. No new distinct status/hash/metadata case was established in this pass.
- `compat_directory.md` already owns direct native open/read/close/existence backend failure seams CDR-01–20. A native `cmp_dir_open`/`cmp_dir_read` fault should be added there if desired; it is not recounted here as a File adapter gap. For a future end-to-end `file_list_directory` read-failure assertion, the test must prove the native read error was reached, that the public function propagates it, and specify whether entries appended before failure remain; current implementation appends incrementally and does not roll back.

## Seam findings and totals

The direct File adapter maps a null `file_opendir` result to `FT_ERR_FILE_OPEN_FAILED`; `cmp_directory_exists` has a separate status-plus-error output contract; `file_create_directory` forwards the compatibility error; recursive delete calls `cmp_file_remove_directory` only after closing the stream; recursive listing and transfer iterate through the shared `file_directory_read_entry` helper. The compatibility ledgers have native-level seams, but the inspected File tests have no hook at `file_opendir`, `file_directory_read_entry`, or `cmp_file_remove_directory` that can force a particular native failure end-to-end. Use a test-only scoped backend hook or recorded native stub if deterministic public propagation is required; permission-based failures are not stable on Windows under elevated/user ACLs. Cleanup/close behavior after injected failure must be asserted explicitly.

This follow-up records **8 MISSING**, **1 STRENGTHEN**, and **2 PROVISIONAL** rows. No production/test edits, builds, WSL use, or failure reproduction were performed.

