# Parser allocation and partial writes tests awaiting verification

21 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Allocation cases measure per-operation callback deltas and live slots before retry. The short-write fixture separately checks descriptor, pointer and length progression before an unhooked file write.

| Checklist | Registration |
| --- | --- |
| [PF-88-01](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_copy_object](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-02](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_copy_bytes](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-03](parser_allocation_and_io_cases.md) | [test_parser_allocation_name_cstring](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-04](parser_allocation_and_io_cases.md) | [test_parser_allocation_value_cstring](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-05](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_new_cstring_key](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-06](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_new_cstring_value](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-07](parser_allocation_and_io_cases.md) | [test_parser_allocation_child_vector](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-08](parser_allocation_and_io_cases.md) | [test_parser_allocation_schema_path](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-09](parser_allocation_and_io_cases.md) | [test_parser_allocation_schema_growth](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-10](parser_allocation_and_io_cases.md) | [test_parser_allocation_validation_report_path](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-11](parser_allocation_and_io_cases.md) | [test_parser_allocation_validation_report_message](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-12](parser_allocation_and_io_cases.md) | [test_parser_allocation_validation_report_growth](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-13](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_key_vector](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-14](parser_allocation_and_io_cases.md) | [test_parser_allocation_name_counted](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-15](parser_allocation_and_io_cases.md) | [test_parser_allocation_value_counted](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-16](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_new_counted_key](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-17](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_new_counted_value](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-88-18](parser_allocation_and_io_cases.md) | [test_parser_allocation_attribute_cstring](../../Test/Test/test_parser_allocation_cases.cpp) |
| [PF-89-01](parser_allocation_and_io_cases.md) | [test_parser_write_byte_progress](../../Test/Test/test_parser_partial_writes.cpp) |
| [PF-89-02](parser_allocation_and_io_cases.md) | [test_parser_write_stalled](../../Test/Test/test_parser_partial_writes.cpp) |
| [PF-89-03](parser_allocation_and_io_cases.md) | [test_parser_write_failure_after_progress](../../Test/Test/test_parser_partial_writes.cpp) |
