# File resolution results and inventory reconciliation

The six File cases in the shared canonicalization plan passed with the two older resolution tests on both Windows and Ubuntu (8/8 per platform). The Ubuntu run used a focused executable with current File sources and the existing support archive. An existing regular file succeeds. A missing root or parent returns FT_ERR_IO on Windows and FT_ERR_NOT_FOUND on Ubuntu. The remaining cases verify both null inputs and a lexical rejection with a nonexistent root.

The unfiltered Windows suite passed **18,156/18,156** (build/regression_20261219/resolution_batch_all_complete.log) with 1,400 linked test objects. This verifies the six File path registrations and 11 worker regressions alongside all older tests.

## File inventory

| Report | Distinct File registrations |
| --- | ---: |
| [Temporary files, replacement and I/O](file_implementation_batch.md) | 44 |
| [Public API, directories and relative paths](file_public_implementation_batch.md) | 40 |
| [Watcher ownership and copy](file_watch_copy_batch.md) | 59 |
| [Worker startup, cleanup and callbacks](file_watch_worker_batch.md) | 11 |
| Resolution cases below | 6 |
| Total | 160 |

The 160 case IDs above map to 160 distinct test names. Two are POSIX-only (FDIR-M06 and FAPI-M03). The five FCP-C cases belong to Compatebility. Three split stdio registrations and strengthened existing bodies receive no extra credit.

The original File total of 161 includes the same null-path deletion requirement under [FWR-M01](file_wrapper_residuals.md) and [FAPI-M30](file_public_api_remaining.md). Both require file_delete with a null path to return FT_ERR_INVALID_ARGUMENT. The [single test](../../Test/Test/test_file_public_contracts.cpp) is test_file_api_delete_null. The live estimate removes the duplicate separately and preserves the historical baseline. The [native watcher](compat_file_watch.md) cases and unresolved policy questions are outside this count.

## Case index

| Plan | Test |
| --- | --- |
| [FPATH-M04](filesystem_canonicalization_ownership.md) | [test_file_resolution_regular](../../Test/Test/test_file_resolution_contracts.cpp) |
| [FPATH-M05](filesystem_canonicalization_ownership.md) | [test_file_resolution_absent_root](../../Test/Test/test_file_resolution_contracts.cpp) |
| [FPATH-M06](filesystem_canonicalization_ownership.md) | [test_file_resolution_absent_parent](../../Test/Test/test_file_resolution_contracts.cpp) |
| [FPATH-M09](filesystem_canonicalization_ownership.md) | [test_file_resolution_null_root](../../Test/Test/test_file_resolution_contracts.cpp) |
| [FPATH-M10](filesystem_canonicalization_ownership.md) | [test_file_resolution_null_path](../../Test/Test/test_file_resolution_contracts.cpp) |
| [FPATH-M11](filesystem_canonicalization_ownership.md) | [test_file_resolution_outside](../../Test/Test/test_file_resolution_contracts.cpp) |
