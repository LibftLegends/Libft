# System_utils regression batches

All 136 planned production-path additions have coverage. The 128 registrations below and the [eight locale cases](advanced_case_index.md) count once each. The 20 [test runner cases](system_utils_test_runner.md) are separate.

## Environment and health regressions

31 new planned cases passed across two focused runs. Windows passed 62/62 including 29 new cases and 33 existing tests (env_second.log). Ubuntu under WSL passed 28/28 (env_posix.log) using current sources for the affected modules linked with the existing Linux archive. The 26 shared cases count once. The earlier [eight locale cases](advanced_case_index.md) are separate.

Three strengthened tests add no registrations. SHL-S01 checks the destroyed name and initialized empty detail. SEN-S01 and SEN-S02 check allocation failure and validation before allocation.

| Plan | Registration | Platforms |
| --- | --- | --- |
| [SHL-01](system_utils_health_locale.md) | [test_system_utils_health_shared_entry_denied](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-02](system_utils_health_locale.md) | [test_system_utils_health_owned_name_denied](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-03](system_utils_health_locale.md) | [test_system_utils_health_vector_growth_denied](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-04](system_utils_health_locale.md) | [test_system_utils_health_null_name_preserves_result](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-05](system_utils_health_locale.md) | [test_system_utils_health_missing_unregister](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-06](system_utils_health_locale.md) | [test_system_utils_health_heap_order](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-07](system_utils_health_locale.md) | [test_system_utils_health_snapshot_denied](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-08](system_utils_health_locale.md) | [test_system_utils_health_detail_copy_denied](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-09](system_utils_health_locale.md) | [test_system_utils_health_stop_on_first_failure](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SHL-10](system_utils_health_locale.md) | [test_system_utils_health_register_during_snapshot](../../Test/Test/test_system_utils_health_registry.cpp) | Both |
| [SEN-01](system_utils_environment_followup.md) | [test_system_utils_environment_empty_snapshot](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SEN-02](system_utils_environment_followup.md) | [test_system_utils_environment_denied_reserve](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SEN-03](system_utils_environment_followup.md) | [test_system_utils_environment_denied_second_copy](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SEN-04](system_utils_environment_followup.md) | [test_system_utils_environment_dispose_populated](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SEN-05](system_utils_environment_followup.md) | [test_system_utils_environment_dispose_twice](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SEN-06](system_utils_environment_followup.md) | [test_system_utils_environment_no_changes](../../Test/Test/test_system_utils_env_restore.cpp) | Both |
| [SEN-07](system_utils_environment_followup.md) | [test_system_utils_environment_reject_empty_entry](../../Test/Test/test_system_utils_env_restore.cpp) | Both |
| [SEN-08](system_utils_environment_followup.md) | [test_system_utils_environment_reject_empty_key](../../Test/Test/test_system_utils_env_restore.cpp) | Ubuntu |
| [SEN-09](system_utils_environment_followup.md) | [test_system_utils_environment_reject_invalid_after_change](../../Test/Test/test_system_utils_env_restore.cpp) | Both |
| [SEN-10](system_utils_environment_followup.md) | [test_system_utils_environment_drive_entry](../../Test/Test/test_system_utils_env_restore.cpp) | Windows |
| [SEN-11](system_utils_environment_followup.md) | [test_system_utils_environment_bare_removes](../../Test/Test/test_system_utils_env_restore.cpp) | Both |
| [SEN-12](system_utils_environment_followup.md) | [test_system_utils_environment_empty_present](../../Test/Test/test_system_utils_env_restore.cpp) | Ubuntu |
| [SEN-13](system_utils_environment_followup.md) | [test_system_utils_environment_empty_removes](../../Test/Test/test_system_utils_env_restore.cpp) | Windows |
| [SEN-14](system_utils_environment_followup.md) | [test_system_utils_environment_denied_parsed_plan](../../Test/Test/test_system_utils_env_restore.cpp) | Both |
| [SEN-15](system_utils_environment_followup.md) | [test_system_utils_environment_denied_change_plan](../../Test/Test/test_system_utils_env_restore.cpp) | Both |
| [SEN-16](system_utils_environment_followup.md) | [test_system_utils_environment_partial_commit_retry](../../Test/Test/test_system_utils_env_restore.cpp) | Both |
| [SEN-17](system_utils_environment_followup.md) | [test_system_utils_environment_unset_native_error](../../Test/Test/test_system_utils_env_restore.cpp) | Windows |
| [SEN-18](system_utils_environment_followup.md) | [test_system_utils_environment_mutex_capture](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SEN-19](system_utils_environment_followup.md) | [test_system_utils_environment_mutex_restore](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SEN-20](system_utils_environment_followup.md) | [test_system_utils_environment_mutex_unlock](../../Test/Test/test_system_utils_env_capture.cpp) | Both |
| [SU-PE-01](system_utils_process_env.md) | [test_system_utils_environment_null_disposal](../../Test/Test/test_system_utils_env_capture.cpp) | Both |

