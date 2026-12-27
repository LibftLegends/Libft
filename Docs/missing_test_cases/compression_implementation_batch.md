# Compression regression results

The Windows runner passed **188/188** tests in the Compression selection (compression_complete.log). The 124 accepted cases consist of 118 new registrations plus six [previous lifecycle guards](lifecycle_implementation_batch_2000.md). The 17 strengthened tests below are separate. Logs are local to build/regression_20261219.

## Evidence

- [Stream options](../../Modules/Compression/Compression_stream.cpp) use the shared lifecycle constants and diagnostic. Destroy preserves the uninitialized or destroyed state. Live cleanup shares the locked disable operation and does not reacquire the transition mutex. Presets accept fresh, destroyed and live options.
- The regular test build suppresses lifecycle diagnostic text. A separate Windows child compiled the stream and Errno diagnostic sources without test hooks, linked against the Windows library archive, captured the state 2 and initialize method diagnostic, and exited via a SIGABRT handler (compression_lifecycle_probe.log). Both modified library sources passed production syntax checks.
- The [access cases](../../Test/Test/test_compression_options_access.cpp) target only the receiver's recursive mutex with the thread-local failure hook and verify the full snapshot on recovery. The canonical snapshot is shared through the internal header. Unaccepted accessor guard and field-retention questions remain open.
- [Codec probes](../../Test/Test/test_compression_buffer_stages.cpp) check destination allocation before a native failure, a successful decode followed by an inconsistent length, and the original frame surviving a denied shrink. The [adapter tests](../../Test/Test/test_compression_adapter_rollback.cpp) distinguish scratch allocation from destination growth and verify recovery.
- [Stream probes](../../Test/Test/test_compression_stream_probe.hpp) use real temporary descriptors, compare accepted bytes, check allocation balance, and distinguish callback stages. System_utils owns syscall retries. Compression consumes the typed write result. The short-write cases check the remaining span and independently decode successful compressed output.
- The native read-failure cases use write-only descriptors. CSF-03 independently forces a read-hook rejection. Thirteen legacy failures now retry on fresh streams and check the resulting bytes.

