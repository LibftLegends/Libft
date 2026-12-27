# Printf regression results

The Windows runner passed **188/188** tests selected from all Printf test files (printf_complete.log). This includes 118 previous registrations, 69 planned additions and one supplemental exception recovery check. PFC-08 also passed alone in a child process with a 15-second runner watchdog and a 25-second parent timeout (printf_self.log). Logs are in build/regression_20261219.

The [sequential engine](../../Modules/Printf/printf_engine.cpp) now ends its copied argument list on exceptions as well as normal returns. The supplemental case checks the reported error, skipped count store and subsequent successful reuse. Cleanup itself was verified by code inspection. Both modified library sources passed production syntax checks without LIBFT_TEST_BUILD.

The [existing FILE test](../../Test/Test/test_printf_fprintf.cpp) now keeps a valid stream and uses a [test-only writer hook](../../Modules/Printf/printf_ft_fprintf.cpp). It checks one attempted write of the exact payload and zero flushes. PRT-O10 separately proves the bytes were submitted before a failed final flush. Neither case specifies public errno semantics.

PFC-04 through PFC-06 inject failure immediately before the handler appends to its output, check the attempt and live-slot deltas and inspect outstanding allocations before teardown. The original held questions on stream positioning, reserved counts, registry locks and accessor errors remain outside the accepted inventory.

