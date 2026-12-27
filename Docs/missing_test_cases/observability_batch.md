# Observability results

All 87 checklist cases passed on Windows. The 76 portable additions also passed on Linux. The 11 Windows cases cover a verified comma-decimal thread locale and ten isolated bridge fault scenarios. OBS-L7 and OBS-O2 are represented by their detailed follow-up cases.

The unfiltered Windows suite passed **18,581/18,581** (build/regression_20261219/observability_batch_all_complete.log) with 1,448 linked test objects, including all older registrations and 115 new Windows tests across socket adapters, entropy and Observability.

## Verification

- Windows passed 113/113 focused tests. Linux under WSL passed 102/102 after rebuilding the parser dependencies from current sources. Named logs are in build/regression_20261219/obs_windows.log and obs_linux.log. Windows production compilation checks passed for all four changed sources.
- The initial histogram run passed 50/51. JSON now uses locale-independent floating-point conversion with 17 significant digits. The test verifies that the active CRT produces a comma and compares the complete JSON document against decimal-point output.
- The metric run passed 91/93 before the fix. Both exporters now normalize inconsistent failure codes before choosing a default tag. Explicit tags remain unchanged.
- The isolated bridge run passed 6/10 before the fix. All four failed map setup paths retained the bridge mutex. The initializer now releases setup resources before returning the original error. The once-initializer retry policy is unchanged.
- [OBS-BR-S01](../../Test/Test/test_observability_task_scheduler_bridge.cpp) strengthens the existing asynchronous span case with exact queue, execution and total durations and terminal worker and queue statistics. It adds no new case credit.