## Process and service regressions

31 more planned cases passed. Windows ran 23 new cases and 12 earlier tests (35/35 in service_second.log). Ubuntu ran 28 new cases and seven earlier tests (35/35 in service_posix.log). The 20 shared cases count once. Ubuntu linked the current process, service and file I/O sources with the existing Linux archive. The tests simulate daemon detachment and stream redirection, use real PID files, and check signal restoration in child processes. SU-PE-S01 verifies the installed environment value. SSD-S01 restores the no-fork flag before asserting the result.

| Plan | Registration | Platforms |
| --- | --- | --- |
| [SSD-01](system_utils_service_followup.md) | [test_system_utils_service_stdin_failure](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SSD-02](system_utils_service_followup.md) | [test_system_utils_service_stdout_failure](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SSD-03](system_utils_service_followup.md) | [test_system_utils_service_stderr_failure](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SSD-04](system_utils_service_followup.md) | [test_system_utils_service_redirect_order](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SSD-05](system_utils_service_followup.md) | [test_system_utils_service_pid_write_failure](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SSD-06](system_utils_service_followup.md) | [test_system_utils_service_pid_close_failure](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SSD-07](system_utils_service_followup.md) | [test_system_utils_service_truncate_pid](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SSD-08](system_utils_service_followup.md) | [test_system_utils_service_missing_console](../../Test/Test/test_system_utils_service_setup.cpp) | Windows |
| [SSD-09](system_utils_service_followup.md) | [test_system_utils_service_release_denied](../../Test/Test/test_system_utils_service_setup.cpp) | Windows |
| [SSD-10](system_utils_service_followup.md) | [test_system_utils_service_first_fork](../../Test/Test/test_system_utils_service_setup.cpp) | Ubuntu |
| [SSD-11](system_utils_service_followup.md) | [test_system_utils_service_parent_return](../../Test/Test/test_system_utils_service_setup.cpp) | Ubuntu |
| [SSD-12](system_utils_service_followup.md) | [test_system_utils_service_session_failure](../../Test/Test/test_system_utils_service_setup.cpp) | Ubuntu |
| [SSD-13](system_utils_service_followup.md) | [test_system_utils_service_second_fork](../../Test/Test/test_system_utils_service_setup.cpp) | Ubuntu |
| [SSD-14](system_utils_service_followup.md) | [test_system_utils_service_final_child](../../Test/Test/test_system_utils_service_setup.cpp) | Ubuntu |
| [SSD-15](system_utils_service_followup.md) | [test_system_utils_service_hangup_rollback](../../Test/Test/test_system_utils_service_setup.cpp) | Ubuntu |
| [SSD-16](system_utils_service_followup.md) | [test_system_utils_service_hangup_clear](../../Test/Test/test_system_utils_service_setup.cpp) | Ubuntu |
| [SSD-17](system_utils_service_followup.md) | [test_system_utils_service_assertion_default](../../Test/Test/test_system_utils_service_setup.cpp) | Both |
| [SU-PE-02](system_utils_process_env.md) | [test_system_utils_process_home_exact](../../Test/Test/test_system_utils_process.cpp) | Ubuntu |
| [SU-PE-03](system_utils_process_env.md) | [test_system_utils_process_windows_home_denied](../../Test/Test/test_system_utils_home.cpp) | Windows |
| [SU-PE-04](system_utils_process_env.md) | [test_system_utils_process_abort](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-05](system_utils_process_env.md) | [test_system_utils_process_sigabrt](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-06](system_utils_process_env.md) | [test_system_utils_process_assert_true](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-07](system_utils_process_env.md) | [test_system_utils_process_assert_false](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-08](system_utils_process_env.md) | [test_system_utils_process_sigfpe](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-09](system_utils_process_env.md) | [test_system_utils_process_sigill](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-10](system_utils_process_env.md) | [test_system_utils_process_sigint](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-11](system_utils_process_env.md) | [test_system_utils_process_sigsegv](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-12](system_utils_process_env.md) | [test_system_utils_process_sigterm](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-13](system_utils_process_env.md) | [test_system_utils_process_skip_pid](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-14](system_utils_process_env.md) | [test_system_utils_process_invalid_directory](../../Test/Test/test_system_utils_process.cpp) | Both |
| [SU-PE-15](system_utils_process_env.md) | [test_system_utils_process_invalid_pid_parent](../../Test/Test/test_system_utils_process.cpp) | Both |

