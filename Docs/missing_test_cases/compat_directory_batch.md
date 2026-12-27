# Directory streams and temporary paths

Of 30 planned cases, 29 passed on their target platforms. CDR-16 passed only with the generic POSIX branch selected on Ubuntu. It remains pending on a non-Linux POSIX host. The two strengthened tests below are excluded from new-case totals.

- [CDR-S01](../../Test/Test/test_file_directory.cpp) verifies which allocation the one-byte limit rejected and whether a native close was required.
- [CDR-S02](../../Test/Test/test_compatebility_mutex_failure.cpp) verifies that a lock failure leaves the first directory entry available for retry.

[Directory streams](../../Modules/Compatebility/Compatebility_file_dir.cpp) now construct the object containing the mutex in CMA storage and run its destructor before releasing storage. The existing explicit mutex initialization and destruction remain in place. The [test hooks](../../Modules/Compatebility/compatebility_directory_test_hooks.hpp) are thread-local and compiled only in test builds.

The unfiltered Windows suite passed **18,220/18,220** (build/regression_20261219/native_dir_batch_all_complete.log) with 1,407 linked test objects. This verifies the 25 new Windows directory and temporary path registrations alongside all older tests.

## Verification

- Windows passed 25/25 new cases and 37/37 including related tests (directory_new.log and directory_final.log).
- Ubuntu under WSL passed 21/21 including 13 new cases (cmp_directory_posix.log). Nine new cases also ran on Windows.
- The generic POSIX branch passed 9/9 on Ubuntu using build-only copies with Linux directory selection disabled (cmp_readdir_sim.log).
- Both changed production translation units passed syntax checks without test hooks on Windows and Ubuntu. Logs are local to build/regression_20261219.

## Case index

| Plan | Regression | Native coverage |
| --- | --- | --- |
| [CDR-01](compat_directory.md) | [`test_cmp_directory_contract_forward_slash`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Windows |
| [CDR-02](compat_directory.md) | [`test_cmp_directory_contract_backslash`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Windows |
| [CDR-03](compat_directory.md) | [`test_cmp_directory_contract_zero_open_error`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Windows |
| [CDR-04](compat_directory.md) | [`test_cmp_directory_contract_stream_failure`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Windows |
| [CDR-05](compat_directory.md) | [`test_cmp_directory_contract_buffer_failure`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Ubuntu |
| [CDR-06](compat_directory.md) | [`test_cmp_directory_contract_mutex_failure`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CDR-07](compat_directory.md) | [`test_cmp_directory_contract_denied`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CDR-08](compat_directory.md) | [`test_cmp_directory_contract_read_unset`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CDR-09](compat_directory.md) | [`test_cmp_directory_contract_read_closed`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CDR-10](compat_directory.md) | [`test_cmp_directory_contract_cached`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Windows |
| [CDR-11](compat_directory.md) | [`test_cmp_directory_contract_next_denied`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Windows |
| [CDR-12](compat_directory.md) | [`test_cmp_directory_contract_next_zero`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Windows |
| [CDR-13](compat_directory.md) | [`test_cmp_directory_contract_batch`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Ubuntu |
| [CDR-14](compat_directory.md) | [`test_cmp_directory_contract_retry`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Ubuntu |
| [CDR-15](compat_directory.md) | [`test_cmp_directory_contract_exhausted`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Ubuntu |
| [CDR-16](compat_directory.md) | [`test_cmp_directory_contract_readdir_error`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Other POSIX, pending |
| [CDR-17](compat_directory.md) | [`test_cmp_directory_contract_null_close`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CDR-18](compat_directory.md) | [`test_cmp_directory_contract_close_unset`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CDR-19](compat_directory.md) | [`test_cmp_directory_contract_close_closed`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CDR-20](compat_directory.md) | [`test_cmp_directory_contract_optional_exists`](../../Test/Test/test_cmp_file_directory_contracts.cpp) | Both |
| [CPT-01](compat_path_followup.md) | [`test_cmp_temp_contract_tmpdir`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-02](compat_path_followup.md) | [`test_cmp_temp_contract_temp`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-03](compat_path_followup.md) | [`test_cmp_temp_contract_tmp`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-04](compat_path_followup.md) | [`test_cmp_temp_contract_default`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-05](compat_path_followup.md) | [`test_cmp_temp_contract_native`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-06](compat_path_followup.md) | [`test_cmp_temp_contract_maximum`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-07](compat_path_followup.md) | [`test_cmp_temp_contract_too_long`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-08](compat_path_followup.md) | [`test_cmp_temp_contract_allocation`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
| [CPT-09](compat_path_followup.md) | [`test_cmp_temp_contract_prefix`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Both |
| [CPT-10](compat_path_followup.md) | [`test_cmp_temp_contract_separators`](../../Test/Test/test_cmp_file_temp_contracts.cpp) | Windows |