## New cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [OBS-01](observability.md) | [`test_observability_null_counter_output`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-BF-01](observability_bridge_failures.md) | [`test_observability_bridge_fault_plain_mutex`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BF-02](observability_bridge_failures.md) | [`test_observability_bridge_fault_map_entries`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BF-03](observability_bridge_failures.md) | [`test_observability_bridge_fault_map_occupancy`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BF-04](observability_bridge_failures.md) | [`test_observability_bridge_fault_outer_mutex`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BF-05](observability_bridge_failures.md) | [`test_observability_bridge_fault_native_mutex`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BF-06](observability_bridge_failures.md) | [`test_observability_bridge_fault_registry_growth`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BF-07](observability_bridge_failures.md) | [`test_observability_bridge_fault_replace_lock`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BF-08](observability_bridge_failures.md) | [`test_observability_bridge_fault_shutdown_lock`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BO-01](observability_bridge_failures.md) | [`test_observability_bridge_fault_grow_entries`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BO-02](observability_bridge_failures.md) | [`test_observability_bridge_fault_grow_occupancy`](../../Test/Test/test_observability_bridge_failures.cpp) | Windows |
| [OBS-BR-I01](observability_broader_followup.md) | [`test_observability_bridge_replace_exporter`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-I02](observability_broader_followup.md) | [`test_observability_bridge_self_shutdown`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-I03](observability_broader_followup.md) | [`test_observability_bridge_inactive_shutdown`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-I04](observability_broader_followup.md) | [`test_observability_bridge_restart`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-I05](observability_broader_followup.md) | [`test_observability_bridge_pending_replacement`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-I06](observability_broader_followup.md) | [`test_observability_bridge_discard_pending`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-I07](observability_broader_followup.md) | [`test_observability_bridge_overlap`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-O01](observability_broader_followup.md) | [`test_observability_bridge_started_only`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-O02](observability_broader_followup.md) | [`test_observability_bridge_submitted_only`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-BR-O03](observability_broader_followup.md) | [`test_observability_bridge_retain_timer`](../../Test/Test/test_observability_bridge_lifecycle.cpp) | Windows, Linux |
| [OBS-CT-01](observability_core_followup.md) | [`test_observability_unknown_record`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-CT-02](observability_core_followup.md) | [`test_observability_unknown_query`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-CT-03](observability_core_followup.md) | [`test_observability_unknown_reset`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-CT-04](observability_core_followup.md) | [`test_observability_partial_transfer_failure`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-CT-05](observability_core_followup.md) | [`test_observability_concurrent_counter_totals`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-GM-I01a](observability_broader_followup.md) | [`test_observability_game_missing_event_name`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-I01b](observability_broader_followup.md) | [`test_observability_game_missing_entity`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-I01c](observability_broader_followup.md) | [`test_observability_game_missing_attribute`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-I01d](observability_broader_followup.md) | [`test_observability_game_missing_unit`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-I02](observability_broader_followup.md) | [`test_observability_game_default_failure_tag`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-I03](observability_broader_followup.md) | [`test_observability_game_explicit_failure_tag`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-L01](observability_broader_followup.md) | [`test_observability_game_enable_no_exporter`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-L02](observability_broader_followup.md) | [`test_observability_game_disable_thread_safety_state`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-L03](observability_broader_followup.md) | [`test_observability_game_shutdown_state`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-GM-L04](observability_broader_followup.md) | [`test_observability_game_stop_in_flight`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-HG-01](observability_histogram_followup.md) | [`test_observability_histogram_null_target`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-02](observability_histogram_followup.md) | [`test_observability_histogram_null_storage`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-03](observability_histogram_followup.md) | [`test_observability_histogram_zero_capacity`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-04](observability_histogram_followup.md) | [`test_observability_histogram_descending_rebind`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-05](observability_histogram_followup.md) | [`test_observability_histogram_reset_seed`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-06](observability_histogram_followup.md) | [`test_observability_histogram_replace_storage`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-07](observability_histogram_followup.md) | [`test_observability_histogram_clear_null`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-08](observability_histogram_followup.md) | [`test_observability_histogram_clear_missing_storage`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-09](observability_histogram_followup.md) | [`test_observability_histogram_record_null`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-10](observability_histogram_followup.md) | [`test_observability_histogram_record_missing_storage`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-11](observability_histogram_followup.md) | [`test_observability_histogram_record_zero_capacity`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-12](observability_histogram_followup.md) | [`test_observability_histogram_negative_infinity`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-13](observability_histogram_followup.md) | [`test_observability_histogram_record_after_clear`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-14](observability_histogram_followup.md) | [`test_observability_histogram_text_null_input`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-15](observability_histogram_followup.md) | [`test_observability_histogram_text_missing_storage`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-16](observability_histogram_followup.md) | [`test_observability_histogram_text_zero_count`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-17](observability_histogram_followup.md) | [`test_observability_histogram_text_null_exporter`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-18](observability_histogram_followup.md) | [`test_observability_histogram_json_null_input`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-19](observability_histogram_followup.md) | [`test_observability_histogram_json_missing_storage`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-20](observability_histogram_followup.md) | [`test_observability_histogram_json_zero_count`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-21](observability_histogram_followup.md) | [`test_observability_histogram_json_null_exporter`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-22](observability_histogram_followup.md) | [`test_observability_histogram_text_null_name`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-23](observability_histogram_followup.md) | [`test_observability_histogram_text_null_unit`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-24](observability_histogram_followup.md) | [`test_observability_histogram_json_null_name`](../../Test/Test/test_observability_histogram.cpp) | Windows, Linux |
| [OBS-HG-25](observability_histogram_followup.md) | [`test_observability_histogram_json_comma_locale`](../../Test/Test/test_observability_histogram.cpp) | Windows |
| [OBS-L6](observability.md) | [`test_observability_isolated_module_reset`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-NM-I01](observability_broader_followup.md) | [`test_observability_networking_default_failure_tag`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-I02](observability_broader_followup.md) | [`test_observability_networking_explicit_failure_tag`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-I03](observability_broader_followup.md) | [`test_observability_networking_disabled_record_status`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-I04](observability_broader_followup.md) | [`test_observability_networking_enabled_no_exporter`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-L01](observability_broader_followup.md) | [`test_observability_networking_disabled_initialize`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-L02](observability_broader_followup.md) | [`test_observability_networking_disabled_shutdown`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-L03](observability_broader_followup.md) | [`test_observability_networking_active_registration`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-L04](observability_broader_followup.md) | [`test_observability_networking_keep_exporter`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-L05](observability_broader_followup.md) | [`test_observability_networking_replace_after_shutdown`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-NM-L06](observability_broader_followup.md) | [`test_observability_networking_stop_in_flight`](../../Test/Test/test_observability_metric_exporters.cpp) | Windows, Linux |
| [OBS-OC-01](observability_core_followup.md) | [`test_observability_clear_null_context`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OC-02](observability_core_followup.md) | [`test_observability_context_null_resource`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OC-03](observability_core_followup.md) | [`test_observability_context_null_detail`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OC-04](observability_core_followup.md) | [`test_observability_context_empty_resource`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OC-05](observability_core_followup.md) | [`test_observability_context_empty_detail`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OC-06](observability_core_followup.md) | [`test_observability_context_invalid_module`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-01](observability_core_followup.md) | [`test_observability_trace_null_event`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-02](observability_core_followup.md) | [`test_observability_trace_no_hook`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-03](observability_core_followup.md) | [`test_observability_trace_clear_hook`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-04](observability_core_followup.md) | [`test_observability_trace_set_null`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-05](observability_core_followup.md) | [`test_observability_trace_replace_inflight`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-06](observability_core_followup.md) | [`test_observability_trace_clear_inflight`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-07](observability_core_followup.md) | [`test_observability_trace_self_clear`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-08](observability_core_followup.md) | [`test_observability_trace_null_resource`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
| [OBS-OT-09](observability_core_followup.md) | [`test_observability_trace_empty_resource`](../../Test/Test/test_observability_core.cpp) | Windows, Linux |
