# File wrapper residual inventory

[Verified resolution cases and File reconciliation](file_resolution_batch.md) are recorded separately from this audit.

## Scope and evidence

Static Windows-workspace audit of remaining `Modules/File` public wrappers for directory iteration/listing, simple existence/delete/move, and hash/metadata. Compared wrapper bodies in `file_check_directory.cpp`, `file_delete.cpp`, `file_move.cpp`, `file_list_directory.cpp`, `file_status.cpp`, `file_metadata.cpp`, and `file_hash.cpp` with their `FT_TEST` bodies and the existing File, Compatebility, and Filesystem ledgers cited below. No implementation or tests were changed or executed. No WSL use or failure reproduction was performed.

`MISSING` means a distinct public-wrapper assertion is absent. `STRENGTHEN` means an existing body reaches the behavior but can pass without proving it. IDs in earlier ledgers below are references, not new cases.

## Verified residuals

| ID | Status | Public API | Assertion target | Evidence |
|---|---|---|---|---|
| FWR-M01 | MISSING | `file_delete` | Null path returns `FT_ERR_INVALID_ARGUMENT`. | `file_delete` forwards to `cmp_file_delete`; both native implementations preflight null with this code. The inspected File tests only use valid paths or ignore cleanup returns. No direct null wrapper assertion was found. |

This is the only additional independently assertable gap established in this pass. Do not recount the cases already listed in `file_public_api_remaining.md` or `file_directory_followup.md`.

## Existing File cases in scope (aliases only)

- **Directory listing and iteration:** FAPI-M07/M08 cover null-path preflight for nonrecursive and recursive list wrappers; FAPI-M09/M10 cover `file_readdir_string` null stream/output; FAPI-P01 holds the meaning of `FILE_LIST_FOLLOW_SYMLINKS`. FDIR-M01/M02/M04/M05/M06/M07/M08 cover directory existence/create/delete and filtered tree transfer cases. Current ordinary listing tests assert files-only filtering and missing-root behavior; direct `file_readdir`/`file_closedir` bodies cover native entry/end and stream cases. No additional unaliased File wrapper result was established.
- **Simple existence and move:** FAPI-M16/M18/M19 cover `file_exists` null, existing-file, and missing-file results; FAPI-M02 covers same-volume `file_move` success; FAPI-S01 is the cross-device fallback strengthening below. `file_dir_exists` null and regular-file behavior are FDIR-M01/M02. `file_get_type` null/symlink results are FAPI-M03/M17.
- **Hash and metadata:** FAPI-M11/M12/M13 cover `file_metadata_diff` null left/right/output; FAPI-M20/M21/M22/M23 cover SHA1/SHA256 null path/digest; FAPI-M24a/M24b cover missing-file return and unchanged digest. The current hash tests assert known SHA1/SHA256 outputs on binary content with allocation restricted, and content sensitivity; metadata tests assert type, size, missing, and permission differences. No extra hash/metadata case was supported by a distinct missing assertion after those IDs were reconciled.
- **Lower-level backend ownership:** CDR-01–20 in `compat_directory.md` own native directory open/read/close/existence backend cases. `compat_file_metadata.md` owns direct `cmp_*` metadata contracts; `compat_file_mutations.md` owns native delete/move seams. Those are not additional `File` wrapper cases.

## Existing body correction

| ID | Status | Body | Correction |
|---|---|---|---|
| FWR-S01 (FAPI-S01) | STRENGTHEN | `test_file_move_cross_device_fallback` in `test_file_utils.cpp` | Require `file_move` to return `FT_ERR_SUCCESS`, then verify destination contents and source disappearance. Reset `cmp_set_force_cross_device_move(0)` before any assertion that can exit early. The current body accepts any non-`FT_ERR_INVALID_ARGUMENT` result and treats other failures as a passing case. |

## Held contract

| ID | Owner | Question held open |
|---|---|---|
| FWR-P01 (FAPI-P01) | `file_list_directory` / `file_list_directory_recursive` | Define whether `FILE_LIST_FOLLOW_SYMLINKS` means include link entries, follow targets during recursion, or another documented behavior. The current filter suppresses symlinks when the flag is set, while recursive descent is limited to entries classified as directories. Preserve this as a contract question until resolved; do not infer a test expectation from the flag name. |

## Count

This residual file contributes **1 MISSING** case. It references **1 STRENGTHEN** body correction and **1 PROVISIONAL** contract question from the existing File ledger; neither is added to the new-case count.
