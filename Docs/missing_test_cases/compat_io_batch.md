# File I/O, metadata and memory protection

The 34 new registrations cover 31 planned cases, two cross-platform extensions (CIO-10 and CIO-15) and one provisional case (CIO-21). The 31 include 11 direct I/O cases, CMF-01 through CMF-19 and the promoted CIO-29. Six older bodies now check native open errors, stream-size output reset or actual page protections.

CIO-27 and FCP-C05 specify the same read-only destination failure. Both inventories counted it, and [the copy batch](file_watch_copy_batch.md) already verified FCP-C05. Retire one duplicate without crediting a second test. CIO-28 also matches FCP-C03, but CIO-28 was provisional and never counted.

## Failures and changes

- [Copy preparation](../../Modules/Compatebility/Compatebility_file_io.cpp) on Windows accepted an invalid source and truncated the disposable target. It now rejects negative descriptors before CRT conversion and rejects an unknown input handle type before truncation. Pipe input and output remain covered.
- Windows returned success for pipe size and absolute seek. The size query now requires a disk handle and stream seek rejects a pipe.
- Windows reported 18,446,744,071,562,068,011 bytes for a sparse file of 2,147,483,691 bytes. [Path metadata](../../Modules/Compatebility/Compatebility_file_ops.cpp) now uses the 64-bit CRT stat structure. Both large-file tests require sparse support before extending the logical length.
- On both platforms the combined size and modification-time query returned FT_ERR_IO for a missing file. It now reports FT_ERR_NOT_FOUND and clears both outputs. The [public file_get_size wrapper](../../Modules/File/file_status.cpp) retains FT_ERR_IO as required by FAPI-M28.
- Windows fault fixtures intercept descriptor attachment and allocation in test builds only. The page checks inspect protection without reading inaccessible memory.

The unfiltered Windows suite passed **18,268/18,268** (build/regression_20261219/native_io_batch_all_complete.log) with 1,410 linked test objects. This verifies the 32 new Windows I/O and memory registrations alongside all older tests.

## Verification

- Windows initially passed 73/78 and Ubuntu passed 53/54. After the fixes the expanded groups passed 98/98 and 68/68 respectively.
- Named reruns passed 41/41 on Windows and 33/33 on Ubuntu, including all new registrations applicable on each platform and all nine related cases below.
- All four changed production translation units passed syntax checks without test hooks on Windows and Ubuntu.
- Logs under build/regression_20261219 include io_before.log, io_before_failures.log, cmp_io_linux.log, io_after.log, cmp_io_fixed.log, io_windows_names.log and io_linux_names.log.

## Related tests

| Case | Registration |
| --- | --- |
| CIO-01 | [`test_su_open_null_path_returns_negative`](../../Test/Test/test_system_utils_additional_coverage.cpp) |
| CIO-02 | [`test_su_open_with_flags_null_path_returns_negative`](../../Test/Test/test_system_utils_additional_coverage.cpp) |
| CIO-03 | [`test_su_open_with_mode_null_path_returns_negative`](../../Test/Test/test_system_utils_additional_coverage.cpp) |
| CIO-04 | [`test_cmp_open_failure_sets_errno`](../../Test/Test/test_system_utils_file_io.cpp) |
| CIO-27 / FCP-C05 | [`test_file_copy_contract_prepare_readonly`](../../Test/Test/test_file_copy_contracts.cpp) |
| CIO-28 / FCP-C03 | [`test_file_copy_contract_prepare_pipe_output`](../../Test/Test/test_file_copy_contracts.cpp) |
| CMF stream position | [`test_cmp_file_stream_size_preserves_position`](../../Test/Test/test_system_utils_file_io.cpp) |
| CMF page protections | [`test_compatebility_cma_platform_maps_protects_restores_and_unmaps`](../../Test/Test/test_compatebility_cma_platform.cpp) |
| FAPI-M28 | [`test_file_api_size_missing`](../../Test/Test/test_file_public_contracts.cpp) |

