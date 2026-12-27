# GetNextLine file wrappers

The final 18 planned cases passed, bringing GetNextLine to 96/96. See the [stream](get_next_line_stream_batch.md), [file](get_next_line_file_batch.md), [cache](get_next_line_cache_batch.md) and [read failure](get_next_line_read_batch.md) results for the earlier 78 cases.

The test_get_next_line_ filter passed 51/51 on Windows and Linux under WSL. The logs are in build/regression_20261219/gnwrap_windows.log and gnwrap_linux.log. Both platforms initially passed 45/51. The wrappers now reject SIZE_MAX before I/O, use the status-returning open helper, and distinguish EOF from read and allocation failures. The public get_next_line signature is unchanged. The missing-file fixture creates its directory before measuring live allocations and checks the raw native error.

OFR-M04 includes the OFR-P03 closure check. OFR-P06 includes OFR-P04. Neither closure assertion earns an additional case.

The unfiltered Windows suite passed **19,085/19,085** (build/regression_20261219/gnl_wrapper_batch_all_complete.log) with 1,472 linked test objects, including all older tests and 96 planned GetNextLine cases and two support tests. This run preceded the [seven allocation test revisions](get_next_line_existing_allocation_evidence.md), which subsequently passed in the 51/51 focused run on each platform.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [GFW-01](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_max_fd_buffer`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GFW-02](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_max_path_buffer`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GFW-03](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_denied_path`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GFW-04](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_read_error`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GFW-05](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_second_chunk`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GFW-06](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_empty_fd`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GFW-07](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_empty_path`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-OFR-M01](get_next_line_c_api.md) | [`test_get_next_line_wrapper_null_path`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-OFR-M02](get_next_line_c_api.md) | [`test_get_next_line_wrapper_zero_path_buffer`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-OFR-M04](get_next_line_c_api.md) | [`test_get_next_line_wrapper_ordered_path`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-OFR-P01](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_close_error`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-OFR-P02](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_conversion_before_close`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-OFR-P05](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_missing_path`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-OFR-P06](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_close_after_prefix`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-RFL-M01](get_next_line_c_api.md) | [`test_get_next_line_wrapper_negative_fd`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-RFL-M02](get_next_line_c_api.md) | [`test_get_next_line_wrapper_zero_fd_buffer`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-RFL-P01](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_conversion`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
| [GNL-CA-RFL-P02](get_next_line_file_wrapper_followup.md) | [`test_get_next_line_wrapper_vector_growth`](../../Test/Test/test_get_next_line_wrappers.cpp) | Windows, Linux |
