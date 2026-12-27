# Parser local backends tests awaiting verification

53 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Public base methods use concrete memory sources and sinks. The two memory assignment faults target backing-buffer reallocation.

| Checklist | Registration |
| --- | --- |
| [PLB-BASE-01](parser_local_backends_broader_followup.md) | [test_parser_document_source_initialize_live](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-02](parser_local_backends_broader_followup.md) | [test_parser_document_sink_initialize_live](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-03](parser_local_backends_broader_followup.md) | [test_parser_document_source_enable_thread_safety_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-04](parser_local_backends_broader_followup.md) | [test_parser_document_source_enable_thread_safety_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-05](parser_local_backends_broader_followup.md) | [test_parser_document_sink_enable_thread_safety_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-06](parser_local_backends_broader_followup.md) | [test_parser_document_sink_enable_thread_safety_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-07](parser_local_backends_broader_followup.md) | [test_parser_document_source_lock_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-08](parser_local_backends_broader_followup.md) | [test_parser_document_source_lock_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-09](parser_local_backends_broader_followup.md) | [test_parser_document_sink_lock_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-10](parser_local_backends_broader_followup.md) | [test_parser_document_sink_lock_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-11](parser_local_backends_broader_followup.md) | [test_parser_document_source_unlock_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-12](parser_local_backends_broader_followup.md) | [test_parser_document_source_unlock_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-13](parser_local_backends_broader_followup.md) | [test_parser_document_sink_unlock_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-14](parser_local_backends_broader_followup.md) | [test_parser_document_sink_unlock_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-15](parser_local_backends_broader_followup.md) | [test_parser_document_source_destroy_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-16](parser_local_backends_broader_followup.md) | [test_parser_document_source_destroy_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-17](parser_local_backends_broader_followup.md) | [test_parser_document_sink_destroy_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-18](parser_local_backends_broader_followup.md) | [test_parser_document_sink_destroy_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-19](parser_local_backends_broader_followup.md) | [test_parser_document_source_disable_thread_safety_live](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-BASE-20](parser_local_backends_broader_followup.md) | [test_parser_document_sink_disable_thread_safety_live](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G01](parser_local_backends_broader_followup.md) | [test_parser_file_document_source_initialize_live](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G02](parser_local_backends_broader_followup.md) | [test_parser_file_document_source_set_path_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G03](parser_local_backends_broader_followup.md) | [test_parser_file_document_source_set_path_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G04](parser_local_backends_broader_followup.md) | [test_parser_file_document_source_get_path_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G05](parser_local_backends_broader_followup.md) | [test_parser_file_document_source_get_path_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G06](parser_local_backends_broader_followup.md) | [test_parser_file_document_source_read_all_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G07](parser_local_backends_broader_followup.md) | [test_parser_file_document_source_read_all_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G08](parser_local_backends_broader_followup.md) | [test_parser_file_document_sink_initialize_live](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G09](parser_local_backends_broader_followup.md) | [test_parser_file_document_sink_set_path_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G10](parser_local_backends_broader_followup.md) | [test_parser_file_document_sink_set_path_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G11](parser_local_backends_broader_followup.md) | [test_parser_file_document_sink_get_path_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G12](parser_local_backends_broader_followup.md) | [test_parser_file_document_sink_get_path_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G13](parser_local_backends_broader_followup.md) | [test_parser_file_document_sink_write_all_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G14](parser_local_backends_broader_followup.md) | [test_parser_file_document_sink_write_all_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G15](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_set_data_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G16](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_set_data_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G17](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_get_data_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G18](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_get_data_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G19](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_get_length_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G20](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_get_length_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G21](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_read_all_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G22](parser_local_backends_broader_followup.md) | [test_parser_memory_document_source_read_all_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G24](parser_local_backends_broader_followup.md) | [test_parser_memory_document_sink_set_storage_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G25](parser_local_backends_broader_followup.md) | [test_parser_memory_document_sink_set_storage_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G26](parser_local_backends_broader_followup.md) | [test_parser_memory_document_sink_get_storage_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G27](parser_local_backends_broader_followup.md) | [test_parser_memory_document_sink_get_storage_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G28](parser_local_backends_broader_followup.md) | [test_parser_memory_document_sink_write_all_fresh](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-G29](parser_local_backends_broader_followup.md) | [test_parser_memory_document_sink_write_all_destroyed](../../Test/Test/test_parser_local_guards.cpp) |
| [PLB-M01](parser_local_backends_broader_followup.md) | [test_parser_memory_source_growth_failure](../../Test/Test/test_parser_memory_cases.cpp) |
| [PLB-M02](parser_local_backends_broader_followup.md) | [test_parser_memory_sink_growth_failure](../../Test/Test/test_parser_memory_cases.cpp) |
| [PLB-M03](parser_local_backends_broader_followup.md) | [test_parser_memory_empty_source](../../Test/Test/test_parser_memory_cases.cpp) |
| [PLB-M04](parser_local_backends_broader_followup.md) | [test_parser_memory_empty_sink](../../Test/Test/test_parser_memory_cases.cpp) |
| [PLB-M05](parser_local_backends_broader_followup.md) | [test_parser_memory_detached_sink](../../Test/Test/test_parser_memory_cases.cpp) |
