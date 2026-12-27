# Parser owner states tests awaiting verification

45 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

PR-L03 through PR-L05 strengthen the existing populated-owner teardown. PF-88-S01 checks report status before a getter can reset it. These four corrections do not add registrations.

| Checklist | Registration |
| --- | --- |
| [PDOM-OWN-01](parser_dom_owner_broader_followup.md) | [test_parser_document_replace_release](../../Test/Test/test_parser_owner_states.cpp) |
| [PDOM-OWN-02](parser_dom_owner_broader_followup.md) | [test_parser_node_destroy_adopted_child](../../Test/Test/test_parser_owner_states.cpp) |
| [PF-G01](parser_followup.md) | [test_parser_dom_node_destroyed_get_type](../../Test/Test/test_parser_owner_states.cpp) |
| [PF-G02](parser_followup.md) | [test_parser_dom_document_fresh_get_root](../../Test/Test/test_parser_owner_states.cpp) |
| [PF-G03](parser_followup.md) | [test_parser_dom_document_destroyed_get_root](../../Test/Test/test_parser_owner_states.cpp) |
| [PF-G04](parser_followup.md) | [test_parser_dom_validation_report_fresh_get_error](../../Test/Test/test_parser_owner_states.cpp) |
| [PF-G05](parser_followup.md) | [test_parser_dom_validation_report_fresh_get_error_str](../../Test/Test/test_parser_owner_states.cpp) |
| [PF-G06](parser_followup.md) | [test_parser_dom_schema_fresh_get_error](../../Test/Test/test_parser_owner_states.cpp) |
| [PF-G07](parser_followup.md) | [test_parser_dom_schema_fresh_get_error_str](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B10](parser_module.md) | [test_parser_file_document_source_destroy_fresh](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B11](parser_module.md) | [test_parser_file_document_sink_destroy_fresh](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B12](parser_module.md) | [test_parser_memory_document_source_destroy_fresh](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B13](parser_module.md) | [test_parser_memory_document_sink_destroy_fresh](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B14](parser_module.md) | [test_parser_http_document_source_destroy_fresh](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B15](parser_module.md) | [test_parser_http_document_sink_destroy_fresh](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B16](parser_module.md) | [test_parser_file_document_source_destroy_destroyed](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B17](parser_module.md) | [test_parser_file_document_sink_destroy_destroyed](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B18](parser_module.md) | [test_parser_memory_document_source_destroy_destroyed](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B19](parser_module.md) | [test_parser_memory_document_sink_destroy_destroyed](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B20](parser_module.md) | [test_parser_http_document_source_destroy_destroyed](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-B21](parser_module.md) | [test_parser_http_document_sink_destroy_destroyed](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-F26](parser_module.md) | [test_parser_memory_document_source_mutex_native_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F27](parser_module.md) | [test_parser_memory_document_sink_mutex_native_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F28](parser_module.md) | [test_parser_dom_node_mutex_native_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F29](parser_module.md) | [test_parser_dom_document_mutex_native_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F30](parser_module.md) | [test_parser_dom_validation_report_mutex_native_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F31](parser_module.md) | [test_parser_dom_schema_mutex_native_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F32](parser_module.md) | [test_parser_memory_document_source_mutex_wrapper_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F33](parser_module.md) | [test_parser_memory_document_sink_mutex_wrapper_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F34](parser_module.md) | [test_parser_dom_node_mutex_wrapper_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F35](parser_module.md) | [test_parser_dom_document_mutex_wrapper_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F36](parser_module.md) | [test_parser_dom_validation_report_mutex_wrapper_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-F37](parser_module.md) | [test_parser_dom_schema_mutex_wrapper_failure](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-L01](parser_module.md) | [test_parser_dom_node_fresh_get_type](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-L02](parser_module.md) | [test_parser_document_initial_root](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-L06](parser_module.md) | [test_parser_document_reinitialize_empty](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-L07](parser_module.md) | [test_parser_document_scope_fresh](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-L08](parser_module.md) | [test_parser_dom_validation_report_destroyed_get_error](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-L09](parser_module.md) | [test_parser_dom_validation_report_destroyed_get_error_str](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-L10](parser_module.md) | [test_parser_dom_schema_destroyed_get_error](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-L11](parser_module.md) | [test_parser_dom_schema_destroyed_get_error_str](../../Test/Test/test_parser_owner_states.cpp) |
| [PR-TS22](parser_module.md) | [test_parser_dom_node_mutex_cleanup](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-TS23](parser_module.md) | [test_parser_dom_document_mutex_cleanup](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-TS24](parser_module.md) | [test_parser_dom_validation_report_mutex_cleanup](../../Test/Test/test_parser_mutex_ownership.cpp) |
| [PR-TS25](parser_module.md) | [test_parser_dom_schema_mutex_cleanup](../../Test/Test/test_parser_mutex_ownership.cpp) |