The unfiltered Windows suite after both Printf and Compression passed **17,709/17,709** (compression_all_complete.log). [Verification history](../review_checkpoint.md#windows-regression-verification) records the first run and the isolated pathfinding repeats.

## Case index

| Plan | Registration | Batch |
| --- | --- | --- |
| [CBB-M01](compression_base64_broader_followup.md) | [`test_compression_base64_one_byte`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M02](compression_base64_broader_followup.md) | [`test_compression_base64_full_group`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M03](compression_base64_broader_followup.md) | [`test_compression_base64_unpadded_pair`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M04](compression_base64_broader_followup.md) | [`test_compression_base64_whitespace`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M05](compression_base64_broader_followup.md) | [`test_compression_base64_caller_exact`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M06](compression_base64_broader_followup.md) | [`test_compression_base64_caller_missing_terminator`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M07](compression_base64_broader_followup.md) | [`test_compression_base64_caller_null_source`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M08](compression_base64_broader_followup.md) | [`test_compression_base64_caller_null_output`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBB-M09](compression_base64_broader_followup.md) | [`test_compression_base64_caller_empty`](../../Test/Test/test_compression_base64_boundaries.cpp) | Compression |
| [CBM-01](compression_memory_broader_followup.md) | [`test_compression_buffer_encoder_recovery`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CBM-02](compression_memory_broader_followup.md) | [`test_compression_buffer_shrink_denial`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-AM01](compression.md) | [`test_compression_uninitialized_source`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-AM02](compression.md) | [`test_compression_uninitialized_destination`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-AM03](compression.md) | [`test_compression_empty_vector_frame`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-CB01](compression_container_broader_followup.md) | [`test_compression_empty_string_clear`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-CB02](compression_container_broader_followup.md) | [`test_compression_empty_vector_clear`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-CB03](compression_container_broader_followup.md) | [`test_compression_resize_string_frame`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-CB04](compression_container_broader_followup.md) | [`test_compression_resize_vector_frame`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-CB05](compression_container_broader_followup.md) | [`test_compression_resize_decoded`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CMP-LM01](compression_options_contract_cases.md) | [`test_compression_options_duplicate_initialize`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CMP-LM02a](compression_options_contract_cases.md) | [`test_compression_options_destroy_uninitialised`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CMP-LM02b](compression_options_contract_cases.md) | [`test_compression_options_destroy_destroyed`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CMP-LM03](compression.md) | [`test_compression_options_native_mutex_denial`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CMP-MM01](compression_memory_broader_followup.md) | [`test_compression_buffer_null_source`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM02](compression_memory_broader_followup.md) | [`test_compression_buffer_encode_denied`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM03](compression_memory_broader_followup.md) | [`test_compression_buffer_empty_roundtrip`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM04](compression_memory_broader_followup.md) | [`test_compression_buffer_null_size`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM05](compression_memory_broader_followup.md) | [`test_compression_buffer_null_frame`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM06](compression_memory_broader_followup.md) | [`test_compression_buffer_short_header`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM07](compression_memory_broader_followup.md) | [`test_compression_buffer_decode_denied`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM08](compression_memory_broader_followup.md) | [`test_compression_buffer_native_error`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-MM09](compression_memory_broader_followup.md) | [`test_compression_buffer_size_mismatch`](../../Test/Test/test_compression_buffer_stages.cpp) | Compression |
| [CMP-OM01](compression.md) | [`test_compression_options_reset_all`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM02](compression.md) | [`test_compression_options_callbacks_progress`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM03](compression.md) | [`test_compression_options_callbacks_cancel`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM04](compression.md) | [`test_compression_options_callbacks_both`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM05](compression.md) | [`test_compression_options_callbacks_context`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM06](compression.md) | [`test_compression_reject_compression_level_low`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM07](compression.md) | [`test_compression_reject_compression_level_high`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM08](compression.md) | [`test_compression_reject_window_bits_low`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM10](compression.md) | [`test_compression_reject_memory_level_low`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM11](compression.md) | [`test_compression_reject_memory_level_high`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM12](compression.md) | [`test_compression_reject_strategy_unknown`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM13](compression.md) | [`test_compression_reject_input_buffer_size_high`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM14](compression.md) | [`test_compression_reject_output_buffer_size_high`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM15](compression.md) | [`test_compression_reject_output_buffer_size_zero`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM16](compression.md) | [`test_compression_reject_input_buffer_size_zero`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM18](compression.md) | [`test_compression_deflate_progress_read`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OM19](compression.md) | [`test_compression_deflate_cancel_start`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OM20](compression.md) | [`test_compression_inflate_progress_read`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OM21](compression.md) | [`test_compression_inflate_cancel_start`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OM22](compression.md) | [`test_compression_options_null_snapshot`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM23](compression.md) | [`test_compression_deflate_input_denied`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM24](compression.md) | [`test_compression_deflate_output_denied`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM25](compression.md) | [`test_compression_inflate_input_denied`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM26](compression.md) | [`test_compression_inflate_output_denied`](../../Test/Test/test_compression_stream_validation.cpp) | Compression |
| [CMP-OM27](compression.md) | [`test_compression_options_null_speed`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM28](compression.md) | [`test_compression_options_null_ratio`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CMP-OM29](compression.md) | [`test_compression_deflate_progress_none`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OM30](compression.md) | [`test_compression_deflate_cancel_none`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OM31](compression.md) | [`test_compression_inflate_progress_none`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OM32](compression.md) | [`test_compression_inflate_cancel_none`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CMP-OP03](compression.md) | [`test_compression_destination_string_denial`](../../Test/Test/test_compression_adapter_rollback.cpp) | Compression |
| [CSF-01](compression_stream_broader_followup.md) | [`test_compression_deflate_bad_output`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-02](compression_stream_broader_followup.md) | [`test_compression_inflate_bad_output`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-03](compression_stream_broader_followup.md) | [`test_compression_deflate_read_rejected`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-04](compression_stream_broader_followup.md) | [`test_compression_inflate_process_z_need_dict`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-05](compression_stream_broader_followup.md) | [`test_compression_inflate_process_z_mem_error`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-06](compression_stream_broader_followup.md) | [`test_compression_inflate_process_z_version_error`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-07](compression_stream_broader_followup.md) | [`test_compression_deflate_write_partial`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-08](compression_stream_broader_followup.md) | [`test_compression_inflate_write_partial`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-09](compression_stream_broader_followup.md) | [`test_compression_deflate_write_interrupt`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-10](compression_stream_broader_followup.md) | [`test_compression_inflate_write_interrupt`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-11](compression_stream_broader_followup.md) | [`test_compression_deflate_write_zero`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-12](compression_stream_broader_followup.md) | [`test_compression_inflate_write_zero`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-13](compression_stream_broader_followup.md) | [`test_compression_deflate_write_hard`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-14](compression_stream_broader_followup.md) | [`test_compression_inflate_write_hard`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-15](compression_stream_broader_followup.md) | [`test_compression_deflate_snapshot_denied`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-16](compression_stream_broader_followup.md) | [`test_compression_inflate_snapshot_denied`](../../Test/Test/test_compression_stream_writes.cpp) | Compression |
| [CSF-17](compression_stream_broader_followup.md) | [`test_compression_deflate_progress_written`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CSF-18](compression_stream_broader_followup.md) | [`test_compression_inflate_progress_written`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CSF-19](compression_stream_broader_followup.md) | [`test_compression_deflate_cancel_read`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CSF-20](compression_stream_broader_followup.md) | [`test_compression_inflate_cancel_read`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CSF-21](compression_stream_broader_followup.md) | [`test_compression_deflate_cancel_written`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CSF-22](compression_stream_broader_followup.md) | [`test_compression_inflate_cancel_written`](../../Test/Test/test_compression_stream_events.cpp) | Compression |
| [CSK-01](compression_options_contract_cases.md) | [`test_compression_options_speed_fresh`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSK-02](compression_options_contract_cases.md) | [`test_compression_options_speed_destroyed`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSK-03](compression_options_contract_cases.md) | [`test_compression_options_ratio_fresh`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSK-04](compression_options_contract_cases.md) | [`test_compression_options_ratio_destroyed`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSK-05](compression_options_contract_cases.md) | [`test_compression_options_snapshot_all_fields`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-G01-D](compression_options_lifecycle.md) | [`test_compression_stream_options_cso_g01_d_enable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) | Earlier |
| [CSO-G01-U](compression_options_lifecycle.md) | [`test_compression_stream_options_cso_g01_u_enable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) | Earlier |
| [CSO-G02-D](compression_options_lifecycle.md) | [`test_compression_stream_options_cso_g02_d_disable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) | Earlier |
| [CSO-G02-U](compression_options_lifecycle.md) | [`test_compression_stream_options_cso_g02_u_disable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) | Earlier |
| [CSO-G03-D](compression_options_lifecycle.md) | [`test_compression_stream_options_cso_g03_d_is_thread_safe`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) | Earlier |
| [CSO-G03-U](compression_options_lifecycle.md) | [`test_compression_stream_options_cso_g03_u_is_thread_safe`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) | Earlier |
| [CSO-L01](compression_options_lifecycle.md) | [`test_compression_options_fresh`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-L02](compression_options_lifecycle.md) | [`test_compression_options_initialize`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-L03](compression_options_lifecycle.md) | [`test_compression_options_destroy`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-L04](compression_options_lifecycle.md) | [`test_compression_options_reactivate`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-L05](compression_options_lifecycle.md) | [`test_compression_options_enable_twice`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-L06](compression_options_lifecycle.md) | [`test_compression_options_disable_twice`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-L07](compression_options_lifecycle.md) | [`test_compression_options_outer_mutex_denial`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-L08](compression_options_lifecycle.md) | [`test_compression_options_scoped_mutex_cleanup`](../../Test/Test/test_compression_options_transitions.cpp) | Compression |
| [CSO-O01](compression_options_lifecycle.md) | [`test_compression_options_lock_reset`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O02](compression_options_lifecycle.md) | [`test_compression_options_lock_set_input_buffer_size`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O03](compression_options_lifecycle.md) | [`test_compression_options_lock_set_output_buffer_size`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O04](compression_options_lifecycle.md) | [`test_compression_options_lock_set_progress_callback`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O05](compression_options_lifecycle.md) | [`test_compression_options_lock_set_cancel_callback`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O06](compression_options_lifecycle.md) | [`test_compression_options_lock_set_callbacks`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O07](compression_options_lifecycle.md) | [`test_compression_options_lock_set_compression_level`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O08](compression_options_lifecycle.md) | [`test_compression_options_lock_set_window_bits`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O09](compression_options_lifecycle.md) | [`test_compression_options_lock_set_memory_level`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O10](compression_options_lifecycle.md) | [`test_compression_options_lock_set_strategy`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O11](compression_options_lifecycle.md) | [`test_compression_options_lock_get_input_buffer_size`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O12](compression_options_lifecycle.md) | [`test_compression_options_lock_get_output_buffer_size`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O13](compression_options_lifecycle.md) | [`test_compression_options_lock_get_progress_callback`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O14](compression_options_lifecycle.md) | [`test_compression_options_lock_get_cancel_callback`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O15](compression_options_lifecycle.md) | [`test_compression_options_lock_get_callback_user_data`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O16](compression_options_lifecycle.md) | [`test_compression_options_lock_get_compression_level`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O17](compression_options_lifecycle.md) | [`test_compression_options_lock_get_window_bits`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O18](compression_options_lifecycle.md) | [`test_compression_options_lock_get_memory_level`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O19](compression_options_lifecycle.md) | [`test_compression_options_lock_get_strategy`](../../Test/Test/test_compression_options_access.cpp) | Compression |
| [CSO-O20](compression_options_lifecycle.md) | [`test_compression_options_lock_snapshot`](../../Test/Test/test_compression_options_access.cpp) | Compression |

## Strengthened tests

| Review | Existing registration |
| --- | --- |
| CMP-LS01 | [`test_compress_stream_options_disable_thread_safety_releases_mutex`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS01 | [`test_ft_compress_stream_reports_deflate_init_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS02 | [`test_ft_compress_stream_reports_read_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS03 | [`test_ft_compress_stream_reports_deflate_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS04 | [`test_ft_compress_stream_reports_buffer_exhaustion`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS05 | [`test_ft_compress_stream_reports_write_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS06 | [`test_ft_decompress_stream_reports_inflate_init_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS07 | [`test_ft_decompress_stream_reports_read_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS08 | [`test_ft_decompress_stream_reports_inflate_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS09 | [`test_ft_decompress_stream_reports_buffer_exhaustion`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS10 | [`test_ft_decompress_stream_reports_stream_errors`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS11 | [`test_ft_decompress_stream_reports_write_failure`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS12 | [`test_ft_decompress_stream_rejects_trailing_bytes`](../../Test/Test/test_compression_stream.cpp) |
| CMP-MS13 | [`test_ft_decompress_stream_reports_truncated_input`](../../Test/Test/test_compression_stream.cpp) |
| CMP-AS01 | [`test_ft_decompress_vector_to_string_reports_allocator_failure`](../../Test/Test/test_compression_memory.cpp) |
| CSF-S01 | [`test_ft_compress_stream_rejects_invalid_descriptors`](../../Test/Test/test_compression_stream.cpp) |
| CSF-S02 | [`test_ft_decompress_stream_rejects_invalid_descriptors`](../../Test/Test/test_compression_stream.cpp) |
