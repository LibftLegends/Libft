# GetNextLine stream results

29 of 96 planned GetNextLine cases passed in this batch. The [following file batch](get_next_line_file_batch.md) covers 29 more cases.

## Verification

The stream name filter passed 60/60 on Windows and WSL. Both runs include the 29 new regressions and 31 earlier registrations, including two outside the stream-specific files. See build/regression_20261219/gnstream_windows.log and gnstream_linux.log. WSL rebuilt the current GetNextLine, Errno and mutex sources, using an existing archive for unchanged dependencies.

The guard fixture checks the abort signal and its method, lifecycle state and reason through a test-only observer. The pipe carries the observed match from the child on Linux and from the captured operation on Windows. The observer leaves production diagnostics unchanged.

Move tests check callback identity, reuse of the source and recovery after a rejected lock. The callback cases exercise EOF, failure after a successful read, overreported length and invalid arguments without writing outside the buffer. The mutex tests separately fail the wrapper and its native allocation, verify ownership before cleanup and check that retries work.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [FND-09k4](get_next_line.md) | [`test_gnl_stream_callback_move_fresh`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09l2](get_next_line.md) | [`test_gnl_stream_move_destroyed_source_to_fresh`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09l3](get_next_line.md) | [`test_gnl_stream_move_fresh_source_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-09l4](get_next_line.md) | [`test_gnl_stream_move_rejects_source_lock_failure`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09n2](get_next_line.md) | [`test_gnl_stream_reset_callback`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09n3](get_next_line.md) | [`test_gnl_stream_destroyed_reset_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-09p1](get_next_line.md) | [`test_gnl_stream_disabled_after_initialize`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09p2](get_next_line.md) | [`test_gnl_stream_enabled_after_enable`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09p3](get_next_line.md) | [`test_gnl_stream_destroyed_is_thread_safe_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-09q1](get_next_line.md) | [`test_gnl_stream_direct_disable`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09q2](get_next_line.md) | [`test_gnl_stream_repeated_disable`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09q3](get_next_line.md) | [`test_gnl_stream_disable_and_reenable`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-09s1](get_next_line.md) | [`test_gnl_stream_destroyed_enable_thread_safety_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-09s2](get_next_line.md) | [`test_gnl_stream_destroyed_disable_thread_safety_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-09s3](get_next_line.md) | [`test_gnl_stream_destroyed_init_from_fd_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-09s4](get_next_line.md) | [`test_gnl_stream_destroyed_init_from_file_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-09s5](get_next_line.md) | [`test_gnl_stream_destroyed_init_from_callback_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [FND-10a1](get_next_line.md) | [`test_gnl_stream_repeated_eof`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-10b2](get_next_line.md) | [`test_gnl_stream_failure_after_data`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-10f1](get_next_line.md) | [`test_gnl_stream_oversized_count`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-10h1](get_next_line.md) | [`test_gnl_stream_enable_wrapper_failure`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [FND-10h2](get_next_line.md) | [`test_gnl_stream_enable_native_failure`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [GNR-07](get_next_line_module_review.md) | [`test_gnl_stream_null_buffer`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [GNR-08](get_next_line_module_review.md) | [`test_gnl_stream_size_above_signed_range`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [GNR-L01](get_next_line_module_review.md) | [`test_gnl_stream_fresh_enable_thread_safety_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [GNR-L02](get_next_line_module_review.md) | [`test_gnl_stream_fresh_disable_thread_safety_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [GNR-L03](get_next_line_module_review.md) | [`test_gnl_stream_fresh_is_thread_safe_guard`](../../Test/Test/test_get_next_line_stream_guards.cpp) | Windows, Linux |
| [GNR-L04](get_next_line_module_review.md) | [`test_gnl_stream_repeat_enable_no_allocations`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
| [GNR-L05](get_next_line_module_review.md) | [`test_gnl_stream_callback_move_destroyed`](../../Test/Test/test_get_next_line_stream_boundaries.cpp) | Windows, Linux |
