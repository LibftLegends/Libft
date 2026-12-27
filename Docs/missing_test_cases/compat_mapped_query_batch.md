# Mapped storage and system query regressions

All 23 mapped-storage cases and 21 of 26 system-query cases passed on their target platforms. CSY-02, CSY-03 and CSY-10 through CSY-12 passed with a simulated sysctl callback on Ubuntu. They still require a native macOS run. Only 44 cases reduce the baseline.

## Mapped storage fixes

The first Windows run passed 22/24. The first Ubuntu run passed 18/19. Both recorded a successful callback entry without a subsequent unmap when the callback threw. Windows also reported invalid operation for a missing parent directory.

The [reader](../../Modules/Compatebility/Compatebility_storage_memory_mapped.cpp) now releases the view on normal return and exception unwinding, preserving the original callback status or exception. It recognizes both Windows file and directory absence. The [fixture](../../Test/Test/test_cmp_mapped_fixture.hpp) records the acquisition and cleanup order, verifies identity and closes any test mapping deliberately retained by the unmap-failure case.

The existing Storage test observes the injected durable sync failure before verifying that the old snapshot remains readable. Separate mapped-write cases cover the earlier view flush. The wipe test now checks both adjacent bytes after an interior wipe and still verifies the full buffer.

The unfiltered Windows suite passed **18,312/18,312** (build/regression_20261219/native_mq_batch_all_complete.log) with 1,418 linked test objects. This verifies the 37 new Windows mapped-storage and system-query registrations alongside all older tests.

## Verification

- After the fixes Windows passed 163/163 related tests and Ubuntu passed 20/20 mapped-storage checks including the caller. The Ubuntu build linked the current JSON stream writer and Storage sources.
- The combined groups passed 53/53 on Windows and 44/44 on Ubuntu through WSL. Named reruns passed 39/39 and 34/34, including the two strengthened tests.
- A build-only copy selecting the macOS CPU and memory branches passed 5/5 with simulated selectors on Ubuntu. This does not verify the native Apple ABI.
- Production syntax checks passed on Windows and Ubuntu without test hooks. Logs under build/regression_20261219 include mapped_before.log, mapped_before_failures.log, cmp_mapped_linux_before.log, mapped_after.log, cmp_mapped_fixed.log, query_windows.log, cmp_query_linux.log, cmp_query_darwin_sim.log, mq_windows_names.log and mq_linux_names.log.

## Strengthened tests

| Case | Registration |
| --- | --- |
| Storage snapshot | [`test_storage_kv_store_mapped_flush_preserves_snapshot_on_sync_failure`](../../Test/Test/test_storage_kv_store_formats.cpp) |
| CSY-S01 | [`test_encryption_secure_wipe_overwrites_bytes`](../../Test/Test/test_encryption_secure_wipe.cpp) |

## New cases

