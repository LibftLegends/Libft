# Filesystem regression coverage

All 79 planned additions have a distinct registration. The focused Windows run passed 116/116 including six File atomic-write tests (filesystem_after.log). Ubuntu under WSL passed the 110 Filesystem tests (fs_posix.log). The Ubuntu build linked current Filesystem, path, directory, string and allocator sources with the existing Linux archive. Both changed Windows sources also passed compilation checks with test hooks disabled.

The unfiltered Windows suite passed **17,990/17,990** (build/regression_20261219/filesystem_batch_all_complete.log) with 1,393 linked test objects. This verifies the 79 new Filesystem registrations and the two allocation status fixes alongside all older tests.

## Error reporting and cleanup

The first run with all 79 additions passed 108/110 (filesystem_before.log). The two failures were FSAPI-P02 and FST-10. The recursive walker and temporary path builder now return FT_ERR_NO_MEMORY when they cannot allocate the normalized path owner. The walk tests track real directory streams and verify close order and callback error precedence. Temporary-path tests check that a failed move or allocation preserves the caller's prior output.

The allocation observer distinguishes initial storage from growth of an existing allocation. The tested implementation routes null storage through allocation. FPH-27 therefore reaches the 33-byte growth request after four successful requests for the two owners and their 17-byte buffers. The tests check live slots before the controller releases its storage. The canonical tests track CMA ownership. Native realpath storage remains outside this observer.

## Existing registrations

The [path and walk tests](../../Test/Test/test_filesystem.cpp) now assert exact normalized, joined and stem values (FPH-11, FPH-12 and FPH-14), walk count and path/type pairs (FSAPI-S01), and the missing-parent status (FAR-11). The [failed replacement test](../../Test/Test/test_file_write_all_atomic.cpp) checks the Filesystem and safe-replacement wrappers against a directory (FAR-22). These changes add no registrations.

The original policy questions about throwing callbacks, failures during split-output destruction, and native symlink and reparse behavior remain separate from this count.

## Case index

