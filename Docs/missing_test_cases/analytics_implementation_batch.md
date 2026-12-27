# Analytics regression results

All **173 planned cases** have independent registrations. The original review classified 85 as lifecycle and 88 as ordinary regressions. One additional test, [`test_analytics_one_buffer_callback_cannot_overwrite_drain`](../../Test/Test/test_analytics_session_cases.cpp), exercises nested flush and producer writes during callback delivery. The net increase is **174 tests**.

## Verification

The native Windows run passed **212/212**, including the previous 38. The index below reconciles the seven checklists with source IDs. All 174 new names were checked for collisions and inclusion in compiled test objects. The production Analytics source passed a syntax-only compilation without `LIBFT_TEST_BUILD`. Logs are under `build/regression_20261219`.

| Run | Passed | Finding |
| --- | ---: | --- |
| `analytics_initial.log` | 38/108 | Inactive receiver, session or output checks and repeated initialization failed to abort |
| `analytics_guards.log` | 108/108 | Guards now precede locking and side effects |
| `analytics_ops_second.log` | 163/167 | Invalid output formats were accepted, partial runtime registration consumed IDs and both single-buffer drains missed frames |
| `analytics_ops_fixed.log` | 167/167 | Format validation, runtime registration and single-buffer delivery passed |
| `analytics_exp_fixed.log` | 195/195 | First growth selects allocation, later growth selects reallocation. Both macro configurations passed. |
| `analytics_io_first.log` | 210/211 | Worker replaced the first allocation failure with an I/O error |
| `analytics_final.log` | 212/212 | Worker preserves the drain error and the supplemental callback test passes |

The Windows abort fixture verifies the signal. Stream tests use real regular files and test-only controls for short writes, startup, flush and close errors. Threaded allocation failure targets the worker's first frame serialization request. The held questions in the [original review](analytics_module_review.md) remain outside this count.

The unfiltered Windows run passed **17,040/17,040** including legacy tests (`analytics_all_complete.log`). Four OpenSSL-dependent sources and the non-test template are excluded by this build configuration.

## Planned case index