| Plan | Regression | Native coverage |
| --- | --- | --- |
| [CMR-01](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_null_path`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-02](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_null_callback`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-03](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_missing_leaf`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-04](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_missing_parent`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-05](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_empty`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-06](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_binary`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-07](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_callback_error`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-08](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_callback_exception`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-09](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_size_failed`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMR-10](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_mapping_failed`](../../Test/Test/test_cmp_mapped_read.cpp) | Windows |
| [CMR-11](compat_mapped_storage_io.md) | [`test_cmp_mapped_read_view_failed`](../../Test/Test/test_cmp_mapped_read.cpp) | Both |
| [CMW-01](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_negative`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-02](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_null`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-03](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_oversized`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-04](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_untracked`](../../Test/Test/test_cmp_mapped_write.cpp) | Windows |
| [CMW-05](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_seek_failed`](../../Test/Test/test_cmp_mapped_write.cpp) | Windows |
| [CMW-06](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_readonly`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-07](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_truncate_empty`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-08](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_binary`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-09](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_mapping_failed`](../../Test/Test/test_cmp_mapped_write.cpp) | Windows |
| [CMW-10](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_view_failed`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-11](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_flush_failed`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CMW-12](compat_mapped_storage_io.md) | [`test_cmp_mapped_write_unmap_failed`](../../Test/Test/test_cmp_mapped_write.cpp) | Both |
| [CSY-01](compat_system_queries.md) | [`test_cmp_query_windows_processors`](../../Test/Test/test_cmp_query_hardware.cpp) | Windows |
| [CSY-02](compat_system_queries.md) | [`test_cmp_query_mac_processors`](../../Test/Test/test_cmp_query_hardware.cpp) | macOS pending |
| [CSY-03](compat_system_queries.md) | [`test_cmp_query_mac_processors_failed`](../../Test/Test/test_cmp_query_hardware.cpp) | macOS pending |
| [CSY-04](compat_system_queries.md) | [`test_cmp_query_posix_processors`](../../Test/Test/test_cmp_query_hardware.cpp) | Ubuntu |
| [CSY-05](compat_system_queries.md) | [`test_cmp_query_posix_processors_failed`](../../Test/Test/test_cmp_query_hardware.cpp) | Ubuntu |
| [CSY-06](compat_system_queries.md) | [`test_cmp_query_null_memory`](../../Test/Test/test_cmp_query_hardware.cpp) | Both |
| [CSY-07](compat_system_queries.md) | [`test_cmp_query_windows_memory`](../../Test/Test/test_cmp_query_hardware.cpp) | Windows |
| [CSY-08](compat_system_queries.md) | [`test_cmp_query_windows_memory_failure`](../../Test/Test/test_cmp_query_hardware.cpp) | Windows |
| [CSY-09](compat_system_queries.md) | [`test_cmp_query_windows_memory_no_error`](../../Test/Test/test_cmp_query_hardware.cpp) | Windows |
| [CSY-10](compat_system_queries.md) | [`test_cmp_query_mac_memory`](../../Test/Test/test_cmp_query_hardware.cpp) | macOS pending |
| [CSY-11](compat_system_queries.md) | [`test_cmp_query_mac_memory_failure`](../../Test/Test/test_cmp_query_hardware.cpp) | macOS pending |
| [CSY-12](compat_system_queries.md) | [`test_cmp_query_mac_memory_no_error`](../../Test/Test/test_cmp_query_hardware.cpp) | macOS pending |
| [CSY-13](compat_system_queries.md) | [`test_cmp_query_posix_memory`](../../Test/Test/test_cmp_query_hardware.cpp) | Ubuntu |
| [CSY-14](compat_system_queries.md) | [`test_cmp_query_posix_memory_failure`](../../Test/Test/test_cmp_query_hardware.cpp) | Ubuntu |
| [CSY-15](compat_system_queries.md) | [`test_cmp_query_posix_memory_no_error`](../../Test/Test/test_cmp_query_hardware.cpp) | Ubuntu |
| [CSY-16](compat_system_queries.md) | [`test_cmp_query_posix_page_size_failure`](../../Test/Test/test_cmp_query_hardware.cpp) | Ubuntu |
| [CSY-17](compat_system_queries.md) | [`test_cmp_query_posix_page_size_no_error`](../../Test/Test/test_cmp_query_hardware.cpp) | Ubuntu |
| [CSY-18](compat_system_queries.md) | [`test_cmp_query_message_offset`](../../Test/Test/test_cmp_query_message.cpp) | Both |
| [CSY-19](compat_system_queries.md) | [`test_cmp_query_message_trim`](../../Test/Test/test_cmp_query_message.cpp) | Windows |
| [CSY-20](compat_system_queries.md) | [`test_cmp_query_message_failure`](../../Test/Test/test_cmp_query_message.cpp) | Windows |
| [CSY-21](compat_system_queries.md) | [`test_cmp_query_message_whitespace`](../../Test/Test/test_cmp_query_message.cpp) | Windows |
| [CSY-22](compat_system_queries.md) | [`test_cmp_query_utc_null`](../../Test/Test/test_cmp_query_timegm.cpp) | Both |
| [CSY-23](compat_system_queries.md) | [`test_cmp_query_utc_errno`](../../Test/Test/test_cmp_query_timegm.cpp) | Both |
| [CSY-24](compat_system_queries.md) | [`test_cmp_query_wipe_null`](../../Test/Test/test_cmp_query_secure_memzero.cpp) | Both |
| [CSY-25](compat_system_queries.md) | [`test_cmp_query_wipe_empty`](../../Test/Test/test_cmp_query_secure_memzero.cpp) | Both |
| [CSY-26](compat_system_queries.md) | [`test_cmp_query_windows_profile_priority`](../../Test/Test/test_cmp_query_home.cpp) | Windows |
