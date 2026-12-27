# Canonical paths, translation and temporary directories

All 19 missing cases from the original path plan passed on their target platforms. Three additional tests resolve CPATH-06 and the two provisional Windows cases FPATH-P02 and FPATH-P03. These three and the strengthened [CPATH-21 parent check](../../Test/Test/test_filesystem.cpp) are excluded from baseline reductions. CPATH-05 and CPATH-22 remain aliases covered by [Filesystem](filesystem_implementation_batch.md) and [temporary paths](compat_directory_batch.md).

## Canonical path correction

On Ubuntu the initial run passed 25/26. CPATH-06 created two different files, one containing a literal backslash in its name and one in a subdirectory. The path returned for the first file pointed to the second. The [canonical path copy](../../Modules/Compatebility/Compatebility_path_canonical.cpp) now preserves the exact POSIX realpath result. Windows still normalizes separators. The regression checks file identity, exact bytes and the public wrapper.

Windows tests use a real file handle with a controlled final-name query. They verify the capacity boundary, an oversized result and an access-denied error. The close callback changes the last error after closing the same handle to verify that the original failure survives cleanup.

The unfiltered Windows suite passed **18,236/18,236** (build/regression_20261219/native_path_batch_all_complete.log) with 1,408 linked test objects. This verifies the 16 new Windows path registrations alongside all older tests.

## Verification

- Windows passed 78/78 focused tests and a named rerun of 17/17 including the strengthened parent check.
- Ubuntu through WSL passed 32/32 focused tests and a named rerun of 20/20 with all three directory variables populated and a space in TMPDIR.
- Production syntax checks passed on Windows and Ubuntu with test hooks disabled.
- Local logs under build/regression_20261219 include cmp_paths_before.log, cmp_paths_fixed.log, paths_final.log, paths_windows_names.log and paths_linux_names.log.

## Case index

| Plan | Regression | Native coverage |
| --- | --- | --- |
| [CPATH-01](compat_path_canonicalization.md) | [`test_cmp_path_contract_canonical_no_output`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-02](compat_path_canonicalization.md) | [`test_cmp_path_contract_canonical_null`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-03](compat_path_canonicalization.md) | [`test_cmp_path_contract_canonical_empty`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-04](compat_path_canonicalization.md) | [`test_cmp_path_contract_canonical_missing`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-06](compat_path_canonicalization.md) | [`test_cmp_path_contract_canonical_literal_backslash`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Ubuntu |
| [CPATH-07](compat_path_canonicalization.md) | [`test_cmp_path_contract_native_no_output`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-08](compat_path_canonicalization.md) | [`test_cmp_path_contract_portable_null`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-09](compat_path_canonicalization.md) | [`test_cmp_path_contract_native_allocation`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-10](compat_path_canonicalization.md) | [`test_cmp_path_contract_portable_allocation`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-11](compat_path_canonicalization.md) | [`test_cmp_path_contract_normalize_null`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-12](compat_path_canonicalization.md) | [`test_cmp_path_contract_ascii_fold`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Windows |
| [CPATH-13](compat_path_canonicalization.md) | [`test_cmp_path_contract_case_sensitive`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Ubuntu |
| [CPATH-14](compat_path_canonicalization.md) | [`test_cmp_path_contract_null_left`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-15](compat_path_canonicalization.md) | [`test_cmp_path_contract_null_right`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-16](compat_path_canonicalization.md) | [`test_cmp_path_contract_select_tmpdir`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Ubuntu |
| [CPATH-17](compat_path_canonicalization.md) | [`test_cmp_path_contract_select_temp`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Ubuntu |
| [CPATH-18](compat_path_canonicalization.md) | [`test_cmp_path_contract_select_tmp`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Ubuntu |
| [CPATH-19](compat_path_canonicalization.md) | [`test_cmp_path_contract_select_default`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Ubuntu |
| [CPATH-20](compat_path_canonicalization.md) | [`test_cmp_path_contract_temp_allocation`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [CPATH-23](compat_path_canonicalization.md) | [`test_cmp_path_contract_temp_no_output`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Both |
| [FPATH-P02](filesystem_canonicalization_ownership.md) | [`test_cmp_path_contract_canonical_capacity`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Windows |
| [FPATH-P03](filesystem_canonicalization_ownership.md) | [`test_cmp_path_contract_canonical_query_failed`](../../Test/Test/test_cmp_file_path_contracts.cpp) | Windows |
