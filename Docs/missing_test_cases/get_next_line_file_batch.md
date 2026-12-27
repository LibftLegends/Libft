# GetNextLine file and descriptor results

29 additional cases passed. Together with [29 stream checks](get_next_line_stream_batch.md), this accounts for 58 of 96 planned GetNextLine cases. 38 remain open.

The unfiltered Windows suite passed **19,045/19,045** (build/regression_20261219/gnl_file_batch_all_complete.log) with 1,469 linked test objects, including all older tests and 58 new GetNextLine cases.

## Verification

The stream filter initially passed 87/89 on Windows and WSL. Both platforms now pass 89/89, including every earlier stream registration. See build/regression_20261219/gnfile_windows.log and gnfile_linux.log. Production compilation passed with test hooks disabled.

The fixtures use seekable temporary files. They count actual closes, probe the saved descriptor for EBADF and read from caller-owned FILE handles after replacement and teardown. A close fault reports an error after a successful real release. A separate read fixture returns zero bytes and an error flag.

GNL-FOWN-P01 and FND-09l5 exposed ignored close failures. The [stream implementation](../../Modules/GetNextLine/get_next_line_stream.cpp) now returns FT_ERR_IO on failed close during destruction while preserving any earlier cleanup error. A failed move leaves the destination empty and destroyed and the source readable. The void reset API retains its signature.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [FND-09k1](get_next_line.md) | [`test_gnl_stream_file_move_fd`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09k2](get_next_line.md) | [`test_gnl_stream_file_move_owned`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09k3](get_next_line.md) | [`test_gnl_stream_file_move_borrowed`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09k5](get_next_line.md) | [`test_gnl_stream_file_move_replaces_target`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09l1](get_next_line.md) | [`test_gnl_stream_file_self_move`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09l5](get_next_line_module_review.md) | [`test_gnl_stream_file_move_target_close_failure`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09m2a](get_next_line.md) | [`test_gnl_stream_file_replace_borrowed_with_descriptor`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09m2b](get_next_line.md) | [`test_gnl_stream_file_reset_borrowed`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09m3a](get_next_line.md) | [`test_gnl_stream_file_replace_callback_with_fd`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09m3b](get_next_line.md) | [`test_gnl_stream_file_replace_callback_with_file`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09n1](get_next_line.md) | [`test_gnl_stream_file_reset_descriptor`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09r1](get_next_line.md) | [`test_gnl_stream_file_destructor_owned`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [FND-09r2](get_next_line.md) | [`test_gnl_stream_file_destructor_borrowed`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M01](get_next_line_file_ownership.md) | [`test_gnl_stream_file_borrowed_alias_to_fd`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M02](get_next_line_file_ownership.md) | [`test_gnl_stream_file_same_pointer_upgrade`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M03](get_next_line_file_ownership.md) | [`test_gnl_stream_file_owned_to_owned`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M04](get_next_line_file_ownership.md) | [`test_gnl_stream_file_owned_to_borrowed`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M05](get_next_line_file_ownership.md) | [`test_gnl_stream_file_borrowed_to_owned`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M06](get_next_line_file_ownership.md) | [`test_gnl_stream_file_borrowed_to_borrowed`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M07](get_next_line_file_ownership.md) | [`test_gnl_stream_file_destroy_owned`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M08](get_next_line_file_ownership.md) | [`test_gnl_stream_file_destroy_borrowed`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M09](get_next_line_file_ownership.md) | [`test_gnl_stream_file_owned_null_replacement`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M10](get_next_line_file_ownership.md) | [`test_gnl_stream_file_owned_replacement_lock_failure`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-M11](get_next_line_file_ownership.md) | [`test_gnl_stream_file_owned_reset_lock_failure`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-FOWN-P01](get_next_line_module_review.md) | [`test_gnl_stream_file_destroy_close_failure`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNL-STREAM-MOVE-DST-INIT-01](get_next_line_stream_followup.md) | [`test_gnl_stream_file_destroyed_source_releases_target`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNR-09](get_next_line_module_review.md) | [`test_gnl_stream_file_descriptor_eof`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNR-10](get_next_line_module_review.md) | [`test_gnl_stream_file_borrowed_eof`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
| [GNR-11](get_next_line_module_review.md) | [`test_gnl_stream_file_borrowed_read_error`](../../Test/Test/test_get_next_line_stream_files.cpp) | Windows, Linux |
