# Parser DOM operations tests awaiting verification

44 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Five scope-exit checks supplement the 70 earlier receiver cases. Path and lock tests cover exact node identity, attribute bytes and ownership after failure.

| Checklist | Registration |
| --- | --- |
| [PDD-L07D](parser_dom_guard_broader_followup.md) | [test_parser_document_scope_destroyed](../../Test/Test/test_parser_dom_scope.cpp) |
| [PDD-L08I](parser_dom_guard_broader_followup.md) | [test_parser_document_scope_populated](../../Test/Test/test_parser_dom_scope.cpp) |
| [PDL-01](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_node](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-02](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_read_type](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-03](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_write_type](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-04](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_name_counted](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-05](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_name_cstring](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-06](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_value_counted](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-07](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_value_cstring](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-08](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_adopt](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-09](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_attribute_counted](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-10](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_attribute_cstring](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-11](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_has_attribute](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-12](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_get_attribute](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-13](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_find_string](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-14](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_find_slice](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-15](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_doc](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-16](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_read_root](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-17](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_replace_root](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-18](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_set_root](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDL-19](parser_dom_lock_broader_followup.md) | [test_parser_dom_lock_clear](../../Test/Test/test_parser_dom_lock.cpp) |
| [PDN-L07D](parser_dom_guard_broader_followup.md) | [test_parser_node_scope_destroyed](../../Test/Test/test_parser_dom_scope.cpp) |
| [PDN-L07U](parser_dom_guard_broader_followup.md) | [test_parser_node_scope_fresh](../../Test/Test/test_parser_dom_scope.cpp) |
| [PDN-L08I](parser_dom_guard_broader_followup.md) | [test_parser_node_scope_populated](../../Test/Test/test_parser_dom_scope.cpp) |
| [PDOM-PN-01](parser_path_node_cases.md) | [test_parser_dom_nested](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-02](parser_path_node_cases.md) | [test_parser_dom_missing_leaf](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-03](parser_path_node_cases.md) | [test_parser_dom_null_root](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-04](parser_path_node_cases.md) | [test_parser_dom_null_output](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-05](parser_path_node_cases.md) | [test_parser_dom_slice_exact](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-06](parser_path_node_cases.md) | [test_parser_dom_slice_prefix](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-07](parser_path_node_cases.md) | [test_parser_dom_string_exact](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-08](parser_path_node_cases.md) | [test_parser_dom_string_prefix](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-09](parser_path_node_cases.md) | [test_parser_dom_type_roundtrip](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-10](parser_path_node_cases.md) | [test_parser_dom_name_roundtrip](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-11](parser_path_node_cases.md) | [test_parser_dom_value_roundtrip](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-12](parser_path_node_cases.md) | [test_parser_dom_null_name](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-13](parser_path_node_cases.md) | [test_parser_dom_null_value](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-14](parser_path_node_cases.md) | [test_parser_dom_null_attribute_key](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-15](parser_path_node_cases.md) | [test_parser_dom_null_attribute_value](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-16](parser_path_node_cases.md) | [test_parser_dom_binary_attribute_update](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-17](parser_path_node_cases.md) | [test_parser_dom_attribute_present](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-18](parser_path_node_cases.md) | [test_parser_dom_attribute_absent](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-19](parser_path_node_cases.md) | [test_parser_dom_missing_attribute_copy](../../Test/Test/test_parser_dom_paths.cpp) |
| [PDOM-PN-20](parser_path_node_cases.md) | [test_parser_dom_same_root](../../Test/Test/test_parser_dom_paths.cpp) |