| Checklist ID | Registration |
| --- | --- |
| [AN-EX-01](analytics_exporter_followup.md) | [`test_analytics_export_frame_json_null_output`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-02](analytics_exporter_followup.md) | [`test_analytics_export_frame_csv_null_output`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-03](analytics_exporter_followup.md) | [`test_analytics_export_trace_json_null_output`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-04](analytics_exporter_followup.md) | [`test_analytics_export_json_oversize_breakdown`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-05](analytics_exporter_followup.md) | [`test_analytics_export_csv_oversize_breakdown`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-06](analytics_exporter_followup.md) | [`test_analytics_export_null_events_nonempty`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-07](analytics_exporter_followup.md) | [`test_analytics_export_null_events_empty`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-08](analytics_exporter_followup.md) | [`test_analytics_export_json_empty_frame`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-09](analytics_exporter_followup.md) | [`test_analytics_export_csv_header_only`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-10](analytics_exporter_followup.md) | [`test_analytics_export_csv_bad_second_region`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-11](analytics_exporter_followup.md) | [`test_analytics_export_json_bad_second_region`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-12](analytics_exporter_followup.md) | [`test_analytics_export_trace_bad_second_region`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-13](analytics_exporter_followup.md) | [`test_analytics_export_json_initial_growth`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-14](analytics_exporter_followup.md) | [`test_analytics_export_json_later_growth`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-15](analytics_exporter_followup.md) | [`test_analytics_export_csv_initial_growth`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-16](analytics_exporter_followup.md) | [`test_analytics_export_csv_later_growth`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-17](analytics_exporter_followup.md) | [`test_analytics_export_trace_initial_growth`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-EX-18](analytics_exporter_followup.md) | [`test_analytics_export_trace_later_growth`](../../Test/Test/test_analytics_export_rollback.cpp) |
| [AN-I1](analytics.md) | [`test_analytics_primary_open_rollback`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-I2](analytics.md) | [`test_analytics_world_open_rollback`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-IO-01](analytics_exporter_io_followup.md) | [`test_analytics_io_primary_zero`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-02](analytics_exporter_io_followup.md) | [`test_analytics_io_csv_short_progress`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-03](analytics_exporter_io_followup.md) | [`test_analytics_io_zero_after_progress`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-04](analytics_exporter_io_followup.md) | [`test_analytics_io_world_frame_zero`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-05](analytics_exporter_io_followup.md) | [`test_analytics_io_primary_trace_zero`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-06](analytics_exporter_io_followup.md) | [`test_analytics_io_world_trace_zero`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-07](analytics_exporter_io_followup.md) | [`test_analytics_io_worker_reports_memory`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-08](analytics_exporter_io_followup.md) | [`test_analytics_io_primary_flush`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-09](analytics_exporter_io_followup.md) | [`test_analytics_io_primary_close`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-10](analytics_exporter_io_followup.md) | [`test_analytics_io_world_flush`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-11](analytics_exporter_io_followup.md) | [`test_analytics_io_world_close`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-12](analytics_exporter_io_followup.md) | [`test_analytics_io_auto_start_failure`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-13](analytics_exporter_io_followup.md) | [`test_analytics_io_explicit_start_retry`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-14](analytics_exporter_io_followup.md) | [`test_analytics_io_no_file`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-15](analytics_exporter_io_followup.md) | [`test_analytics_io_duplicate_worker`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-IO-16](analytics_exporter_io_followup.md) | [`test_analytics_io_first_error_before_flush`](../../Test/Test/test_analytics_stream_failures.cpp) |
| [AN-L5a](analytics.md) | [`test_analytics_destroy_repeated`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-L5u](analytics.md) | [`test_analytics_destroy_never_initialized`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-L6](analytics.md) | [`test_analytics_reuse_after_destroy`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-L7b](analytics.md) | [`test_analytics_runtime_reinstall`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-LA-EFC-D](analytics_lifecycle_argument_followup.md) | [`test_analytics_frame_csv_destroyed_session`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-LA-EFC-U](analytics_lifecycle_argument_followup.md) | [`test_analytics_frame_csv_fresh_session`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-LA-EFJ-D](analytics_lifecycle_argument_followup.md) | [`test_analytics_frame_json_destroyed_session`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-LA-EFJ-U](analytics_lifecycle_argument_followup.md) | [`test_analytics_frame_json_fresh_session`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-LA-ETJ-D](analytics_lifecycle_argument_followup.md) | [`test_analytics_trace_json_destroyed_session`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-LA-ETJ-U](analytics_lifecycle_argument_followup.md) | [`test_analytics_trace_json_fresh_session`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-MA-01](analytics_instrumentation_followup.md) | [`test_analytics_macro_enabled_begin_frame`](../../Test/Test/test_analytics_instrumentation_enabled.cpp) |
| [AN-MA-02](analytics_instrumentation_followup.md) | [`test_analytics_macro_enabled_end_frame`](../../Test/Test/test_analytics_instrumentation_enabled.cpp) |
| [AN-MA-03](analytics_instrumentation_followup.md) | [`test_analytics_macro_enabled_end_thread_frame`](../../Test/Test/test_analytics_instrumentation_enabled.cpp) |
| [AN-MA-04](analytics_instrumentation_followup.md) | [`test_analytics_macro_enabled_begin_scope`](../../Test/Test/test_analytics_instrumentation_enabled.cpp) |
| [AN-MA-05](analytics_instrumentation_followup.md) | [`test_analytics_macro_enabled_end_scope`](../../Test/Test/test_analytics_instrumentation_enabled.cpp) |
| [AN-MA-06](analytics_instrumentation_followup.md) | [`test_analytics_macro_disabled_begin_frame`](../../Test/Test/test_analytics_instrumentation_disabled.cpp) |
| [AN-MA-07](analytics_instrumentation_followup.md) | [`test_analytics_macro_disabled_end_frame`](../../Test/Test/test_analytics_instrumentation_disabled.cpp) |
| [AN-MA-08](analytics_instrumentation_followup.md) | [`test_analytics_macro_disabled_end_thread_frame`](../../Test/Test/test_analytics_instrumentation_disabled.cpp) |
| [AN-MA-09](analytics_instrumentation_followup.md) | [`test_analytics_macro_disabled_begin_scope`](../../Test/Test/test_analytics_instrumentation_disabled.cpp) |
| [AN-MA-10](analytics_instrumentation_followup.md) | [`test_analytics_macro_disabled_end_scope`](../../Test/Test/test_analytics_instrumentation_disabled.cpp) |
| [AN-O1a](analytics.md) | [`test_analytics_last_region_preserved`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-O1b](analytics.md) | [`test_analytics_reject_excess_buffer_count`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-O1c](analytics.md) | [`test_analytics_reject_excess_reserved_frame_exports`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-O1d](analytics.md) | [`test_analytics_reject_excess_reserved_trace_events`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-O1e](analytics.md) | [`test_analytics_reject_excess_overflow_policy`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SL-C01-D](analytics_session_lifecycle_followup.md) | [`test_analytics_clock_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-C01-U](analytics_session_lifecycle_followup.md) | [`test_analytics_clock_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-I01](analytics_session_lifecycle_followup.md) | [`test_analytics_double_initialize`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-I02](analytics_session_lifecycle_followup.md) | [`test_analytics_double_initialize_config`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-O01-D](analytics_session_lifecycle_followup.md) | [`test_analytics_frame_json_destroyed_output`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-O01-U](analytics_session_lifecycle_followup.md) | [`test_analytics_frame_json_fresh_output`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-O02-D](analytics_session_lifecycle_followup.md) | [`test_analytics_trace_json_destroyed_output`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-O02-U](analytics_session_lifecycle_followup.md) | [`test_analytics_trace_json_fresh_output`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-O03-D](analytics_session_lifecycle_followup.md) | [`test_analytics_frame_csv_destroyed_output`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-O03-U](analytics_session_lifecycle_followup.md) | [`test_analytics_frame_csv_fresh_output`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P01-D](analytics_session_lifecycle_followup.md) | [`test_analytics_runtime_register_regions_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P01-U](analytics_session_lifecycle_followup.md) | [`test_analytics_runtime_register_regions_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P02-D](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_frame_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P02-U](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_frame_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P03-D](analytics_session_lifecycle_followup.md) | [`test_analytics_end_frame_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P03-U](analytics_session_lifecycle_followup.md) | [`test_analytics_end_frame_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P04-D](analytics_session_lifecycle_followup.md) | [`test_analytics_end_thread_frame_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P04-U](analytics_session_lifecycle_followup.md) | [`test_analytics_end_thread_frame_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P05-D](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_scope_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P05-U](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_scope_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P06-D](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_scope_at_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P06-U](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_scope_at_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P07-D](analytics_session_lifecycle_followup.md) | [`test_analytics_end_scope_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P07-U](analytics_session_lifecycle_followup.md) | [`test_analytics_end_scope_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P08-D](analytics_session_lifecycle_followup.md) | [`test_analytics_end_scope_at_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P08-U](analytics_session_lifecycle_followup.md) | [`test_analytics_end_scope_at_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P09-D](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_flow_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-P09-U](analytics_session_lifecycle_followup.md) | [`test_analytics_begin_flow_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R01-D](analytics_session_lifecycle_followup.md) | [`test_analytics_start_exporter_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R01-U](analytics_session_lifecycle_followup.md) | [`test_analytics_start_exporter_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R02-D](analytics_session_lifecycle_followup.md) | [`test_analytics_set_world_active_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R02-U](analytics_session_lifecycle_followup.md) | [`test_analytics_set_world_active_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R03-D](analytics_session_lifecycle_followup.md) | [`test_analytics_register_region_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R03-U](analytics_session_lifecycle_followup.md) | [`test_analytics_register_region_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R04-D](analytics_session_lifecycle_followup.md) | [`test_analytics_set_export_callback_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R04-U](analytics_session_lifecycle_followup.md) | [`test_analytics_set_export_callback_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R05-D](analytics_session_lifecycle_followup.md) | [`test_analytics_set_trace_callback_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R05-U](analytics_session_lifecycle_followup.md) | [`test_analytics_set_trace_callback_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R06-D](analytics_session_lifecycle_followup.md) | [`test_analytics_set_enabled_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R06-U](analytics_session_lifecycle_followup.md) | [`test_analytics_set_enabled_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R07-D](analytics_session_lifecycle_followup.md) | [`test_analytics_record_scope_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R07-U](analytics_session_lifecycle_followup.md) | [`test_analytics_record_scope_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R08-D](analytics_session_lifecycle_followup.md) | [`test_analytics_record_scope_batch_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R08-U](analytics_session_lifecycle_followup.md) | [`test_analytics_record_scope_batch_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R09-D](analytics_session_lifecycle_followup.md) | [`test_analytics_note_dropped_scope_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R09-U](analytics_session_lifecycle_followup.md) | [`test_analytics_note_dropped_scope_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R10-D](analytics_session_lifecycle_followup.md) | [`test_analytics_get_region_statistics_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R10-U](analytics_session_lifecycle_followup.md) | [`test_analytics_get_region_statistics_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R11-D](analytics_session_lifecycle_followup.md) | [`test_analytics_get_region_name_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R11-U](analytics_session_lifecycle_followup.md) | [`test_analytics_get_region_name_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R12-D](analytics_session_lifecycle_followup.md) | [`test_analytics_get_region_percentile_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R12-U](analytics_session_lifecycle_followup.md) | [`test_analytics_get_region_percentile_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R13-D](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_frame_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R13-U](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_frame_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R14-D](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_frame_explicit_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R14-U](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_frame_explicit_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R15-D](analytics_session_lifecycle_followup.md) | [`test_analytics_get_latest_frame_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R15-U](analytics_session_lifecycle_followup.md) | [`test_analytics_get_latest_frame_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R16-D](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_trace_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R16-U](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_trace_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R17-D](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_trace_explicit_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R17-U](analytics_session_lifecycle_followup.md) | [`test_analytics_publish_trace_explicit_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R18-D](analytics_session_lifecycle_followup.md) | [`test_analytics_flush_exports_destroyed`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SL-R18-U](analytics_session_lifecycle_followup.md) | [`test_analytics_flush_exports_fresh`](../../Test/Test/test_analytics_session_guards.cpp) |
| [AN-SO-01](analytics_session_operations_followup.md) | [`test_analytics_null_default_config`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-02](analytics_session_operations_followup.md) | [`test_analytics_restore_all_default_fields`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-03](analytics_session_operations_followup.md) | [`test_analytics_exact_max_buffers`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-04](analytics_session_operations_followup.md) | [`test_analytics_default_buffers`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-05](analytics_session_operations_followup.md) | [`test_analytics_default_frame_reserve`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-06](analytics_session_operations_followup.md) | [`test_analytics_default_trace_reserve`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-07](analytics_session_operations_followup.md) | [`test_analytics_default_trace_cadence`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-08](analytics_session_operations_followup.md) | [`test_analytics_default_frame_cadence`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-09](analytics_session_operations_followup.md) | [`test_analytics_unknown_format_rejected_before_open`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-10](analytics_session_operations_followup.md) | [`test_analytics_register_null_name`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-11](analytics_session_operations_followup.md) | [`test_analytics_register_null_id`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-12](analytics_session_operations_followup.md) | [`test_analytics_register_long_name`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-13](analytics_session_operations_followup.md) | [`test_analytics_register_long_category`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-14](analytics_session_operations_followup.md) | [`test_analytics_register_null_category`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-15](analytics_session_operations_followup.md) | [`test_analytics_invalid_scope_region`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-16](analytics_session_operations_followup.md) | [`test_analytics_batch_null_ids`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-17](analytics_session_operations_followup.md) | [`test_analytics_batch_null_inclusive`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-18](analytics_session_operations_followup.md) | [`test_analytics_batch_null_exclusive`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-19](analytics_session_operations_followup.md) | [`test_analytics_batch_empty`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-20](analytics_session_operations_followup.md) | [`test_analytics_batch_overflow`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-21](analytics_session_operations_followup.md) | [`test_analytics_unregistered_statistics`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-22](analytics_session_operations_followup.md) | [`test_analytics_unregistered_name`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-23](analytics_session_operations_followup.md) | [`test_analytics_unregistered_percentile`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-24](analytics_session_operations_followup.md) | [`test_analytics_empty_frame_preserves_output`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-25](analytics_session_operations_followup.md) | [`test_analytics_clock_moves_backwards`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-26](analytics_session_operations_followup.md) | [`test_analytics_runtime_zero_rate`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-27](analytics_session_operations_followup.md) | [`test_analytics_runtime_invalid_region`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-28](analytics_session_operations_followup.md) | [`test_analytics_null_runtime_end`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-29](analytics_session_operations_followup.md) | [`test_analytics_null_time_output`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-30](analytics_session_operations_followup.md) | [`test_analytics_end_frame_with_open_scope`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-31](analytics_session_operations_followup.md) | [`test_analytics_end_thread_frame_with_open_scope`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-32](analytics_session_operations_followup.md) | [`test_analytics_zero_flow`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-33](analytics_session_operations_followup.md) | [`test_analytics_unknown_flow_region`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-34](analytics_session_operations_followup.md) | [`test_analytics_single_buffer_flush`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-35](analytics_session_operations_followup.md) | [`test_analytics_single_buffer_worker_shutdown`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-36](analytics_session_operations_followup.md) | [`test_analytics_runtime_no_partial_registration`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-37](analytics_session_operations_followup.md) | [`test_analytics_runtime_retry_another_session`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-38](analytics_session_operations_followup.md) | [`test_analytics_null_statistics_result`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-39](analytics_session_operations_followup.md) | [`test_analytics_null_name_result`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-40](analytics_session_operations_followup.md) | [`test_analytics_null_percentile_result`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-41](analytics_session_operations_followup.md) | [`test_analytics_null_frame_result`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-42](analytics_session_operations_followup.md) | [`test_analytics_runtime_null_registration`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-43](analytics_session_operations_followup.md) | [`test_analytics_runtime_null_token`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-44](analytics_session_operations_followup.md) | [`test_analytics_runtime_sample_pair`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-45](analytics_session_operations_followup.md) | [`test_analytics_duplicate_begin_preserves_frame`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-46](analytics_session_operations_followup.md) | [`test_analytics_scope_exact_depth`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-47](analytics_session_operations_followup.md) | [`test_analytics_end_at_empty_scope_stack`](../../Test/Test/test_analytics_session_cases.cpp) |
| [AN-SO-48](analytics_session_operations_followup.md) | [`test_analytics_thread_session_capacity_retry`](../../Test/Test/test_analytics_session_cases.cpp) |
