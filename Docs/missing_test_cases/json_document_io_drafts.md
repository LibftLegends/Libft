# JSON document locks and I/O tests awaiting verification

39 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

There are 28 per-call lock tests and 11 I/O tests. The memory source cases require an initialized output string at the backend call site. The absent-file test compares the document error with the mapped open error for the same path.

| Checklist | Registration |
| --- | --- |
| [JDI-01](json_document_io_followup.md) | [test_json_doc_free_memory_source](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-02](json_document_io_followup.md) | [test_json_doc_memory_source](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-03](json_document_io_followup.md) | [test_json_doc_empty_string](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-04](json_document_io_followup.md) | [test_json_doc_empty_file](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-05](json_document_io_followup.md) | [test_json_doc_empty_stream](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-06](json_document_io_followup.md) | [test_json_doc_empty_backend](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-07](json_document_io_followup.md) | [test_json_doc_source_error](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-08](json_document_io_followup.md) | [test_json_doc_absent_file](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-09](json_document_io_followup.md) | [test_json_doc_parser_denial](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-10](json_document_io_followup.md) | [test_json_doc_sink_error](../../Test/Test/test_json_document_io_cases.cpp) |
| [JDI-11](json_document_io_followup.md) | [test_json_doc_serialization_denial](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-01](json_document_lock_followup.md) | [test_json_doc_lock_create_group](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-02](json_document_lock_followup.md) | [test_json_doc_lock_create_item_string](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-03](json_document_lock_followup.md) | [test_json_doc_lock_create_item_big](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-04](json_document_lock_followup.md) | [test_json_doc_lock_create_item_int](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-05](json_document_lock_followup.md) | [test_json_doc_lock_create_item_bool](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-06](json_document_lock_followup.md) | [test_json_doc_lock_add_item](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-07](json_document_lock_followup.md) | [test_json_doc_lock_append_group](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-08](json_document_lock_followup.md) | [test_json_doc_lock_write_to_file](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-09](json_document_lock_followup.md) | [test_json_doc_lock_write_to_backend](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-10](json_document_lock_followup.md) | [test_json_doc_lock_write_to_string](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-11](json_document_lock_followup.md) | [test_json_doc_lock_read_from_file](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-12](json_document_lock_followup.md) | [test_json_doc_lock_read_from_file_streaming](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-13](json_document_lock_followup.md) | [test_json_doc_lock_read_from_backend](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-14](json_document_lock_followup.md) | [test_json_doc_lock_read_from_string](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-15](json_document_lock_followup.md) | [test_json_doc_lock_find_group](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-16](json_document_lock_followup.md) | [test_json_doc_lock_find_item](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-17](json_document_lock_followup.md) | [test_json_doc_lock_find_item_by_pointer](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-18](json_document_lock_followup.md) | [test_json_doc_lock_get_value_by_pointer](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-19](json_document_lock_followup.md) | [test_json_doc_lock_remove_group](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-20](json_document_lock_followup.md) | [test_json_doc_lock_remove_item](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-21](json_document_lock_followup.md) | [test_json_doc_lock_update_item_string](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-22](json_document_lock_followup.md) | [test_json_doc_lock_update_item_big](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-23](json_document_lock_followup.md) | [test_json_doc_lock_update_item_int](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-24](json_document_lock_followup.md) | [test_json_doc_lock_update_item_bool](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-25](json_document_lock_followup.md) | [test_json_doc_lock_clear](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-26](json_document_lock_followup.md) | [test_json_doc_lock_get_groups](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-27](json_document_lock_followup.md) | [test_json_doc_lock_get_error](../../Test/Test/test_json_document_io_cases.cpp) |
| [JLK-28](json_document_lock_followup.md) | [test_json_doc_lock_get_error_str](../../Test/Test/test_json_document_io_cases.cpp) |