| Plan | Test |
| --- | --- |
| [FAR-01](file_atomic_replace.md) | [test_filesystem_atomic_shorter](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FAR-05](file_atomic_replace.md) | [test_filesystem_atomic_null_path](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FAR-06a](file_atomic_replace.md) | [test_filesystem_atomic_empty_path](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FAR-18a](file_atomic_replace.md) | [test_filesystem_atomic_no_sync](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPATH-M01](filesystem_canonicalization_ownership.md) | [test_filesystem_canonical_null](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPATH-M02](filesystem_canonicalization_ownership.md) | [test_filesystem_canonical_empty](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPATH-M08](filesystem_canonicalization_ownership.md) | [test_filesystem_canonical_deny_owner](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPATH-M12](filesystem_canonicalization_ownership.md) | [test_filesystem_canonical_deny_copy](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPG-M01](filesystem_path_glob_followup.md) | [test_filesystem_deny_first_storage](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M02](filesystem_path_glob_followup.md) | [test_filesystem_deny_segment_growth](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M03](filesystem_path_glob_followup.md) | [test_filesystem_deny_join_right_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M04](filesystem_path_glob_followup.md) | [test_filesystem_deny_join_right_growth](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M05](filesystem_path_glob_followup.md) | [test_filesystem_deny_basename_span](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M06](filesystem_path_glob_followup.md) | [test_filesystem_deny_dirname_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M07](filesystem_path_glob_followup.md) | [test_filesystem_deny_extension_span](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M08](filesystem_path_glob_followup.md) | [test_filesystem_deny_stem_span](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M09](filesystem_path_glob_followup.md) | [test_filesystem_glob_null_path](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M10](filesystem_path_glob_followup.md) | [test_filesystem_glob_empty_pair](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M11](filesystem_path_glob_followup.md) | [test_filesystem_glob_question_slash](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M12](filesystem_path_glob_followup.md) | [test_filesystem_glob_trailing_slash](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M13](filesystem_path_glob_followup.md) | [test_filesystem_glob_rows_512](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M14](filesystem_path_glob_followup.md) | [test_filesystem_deny_basename_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M15](filesystem_path_glob_followup.md) | [test_filesystem_deny_extension_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M16](filesystem_path_glob_followup.md) | [test_filesystem_deny_stem_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M17](filesystem_path_glob_followup.md) | [test_filesystem_glob_empty_pattern](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M18](filesystem_path_glob_followup.md) | [test_filesystem_glob_question_backslash](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M19](filesystem_path_glob_followup.md) | [test_filesystem_glob_trailing_backslash](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPG-M20](filesystem_path_glob_followup.md) | [test_filesystem_glob_rows_511](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FPH-17](file_stdio_path_helpers.md) | [test_filesystem_split_null_directory](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPH-17a](file_stdio_path_helpers.md) | [test_filesystem_split_null_basename](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPH-18](file_stdio_path_helpers.md) | [test_filesystem_split_aliased_outputs](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FPH-27](file_stdio_path_helpers.md) | [test_filesystem_safe_join_final_growth](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSAPI-M01](filesystem_api_coverage.md) | [test_filesystem_temp_null_prefix](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FSAPI-M02](filesystem_api_coverage.md) | [test_filesystem_temp_empty_prefix](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FSAPI-M03](filesystem_api_coverage.md) | [test_filesystem_temp_null_extension](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FSAPI-M04](filesystem_api_coverage.md) | [test_filesystem_temp_empty_extension](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FSAPI-M05](filesystem_api_coverage.md) | [test_filesystem_walk_null_root](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FSAPI-M06](filesystem_api_coverage.md) | [test_filesystem_walk_regular_file](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FSAPI-M07](filesystem_api_coverage.md) | [test_filesystem_walk_nested_error](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FSAPI-M08](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_fail_directory_copy](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FSAPI-M09](filesystem_api_coverage.md) | [test_filesystem_absolute_null](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSAPI-M10](filesystem_api_coverage.md) | [test_filesystem_walk_stop_first_error](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FSAPI-P02](filesystem_walk_temp_failure_cases.md) | [test_filesystem_walk_prefix_denied](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FSN-01](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_null_root](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-02](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_null_relative](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-03](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_empty_relative](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-04](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_relative_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-05](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_relative_storage](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-06](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_root_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-07](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_root_storage](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-08](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_separator_growth](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-09](filesystem_normalization_ownership_followup.md) | [test_filesystem_safe_join_containment_owner](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-10](filesystem_normalization_ownership_followup.md) | [test_filesystem_empty_relative](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-11](filesystem_normalization_ownership_followup.md) | [test_filesystem_interior_periods](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-12](filesystem_normalization_ownership_followup.md) | [test_filesystem_relative_fast_path](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-13](filesystem_normalization_ownership_followup.md) | [test_filesystem_relative_owner_denied](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-14](filesystem_normalization_ownership_followup.md) | [test_filesystem_inside_root_first_denied](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-15](filesystem_normalization_ownership_followup.md) | [test_filesystem_inside_candidate_denied](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-16](filesystem_normalization_ownership_followup.md) | [test_filesystem_validate_null_root](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-17](filesystem_normalization_ownership_followup.md) | [test_filesystem_validate_null_candidate](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-18](filesystem_normalization_ownership_followup.md) | [test_filesystem_inside_equal_fast_path](../../Test/Test/test_filesystem_path_requests.cpp) |
| [FSN-19](filesystem_normalization_ownership_followup.md) | [test_filesystem_canonical_independent_file_owners](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FST-01](filesystem_walk_temp_failure_cases.md) | [test_filesystem_walk_child_denied](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FST-02](filesystem_walk_temp_failure_cases.md) | [test_filesystem_walk_late_error](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FST-03](filesystem_walk_temp_failure_cases.md) | [test_filesystem_walk_close_error](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FST-04](filesystem_walk_temp_failure_cases.md) | [test_filesystem_walk_callback_precedes_close](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FST-05](filesystem_walk_temp_failure_cases.md) | [test_filesystem_walk_child_open_error](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FST-06](filesystem_walk_temp_failure_cases.md) | [test_filesystem_walk_empty_directory](../../Test/Test/test_filesystem_walk_boundaries.cpp) |
| [FST-07](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_fail_prefix](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FST-08](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_fail_suffix](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FST-09](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_fail_extension](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FST-10](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_fail_join_owner](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FST-11](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_fail_move_lock](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FST-12](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_extension_alias](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FST-13](filesystem_walk_temp_failure_cases.md) | [test_filesystem_split_deny_normalize](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FST-14](filesystem_walk_temp_failure_cases.md) | [test_filesystem_split_deny_basename](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FST-L01](filesystem_walk_temp_failure_cases.md) | [test_filesystem_temp_destroyed_output](../../Test/Test/test_filesystem_temp_boundaries.cpp) |
| [FST-L02](filesystem_walk_temp_failure_cases.md) | [test_filesystem_split_fresh](../../Test/Test/test_filesystem_output_contracts.cpp) |
| [FST-L03](filesystem_walk_temp_failure_cases.md) | [test_filesystem_split_destroyed](../../Test/Test/test_filesystem_output_contracts.cpp) |
