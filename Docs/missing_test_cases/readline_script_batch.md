# ReadLine scripted input and editing

45 additional cases passed. Together with [26 helper cases](readline_unicode_batch.md), this covers all 41 Unicode cases, all 26 event and recall cases and four direct key reads. The ten native session cases remain separate.

The focused run passed 45/45 on each platform. After fixture repairs the ReadLine filter reported 111/111 on Windows and 110/110 under WSL. The 110 shared names match. The Windows-only repeated raw mode test can skip its real console assertions and earns no native verification credit here. Logs are in build/regression_20261219/rdall_windows.log and rdall_linux.log. Both platforms also compiled the production ReadLine sources in syntax-only mode with test hooks disabled.

## Findings

Both platforms initially failed all three non-ASCII sessions. Unbound bytes above ASCII now reach the existing printable handler. The tests check exact accepted bytes, display columns and a combining cluster rendered before Backspace. Malformed input policy remains separate.

The Windows run exposed four stale history indices and a repeated Ctrl-R that kept the latest match. Search now restores draft text, byte cursor, display metrics and history index together. Repeating Ctrl-R steps back from the current match. The allocation tests only reject growth of the exact edit buffer, avoiding unrelated reallocation during redraw.

## Scripted cases

| Plan | [Regression](../../Test/Test/test_readline_script.cpp) |
| --- | --- |
| [RDN-11](readline_native_session_followup.md) | `test_readline_script_null_output` |
| [RDN-12](readline_native_session_followup.md) | `test_readline_script_escape_key` |
| [RDN-13](readline_native_session_followup.md) | `test_readline_script_key_eof` |
| [RDN-14](readline_native_session_followup.md) | `test_readline_script_key_error` |
| [RDU-04](readline_unicode_navigation_followup.md) | `test_readline_script_left_cluster` |
| [RDU-05](readline_unicode_navigation_followup.md) | `test_readline_script_right_cluster` |
| [RDU-06](readline_unicode_navigation_followup.md) | `test_readline_script_left_wide` |
| [RDU-07](readline_unicode_navigation_followup.md) | `test_readline_script_down_to_draft` |
| [RDU-08](readline_unicode_navigation_followup.md) | `test_readline_script_up_at_oldest` |
| [RDU-09](readline_unicode_navigation_followup.md) | `test_readline_script_down_at_draft` |
| [RDU-10](readline_unicode_navigation_followup.md) | `test_readline_script_unknown_cancels` |
| [RDU-11](readline_unicode_navigation_followup.md) | `test_readline_script_right_wide` |
| [RDU-21](readline_unicode_navigation_followup.md) | `test_readline_script_left_at_zero` |
| [RDU-22](readline_unicode_navigation_followup.md) | `test_readline_script_right_at_end` |
| [RDU-23](readline_unicode_navigation_followup.md) | `test_readline_script_non_csi` |
| [RDU-24](readline_unicode_navigation_followup.md) | `test_readline_script_down_to_newer` |
| [RDU-25](readline_unicode_navigation_followup.md) | `test_readline_script_two_bytes` |
| [RDU-26](readline_unicode_navigation_followup.md) | `test_readline_script_three_bytes` |
| [RDU-27](readline_unicode_navigation_followup.md) | `test_readline_script_backspace_cluster` |
| [RLEF-01](readline_event_and_recall_failures.md) | `test_readline_script_suffix_full` |
| [RLEF-02](readline_event_and_recall_failures.md) | `test_readline_script_suffix_split` |
| [RLEF-03](readline_event_and_recall_failures.md) | `test_readline_script_suffix_empty` |
| [RLEF-04](readline_event_and_recall_failures.md) | `test_readline_script_suffix_partial` |
| [RLEF-05](readline_event_and_recall_failures.md) | `test_readline_script_suffix_error` |
| [RLEF-06](readline_event_and_recall_failures.md) | `test_readline_script_suffix_partial_error` |
| [RLEF-07](readline_event_and_recall_failures.md) | `test_readline_script_handler_eof` |
| [RLEF-08](readline_event_and_recall_failures.md) | `test_readline_script_handler_error` |
| [RLEF-09](readline_event_and_recall_failures.md) | `test_readline_script_up_resize` |
| [RLEF-10](readline_event_and_recall_failures.md) | `test_readline_script_down_resize` |
| [RLEF-11](readline_event_and_recall_failures.md) | `test_readline_script_search_resize` |
| [RLEF-12](readline_event_and_recall_failures.md) | `test_readline_script_search_null_state` |
| [RLEF-13](readline_event_and_recall_failures.md) | `test_readline_script_search_null_prompt` |
| [RLEF-14](readline_event_and_recall_failures.md) | `test_readline_script_search_snapshot_denied` |
| [RLEF-15](readline_event_and_recall_failures.md) | `test_readline_script_search_eof` |
| [RLEF-16](readline_event_and_recall_failures.md) | `test_readline_script_search_read_error` |
| [RLEF-17](readline_event_and_recall_failures.md) | `test_readline_script_search_escape` |
| [RLEF-18](readline_event_and_recall_failures.md) | `test_readline_script_search_ctrl_g` |
| [RLEF-19](readline_event_and_recall_failures.md) | `test_readline_script_search_erase_query` |
| [RLEF-20](readline_event_and_recall_failures.md) | `test_readline_script_search_earlier` |
| [RLEF-21](readline_event_and_recall_failures.md) | `test_readline_script_tab_null_state` |
| [RLEF-22](readline_event_and_recall_failures.md) | `test_readline_script_tab_null_prompt` |
| [RLEF-23](readline_event_and_recall_failures.md) | `test_readline_script_tab_empty_word` |
| [RLEF-24](readline_event_and_recall_failures.md) | `test_readline_script_tab_no_match` |
| [RLEF-25](readline_event_and_recall_failures.md) | `test_readline_script_tab_dynamic_count_lock` |
| [RLEF-26](readline_event_and_recall_failures.md) | `test_readline_script_tab_merged_limit` |

## Existing fixture repairs

These four corrections retain their original registrations and earn no new case credit. The tests rely on normal construction of the nested file owner. The fuzzy completion test temporarily takes ownership of the original suggestion registry and restores it after freeing its own entries.

- RLS-R01 [test_readline_state_insert_and_delete_text](../../Test/Test/test_readline.cpp)
- RLS-R02 [test_readline_tab_completion_supports_fuzzy_matches](../../Test/Test/test_readline_completion.cpp)
- RLS-R03 [test_readline_custom_key_bindings_dispatch](../../Test/Test/test_readline_keybindings.cpp)
- RLS-R04 [test_readline_reverse_history_search_dispatches_ctrl_r_binding](../../Test/Test/test_readline_history.cpp)
