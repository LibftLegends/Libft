# File public API and directory regressions

The new source covers **40 planned cases** across the 31 remaining public API cases, eight directory cases and one relative path case. Windows ran 38 of them. Ubuntu ran all 40, including symlink classification (FAPI-M03) and symlink leaf deletion (FDIR-M06).

All 215 Windows tests matching test_file_ passed from Test with the Scripting fixture available. The initial focused Ubuntu run passed 42/44. The two failures were reproduced before fixing the POSIX implementation. After the changes the focused Ubuntu runner passed 64/64, including 20 additional compatibility checks. It compiled the current File sources and dependencies against the existing support archive. Both production branches passed syntax checks. Windows preprocessor output for the changed implementation was identical before and after the fixes.

The unfiltered Windows suite passed **18,075/18,075** (build/regression_20261219/file_api_batch_all_complete.log) with 1,396 linked test objects. This verifies the 38 new Windows File registrations and four strengthened checks alongside all older tests.

## Corrections

- [POSIX file operations](../../Modules/Compatebility/Compatebility_file_ops.cpp) now use lstat to classify the entry being deleted. A symlink pointing to a directory can be removed while preserving the directory and its contents. The cross-device fallback now accepts a missing destination when checking for a directory before copying.
- [FAPI-S01](../../Test/Test/test_file_utils.cpp) requires a successful forced cross-device move, verifies the source disappears and reads the destination payload. Previously a failed move could pass.
- [FAPI-S02](../../Test/Test/test_file_get_permissions.cpp) checks the owner read/write bits on Windows and the configured mode on POSIX.
- [FAPI-S03](../../Test/Test/test_file_secure_temp_file.cpp) verifies both outputs survive a missing-directory failure.
- [FDIR-S01](../../Test/Test/test_file_create_directory.cpp) checks the missing-parent error and verifies the parent remains absent.

The four strengthened tests receive no additional backlog credit.

## Case index

| Plan | Test |
| --- | --- |
| [FAPI-M01](file_public_api_remaining.md) | [test_file_api_copy_binary](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M02](file_public_api_remaining.md) | [test_file_api_move_binary](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M03](file_public_api_remaining.md) | [test_file_api_symlink_type](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M04](file_public_api_remaining.md) | [test_file_api_close_negative](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M05](file_public_api_remaining.md) | [test_file_api_write_negative](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M06](file_public_api_remaining.md) | [test_file_api_write_null_size_1](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M07](file_public_api_remaining.md) | [test_file_api_list_directory_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M08](file_public_api_remaining.md) | [test_file_api_list_directory_recursive_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M09](file_public_api_remaining.md) | [test_file_api_read_null_stream](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M10](file_public_api_remaining.md) | [test_file_api_read_null_output](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M11](file_public_api_remaining.md) | [test_file_api_diff_null_left](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M12](file_public_api_remaining.md) | [test_file_api_diff_null_right](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M13](file_public_api_remaining.md) | [test_file_api_diff_null_output](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M14](file_public_api_remaining.md) | [test_file_api_temp_default_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M15](file_public_api_remaining.md) | [test_file_api_temp_default_empty](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M16](file_public_api_remaining.md) | [test_file_api_exists_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M17](file_public_api_remaining.md) | [test_file_api_type_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M18](file_public_api_remaining.md) | [test_file_api_exists_regular](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M19](file_public_api_remaining.md) | [test_file_api_exists_missing](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M20](file_public_api_remaining.md) | [test_file_api_sha1_null_path](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M21](file_public_api_remaining.md) | [test_file_api_sha1_null_output](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M22](file_public_api_remaining.md) | [test_file_api_sha256_null_path](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M23](file_public_api_remaining.md) | [test_file_api_sha256_null_output](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M24a](file_public_api_remaining.md) | [test_file_api_sha1_missing](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M24b](file_public_api_remaining.md) | [test_file_api_sha256_missing](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M25](file_public_api_remaining.md) | [test_file_api_write_null_size_0](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M26](file_public_api_remaining.md) | [test_file_api_mode_null_path](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M27](file_public_api_remaining.md) | [test_file_api_mode_null_out](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M28](file_public_api_remaining.md) | [test_file_api_size_missing](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M29](file_public_api_remaining.md) | [test_file_api_mode_missing](../../Test/Test/test_file_public_contracts.cpp) |
| [FAPI-M30](file_public_api_remaining.md) | [test_file_api_delete_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M01](file_directory_followup.md) | [test_file_dir_contract_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M02](file_directory_followup.md) | [test_file_dir_contract_regular](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M03](file_directory_followup.md) | [test_file_dir_contract_existing](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M04](file_directory_followup.md) | [test_file_dir_contract_parents_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M05](file_directory_followup.md) | [test_file_dir_contract_delete_null](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M06](file_directory_followup.md) | [test_file_dir_contract_delete_link](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M07](file_directory_followup.md) | [test_file_dir_contract_move_conflict](../../Test/Test/test_file_public_contracts.cpp) |
| [FDIR-M08](file_directory_followup.md) | [test_file_dir_contract_copy_conflict](../../Test/Test/test_file_public_contracts.cpp) |
| [FPF-02](file_path_followup.md) | [test_file_api_relative_empty_pair](../../Test/Test/test_file_public_contracts.cpp) |