The unfiltered Windows suite after both Printf and Compression passed **17,709/17,709** (compression_all_complete.log). [Verification history](../review_checkpoint.md#windows-regression-verification) records the first run and the isolated pathfinding repeats.

## Case index

| Plan | Registration |
| --- | --- |
| [PFC-01](printf_custom_followup.md) | [`test_printf_positional_custom_rejected`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-02](printf_custom_followup.md) | [`test_printf_file_custom_error`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-03](printf_custom_followup.md) | [`test_printf_file_custom_context`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-04](printf_custom_followup.md) | [`test_printf_custom_denial_bounded`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-05](printf_custom_followup.md) | [`test_printf_custom_denial_descriptor`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-06](printf_custom_followup.md) | [`test_printf_custom_denial_stream`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-07](printf_custom_followup.md) | [`test_printf_unregister_absent`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-08](printf_custom_followup.md) | [`test_printf_custom_self_removal`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-09](printf_custom_followup.md) | [`test_printf_custom_null_handled`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-10](printf_custom_followup.md) | [`test_printf_custom_null_arguments`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-11](printf_custom_followup.md) | [`test_printf_custom_missing_handler`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFC-12](printf_custom_followup.md) | [`test_printf_custom_prefix_failed`](../../Test/Test/test_printf_custom_dispatch.cpp) |
| [PFE-01](printf_engine_followup.md) | [`test_printf_negative_width`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-02](printf_engine_followup.md) | [`test_printf_negative_precision`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-03](printf_engine_followup.md) | [`test_printf_positional_negative_width`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-04](printf_engine_followup.md) | [`test_printf_positional_negative_precision`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-05](printf_engine_followup.md) | [`test_printf_positional_precision`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-06](printf_engine_followup.md) | [`test_printf_engine_unfinished`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-07](printf_engine_followup.md) | [`test_printf_engine_mixed_positions`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-08](printf_engine_followup.md) | [`test_printf_engine_null_format`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-09](printf_engine_followup.md) | [`test_printf_engine_null_writer`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-10](printf_engine_followup.md) | [`test_printf_engine_null_count`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-11](printf_engine_followup.md) | [`test_printf_engine_empty`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-12](printf_engine_followup.md) | [`test_printf_engine_rejected_literal`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-13](printf_engine_followup.md) | [`test_printf_engine_rejected_prefix`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-14](printf_engine_followup.md) | [`test_printf_engine_allocation_exception`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-15](printf_engine_followup.md) | [`test_printf_engine_sentinel_exception`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-16](printf_engine_followup.md) | [`test_printf_engine_decreasing_count`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-17](printf_engine_followup.md) | [`test_printf_engine_prior_count`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-18](printf_engine_followup.md) | [`test_printf_store_hhn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-19](printf_engine_followup.md) | [`test_printf_store_hn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-20](printf_engine_followup.md) | [`test_printf_store_lln`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-21](printf_engine_followup.md) | [`test_printf_store_zn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-22](printf_engine_followup.md) | [`test_printf_store_positional_hhn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-23](printf_engine_followup.md) | [`test_printf_store_positional_hn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-24](printf_engine_followup.md) | [`test_printf_store_positional_lln`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-25](printf_engine_followup.md) | [`test_printf_store_positional_zn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-26](printf_engine_followup.md) | [`test_printf_store_positional_jn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFE-27](printf_engine_followup.md) | [`test_printf_store_positional_tn`](../../Test/Test/test_printf_engine_callbacks.cpp) |
| [PFH-01](printf_stream_hook_followup.md) | [`test_printf_tell_one_byte`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PFH-02](printf_stream_hook_followup.md) | [`test_printf_tell_length_only`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PFH-03](printf_stream_hook_followup.md) | [`test_printf_tell_embedded_zero`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PFH-04](printf_stream_hook_followup.md) | [`test_printf_reject_second_flush`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PFH-05](printf_stream_hook_followup.md) | [`test_printf_null_flush`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PFH-06](printf_stream_hook_followup.md) | [`test_printf_restore_flush`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PFH-07](printf_stream_hook_followup.md) | [`test_printf_restore_tell`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PRA-01](printf_arguments_followup.md) | [`test_printf_argument_empty_text`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-02](printf_arguments_followup.md) | [`test_printf_argument_prior_character`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-03](printf_arguments_followup.md) | [`test_printf_argument_pointer_prefix_failure`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-04](printf_arguments_followup.md) | [`test_printf_argument_pointer_digits_failure`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-05](printf_arguments_followup.md) | [`test_printf_argument_sign_failure`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-06](printf_arguments_followup.md) | [`test_printf_argument_magnitude_failure`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-07](printf_arguments_followup.md) | [`test_printf_argument_zero_octal`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-08](printf_arguments_followup.md) | [`test_printf_argument_full_octal`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-09](printf_arguments_followup.md) | [`test_printf_argument_full_hex`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-10](printf_arguments_followup.md) | [`test_printf_argument_default_float`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-11](printf_arguments_followup.md) | [`test_printf_argument_default_scientific`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-12](printf_arguments_followup.md) | [`test_printf_argument_zero_general`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-13](printf_arguments_followup.md) | [`test_printf_argument_default_general`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-14](printf_arguments_followup.md) | [`test_printf_argument_precision_denial`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-15](printf_arguments_followup.md) | [`test_printf_argument_float_failure`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-16](printf_arguments_followup.md) | [`test_printf_argument_empty_string`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-17](printf_arguments_followup.md) | [`test_printf_argument_stored_error`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRA-18](printf_arguments_followup.md) | [`test_printf_argument_embedded_zero`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRT-B01](printf_buffer_followup.md) | [`test_printf_one_byte_buffer`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PRT-B02](printf_buffer_followup.md) | [`test_printf_variadic_one_byte_buffer`](../../Test/Test/test_printf_stream_hooks.cpp) |
| [PRT-O07](printf.md) | [`test_printf_descriptor_second_span_failure`](../../Test/Test/test_printf_descriptor_arguments.cpp) |
| [PRT-O10](printf.md) | [`test_printf_failed_final_flush`](../../Test/Test/test_printf_fprintf.cpp) |
| [PRT-O11](printf.md) | [`test_printf_variadic_null_destination`](../../Test/Test/test_printf_stream_hooks.cpp) |
| Supplemental | [`test_printf_throwing_custom_recovery`](../../Test/Test/test_printf_custom_dispatch.cpp) |