## Descriptor streams and resource tracers

35 new cases passed on Windows and Ubuntu. Windows also ran 29 existing tests (64/64 in stream_second.log). Ubuntu used the current stream, tracer, descriptor I/O and mutex lock sources with the existing archive (35/35 in stream_posix.log). The first Windows run exposed a collision with a compression fixture constructor. The stream fixture now has internal linkage. SU-G01c-S01 strengthens the existing negative descriptor check. SFS-L01 covers a descriptor closed independently, leaving the separate valid-descriptor close error policy open.

| Plan | Registration | Platforms |
| --- | --- | --- |
| [SFS-L01](system_utils_stream_boundaries.md) | [test_system_utils_stream_native_bad_descriptor](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L02](system_utils_stream_boundaries.md) | [test_system_utils_stream_closed_close](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L03](system_utils_stream_boundaries.md) | [test_system_utils_stream_closed_read](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L04](system_utils_stream_boundaries.md) | [test_system_utils_stream_closed_write](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L05](system_utils_stream_boundaries.md) | [test_system_utils_stream_closed_seek](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L06](system_utils_stream_boundaries.md) | [test_system_utils_stream_closed_tell](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L07](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_denied_close](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L08](system_utils_stream_boundaries.md) | [test_system_utils_stream_prepare_twice](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-L09](system_utils_stream_boundaries.md) | [test_system_utils_stream_teardown_unprepared](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M01](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_denied_read](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M02](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_denied_write](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M03](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_denied_seek](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M04](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_denied_tell](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M05](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_denied_direct](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M06](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_null](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M07](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_null_output](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M08](system_utils_stream_boundaries.md) | [test_system_utils_stream_lock_without_mutex](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M09](system_utils_stream_boundaries.md) | [test_system_utils_stream_unlock_false](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-M10](system_utils_stream_boundaries.md) | [test_system_utils_stream_prepare_null](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O01](system_utils_stream_boundaries.md) | [test_system_utils_stream_zero_read](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O02](system_utils_stream_boundaries.md) | [test_system_utils_stream_zero_write](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O03](system_utils_stream_boundaries.md) | [test_system_utils_stream_read_elements](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O04](system_utils_stream_boundaries.md) | [test_system_utils_stream_read_partial](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O05](system_utils_stream_boundaries.md) | [test_system_utils_stream_empty_read](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O06](system_utils_stream_boundaries.md) | [test_system_utils_stream_read_write_only](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O07](system_utils_stream_boundaries.md) | [test_system_utils_stream_write_elements](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O08](system_utils_stream_boundaries.md) | [test_system_utils_stream_partial_write_error](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O09](system_utils_stream_boundaries.md) | [test_system_utils_stream_seek_current](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O10](system_utils_stream_boundaries.md) | [test_system_utils_stream_seek_end](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O11](system_utils_stream_boundaries.md) | [test_system_utils_stream_seek_negative](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O12](system_utils_stream_boundaries.md) | [test_system_utils_stream_missing_flags](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SFS-O13](system_utils_stream_boundaries.md) | [test_system_utils_stream_missing_mode](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SU-G01a](system_utils_stream_tracer.md) | [test_system_utils_stream_write_retry](../../Test/Test/test_system_utils_stream_boundaries.cpp) | Both |
| [SU-TR-01](system_utils_stream_tracer.md) | [test_system_utils_tracer_insert_denied](../../Test/Test/test_system_utils_tracer_denial.cpp) | Both |
| [SU-TR-02](system_utils_stream_tracer.md) | [test_system_utils_tracer_snapshot_denied](../../Test/Test/test_system_utils_tracer_denial.cpp) | Both |

