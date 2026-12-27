# GetNextLine read failures

Seven additional planned cases passed, bringing GetNextLine to 78/96. The remaining 18 cases cover file wrappers.

The test_get_next_line_ filter passed 33/33 on Windows and Linux under WSL. The logs are in build/regression_20261219/gnread_windows.log and gnread_linux.log. The tests isolate stream insertion, chunk and combined-buffer allocation, growth fallback, both output allocation paths and a read error after partial input.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [FND-10d1](get_next_line.md) | [`test_get_next_line_fault_after_partial_read`](../../Test/Test/test_get_next_line_read_failures.cpp) | Windows, Linux |
| [GNR-01](get_next_line_module_review.md) | [`test_get_next_line_fault_stream_insertion`](../../Test/Test/test_get_next_line_read_failures.cpp) | Windows, Linux |
| [GNR-02](get_next_line_module_review.md) | [`test_get_next_line_fault_chunk`](../../Test/Test/test_get_next_line_read_failures.cpp) | Windows, Linux |
| [GNR-03](get_next_line_module_review.md) | [`test_get_next_line_fault_initial_combination`](../../Test/Test/test_get_next_line_read_failures.cpp) | Windows, Linux |
| [GNR-04](get_next_line_module_review.md) | [`test_get_next_line_fault_growth_fallback`](../../Test/Test/test_get_next_line_read_failures.cpp) | Windows, Linux |
| [GNR-05](get_next_line_module_review.md) | [`test_get_next_line_fault_terminated_output`](../../Test/Test/test_get_next_line_read_failures.cpp) | Windows, Linux |
| [GNR-06](get_next_line_module_review.md) | [`test_get_next_line_fault_final_output`](../../Test/Test/test_get_next_line_read_failures.cpp) | Windows, Linux |
