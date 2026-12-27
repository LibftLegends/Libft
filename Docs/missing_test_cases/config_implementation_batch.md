# Config regression results

The Windows build contains all **119 planned additions** (45 lifecycle or ownership cases and 74 ordinary cases). The [21 earlier tests](../../Test/Test/test_config.cpp) remain in the runner. CFM-S01 now checks the denied 128-slot optional index request and the mandatory result array. CFP-S01 previously removed the duplicate test functions so save, reload and watcher calls resolve to the library. Neither repair adds a registration.

## Verification

Three consecutive focused Windows runs passed **140/140** each. The combined Windows rerun with Encoding passed **17,521/17,521**. See the [verification history](../review_checkpoint.md#windows-regression-verification) for the earlier scheduler failure. The first ownership run passed 33/34. With a populated record and an injected lock failure, CPE-L03 found six live allocations after free. The [cleanup code](../../Modules/Config/config_parse.cpp) now releases every entry and its mutex before disposing of the table and owner, including after a generic lock failure. The exclusive ownership requirement for teardown still applies. The repeated ownership run passed 34/34. All eight modified library sources passed production syntax checks without test hooks.

The parser tests simulate a read error with a positive stream error indicator and record completed lines and close calls. The JSON snapshot fixture uses a named group. Environment tests use short synthetic lists except for CFE-O01, which uses the [serial runner](../../Modules/System_utils/test_system_utils_runner.cpp) and removes a previously absent fixture variable before checking the saved value. The merge cases check the index threshold, preferred and exact-capacity growth requests, cleanup and input ownership.

Writer tests inspect the temporary sibling and actual close result. A failed directory sync leaves the new file in place. Earlier failures preserve the previous bytes. The live watcher receives a sibling notification with the supplied user data. CFWR-01 intercepts the allocation callback because CMA routes a resize of null string storage to that callback. The other watcher cases distinguish initialization, native startup and thread launch.

Focused logs in build/regression_20261219 include config_owner_first.log, config_owner_after.log, config_environment.log, config_merge_all.log, config_writer.log and config_watch_final.log.

## Case index

| Case | Registration |
| --- | --- |
| [CFE-L01](config_merge_environment_watch.md) | [`test_config_environment_array_failure`](../../Test/Test/test_config_environment.cpp) |
| [CFE-L02](config_merge_environment_watch.md) | [`test_config_environment_first_key_denied`](../../Test/Test/test_config_environment.cpp) |
| [CFE-L03](config_merge_environment_watch.md) | [`test_config_environment_later_value_denied`](../../Test/Test/test_config_environment.cpp) |
| [CFE-L04](config_merge_environment_watch.md) | [`test_config_environment_bare_name_denied`](../../Test/Test/test_config_environment.cpp) |
| [CFE-O01](config_merge_environment_watch.md) | [`test_config_native_environment_copy`](../../Test/Test/test_config_environment.cpp) |
| [CFE-O02](config_merge_environment_watch.md) | [`test_config_environment_equals`](../../Test/Test/test_config_environment.cpp) |
| [CFE-O03](config_merge_environment_watch.md) | [`test_config_environment_empty_value`](../../Test/Test/test_config_environment.cpp) |
| [CFE-O04](config_merge_environment_watch.md) | [`test_config_environment_bare_key`](../../Test/Test/test_config_environment.cpp) |
| [CFE-O05](config_merge_environment_watch.md) | [`test_config_environment_terminated_empty`](../../Test/Test/test_config_environment.cpp) |
| [CFER-01](config_runtime_followup.md) | [`test_config_environment_source_unavailable`](../../Test/Test/test_config_environment.cpp) |
| [CFER-02](config_runtime_followup.md) | [`test_config_environment_order`](../../Test/Test/test_config_environment.cpp) |
| [CFER-03](config_runtime_followup.md) | [`test_config_environment_owner_record`](../../Test/Test/test_config_environment.cpp) |
| [CFER-04](config_runtime_followup.md) | [`test_config_environment_owner_mutex`](../../Test/Test/test_config_environment.cpp) |
| [CFER-05](config_runtime_followup.md) | [`test_config_environment_owner_native`](../../Test/Test/test_config_environment.cpp) |
| [CFER-06](config_runtime_followup.md) | [`test_config_environment_first_mutex`](../../Test/Test/test_config_environment.cpp) |
| [CFER-07](config_runtime_followup.md) | [`test_config_environment_second_mutex`](../../Test/Test/test_config_environment.cpp) |
| [CFER-08](config_runtime_followup.md) | [`test_config_environment_second_native`](../../Test/Test/test_config_environment.cpp) |
| [CFG-01](config.md) | [`test_config_reject_json_null_value`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFG-L-01](config.md) | [`test_config_first_value_limit`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CFG-L-02](config.md) | [`test_config_later_value_limit`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CFG-O-01](config.md) | [`test_config_stage_ini_sync`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFM-I01](config_merge_io_followup.md) | [`test_config_merge_null_replacement`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-I02](config_merge_io_followup.md) | [`test_config_merge_below_index_threshold`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-I03](config_merge_io_followup.md) | [`test_config_merge_at_index_threshold`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-I04](config_merge_io_followup.md) | [`test_config_merge_exact_capacity_fallback`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-I05](config_merge_io_followup.md) | [`test_config_merge_second_copy_mutex_denial`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-I06](config_merge_io_followup.md) | [`test_config_merge_append_native_mutex_denial`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L01](config_merge_environment_watch.md) | [`test_config_merge_owner_denied`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L02](config_merge_environment_watch.md) | [`test_config_merge_native_denied`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L03](config_merge_environment_watch.md) | [`test_config_merge_table_denied`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L04](config_merge_environment_watch.md) | [`test_config_merge_denied_section`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L05](config_merge_environment_watch.md) | [`test_config_merge_denied_later_key`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L06](config_merge_environment_watch.md) | [`test_config_merge_denied_value`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L07](config_merge_environment_watch.md) | [`test_config_merge_denied_replacement`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-L08](config_merge_environment_watch.md) | [`test_config_merge_both_growth_requests_fail`](../../Test/Test/test_config_merge_failures.cpp) |
| [CFM-O01](config_merge_environment_watch.md) | [`test_config_merge_both_null`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O02](config_merge_environment_watch.md) | [`test_config_merge_base_only`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O03](config_merge_environment_watch.md) | [`test_config_merge_override_only`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O04](config_merge_environment_watch.md) | [`test_config_merge_same_owner`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O05](config_merge_environment_watch.md) | [`test_config_merge_case_sensitive`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O06](config_merge_environment_watch.md) | [`test_config_merge_matching_section`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O07](config_merge_environment_watch.md) | [`test_config_merge_null_and_empty_key`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O08](config_merge_environment_watch.md) | [`test_config_merge_bad_base_table`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O09](config_merge_environment_watch.md) | [`test_config_merge_bad_override_table`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O10](config_merge_environment_watch.md) | [`test_config_merge_held_first_owner`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O11](config_merge_environment_watch.md) | [`test_config_merge_held_second_owner`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O12](config_merge_environment_watch.md) | [`test_config_merge_held_base_entry`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFM-O13](config_merge_environment_watch.md) | [`test_config_merge_held_override_entry`](../../Test/Test/test_config_merge_ownership.cpp) |
| [CFP-I01](config_merge_io_followup.md) | [`test_config_write_empty_json_bytes`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-I02](config_merge_io_followup.md) | [`test_config_stage_json_first_write`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-I03](config_merge_io_followup.md) | [`test_config_stage_json_close`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-L01](config_persistence_boundaries.md) | [`test_config_owner_allocation_denied`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L02](config_persistence_boundaries.md) | [`test_config_owner_native_denied`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L03](config_persistence_boundaries.md) | [`test_config_null_owner_prepare`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L04](config_persistence_boundaries.md) | [`test_config_repeat_owner_prepare`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L05](config_persistence_boundaries.md) | [`test_config_entry_outer_denied`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L06](config_persistence_boundaries.md) | [`test_config_entry_native_denied`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L07](config_persistence_boundaries.md) | [`test_config_repeat_entry_prepare`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L08](config_persistence_boundaries.md) | [`test_config_repeat_entry_teardown`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L09](config_persistence_boundaries.md) | [`test_config_entry_lock_failure_retry`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-L10](config_persistence_boundaries.md) | [`test_config_entry_unlock_false`](../../Test/Test/test_config_ownership.cpp) |
| [CFP-P01](config_persistence_boundaries.md) | [`test_config_parse_unclosed_header_rollback`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CFP-P02](config_persistence_boundaries.md) | [`test_config_parse_final_short_line`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CFP-P03](config_persistence_boundaries.md) | [`test_config_parse_comments_only`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CFP-P04](config_persistence_boundaries.md) | [`test_config_parse_crlf_fields`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CFP-P05](config_persistence_boundaries.md) | [`test_config_parse_clear_section`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CFP-W01](config_persistence_boundaries.md) | [`test_config_write_null_owner`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W02](config_persistence_boundaries.md) | [`test_config_write_null_path`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W03](config_persistence_boundaries.md) | [`test_config_write_bad_entries`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W04](config_persistence_boundaries.md) | [`test_config_write_lock_error_retry`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W05](config_persistence_boundaries.md) | [`test_config_write_empty_path`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W06](config_persistence_boundaries.md) | [`test_config_write_missing_parent`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W07](config_persistence_boundaries.md) | [`test_config_reject_closing_bracket`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W08](config_persistence_boundaries.md) | [`test_config_reject_equals_key`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W09](config_persistence_boundaries.md) | [`test_config_reject_semicolon_key`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W10](config_persistence_boundaries.md) | [`test_config_reject_hash_key`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W11](config_persistence_boundaries.md) | [`test_config_reject_leading_space`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W12](config_persistence_boundaries.md) | [`test_config_reject_trailing_space`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W13](config_persistence_boundaries.md) | [`test_config_reject_carriage_return`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W14](config_persistence_boundaries.md) | [`test_config_reject_empty_value`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W15](config_persistence_boundaries.md) | [`test_config_reject_json_null_key`](../../Test/Test/test_config_writer_validation.cpp) |
| [CFP-W16](config_persistence_boundaries.md) | [`test_config_stage_json_sync`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-W17](config_persistence_boundaries.md) | [`test_config_stage_ini_directory_sync`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-W18](config_persistence_boundaries.md) | [`test_config_stage_json_directory_sync`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-W19](config_persistence_boundaries.md) | [`test_config_replacement_directory_target`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-W20](config_persistence_boundaries.md) | [`test_config_stage_ini_first_write`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-W21](config_persistence_boundaries.md) | [`test_config_stage_ini_short_prefix`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-W22](config_persistence_boundaries.md) | [`test_config_stage_ini_close`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFP-W23](config_persistence_boundaries.md) | [`test_config_stage_ini_first_error_wins`](../../Test/Test/test_config_writer_stages.cpp) |
| [CFR-01](config_runtime_followup.md) | [`test_config_reload_changed_ini`](../../Test/Test/test_config_reload_and_sections.cpp) |
| [CFR-02](config_runtime_followup.md) | [`test_config_reload_removed_snapshot`](../../Test/Test/test_config_reload_and_sections.cpp) |
| [CFR-03](config_runtime_followup.md) | [`test_config_reload_null_path`](../../Test/Test/test_config_reload_and_sections.cpp) |
| [CFR-04](config_runtime_followup.md) | [`test_config_reload_changed_json`](../../Test/Test/test_config_reload_and_sections.cpp) |
| [CFV-L01](config_merge_environment_watch.md) | [`test_config_directory_name_failure`](../../Test/Test/test_config_watcher.cpp) |
| [CFV-L02](config_merge_environment_watch.md) | [`test_config_watch_object_failure`](../../Test/Test/test_config_watcher.cpp) |
| [CFV-L03](config_merge_environment_watch.md) | [`test_config_watch_context_failure`](../../Test/Test/test_config_watcher.cpp) |
| [CFV-O01](config_merge_environment_watch.md) | [`test_config_watch_null_filename`](../../Test/Test/test_config_watcher.cpp) |
| [CFV-O02](config_merge_environment_watch.md) | [`test_config_watch_null_callback`](../../Test/Test/test_config_watcher.cpp) |
| [CFV-O03](config_merge_environment_watch.md) | [`test_config_watch_absent_leaf`](../../Test/Test/test_config_watcher.cpp) |
| [CFV-O04](config_merge_environment_watch.md) | [`test_config_missing_parent_failure`](../../Test/Test/test_config_watcher.cpp) |
| [CFWR-01](config_runtime_followup.md) | [`test_config_watch_path_failure`](../../Test/Test/test_config_watcher.cpp) |
| [CFWR-02](config_runtime_followup.md) | [`test_config_watch_start_failure`](../../Test/Test/test_config_watcher.cpp) |
| [CFWR-03](config_runtime_followup.md) | [`test_config_watch_worker_failure`](../../Test/Test/test_config_watcher.cpp) |
| [CFWR-04](config_runtime_followup.md) | [`test_config_watch_sibling_forwards_user_data`](../../Test/Test/test_config_watcher.cpp) |
| [CPE-L01](config_parse_entry_followup.md) | [`test_config_null_entry_prepare`](../../Test/Test/test_config_ownership.cpp) |
| [CPE-L02](config_parse_entry_followup.md) | [`test_config_null_entry_lock_clears_flag`](../../Test/Test/test_config_ownership.cpp) |
| [CPE-L03](config_parse_entry_followup.md) | [`test_config_free_after_owner_lock_error`](../../Test/Test/test_config_ownership.cpp) |
| [CPE-O01](config_parse_entry_followup.md) | [`test_config_parse_reserve_exact_retry`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPE-O02](config_parse_entry_followup.md) | [`test_config_parse_duplicate_keys`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPE-O04](config_parse_entry_followup.md) | [`test_config_parse_empty_assignment`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPE-O05](config_parse_entry_followup.md) | [`test_config_parse_equals_in_value`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPS-L01](config_parse_failure_stages.md) | [`test_config_section_name_allocation`](../../Test/Test/test_config_reload_and_sections.cpp) |
| [CPS-L02](config_parse_failure_stages.md) | [`test_config_entry_section_copy_allocation`](../../Test/Test/test_config_reload_and_sections.cpp) |
| [CPS-L03](config_parse_failure_stages.md) | [`test_config_later_entry_outer_failure`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPS-L04](config_parse_failure_stages.md) | [`test_config_later_entry_native_failure`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPS-O01](config_parse_failure_stages.md) | [`test_config_parse_absent_leaf`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPS-O02](config_parse_failure_stages.md) | [`test_config_parse_first_read_failed`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPS-O03](config_parse_failure_stages.md) | [`test_config_parse_read_after_entry_failed`](../../Test/Test/test_config_parse_boundaries.cpp) |
| [CPS-O04](config_parse_failure_stages.md) | [`test_config_parse_read_inside_long_line_failed`](../../Test/Test/test_config_parse_boundaries.cpp) |
