# CrossProcess and compatibility wrapper results

All 23 public cases and 25 native wrapper cases passed. Fourteen ran on both platforms, 26 on Windows only and eight on Linux only. Each checklist ID counts once.

The unfiltered Windows suite passed **18,466/18,466** (build/regression_20261219/native_cross_batch_all_complete.log) with 1,441 linked test objects, including 11 new rendering tests and 40 new CrossProcess and wrapper tests and all older registrations.

## Verification

- Windows passed 176/176 focused tests including the CrossProcess cases and related string, regex, service and error handling tests. Ubuntu under WSL passed 52/52 CrossProcess tests. The named logs are in build/regression_20261219/cross_windows.log and cross_linux.log.
- Both platforms passed production syntax checks with test hooks disabled. The Windows test manifest matched 1,441 linked test objects.
- The initial Windows run passed 39/45. Windows timeout and generic I/O failures now map to FT_ERR_IO. The public reader and writer preserve the first failure if cleanup also fails.
- The next run passed 47/49. Failing either output lock exposed early consumption. The reader now prepares both strings and locks the destinations before exchanging storage and clearing the record. The tests verify unchanged outputs and mapped bytes on failure and successful retry.
- Two existing cases were strengthened without adding to the count. CXP-S01 checks a single-bit magic corruption in test_cross_process_descriptor_wire_decode_is_transactional on both platforms. CXP-S02 checks the actual POSIX mapping size in test_cross_process_write_memory_rejects_oversized_mapping on Linux.

## New cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [CP-06](cross_process.md) | [`test_cross_process_public_prefix_eof`](../../Test/Test/test_cross_process_public.cpp) | Linux |
| [CP-07](cross_process.md) | [`test_cross_process_public_invalid_sender`](../../Test/Test/test_cross_process_public.cpp) | Windows, Linux |
| [CP-MC-01](cross_process_mapping_cleanup_followup.md) | [`test_cross_process_public_receive_close_failure`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-MC-02](cross_process_mapping_cleanup_followup.md) | [`test_cross_process_public_write_close_failure`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-MC-03](cross_process_mapping_cleanup_followup.md) | [`test_cross_process_public_receive_first_failure`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-MC-04](cross_process_mapping_cleanup_followup.md) | [`test_cross_process_public_write_first_failure`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-MC-05](cross_process_mapping_cleanup_followup.md) | [`test_cross_process_public_recovery_before_unlock_failure`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-MC-06](cross_process_mapping_cleanup_followup.md) | [`test_cross_process_public_zero_payload`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-MC-07](cross_process_mapping_cleanup_followup.md) | [`test_cross_process_public_exact_without_slot`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-RS-01](cross_process_result_followup.md) | [`test_cross_process_public_destroyed_shared_memory_name`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-RS-02](cross_process_result_followup.md) | [`test_cross_process_public_destroyed_payload`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-RS-03](cross_process_result_followup.md) | [`test_cross_process_public_retire_previous_buffers`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-RS-04](cross_process_result_followup.md) | [`test_cross_process_public_name_allocation_failure`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-RS-05](cross_process_result_followup.md) | [`test_cross_process_public_deny_shared_memory_name_publication`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-RS-06](cross_process_result_followup.md) | [`test_cross_process_public_deny_payload_publication`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-RS-07](cross_process_result_followup.md) | [`test_cross_process_public_reset_consumed`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-WIN-01](cross_process.md) | [`test_cross_process_public_receive_timeout`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-WIN-02](cross_process_windows_followup.md) | [`test_cross_process_public_write_timeout`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-WIN-03](cross_process_windows_followup.md) | [`test_cross_process_public_write_abandoned`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-WIN-04](cross_process_windows_followup.md) | [`test_cross_process_public_receive_abandoned`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-WIN-05](cross_process_windows_followup.md) | [`test_cross_process_public_oversize`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-WIN-06](cross_process_windows_followup.md) | [`test_cross_process_public_unavailable`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CP-WIN-07](cross_process_windows_followup.md) | [`test_cross_process_public_commit_before_unlock_error`](../../Test/Test/test_cross_process_public.cpp) | Windows |
| [CXP-01](compat_cross_process.md) | [`test_cmp_cross_null_output`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-02](compat_cross_process.md) | [`test_cmp_cross_short_output`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-03](compat_cross_process.md) | [`test_cmp_cross_unterminated_name`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-04](compat_cross_process.md) | [`test_cmp_cross_null_input`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-05](compat_cross_process.md) | [`test_cmp_cross_trailing_byte`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-06](compat_cross_process.md) | [`test_cmp_cross_unsupported_version`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-07](compat_cross_process.md) | [`test_cmp_cross_nonzero_reserved`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-08](compat_cross_process.md) | [`test_cmp_cross_split_send`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-09](compat_cross_process.md) | [`test_cmp_cross_zero_send`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-10](compat_cross_process.md) | [`test_cmp_cross_interrupted_write`](../../Test/Test/test_cmp_cross_process.cpp) | Linux |
| [CXP-11](compat_cross_process.md) | [`test_cmp_cross_split_receive`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-12](compat_cross_process.md) | [`test_cmp_cross_interrupted_read`](../../Test/Test/test_cmp_cross_process.cpp) | Linux |
| [CXP-13](compat_cross_process.md) | [`test_cmp_cross_receive_error`](../../Test/Test/test_cmp_cross_process.cpp) | Windows |
| [CXP-14](compat_cross_process.md) | [`test_cmp_cross_view_failure`](../../Test/Test/test_cmp_cross_process.cpp) | Windows |
| [CXP-15](compat_cross_process.md) | [`test_cmp_cross_query_failure`](../../Test/Test/test_cmp_cross_process.cpp) | Windows |
| [CXP-16](compat_cross_process.md) | [`test_cmp_cross_short_region`](../../Test/Test/test_cmp_cross_process.cpp) | Windows |
| [CXP-17](compat_cross_process.md) | [`test_cmp_cross_stat_error`](../../Test/Test/test_cmp_cross_process.cpp) | Linux |
| [CXP-18](compat_cross_process.md) | [`test_cmp_cross_mmap_error`](../../Test/Test/test_cmp_cross_process.cpp) | Linux |
| [CXP-19](compat_cross_process.md) | [`test_cmp_cross_fallback_file`](../../Test/Test/test_cmp_cross_process.cpp) | Linux |
| [CXP-20](compat_cross_process.md) | [`test_cmp_cross_clear_view`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-21](compat_cross_process.md) | [`test_cmp_cross_retry_unmap`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
| [CXP-22](compat_cross_process.md) | [`test_cmp_cross_wait_error`](../../Test/Test/test_cmp_cross_process.cpp) | Windows |
| [CXP-23](compat_cross_process.md) | [`test_cmp_cross_deadline_error`](../../Test/Test/test_cmp_cross_process.cpp) | Linux |
| [CXP-24](compat_cross_process.md) | [`test_cmp_cross_consistency_error`](../../Test/Test/test_cmp_cross_process.cpp) | Linux |
| [CXP-25](compat_cross_process.md) | [`test_cmp_cross_unlock_retry`](../../Test/Test/test_cmp_cross_process.cpp) | Windows, Linux |
