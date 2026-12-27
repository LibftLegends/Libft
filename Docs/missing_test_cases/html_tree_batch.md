# HTML trees and writers

Windows and Linux under WSL each passed the same 136 HTML registrations. The logs are build/regression_20261219/htmlall_windows.log and htmlall_linux.log. All 74 new names occur once in the registered sources and appear in both builds. The earlier unfiltered Windows run predates this batch.

The 33 selector, 26 ownership and 15 writer cases bring HTML to 121 of 217 after including [47 earlier lifecycle cases](lifecycle_implementation_batch_2000.md) once. The remaining 96 cases cover document lifecycle, operations, locking and cloning.

Two [existing tests](../../Test/Test/test_html.cpp) were strengthened without adding registrations. HTML-ND-06 compares allocation and free counts for a 100,000-level tree with sibling chains. HTML-AT-05 checks that unlinking the first matching attribute immediately frees its key, value and object.

Writer tests inspect real temporary file contents. Test-only thread-local hooks observe open attempts and close the real descriptor before simulating a close failure. The write hook also covers failures during direct output and final flushing.

## Case mapping

| Plan | Regression |
| --- | --- |
| [HTML-AT-01](html_nodes_followup.md) | [test_html_tree_attr_no_key](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-02](html_nodes_followup.md) | [test_html_tree_attr_no_value](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-03](html_nodes_followup.md) | [test_html_tree_deny_key_copy](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-04](html_nodes_followup.md) | [test_html_tree_deny_value_copy](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-06](html_nodes_followup.md) | [test_html_tree_deny_attr_owner](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-07](html_nodes_followup.md) | [test_html_tree_attach_no_target](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-08](html_nodes_followup.md) | [test_html_tree_add_missing](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-09](html_nodes_followup.md) | [test_html_tree_remove_no_target](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-10](html_nodes_followup.md) | [test_html_tree_remove_no_key](../../Test/Test/test_html_tree.cpp) |
| [HTML-AT-11](html_nodes_followup.md) | [test_html_tree_remove_absent](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-01](html_nodes_followup.md) | [test_html_tree_node_no_tag](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-02](html_nodes_followup.md) | [test_html_tree_node_no_text](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-03](html_nodes_followup.md) | [test_html_tree_deny_tag_copy](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-04](html_nodes_followup.md) | [test_html_tree_deny_text_copy](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-05](html_nodes_followup.md) | [test_html_tree_free_populated](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-07](html_nodes_followup.md) | [test_html_tree_append_chain](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-08](html_nodes_followup.md) | [test_html_tree_no_parent](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-09](html_nodes_followup.md) | [test_html_tree_copy_inputs](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-10](html_nodes_followup.md) | [test_html_tree_deny_node_owner](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-11](html_nodes_followup.md) | [test_html_tree_no_child](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-12](html_nodes_followup.md) | [test_html_tree_no_head_slot](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-13](html_nodes_followup.md) | [test_html_tree_no_append](../../Test/Test/test_html_tree.cpp) |
| [HTML-ND-14](html_nodes_followup.md) | [test_html_tree_first_append](../../Test/Test/test_html_tree.cpp) |
| [HTML-RM-01](html_nodes_followup.md) | [test_html_tree_remove_tag](../../Test/Test/test_html_tree.cpp) |
| [HTML-RM-02](html_nodes_followup.md) | [test_html_tree_remove_attr](../../Test/Test/test_html_tree.cpp) |
| [HTML-RM-03](html_nodes_followup.md) | [test_html_tree_remove_text](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-01](html_selector_followup.md) | [test_html_tree_tag_child](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-02](html_selector_followup.md) | [test_html_tree_tag_preorder](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-03](html_selector_followup.md) | [test_html_tree_tag_case](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-04](html_selector_followup.md) | [test_html_tree_tag_null](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-05](html_selector_followup.md) | [test_html_tree_tag_empty_tree](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-06](html_selector_followup.md) | [test_html_tree_attr_nested](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-07](html_selector_followup.md) | [test_html_tree_attr_present](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-08](html_selector_followup.md) | [test_html_tree_attr_mismatch](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-09](html_selector_followup.md) | [test_html_tree_attr_null](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-10](html_selector_followup.md) | [test_html_tree_attr_empty_tree](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-11](html_selector_followup.md) | [test_html_tree_text_exact](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-12](html_selector_followup.md) | [test_html_tree_text_prefix](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-13](html_selector_followup.md) | [test_html_tree_text_null](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-14](html_selector_followup.md) | [test_html_tree_text_empty_tree](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-15](html_selector_followup.md) | [test_html_tree_count_levels](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-16](html_selector_followup.md) | [test_html_tree_count_absent](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-17](html_selector_followup.md) | [test_html_tree_count_null_name](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-18](html_selector_followup.md) | [test_html_tree_count_null_tree](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-19](html_selector_followup.md) | [test_html_tree_query_tag](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-20](html_selector_followup.md) | [test_html_tree_query_id](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-21](html_selector_followup.md) | [test_html_tree_query_class](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-22](html_selector_followup.md) | [test_html_tree_query_null](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-23](html_selector_followup.md) | [test_html_tree_query_empty](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-24](html_selector_followup.md) | [test_html_tree_find_tag](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-25](html_selector_followup.md) | [test_html_tree_find_id](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-26](html_selector_followup.md) | [test_html_tree_find_class](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-27](html_selector_followup.md) | [test_html_tree_find_null](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-28](html_selector_followup.md) | [test_html_tree_find_empty](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-29](html_selector_followup.md) | [test_html_tree_selector_null_tree](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-30](html_selector_followup.md) | [test_html_tree_selector_unquoted](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-31](html_selector_followup.md) | [test_html_tree_selector_empty_value](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-32](html_selector_followup.md) | [test_html_tree_selector_order](../../Test/Test/test_html_tree.cpp) |
| [HTML-SL-33](html_selector_followup.md) | [test_html_tree_selector_equals](../../Test/Test/test_html_tree.cpp) |
| [HTML-WR-01](html_writer_followup.md) | [test_html_writer_empty_string](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-02](html_writer_followup.md) | [test_html_writer_first_growth_denied](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-03](html_writer_followup.md) | [test_html_writer_null_path](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-04](html_writer_followup.md) | [test_html_writer_second_growth_denied](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-05](html_writer_followup.md) | [test_html_writer_siblings](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-06](html_writer_followup.md) | [test_html_writer_mixed](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-07](html_writer_followup.md) | [test_html_writer_empty_text](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-08](html_writer_followup.md) | [test_html_writer_missing_parent](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-09](html_writer_followup.md) | [test_html_writer_empty_file](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-10](html_writer_followup.md) | [test_html_writer_final_flush_failure](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-11](html_writer_followup.md) | [test_html_writer_direct_span_failure](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-12](html_writer_followup.md) | [test_html_writer_close_failure](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-13](html_writer_followup.md) | [test_html_writer_growth](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-14](html_writer_followup.md) | [test_html_writer_exact_fit](../../Test/Test/test_html_writer_cases.cpp) |
| [HTML-WR-15](html_writer_followup.md) | [test_html_writer_skip_incomplete](../../Test/Test/test_html_writer_cases.cpp) |
