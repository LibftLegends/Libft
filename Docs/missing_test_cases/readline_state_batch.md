# ReadLine state, registry and history results

102 new cases and one existing test correction passed. With [26 Unicode helpers](readline_unicode_batch.md) and [45 scripted cases](readline_script_batch.md), 173 of 214 planned cases are verified. RLR-01 through 29, RDN-01 through 10 and RDL-B06/B07 subsequently passed in the [final batch](readline_final_batch.md).

| Group | Added |
| --- | ---: |
| Public ReadLine API | 41 |
| State and registry failures | 34 |
| Key handler guards and full registry replacement | 8 |
| History eviction and allocation | 2 |
| Completion ranking and providers | 4 |
| History backend setup and locking | 13 |

RDL-K07 adds a cursor assertion to [the existing insertion test](../../Test/Test/test_readline_insert_text.cpp) and receives no additional credit. RDL-B05 is covered by RDL-M27.

## Verification

The unfiltered Windows suite reported **19,258/19,258** (build/regression_20261219/readline_state_all_complete.log) with 1,475 linked test objects. This includes the older tests, the seven GetNextLine allocation corrections and the first 173 ReadLine cases. It predates the 29 rendering cases.

The ReadLine filter reported 213/213 on Windows and 212/212 under WSL. All 212 shared names matched, including every new test and the strengthened insertion test. The additional Windows registration can skip real console checks. It receives no native verification credit. See build/regression_20261219/rdstate_windows.log and rdstate_linux.log. Both platforms also passed production syntax checks of the ReadLine sources and recursive mutex.

The editor tests check recovery after targeted lock failures. Native mutex storage uses the system allocator, so a test-only release observer checks the native address separately from the tracked wrapper and line buffer. The isolated [registry child](../../Test/Test/test_readline_registry_child.hpp) starts before suite initialization and returns a distinct exit status at each failed check. Call counts distinguish backend lock rejection from an attempted operation.

Both platforms initially failed RDL-M23. A provider could add a candidate and return an error while leaving the candidate live. Direct preparation now clears those candidates before returning the error. The test checks both candidate count and tracked live allocations before fixture cleanup.

## Case mapping

