# JSON streaming tests awaiting verification

28 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

There are 11 reader cases, nine writer cases and eight initialization or cleanup cases. [JSW-03](../../Test/Test/test_json_streaming.cpp) now checks the full unaccepted suffix on every partial write. JSR-04 and JSW-05 retain existing coverage.

| Checklist | Registration |
| --- | --- |
| [JSI-01](json_stream_cleanup_cases.md) | [test_json_stream_deny_buffer_direct](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSI-02](json_stream_cleanup_cases.md) | [test_json_stream_deny_buffer_callback_tree](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSI-03](json_stream_cleanup_cases.md) | [test_json_stream_deny_buffer_file_tree](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSI-04](json_stream_cleanup_cases.md) | [test_json_stream_deny_buffer_callback_events](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSI-05](json_stream_cleanup_cases.md) | [test_json_stream_deny_buffer_file_events](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSI-06](json_stream_cleanup_cases.md) | [test_json_stream_native_mutex_retry](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSI-07](json_stream_cleanup_cases.md) | [test_json_stream_lock_retry_events](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSI-08](json_stream_cleanup_cases.md) | [test_json_stream_lock_retry_tree](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-01](json_stream_broader_followup.md) | [test_json_stream_replace_callback](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-02](json_stream_broader_followup.md) | [test_json_stream_deny_replacement](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-03a](json_stream_broader_followup.md) | [test_json_stream_double_destroy_reader](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-03b](json_stream_broader_followup.md) | [test_json_stream_reinitialize_reader](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-05](json_stream_broader_followup.md) | [test_json_stream_short_reads](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-06](json_stream_broader_followup.md) | [test_json_stream_read_error](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-07](json_stream_broader_followup.md) | [test_json_stream_event_error](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-08](json_stream_broader_followup.md) | [test_json_stream_deny_string_scratch](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-09](json_stream_broader_followup.md) | [test_json_stream_deny_second_item](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-10](json_stream_broader_followup.md) | [test_json_stream_deny_number_scratch](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSR-11](json_stream_broader_followup.md) | [test_json_stream_file_eof_ownership](../../Test/Test/test_json_stream_reader_cases.cpp) |
| [JSW-01](json_stream_broader_followup.md) | [test_json_stream_completed_reset](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-02a](json_stream_broader_followup.md) | [test_json_stream_destroy_empty_writer](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-02b](json_stream_broader_followup.md) | [test_json_stream_double_destroy_writer](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-02c](json_stream_broader_followup.md) | [test_json_stream_reuse_destroyed_writer](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-04](json_stream_broader_followup.md) | [test_json_stream_stall_after_prefix](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-06](json_stream_broader_followup.md) | [test_json_stream_escape_roundtrip](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-07](json_stream_broader_followup.md) | [test_json_stream_deny_first_context](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-08](json_stream_broader_followup.md) | [test_json_stream_deny_fifth_context](../../Test/Test/test_json_stream_writer_cases.cpp) |
| [JSW-09](json_stream_broader_followup.md) | [test_json_stream_nested_reuse](../../Test/Test/test_json_stream_writer_cases.cpp) |