## Descriptor I/O

All 13 new cases passed on 64-bit Windows (22/22 with nine older cases in io_second.log) and Ubuntu (13/13 in io_posix_retry.log). Ubuntu linked current file I/O sources with the existing archive. IO-M25 requires a size type that can represent a value above INT64_MAX. IO-M26 remains provisional.

| Plan | Registration | Platforms |
| --- | --- | --- |
| [IO-M01](system_utils_file_io.md) | [test_system_utils_descriptor_read_null_error](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M02](system_utils_file_io.md) | [test_system_utils_descriptor_read_null_buffer](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M03](system_utils_file_io.md) | [test_system_utils_descriptor_write_readonly](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M04](system_utils_file_io.md) | [test_system_utils_descriptor_write_null_error](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M05](system_utils_file_io.md) | [test_system_utils_descriptor_open_null_error](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M23](system_utils_file_io.md) | [test_system_utils_descriptor_read_above_limit](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M24](system_utils_file_io.md) | [test_system_utils_descriptor_write_null_buffer](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M25](system_utils_file_io.md) | [test_system_utils_descriptor_write_above_limit](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M27](system_utils_file_io.md) | [test_system_utils_descriptor_open_null](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M28](system_utils_file_io.md) | [test_system_utils_descriptor_open_empty](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M29](system_utils_file_io.md) | [test_system_utils_descriptor_open_success](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-M30](system_utils_file_io.md) | [test_system_utils_descriptor_write_zero](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |
| [IO-S04](system_utils_file_io.md) | [test_system_utils_descriptor_repeated_close](../../Test/Test/test_system_utils_descriptor_errors.cpp) | Both |

## File copy and permissions

All 18 new registrations passed on Windows with 20 older tests (38/38 in copy_final.log) and Ubuntu with two existing permission tests (20/20 in copy_posix_final.log). The Ubuntu build linked current file, directory and allocator sources with the existing Linux archive. SUF-S01 now checks the independently configured permission bits.

The Windows mount in WSL reported 0777 and 0555 instead of 0640 and 0400. The POSIX permission checks now use disposable native files under /tmp. SUF-04 verifies a three-byte partial destination after the second read fails. SUF-05 verifies truncation before a failed write. The close tests inject an error after a real close to check caller behavior. They do not establish native close-error policy.

| Plan | Registration | Platforms |
| --- | --- | --- |
| [SUF-01](system_utils_file_copy_followup.md) | [test_system_utils_copy_null_target](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-02](system_utils_file_copy_followup.md) | [test_system_utils_copy_target_open_denied](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-03](system_utils_file_copy_followup.md) | [test_system_utils_copy_truncate](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-04](system_utils_file_copy_followup.md) | [test_system_utils_copy_late_read_failure](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-05](system_utils_file_copy_followup.md) | [test_system_utils_copy_write_failure](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-06](system_utils_file_copy_followup.md) | [test_system_utils_copy_source_close_failure](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-07](system_utils_file_copy_followup.md) | [test_system_utils_copy_target_close_failure](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-08](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_null_target](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-09](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_regular_source](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-10](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_blocked_root](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-11](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_prefix_denied](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-12](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_open_denied](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-13](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_child_denied](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-14](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_read_error](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-15](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_blocked_child](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-16](system_utils_file_copy_followup.md) | [test_system_utils_copy_tree_close_error](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-17](system_utils_file_copy_followup.md) | [test_system_utils_copy_permissions_missing](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
| [SUF-18](system_utils_file_copy_followup.md) | [test_system_utils_copy_permissions_change](../../Test/Test/test_system_utils_copy_boundaries.cpp) | Both |
