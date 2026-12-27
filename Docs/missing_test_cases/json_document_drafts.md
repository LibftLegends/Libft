# JSON document lifecycle tests awaiting verification

44 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

There are 25 lifecycle cases, ten mutex cases and nine ownership cases. The [existing copy failure case](../../Test/Test/test_json_document.cpp) now requires a destroyed destination and an intact source before retry (JDL-12). Its original registration name is retained. The test-only document mutex selector defers native allocation denial until destination setup so cloning can complete first.

| Checklist | Registration |
| --- | --- |
| [JDL-01](json_document.md) | [test_json_doc_initialize_u](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-02](json_document.md) | [test_json_doc_initialize_d](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-03](json_document.md) | [test_json_doc_destroy_u](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-04](json_document.md) | [test_json_doc_destroy_d](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-05](json_document.md) | [test_json_doc_destroy_guard](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-06](json_document.md) | [test_json_doc_destroy_synchronized](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-07](json_document.md) | [test_json_doc_copy_into_u](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-08](json_document.md) | [test_json_doc_copy_into_d](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-11](json_document.md) | [test_json_doc_copy_from_destroyed](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-13](json_document.md) | [test_json_doc_rvalue_into_u](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-14](json_document.md) | [test_json_doc_rvalue_into_i](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-15](json_document.md) | [test_json_doc_rvalue_from_destroyed](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-16](json_document.md) | [test_json_doc_move_into_u](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-17](json_document.md) | [test_json_doc_move_into_i](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-18](json_document.md) | [test_json_doc_self_copy](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-19](json_document.md) | [test_json_doc_self_rvalue](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-20](json_document.md) | [test_json_doc_self_move](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-21](json_document.md) | [test_json_doc_destructor_u](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-22](json_document.md) | [test_json_doc_destructor_d](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-23](json_document.md) | [test_json_doc_destructor_i](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-26](json_document_contract_followup.md) | [test_json_doc_destroyed_status](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-27](json_document_contract_followup.md) | [test_json_doc_destroyed_message](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-87](json_document.md) | [test_json_doc_rvalue_into_d](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-88](json_document.md) | [test_json_doc_move_into_d](../../Test/Test/test_json_document_transitions.cpp) |
| [JDL-90](json_document.md) | [test_json_doc_move_from_destroyed](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-01](json_document_contract_followup.md) | [test_json_doc_deny_mutex_outer](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-02](json_document_contract_followup.md) | [test_json_doc_deny_mutex_native](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-03](json_document_contract_followup.md) | [test_json_doc_enable_twice](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-04](json_document_contract_followup.md) | [test_json_doc_disable_inactive](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-05](json_document_contract_followup.md) | [test_json_doc_copy_source_lock](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-06](json_document_contract_followup.md) | [test_json_doc_rvalue_source_lock](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-07](json_document_contract_followup.md) | [test_json_doc_move_source_lock](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-08](json_document_contract_followup.md) | [test_json_doc_copy_native_failure](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-09](json_document_contract_followup.md) | [test_json_doc_rvalue_native_failure](../../Test/Test/test_json_document_transitions.cpp) |
| [JLC-10](json_document_contract_followup.md) | [test_json_doc_move_native_failure](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-01](json_document_ownership_cases.md) | [test_json_doc_detached_tree](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-04](json_document_ownership_cases.md) | [test_json_doc_copy_outlives_source](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-07a](json_document_ownership_cases.md) | [test_json_doc_borrow_find_group](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-07b](json_document_ownership_cases.md) | [test_json_doc_borrow_find_item](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-07c](json_document_ownership_cases.md) | [test_json_doc_borrow_get_groups](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-08](json_document_ownership_cases.md) | [test_json_doc_remove_selected_item](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-09](json_document_ownership_cases.md) | [test_json_doc_remove_selected_group](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-10](json_document_ownership_cases.md) | [test_json_doc_clear_and_rebuild](../../Test/Test/test_json_document_transitions.cpp) |
| [JOWN-11](json_document_ownership_cases.md) | [test_json_doc_borrow_after_update](../../Test/Test/test_json_document_transitions.cpp) |
