# File regression results

The two new sources cover **44 planned cases**. Twenty cover temporary files and atomic replacement. Another 24 cover stream and descriptor operations, allocation failures and path normalization. Three additional registrations separate existing input checks in [test_file_io.cpp](../../Test/Test/test_file_io.cpp). Those splits bring the runner increase to 47 and receive no extra backlog credit.

Windows passed 61/61 focused checks. Ubuntu under WSL passed 58/58 in a separately linked focused runner using the current File sources and the existing support archive. The selections differ. The three changed File implementation sources also passed Windows syntax checks with test hooks disabled.

The unfiltered Windows suite passed **18,037/18,037** (build/regression_20261219/file_batch_all_complete.log) with 1,395 linked test objects. This verifies the 47 additional File registrations alongside all older tests.

## Fixture behavior

The temporary file tests observe candidate ownership and retry counts. The stdio fixtures control seek, tell, write and close outcomes on the test thread. The close failure fixture closes the real stream before reporting failure. The read error test uses a write-only stream and checks the stream error indicator. This avoids closing a descriptor behind a live stream.

## Case index

| Plan | Test |
| --- | --- |
| [FAR-04](file_atomic_replace.md) | [test_file_stage_null_path_guard](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-06](file_atomic_replace.md) | [test_file_stage_empty_path_guard](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-07](file_atomic_replace.md) | [test_file_stage_empty_safe_path_guard](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-08](file_atomic_replace.md) | [test_file_stage_empty_file_write_all_atomic](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-09](file_atomic_replace.md) | [test_file_stage_empty_file_replace_safe](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-12a](file_atomic_followup.md) | [test_file_stage_collision_retry](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-12b](file_atomic_followup.md) | [test_file_stage_collision_exhaustion](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-13](file_atomic_replace.md) | [test_file_stage_writer_rejects](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-14](file_atomic_replace.md) | [test_file_stage_writer_throws](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAR-18](file_atomic_replace.md) | [test_file_stage_skips_sync](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAS-01](file_atomic_followup.md) | [test_file_stage_null_path](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAS-02](file_atomic_followup.md) | [test_file_stage_null_writer](../../Test/Test/test_file_stage_ownership.cpp) |
| [FAS-03](file_atomic_followup.md) | [test_file_stage_empty_path](../../Test/Test/test_file_stage_ownership.cpp) |
| [FIO-05](file_stdio_path_helpers.md) | [test_file_stdio_read_buffer_denied](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-06](file_stdio_failure_followup.md) | [test_file_stdio_read_seek_end](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-07](file_stdio_failure_followup.md) | [test_file_stdio_read_tell](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-08](file_stdio_failure_followup.md) | [test_file_stdio_read_rewind](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-09](file_stdio_failure_followup.md) | [test_file_stdio_read_short_eof](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-10](file_stdio_failure_followup.md) | [test_file_stdio_read_close](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-13](file_stdio_path_helpers.md) | [test_file_stdio_write_null_path](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-16](file_stdio_path_helpers.md) | [test_file_stdio_write_truncate](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-17](file_stdio_path_helpers.md) | [test_file_stdio_write_missing_parent](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-18](file_stdio_failure_followup.md) | [test_file_stdio_write_zero](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FIO-19](file_stdio_failure_followup.md) | [test_file_stdio_write_close](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FMR-01](file_module_review.md) | [test_file_candidate_entropy](../../Test/Test/test_file_stage_ownership.cpp) |
| [FMR-02](file_module_review.md) | [test_file_stage_entropy_error](../../Test/Test/test_file_stage_ownership.cpp) |
| [FMR-03](file_module_review.md) | [test_file_candidate_collision_exhausted](../../Test/Test/test_file_stage_ownership.cpp) |
| [FMR-04](file_module_review.md) | [test_file_candidate_default_directory](../../Test/Test/test_file_stage_ownership.cpp) |
| [FMR-05](file_module_review.md) | [test_file_candidate_output_lock](../../Test/Test/test_file_stage_ownership.cpp) |
| [FMR-L01](file_module_review.md) | [test_file_candidate_fresh_output](../../Test/Test/test_file_stage_ownership.cpp) |
| [FMR-L02](file_module_review.md) | [test_file_candidate_destroyed_output](../../Test/Test/test_file_stage_ownership.cpp) |
| [FPH-04](file_stdio_path_helpers.md) | [test_file_stdio_empty_path_value](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-01](file_stdio_failure_followup.md) | [test_file_stdio_write_partial](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-02](file_stdio_failure_followup.md) | [test_file_stdio_write_partial_then_zero](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-03](file_stdio_failure_followup.md) | [test_file_stdio_write_zero_then_close_error](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-04](file_stdio_failure_followup.md) | [test_file_stdio_read_adopt_lock](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-05](file_stdio_failure_followup.md) | [test_file_stdio_adopt_fresh](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-06](file_stdio_failure_followup.md) | [test_file_stdio_adopt_destroyed](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-07](file_stdio_failure_followup.md) | [test_file_stdio_read_allocation_precedes_close](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-08](file_stdio_failure_followup.md) | [test_file_stdio_descriptor_partial](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-09](file_stdio_failure_followup.md) | [test_file_stdio_descriptor_zero](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-10](file_stdio_failure_followup.md) | [test_file_stdio_descriptor_read_only](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-11](file_stdio_failure_followup.md) | [test_file_stdio_descriptor_error_after_prefix](../../Test/Test/test_file_stdio_outcomes.cpp) |
| [FSI-12](file_stdio_failure_followup.md) | [test_file_stdio_read_read_error](../../Test/Test/test_file_stdio_outcomes.cpp) |
