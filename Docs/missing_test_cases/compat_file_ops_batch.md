# File metadata, mutation and sync results

The two new sources cover **38 planned cases** across CFMETA-01 through CFMETA-18 and CFM-01 through CFM-20. Three additional Windows cases cover the provisional FAR-19 transaction and two other operations affected by native error preservation. The two adjusted [permission tests](../../Test/Test/test_compatebility_file_ops.cpp) compare native file and mode bits and verify unchanged output on a missing file (CFMETA-S01 and CFMETA-S02). Only the 38 planned cases count against the baseline.

## Failures and fixes

The [native adapter](../../Modules/Compatebility/Compatebility_file_ops.cpp) now saves Windows errors before freeing translated paths. The controlled deallocator changes the last error during cleanup, reproducing four incorrect results. The POSIX cross-device fallback now returns the same mapped copy error it reports through its output parameter.

| Case | Expected | Before the fix |
| --- | --- | --- |
| CFM-02 delete | Permission denied | Invalid path |
| CFM-13 move fallback copy | Disk full | Invalid path |
| CFM-EXTRA-01 missing lookup | I/O error | Invalid path |
| CFM-EXTRA-02 directory creation | Already exists | Invalid path |
| CFM-12 POSIX fallback copy | Disk full | Internal error |

The [test-only call table](../../Modules/Compatebility/compatebility_file_ops_test_hooks.hpp) directs selected calls to controlled failures. The tests use fixture files and directories and verify output values, call counts, descriptor ownership and persisted data. FAR-19 fails the flush on a valid staged handle and checks for an unchanged target and no staging residue.

The unchanged Windows runner passed **18,195/18,195** (build/regression_20261219/native_ops_batch_repeat.log) with 1,405 linked test objects. This verifies the 30 new Windows metadata and mutation registrations alongside all older tests. The first run passed 18,194/18,195. The existing test_ft_thread_pool_enable_thread_safety_controls failed at submission with an allocator arena lock error (native_ops_batch_first_failure.log). The individual test passed 25/25 runs on this executable and 25/25 on the previous build. A broader thread-pool and mutex run passed 68/68. The intermittent failure remains unexplained.

## Verification

The pre-fix runs passed 48/52 on Windows and 41/42 on Ubuntu. Expanded focused runs passed 93/93 on Windows and 61/61 on Ubuntu under WSL. Ubuntu linked current file operations and dependencies against the existing support archive. Both production branches passed syntax checks. Each platform passed three isolated repeat runs, 30/30 on Windows and 22/22 on Ubuntu. Eleven shared tests account for the overlap between platforms.

## Case index

| Plan or additional check | Platform | Test |
| --- | --- | --- |
| [CFM-01](compat_file_mutations.md) | Windows | [test_cmp_mutation_delete_translation](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-02](compat_file_mutations.md) | Windows | [test_cmp_mutation_delete_error](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-03](compat_file_mutations.md) | Windows | [test_cmp_mutation_move_translation](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-04](compat_file_mutations.md) | Windows | [test_cmp_mutation_copy_translation](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-05](compat_file_mutations.md) | Windows | [test_cmp_mutation_mkdir_translation](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-06](compat_file_mutations.md) | Windows | [test_cmp_mutation_atomic_retry](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-07](compat_file_mutations.md) | Windows | [test_cmp_mutation_atomic_exhaust](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-08](compat_file_mutations.md) | Windows | [test_cmp_mutation_atomic_terminal](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-09](compat_file_mutations.md) | Both | [test_cmp_mutation_atomic_cross_device](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-10](compat_file_mutations.md) | Both | [test_cmp_mutation_remove_nonempty](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-11](compat_file_mutations.md) | Ubuntu | [test_cmp_mutation_fallback_query](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-12](compat_file_mutations.md) | Ubuntu | [test_cmp_mutation_fallback_copy](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-13](compat_file_mutations.md) | Windows | [test_cmp_mutation_fallback_copy_error](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-14](compat_file_mutations.md) | Both | [test_cmp_mutation_fallback_rollback](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-15](compat_file_mutations.md) | Ubuntu | [test_cmp_mutation_fallback_throw](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-16](compat_file_mutations.md) | Windows | [test_cmp_mutation_untracked](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-17](compat_file_mutations.md) | Windows | [test_cmp_mutation_win_flush](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-18](compat_file_mutations.md) | Ubuntu | [test_cmp_mutation_posix_flush](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-19](compat_file_mutations.md) | Ubuntu | [test_cmp_mutation_directory_sync](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFM-20](compat_file_mutations.md) | Ubuntu | [test_cmp_mutation_directory_close](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| CFM-EXTRA-01 | Windows | [test_cmp_mutation_missing_lookup](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| CFM-EXTRA-02 | Windows | [test_cmp_mutation_mkdir_existing](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
| [CFMETA-01](compat_file_metadata.md) | Both | [test_cmp_metadata_null_type](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-02](compat_file_metadata.md) | Both | [test_cmp_metadata_type_failure](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-03](compat_file_metadata.md) | Windows | [test_cmp_metadata_directory_reparse](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-04](compat_file_metadata.md) | Ubuntu | [test_cmp_metadata_fifo](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-05](compat_file_metadata.md) | Windows | [test_cmp_metadata_details_error_5](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-06](compat_file_metadata.md) | Windows | [test_cmp_metadata_details_error_6](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-07](compat_file_metadata.md) | Ubuntu | [test_cmp_metadata_lstat_failure](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-08](compat_file_metadata.md) | Ubuntu | [test_cmp_metadata_link_target](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-09](compat_file_metadata.md) | Ubuntu | [test_cmp_metadata_link_failure](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-10](compat_file_metadata.md) | Both | [test_cmp_metadata_single_query](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-11](compat_file_metadata.md) | Both | [test_cmp_metadata_query_failure](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-12](compat_file_metadata.md) | Both | [test_cmp_metadata_invalid_owner](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-13](compat_file_metadata.md) | Both | [test_cmp_metadata_invalid_group](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-14](compat_file_metadata.md) | Both | [test_cmp_metadata_invalid_other](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-15](compat_file_metadata.md) | Windows | [test_cmp_metadata_chmod_combined](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-16](compat_file_metadata.md) | Ubuntu | [test_cmp_metadata_chmod_distinct](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-17](compat_file_metadata.md) | Windows | [test_cmp_metadata_chmod_zero_errno](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [CFMETA-18](compat_file_metadata.md) | Both | [test_cmp_metadata_chmod_denied](../../Test/Test/test_cmp_file_metadata_contracts.cpp) |
| [FAR-19](file_atomic_replace.md) | Windows | [test_cmp_mutation_safe_flush_rollback](../../Test/Test/test_cmp_file_mutation_contracts.cpp) |
