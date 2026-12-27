# ReadLine regression results

All 214 accepted checklist cases have passing evidence. The final batch adds 29 rendering cases, ten Windows console cases and two SQLite setup cases to the [previous 173](readline_state_batch.md). These totals exclude existing test corrections, held contract questions and aliases.

| Coverage | Planned cases | Evidence |
| --- | ---: | --- |
| Windows and Linux | 202 | Includes [Unicode](readline_unicode_batch.md), [scripted input](readline_script_batch.md), [state and registry](readline_state_batch.md) and [rendering](readline_rendering_and_edit_failures.md) |
| Windows native adapter with scripted console calls | 10 | [Session fixture](../../Test/Test/test_readline_native_child.hpp) |
| Linux with SQLite enabled | 2 | [Database setup fixture](../../Test/Test/test_readline_registry_child.hpp) |

## Verification

The Windows ReadLine group reported 252/252. Linux under WSL passed 241/241 without SQLite and 244/244 with SQLite enabled. Logs under build/regression_20261219 are rdsql_windows.log, rdrall_linux.log and rdsql_linux.log. The additional Windows registration for a real console can skip its checks and is excluded from planned coverage. Linux also ran the older SQLite round-trip test. The unfiltered Windows suite reported **19,297/19,297** (build/regression_20261219/readline_final_all_complete.log). This includes the older tests, the seven GetNextLine allocation corrections and 212 ReadLine checklist cases available in the Windows build. The two optional SQLite tests ran separately on Linux. It predates the subsequent HTML changes.

The [rendering child](../../Test/Test/test_readline_render_child.hpp) injects permanent stdout failures and records the attempted bytes. Initially 26 of 29 cases failed. The redraw helper now clears the old display width, stops on failed output and propagates errors while retaining committed edits. Completion only advances the selected index after a successful redraw. Linux verification rebuilt Printf from the current source to match the output buffering in this checkout.

The Windows session fixtures intercept console operations inside a fresh child and check the exact flag changes, read counts and allocations. They leave the physical console untouched. The SQLite fixtures use a real temporary database. They observe schema failure or deny the subsequent context allocation and verify connection closure, prior backend usability and successful retry. The optional WSL build used Ubuntu's libsqlite3-dev 3.45.1-1ubuntu2.12 extracted under the build directory.

## Case index