| Plan | Regression |
| --- | --- |
| [RDL-B01a](readline_backend_remaining_followup.md) | [test_readline_registry_history_load_unconfigured](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B01b](readline_backend_remaining_followup.md) | [test_readline_registry_history_save_unconfigured](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B01c](readline_backend_remaining_followup.md) | [test_readline_registry_history_get_unconfigured](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B02](readline_backend_remaining_followup.md) | [test_readline_registry_history_first_mutex](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B03](readline_backend_remaining_followup.md) | [test_readline_registry_history_first_context](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B04](readline_backend_remaining_followup.md) | [test_readline_registry_history_first_path](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B08](readline_backend_remaining_followup.md) | [test_readline_registry_history_select_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B09](readline_backend_remaining_followup.md) | [test_readline_registry_history_get_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B10](readline_backend_remaining_followup.md) | [test_readline_registry_history_storage_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B11](readline_backend_remaining_followup.md) | [test_readline_registry_history_enable_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B12](readline_backend_remaining_followup.md) | [test_readline_registry_history_load_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B13](readline_backend_remaining_followup.md) | [test_readline_registry_history_save_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-B14](readline_backend_remaining_followup.md) | [test_readline_registry_history_notify_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-C01](readline_completion_ranking_followup.md) | [test_readline_registry_cycle_wrap](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-C02](readline_completion_ranking_followup.md) | [test_readline_registry_cycle_suffix](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-C03](readline_completion_ranking_followup.md) | [test_readline_registry_callback_arguments](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-C04](readline_completion_ranking_followup.md) | [test_readline_registry_replace_provider](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-H01](readline_history_input_followup.md) | [test_readline_registry_history_eviction](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-H02](readline_history_input_followup.md) | [test_readline_registry_update_denied](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K01](readline_keybinding_followup.md) | [test_readline_registry_printable_null_state](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K02](readline_keybinding_followup.md) | [test_readline_registry_printable_null_prompt](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K03](readline_keybinding_followup.md) | [test_readline_registry_backspace_null_state](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K04](readline_keybinding_followup.md) | [test_readline_registry_backspace_null_prompt](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K05](readline_keybinding_followup.md) | [test_readline_registry_escape_sequence_null_state](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K06](readline_keybinding_followup.md) | [test_readline_registry_escape_sequence_null_prompt](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K08](readline_keybinding_followup.md) | [test_readline_registry_insert_missing_buffer](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-K09](readline_keybinding_followup.md) | [test_readline_registry_replace_full](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M01](readline.md) | [test_readline_state_native_mutex_failure](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M02](readline.md) | [test_readline_state_initial_buffer_denied](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M03](readline.md) | [test_readline_state_insert_null_state](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M04](readline.md) | [test_readline_state_insert_null_text](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M05](readline.md) | [test_readline_state_empty_insert](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M06](readline.md) | [test_readline_state_delete_null_state](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M07](readline.md) | [test_readline_state_set_cursor_null_state](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M08](readline.md) | [test_readline_state_negative_cursor](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M09a](readline.md) | [test_readline_state_cursor_null_state](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M09b](readline.md) | [test_readline_state_cursor_null_output](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M10a](readline.md) | [test_readline_state_buffer_null_state](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M10b](readline.md) | [test_readline_state_buffer_null_output](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M11](readline.md) | [test_readline_state_get_cursor_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M12](readline.md) | [test_readline_state_refresh_success](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M13a](readline.md) | [test_readline_state_refresh_null_state](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M13b](readline.md) | [test_readline_state_refresh_null_prompt](../../Test/Test/test_readline_editor.cpp) |
| [RDL-M14](readline.md) | [test_readline_registry_null_binding](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M15](readline.md) | [test_readline_registry_new_full](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M16](readline.md) | [test_readline_registry_null_handled](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M17](readline.md) | [test_readline_registry_callback_error](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M18](readline.md) | [test_readline_registry_null_candidate](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M19](readline.md) | [test_readline_registry_duplicate_denied](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M20](readline.md) | [test_readline_registry_null_count](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M21a](readline.md) | [test_readline_registry_negative_index](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M21b](readline.md) | [test_readline_registry_past_end](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M22a](readline.md) | [test_readline_registry_null_buffer](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M22b](readline.md) | [test_readline_registry_null_prefix](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M23](readline.md) | [test_readline_registry_failed_provider_rollback](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M24](readline.md) | [test_readline_registry_history_name](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M25](readline.md) | [test_readline_registry_history_null_name](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M26](readline.md) | [test_readline_registry_history_unknown](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M27](readline.md) | [test_readline_registry_history_null_location](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M28](readline.md) | [test_readline_registry_history_path_allocation](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M29](readline.md) | [test_readline_registry_history_null_storage](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M30](readline.md) | [test_readline_registry_history_missing_file](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M31](readline.md) | [test_readline_registry_null_query](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M32](readline.md) | [test_readline_registry_missing_index](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M33](readline.md) | [test_readline_registry_empty_query](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M34](readline.md) | [test_readline_registry_full_dynamic_list](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M35](readline.md) | [test_readline_registry_full_static_list](../../Test/Test/test_readline_registry_cases.cpp) |
| [RDL-M36](readline.md) | [test_readline_registry_clear_history](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-01](readline_state_and_registry_faults.md) | [test_readline_state_insert_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-02](readline_state_and_registry_faults.md) | [test_readline_state_delete_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-03](readline_state_and_registry_faults.md) | [test_readline_state_set_cursor_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-04](readline_state_and_registry_faults.md) | [test_readline_state_get_buffer_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-05](readline_state_and_registry_faults.md) | [test_readline_state_refresh_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-06](readline_state_and_registry_faults.md) | [test_readline_state_printable_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-07](readline_state_and_registry_faults.md) | [test_readline_state_backspace_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-08](readline_state_and_registry_faults.md) | [test_readline_state_escape_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-09](readline_state_and_registry_faults.md) | [test_readline_state_tab_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-10](readline_state_and_registry_faults.md) | [test_readline_state_search_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-11](readline_state_and_registry_faults.md) | [test_readline_state_reset_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-12](readline_state_and_registry_faults.md) | [test_readline_state_prepare_null](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-13](readline_state_and_registry_faults.md) | [test_readline_state_prepare_again](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-14](readline_state_and_registry_faults.md) | [test_readline_state_lock_null](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-15](readline_state_and_registry_faults.md) | [test_readline_state_lock_disabled](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-16](readline_state_and_registry_faults.md) | [test_readline_state_direct_lock_failure](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-17](readline_state_and_registry_faults.md) | [test_readline_state_unlock_null](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-18](readline_state_and_registry_faults.md) | [test_readline_state_unlock_without_token](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-19](readline_state_and_registry_faults.md) | [test_readline_state_teardown_preserves_editor](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-20](readline_state_and_registry_faults.md) | [test_readline_state_resize_missing_owner](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-21](readline_state_and_registry_faults.md) | [test_readline_state_resize_missing_capacity](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-22](readline_state_and_registry_faults.md) | [test_readline_state_resize_zero](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-23](readline_state_and_registry_faults.md) | [test_readline_state_resize_from_null](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-24](readline_state_and_registry_faults.md) | [test_readline_state_resize_grow](../../Test/Test/test_readline_editor.cpp) |
| [RLSF-25](readline_state_and_registry_faults.md) | [test_readline_registry_first_lock_setup](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-26](readline_state_and_registry_faults.md) | [test_readline_registry_bind_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-27](readline_state_and_registry_faults.md) | [test_readline_registry_unbind_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-28](readline_state_and_registry_faults.md) | [test_readline_registry_dispatch_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-29](readline_state_and_registry_faults.md) | [test_readline_registry_provider_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-30](readline_state_and_registry_faults.md) | [test_readline_registry_candidate_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-31](readline_state_and_registry_faults.md) | [test_readline_registry_clear_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-32](readline_state_and_registry_faults.md) | [test_readline_registry_prepare_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-33](readline_state_and_registry_faults.md) | [test_readline_registry_count_lock](../../Test/Test/test_readline_registry_cases.cpp) |
| [RLSF-34](readline_state_and_registry_faults.md) | [test_readline_registry_lookup_lock](../../Test/Test/test_readline_registry_cases.cpp) |