## New cases

| Plan | Regression | Native coverage |
| --- | --- | --- |
| [CIO-05](compat_file_io.md) | [`test_cmp_io_contract_exclusive_collision`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-06](compat_file_io.md) | [`test_cmp_io_contract_mode`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Ubuntu |
| [CIO-07](compat_file_io.md) | [`test_cmp_io_contract_read_null`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-08](compat_file_io.md) | [`test_cmp_io_contract_read_zero`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-09](compat_file_io.md) | [`test_cmp_io_contract_read_eof`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-10](compat_file_io.md) | [`test_cmp_io_contract_read_bytes`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-13](compat_file_io.md) | [`test_cmp_io_contract_write_null`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-14](compat_file_io.md) | [`test_cmp_io_contract_write_limit`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-15](compat_file_io.md) | [`test_cmp_io_contract_write_bytes`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-19](compat_file_io.md) | [`test_cmp_io_contract_handle_registered`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Windows |
| [CIO-20](compat_file_io.md) | [`test_cmp_io_contract_handle_removed`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Windows |
| [CIO-21](compat_file_io.md) | [`test_cmp_io_contract_attach_failed`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Windows |
| [CIO-25](compat_file_io.md) | [`test_cmp_io_contract_invalid_destination`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CIO-26](compat_file_io.md) | [`test_cmp_io_contract_invalid_source`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Ubuntu |
| [CIO-29](compat_memory_and_file_size.md) | [`test_cmp_io_contract_invalid_source_windows`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Windows |
| [CMF-01](compat_memory_and_file_size.md) | [`test_cmp_memory_contract_zero_page`](../../Test/Test/test_cmp_memory_contracts.cpp) | Both |
| [CMF-02](compat_memory_and_file_size.md) | [`test_cmp_memory_contract_neighbor`](../../Test/Test/test_cmp_memory_contracts.cpp) | Windows |
| [CMF-03](compat_memory_and_file_size.md) | [`test_cmp_memory_contract_reserved`](../../Test/Test/test_cmp_memory_contracts.cpp) | Windows |
| [CMF-04](compat_memory_and_file_size.md) | [`test_cmp_memory_contract_interior`](../../Test/Test/test_cmp_memory_contracts.cpp) | Windows |
| [CMF-05](compat_memory_and_file_size.md) | [`test_cmp_memory_contract_allocation_failure`](../../Test/Test/test_cmp_memory_contracts.cpp) | Windows |
| [CMF-06](compat_memory_and_file_size.md) | [`test_cmp_io_contract_descriptor_null_output`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-07](compat_memory_and_file_size.md) | [`test_cmp_io_contract_negative_descriptor`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-08](compat_memory_and_file_size.md) | [`test_cmp_io_contract_empty_file`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-09](compat_memory_and_file_size.md) | [`test_cmp_io_contract_stream_null_output`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-10](compat_memory_and_file_size.md) | [`test_cmp_io_contract_pipe_size`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-11](compat_memory_and_file_size.md) | [`test_cmp_io_contract_seek_null`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-12](compat_memory_and_file_size.md) | [`test_cmp_io_contract_seek_pipe`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-13](compat_memory_and_file_size.md) | [`test_cmp_io_contract_seek_range`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-14](compat_memory_and_file_size.md) | [`test_cmp_io_contract_seek_success`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-15](compat_memory_and_file_size.md) | [`test_cmp_io_contract_sparse_descriptor`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Windows |
| [CMF-16](compat_memory_and_file_size.md) | [`test_cmp_io_contract_stat_missing`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-17](compat_memory_and_file_size.md) | [`test_cmp_io_contract_stat_no_outputs`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-18](compat_memory_and_file_size.md) | [`test_cmp_io_contract_stat_null`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Both |
| [CMF-19](compat_memory_and_file_size.md) | [`test_cmp_io_contract_sparse_metadata`](../../Test/Test/test_cmp_file_io_contracts.cpp) | Windows |