| Plan | Regression | Verified on |
| --- | --- | --- |
| [RDL-B01a](readline_backend_remaining_followup.md) | [test_readline_registry_history_load_unconfigured](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B01b](readline_backend_remaining_followup.md) | [test_readline_registry_history_save_unconfigured](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B01c](readline_backend_remaining_followup.md) | [test_readline_registry_history_get_unconfigured](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B02](readline_backend_remaining_followup.md) | [test_readline_registry_history_first_mutex](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B03](readline_backend_remaining_followup.md) | [test_readline_registry_history_first_context](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B04](readline_backend_remaining_followup.md) | [test_readline_registry_history_first_path](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B06](readline_backend_remaining_followup.md) | [test_readline_registry_sqlite_schema_failure](../../Test/Test/test_readline_registry_cases.cpp) | Linux with SQLite |
| [RDL-B07](readline_backend_remaining_followup.md) | [test_readline_registry_sqlite_context_failure](../../Test/Test/test_readline_registry_cases.cpp) | Linux with SQLite |
| [RDL-B08](readline_backend_remaining_followup.md) | [test_readline_registry_history_select_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B09](readline_backend_remaining_followup.md) | [test_readline_registry_history_get_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B10](readline_backend_remaining_followup.md) | [test_readline_registry_history_storage_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B11](readline_backend_remaining_followup.md) | [test_readline_registry_history_enable_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B12](readline_backend_remaining_followup.md) | [test_readline_registry_history_load_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B13](readline_backend_remaining_followup.md) | [test_readline_registry_history_save_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-B14](readline_backend_remaining_followup.md) | [test_readline_registry_history_notify_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-C01](readline_completion_ranking_followup.md) | [test_readline_registry_cycle_wrap](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-C02](readline_completion_ranking_followup.md) | [test_readline_registry_cycle_suffix](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-C03](readline_completion_ranking_followup.md) | [test_readline_registry_callback_arguments](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-C04](readline_completion_ranking_followup.md) | [test_readline_registry_replace_provider](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-H01](readline_history_input_followup.md) | [test_readline_registry_history_eviction](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-H02](readline_history_input_followup.md) | [test_readline_registry_update_denied](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K01](readline_keybinding_followup.md) | [test_readline_registry_printable_null_state](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K02](readline_keybinding_followup.md) | [test_readline_registry_printable_null_prompt](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K03](readline_keybinding_followup.md) | [test_readline_registry_backspace_null_state](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K04](readline_keybinding_followup.md) | [test_readline_registry_backspace_null_prompt](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K05](readline_keybinding_followup.md) | [test_readline_registry_escape_sequence_null_state](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K06](readline_keybinding_followup.md) | [test_readline_registry_escape_sequence_null_prompt](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K08](readline_keybinding_followup.md) | [test_readline_registry_insert_missing_buffer](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-K09](readline_keybinding_followup.md) | [test_readline_registry_replace_full](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M01](readline.md) | [test_readline_state_native_mutex_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M02](readline.md) | [test_readline_state_initial_buffer_denied](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M03](readline.md) | [test_readline_state_insert_null_state](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M04](readline.md) | [test_readline_state_insert_null_text](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M05](readline.md) | [test_readline_state_empty_insert](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M06](readline.md) | [test_readline_state_delete_null_state](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M07](readline.md) | [test_readline_state_set_cursor_null_state](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M08](readline.md) | [test_readline_state_negative_cursor](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M09a](readline.md) | [test_readline_state_cursor_null_state](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M09b](readline.md) | [test_readline_state_cursor_null_output](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M10a](readline.md) | [test_readline_state_buffer_null_state](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M10b](readline.md) | [test_readline_state_buffer_null_output](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M11](readline.md) | [test_readline_state_get_cursor_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M12](readline.md) | [test_readline_state_refresh_success](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M13a](readline.md) | [test_readline_state_refresh_null_state](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M13b](readline.md) | [test_readline_state_refresh_null_prompt](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RDL-M14](readline.md) | [test_readline_registry_null_binding](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M15](readline.md) | [test_readline_registry_new_full](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M16](readline.md) | [test_readline_registry_null_handled](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M17](readline.md) | [test_readline_registry_callback_error](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M18](readline.md) | [test_readline_registry_null_candidate](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M19](readline.md) | [test_readline_registry_duplicate_denied](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M20](readline.md) | [test_readline_registry_null_count](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M21a](readline.md) | [test_readline_registry_negative_index](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M21b](readline.md) | [test_readline_registry_past_end](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M22a](readline.md) | [test_readline_registry_null_buffer](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M22b](readline.md) | [test_readline_registry_null_prefix](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M23](readline.md) | [test_readline_registry_failed_provider_rollback](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M24](readline.md) | [test_readline_registry_history_name](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M25](readline.md) | [test_readline_registry_history_null_name](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M26](readline.md) | [test_readline_registry_history_unknown](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M27](readline.md) | [test_readline_registry_history_null_location](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M28](readline.md) | [test_readline_registry_history_path_allocation](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M29](readline.md) | [test_readline_registry_history_null_storage](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M30](readline.md) | [test_readline_registry_history_missing_file](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M31](readline.md) | [test_readline_registry_null_query](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M32](readline.md) | [test_readline_registry_missing_index](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M33](readline.md) | [test_readline_registry_empty_query](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M34](readline.md) | [test_readline_registry_full_dynamic_list](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M35](readline.md) | [test_readline_registry_full_static_list](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDL-M36](readline.md) | [test_readline_registry_clear_history](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RDN-01](readline_native_session_followup.md) | [test_readline_native_mode_fresh](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-02](readline_native_session_followup.md) | [test_readline_native_mode_prebuilt](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-03](readline_native_session_followup.md) | [test_readline_native_lock_fresh](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-04](readline_native_session_followup.md) | [test_readline_native_lock_prebuilt](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-05](readline_native_session_followup.md) | [test_readline_native_buffer_denied](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-06](readline_native_session_followup.md) | [test_readline_native_registry_fresh](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-07](readline_native_session_followup.md) | [test_readline_native_registry_prebuilt](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-08](readline_native_session_followup.md) | [test_readline_native_session_eof](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-09](readline_native_session_followup.md) | [test_readline_native_session_read_error](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-10](readline_native_session_followup.md) | [test_readline_native_session_accept](../../Test/Test/test_readline_registry_cases.cpp) | Windows |
| [RDN-11](readline_native_session_followup.md) | [test_readline_script_null_output](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDN-12](readline_native_session_followup.md) | [test_readline_script_escape_key](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDN-13](readline_native_session_followup.md) | [test_readline_script_key_eof](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDN-14](readline_native_session_followup.md) | [test_readline_script_key_error](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-01](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_u1100](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-02](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_u1f600](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-03](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_u0085](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-04](readline_unicode_navigation_followup.md) | [test_readline_script_left_cluster](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-05](readline_unicode_navigation_followup.md) | [test_readline_script_right_cluster](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-06](readline_unicode_navigation_followup.md) | [test_readline_script_left_wide](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-07](readline_unicode_navigation_followup.md) | [test_readline_script_down_to_draft](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-08](readline_unicode_navigation_followup.md) | [test_readline_script_up_at_oldest](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-09](readline_unicode_navigation_followup.md) | [test_readline_script_down_at_draft](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-10](readline_unicode_navigation_followup.md) | [test_readline_script_unknown_cancels](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-11](readline_unicode_navigation_followup.md) | [test_readline_script_right_wide](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-12](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_u2329](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-13](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_uac00](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-14](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_uf900](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-15](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_ufe10](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-16](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_ufe30](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-17](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_uff10](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-18](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_uffe0](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-19](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_u1f9d0](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-20](readline_unicode_navigation_followup.md) | [test_readline_utf8_width_u20000](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-21](readline_unicode_navigation_followup.md) | [test_readline_script_left_at_zero](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-22](readline_unicode_navigation_followup.md) | [test_readline_script_right_at_end](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-23](readline_unicode_navigation_followup.md) | [test_readline_script_non_csi](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-24](readline_unicode_navigation_followup.md) | [test_readline_script_down_to_newer](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-25](readline_unicode_navigation_followup.md) | [test_readline_script_two_bytes](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-26](readline_unicode_navigation_followup.md) | [test_readline_script_three_bytes](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-27](readline_unicode_navigation_followup.md) | [test_readline_script_backspace_cluster](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RDU-28](readline_unicode_navigation_followup.md) | [test_readline_utf8_columns_null_input](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-29](readline_unicode_navigation_followup.md) | [test_readline_utf8_columns_null_output](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-30](readline_unicode_navigation_followup.md) | [test_readline_utf8_metrics_null_state](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-31](readline_unicode_navigation_followup.md) | [test_readline_utf8_metrics_missing_buffer](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-32](readline_unicode_navigation_followup.md) | [test_readline_utf8_previous_null_buffer](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-33](readline_unicode_navigation_followup.md) | [test_readline_utf8_previous_null_start](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-34](readline_unicode_navigation_followup.md) | [test_readline_utf8_previous_null_end](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-35](readline_unicode_navigation_followup.md) | [test_readline_utf8_previous_null_width](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-36](readline_unicode_navigation_followup.md) | [test_readline_utf8_next_null_buffer](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-37](readline_unicode_navigation_followup.md) | [test_readline_utf8_next_null_start](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-38](readline_unicode_navigation_followup.md) | [test_readline_utf8_next_null_end](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-39](readline_unicode_navigation_followup.md) | [test_readline_utf8_next_null_width](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-40](readline_unicode_navigation_followup.md) | [test_readline_utf8_previous_at_begin](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RDU-41](readline_unicode_navigation_followup.md) | [test_readline_utf8_next_negative_cursor](../../Test/Test/test_readline_utf8.cpp) | Windows and Linux |
| [RLEF-01](readline_event_and_recall_failures.md) | [test_readline_script_suffix_full](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-02](readline_event_and_recall_failures.md) | [test_readline_script_suffix_split](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-03](readline_event_and_recall_failures.md) | [test_readline_script_suffix_empty](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-04](readline_event_and_recall_failures.md) | [test_readline_script_suffix_partial](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-05](readline_event_and_recall_failures.md) | [test_readline_script_suffix_error](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-06](readline_event_and_recall_failures.md) | [test_readline_script_suffix_partial_error](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-07](readline_event_and_recall_failures.md) | [test_readline_script_handler_eof](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-08](readline_event_and_recall_failures.md) | [test_readline_script_handler_error](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-09](readline_event_and_recall_failures.md) | [test_readline_script_up_resize](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-10](readline_event_and_recall_failures.md) | [test_readline_script_down_resize](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-11](readline_event_and_recall_failures.md) | [test_readline_script_search_resize](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-12](readline_event_and_recall_failures.md) | [test_readline_script_search_null_state](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-13](readline_event_and_recall_failures.md) | [test_readline_script_search_null_prompt](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-14](readline_event_and_recall_failures.md) | [test_readline_script_search_snapshot_denied](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-15](readline_event_and_recall_failures.md) | [test_readline_script_search_eof](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-16](readline_event_and_recall_failures.md) | [test_readline_script_search_read_error](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-17](readline_event_and_recall_failures.md) | [test_readline_script_search_escape](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-18](readline_event_and_recall_failures.md) | [test_readline_script_search_ctrl_g](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-19](readline_event_and_recall_failures.md) | [test_readline_script_search_erase_query](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-20](readline_event_and_recall_failures.md) | [test_readline_script_search_earlier](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-21](readline_event_and_recall_failures.md) | [test_readline_script_tab_null_state](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-22](readline_event_and_recall_failures.md) | [test_readline_script_tab_null_prompt](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-23](readline_event_and_recall_failures.md) | [test_readline_script_tab_empty_word](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-24](readline_event_and_recall_failures.md) | [test_readline_script_tab_no_match](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-25](readline_event_and_recall_failures.md) | [test_readline_script_tab_dynamic_count_lock](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLEF-26](readline_event_and_recall_failures.md) | [test_readline_script_tab_merged_limit](../../Test/Test/test_readline_script.cpp) | Windows and Linux |
| [RLR-01](readline_rendering_and_edit_failures.md) | [test_readline_render_null_prompt](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-02](readline_rendering_and_edit_failures.md) | [test_readline_render_one_row](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-03](readline_rendering_and_edit_failures.md) | [test_readline_render_wrapped_rows](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-04](readline_rendering_and_edit_failures.md) | [test_readline_render_first_return](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-05](readline_rendering_and_edit_failures.md) | [test_readline_render_first_erase](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-06](readline_rendering_and_edit_failures.md) | [test_readline_render_cursor_up](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-07](readline_rendering_and_edit_failures.md) | [test_readline_render_last_return](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-08](readline_rendering_and_edit_failures.md) | [test_readline_render_delegated_erase](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-09](readline_rendering_and_edit_failures.md) | [test_readline_render_refresh_clear](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-10](readline_rendering_and_edit_failures.md) | [test_readline_render_refresh_text](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-11](readline_rendering_and_edit_failures.md) | [test_readline_render_refresh_move](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-12](readline_rendering_and_edit_failures.md) | [test_readline_render_printable_clear](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-13](readline_rendering_and_edit_failures.md) | [test_readline_render_printable_text](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-14](readline_rendering_and_edit_failures.md) | [test_readline_render_printable_move](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-15](readline_rendering_and_edit_failures.md) | [test_readline_render_backspace_clear](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-16](readline_rendering_and_edit_failures.md) | [test_readline_render_backspace_text](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-17](readline_rendering_and_edit_failures.md) | [test_readline_render_backspace_move](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-18](readline_rendering_and_edit_failures.md) | [test_readline_render_tab_clear](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-19](readline_rendering_and_edit_failures.md) | [test_readline_render_tab_text](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-20](readline_rendering_and_edit_failures.md) | [test_readline_render_tab_move](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-21](readline_rendering_and_edit_failures.md) | [test_readline_render_left](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-22](readline_rendering_and_edit_failures.md) | [test_readline_render_right](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-23](readline_rendering_and_edit_failures.md) | [test_readline_render_up](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-24](readline_rendering_and_edit_failures.md) | [test_readline_render_down_draft](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-25](readline_rendering_and_edit_failures.md) | [test_readline_render_down_entry](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-26](readline_rendering_and_edit_failures.md) | [test_readline_render_search](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-27](readline_rendering_and_edit_failures.md) | [test_readline_render_shrink_refresh](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-28](readline_rendering_and_edit_failures.md) | [test_readline_render_shrink_delete](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLR-29](readline_rendering_and_edit_failures.md) | [test_readline_render_shrink_completion](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-01](readline_state_and_registry_faults.md) | [test_readline_state_insert_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-02](readline_state_and_registry_faults.md) | [test_readline_state_delete_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-03](readline_state_and_registry_faults.md) | [test_readline_state_set_cursor_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-04](readline_state_and_registry_faults.md) | [test_readline_state_get_buffer_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-05](readline_state_and_registry_faults.md) | [test_readline_state_refresh_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-06](readline_state_and_registry_faults.md) | [test_readline_state_printable_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-07](readline_state_and_registry_faults.md) | [test_readline_state_backspace_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-08](readline_state_and_registry_faults.md) | [test_readline_state_escape_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-09](readline_state_and_registry_faults.md) | [test_readline_state_tab_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-10](readline_state_and_registry_faults.md) | [test_readline_state_search_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-11](readline_state_and_registry_faults.md) | [test_readline_state_reset_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-12](readline_state_and_registry_faults.md) | [test_readline_state_prepare_null](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-13](readline_state_and_registry_faults.md) | [test_readline_state_prepare_again](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-14](readline_state_and_registry_faults.md) | [test_readline_state_lock_null](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-15](readline_state_and_registry_faults.md) | [test_readline_state_lock_disabled](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-16](readline_state_and_registry_faults.md) | [test_readline_state_direct_lock_failure](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-17](readline_state_and_registry_faults.md) | [test_readline_state_unlock_null](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-18](readline_state_and_registry_faults.md) | [test_readline_state_unlock_without_token](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-19](readline_state_and_registry_faults.md) | [test_readline_state_teardown_preserves_editor](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-20](readline_state_and_registry_faults.md) | [test_readline_state_resize_missing_owner](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-21](readline_state_and_registry_faults.md) | [test_readline_state_resize_missing_capacity](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-22](readline_state_and_registry_faults.md) | [test_readline_state_resize_zero](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-23](readline_state_and_registry_faults.md) | [test_readline_state_resize_from_null](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-24](readline_state_and_registry_faults.md) | [test_readline_state_resize_grow](../../Test/Test/test_readline_editor.cpp) | Windows and Linux |
| [RLSF-25](readline_state_and_registry_faults.md) | [test_readline_registry_first_lock_setup](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-26](readline_state_and_registry_faults.md) | [test_readline_registry_bind_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-27](readline_state_and_registry_faults.md) | [test_readline_registry_unbind_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-28](readline_state_and_registry_faults.md) | [test_readline_registry_dispatch_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-29](readline_state_and_registry_faults.md) | [test_readline_registry_provider_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-30](readline_state_and_registry_faults.md) | [test_readline_registry_candidate_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-31](readline_state_and_registry_faults.md) | [test_readline_registry_clear_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-32](readline_state_and_registry_faults.md) | [test_readline_registry_prepare_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-33](readline_state_and_registry_faults.md) | [test_readline_registry_count_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
| [RLSF-34](readline_state_and_registry_faults.md) | [test_readline_registry_lookup_lock](../../Test/Test/test_readline_registry_cases.cpp) | Windows and Linux |
