# JSON tree helpers and free I/O tests awaiting verification

32 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

There are 18 ownership and locking cases and 14 parser and writer cases. The global group-list failures use isolated child processes. Allocation cases compare the selected request with a successful parse before injecting the failure.

| Checklist | Registration |
| --- | --- |
| [JFIO-01](json_free_parser_writer_cases.md) | [test_json_tree_empty_counted_writer](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-02](json_free_parser_writer_cases.md) | [test_json_tree_quoted_group](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-03](json_free_parser_writer_cases.md) | [test_json_tree_backslash_key](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-04](json_free_parser_writer_cases.md) | [test_json_tree_newline_text](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-05](json_free_parser_writer_cases.md) | [test_json_tree_multibyte_text](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-06](json_free_parser_writer_cases.md) | [test_json_tree_deny_group_text](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-07](json_free_parser_writer_cases.md) | [test_json_tree_deny_item_key](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-08](json_free_parser_writer_cases.md) | [test_json_tree_deny_item_value](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-09](json_free_parser_writer_cases.md) | [test_json_tree_deny_item_object](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-10](json_free_parser_writer_cases.md) | [test_json_tree_deny_group_object](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-11](json_free_parser_writer_cases.md) | [test_json_tree_signed_maximum](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-12](json_free_parser_writer_cases.md) | [test_json_tree_signed_minimum](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-13](json_free_parser_writer_cases.md) | [test_json_tree_signed_below_minimum](../../Test/Test/test_json_tree_cases.cpp) |
| [JFIO-14](json_free_parser_writer_cases.md) | [test_json_tree_signed_above_maximum](../../Test/Test/test_json_tree_cases.cpp) |
| [JFT-01](json_free_tree_atomic_cases.md) | [test_json_tree_release_items](../../Test/Test/test_json_tree_cases.cpp) |
| [JFT-02](json_free_tree_atomic_cases.md) | [test_json_tree_release_groups](../../Test/Test/test_json_tree_cases.cpp) |
| [JFT-03a](json_free_tree_atomic_cases.md) | [test_json_tree_null_items](../../Test/Test/test_json_tree_cases.cpp) |
| [JFT-03b](json_free_tree_atomic_cases.md) | [test_json_tree_null_groups](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-01](json_free_tree_atomic_cases.md) | [test_json_tree_group_native](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-02](json_free_tree_atomic_cases.md) | [test_json_tree_item_native](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-03a](json_free_tree_atomic_cases.md) | [test_json_tree_schema_native](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-03b](json_free_tree_atomic_cases.md) | [test_json_tree_schema_field_native](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-04](json_free_tree_atomic_cases.md) | [test_json_tree_global_native](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-05a](json_free_tree_atomic_cases.md) | [test_json_tree_group_disabled_lock](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-05b](json_free_tree_atomic_cases.md) | [test_json_tree_item_disabled_lock](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-06a](json_free_tree_atomic_cases.md) | [test_json_tree_group_outer](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-06b](json_free_tree_atomic_cases.md) | [test_json_tree_item_outer](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-06c](json_free_tree_atomic_cases.md) | [test_json_tree_schema_outer](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-06d](json_free_tree_atomic_cases.md) | [test_json_tree_schema_field_outer](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-06e](json_free_tree_atomic_cases.md) | [test_json_tree_global_outer](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-07](json_free_tree_atomic_cases.md) | [test_json_tree_failed_adoption_item](../../Test/Test/test_json_tree_cases.cpp) |
| [JTS-08](json_free_tree_atomic_cases.md) | [test_json_tree_failed_adoption_group](../../Test/Test/test_json_tree_cases.cpp) |
