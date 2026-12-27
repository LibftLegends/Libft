# Scripting regression results

All 151 planned cases passed on Windows and Linux. The 37 lifecycle cases cover all 28 inactive receiver calls and nine initialization, destruction and ownership transitions. The 114 ordinary cases cover 27 source paths, 33 native and value cases, 42 verifier and executor cases and 12 serialization cases.

The unfiltered Windows suite passed **18,740/18,740** (build/regression_20261219/scripting_batch_all_complete.log) with 1,453 linked test objects, including the older tests, 151 new Scripting cases and eight extra registrations split out of earlier tests.

## Verification

- Windows passed 405/405 focused tests. Linux under WSL passed 176/176 Scripting tests. Both logs contain all 176 Scripting registrations, including the 17 earlier registrations and eight extra registrations from splitting older scenarios. Only the 151 checklist cases reduce the backlog. Logs are in build/regression_20261219/script_windows.log and script_linux.log.
- The initial run passed 252/283. Inactive receivers now abort inside the engine, repeat initialization aborts and moves propagate destroyed state. Two earlier Game tests expected an inactive bridge to allow a limit update. The bridge now enforces its own lifecycle before mutation. The revised tests check for abort. Windows production compilation passed for both changed sources.
- The direct callback failure test reproduced publication of a failed result. The engine now stages callback output until success. A success without a written value is outside the checklist and has no new contract assertion.
- The source tests reproduced stale diagnostics after an oversized source and a runtime error. Diagnostics now reflect the current failure and clear the span when no location is available. Tests also check precise parser spans and exact retained-string allocation requests.

## Existing test corrections

- [Engine and bytecode](../../Test/Test/test_scripting_engine.cpp) checks the parser error span, all bytes of an unchanged program and the successful round trip. [Execution cases](../../Test/Test/test_scripting_execution.cpp) separately exercise stack depths 32 and 33, budget failure, unequal join depths and an unsupported opcode. [Serialization cases](../../Test/Test/test_scripting_bytecode.cpp) separately check checksum, truncation, magic and capacity failures, including all sentinels.
- [Native manifest](../../Test/Test/test_scripting_native_manifest.cpp) checks inactive calls through the abort fixture, null output while active, and preservation of IDs after duplicate registration or lookup failure.
- SCR-L03 and SCR-L04 alias SC-L07-U and SC-L07-D. SCR-S11 through SCR-S15 are covered by executor cases. Parser nesting limits, the unused token limit and logical short-circuit semantics remain outside the ledger.

## New cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [SC-BE01](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_null_buffer`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE02](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_null_size`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE03](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_unsupported_program`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE04](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_null_input`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE05](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_null_destination`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE06](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_short_header`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE07](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_excess_span`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE08](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_unsupported_version`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE09](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_empty_program`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE10](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_excess_instructions`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE11](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_excess_strings`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-BE12](scripting_bytecode_envelope_followup.md) | [`test_scripting_bytecode_trailing_byte`](../../Test/Test/test_scripting_bytecode.cpp) | Windows, Linux |
| [SC-EX01](scripting_execution_followup.md) | [`test_scripting_execute_null_output`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX02](scripting_execution_followup.md) | [`test_scripting_execute_unsupported_version`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX03](scripting_execution_followup.md) | [`test_scripting_execute_exact_budget`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX04](scripting_execution_followup.md) | [`test_scripting_execute_budget_retry`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX05](scripting_execution_followup.md) | [`test_scripting_execute_zero_divisor`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX06](scripting_execution_followup.md) | [`test_scripting_execute_division_range`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX07](scripting_execution_followup.md) | [`test_scripting_execute_negate_minimum`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX08](scripting_execution_followup.md) | [`test_scripting_execute_negate_boolean`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX09](scripting_execution_followup.md) | [`test_scripting_execute_add_overflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX10](scripting_execution_followup.md) | [`test_scripting_execute_subtract_overflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX11](scripting_execution_followup.md) | [`test_scripting_execute_multiply_overflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX12](scripting_execution_followup.md) | [`test_scripting_execute_arithmetic_type`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX13](scripting_execution_followup.md) | [`test_scripting_execute_borrowed_string`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX14](scripting_execution_followup.md) | [`test_scripting_execute_empty_string`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX17](scripting_execution_followup.md) | [`test_scripting_execute_skip_false_branch`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX18](scripting_execution_followup.md) | [`test_scripting_execute_skip_true_branch`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-EX19](scripting_execution_followup.md) | [`test_scripting_execute_maximum_arguments`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-L06](runtime_followup.md) | [`test_scripting_engine_destroy_then_reinitialize_clears_results`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SC-L07-D](runtime_followup.md) | [`test_scripting_engine_destroy_from_destroyed_state`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SC-L07-U](runtime_followup.md) | [`test_scripting_engine_destroy_from_uninitialized_state`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SC-VE01](scripting_execution_followup.md) | [`test_scripting_verify_version`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE02](scripting_execution_followup.md) | [`test_scripting_verify_empty`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE03](scripting_execution_followup.md) | [`test_scripting_verify_excess_count`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE04](scripting_execution_followup.md) | [`test_scripting_verify_excess_data`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE05](scripting_execution_followup.md) | [`test_scripting_verify_boolean_range`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE06](scripting_execution_followup.md) | [`test_scripting_verify_load_slot`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE07](scripting_execution_followup.md) | [`test_scripting_verify_store_slot`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE08](scripting_execution_followup.md) | [`test_scripting_verify_string_range`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE09](scripting_execution_followup.md) | [`test_scripting_verify_dup_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE10](scripting_execution_followup.md) | [`test_scripting_verify_store_local_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE11](scripting_execution_followup.md) | [`test_scripting_verify_negate_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE12](scripting_execution_followup.md) | [`test_scripting_verify_logical_not_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE13](scripting_execution_followup.md) | [`test_scripting_verify_pop_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE14](scripting_execution_followup.md) | [`test_scripting_verify_add_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE15](scripting_execution_followup.md) | [`test_scripting_verify_equal_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE16](scripting_execution_followup.md) | [`test_scripting_verify_logical_and_underflow`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE17](scripting_execution_followup.md) | [`test_scripting_verify_absent_native`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE18](scripting_execution_followup.md) | [`test_scripting_verify_excess_arguments`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE19](scripting_execution_followup.md) | [`test_scripting_verify_missing_operand`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE20](scripting_execution_followup.md) | [`test_scripting_verify_missing_condition`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE21](scripting_execution_followup.md) | [`test_scripting_verify_conditional_target`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE22](scripting_execution_followup.md) | [`test_scripting_verify_jump_target`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE23](scripting_execution_followup.md) | [`test_scripting_verify_empty_return`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE24](scripting_execution_followup.md) | [`test_scripting_verify_surplus_return`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SC-VE25](scripting_execution_followup.md) | [`test_scripting_verify_fallthrough`](../../Test/Test/test_scripting_execution.cpp) | Windows, Linux |
| [SCR-L01](scripting.md) | [`test_scripting_replace_owned_result`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-L02](scripting_lifecycle_followup.md) | [`test_scripting_repeat_initialize`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-L05](scripting_lifecycle_followup.md) | [`test_scripting_move_into_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-L06](scripting_lifecycle_followup.md) | [`test_scripting_self_move_owned`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-L07](scripting_lifecycle_followup.md) | [`test_scripting_move_from_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-L08](scripting_lifecycle_followup.md) | [`test_scripting_move_from_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R01](scripting_lifecycle_followup.md) | [`test_scripting_receiver_register_native_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R02](scripting_lifecycle_followup.md) | [`test_scripting_receiver_register_native_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R03](scripting_lifecycle_followup.md) | [`test_scripting_receiver_set_operation_limit_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R04](scripting_lifecycle_followup.md) | [`test_scripting_receiver_set_operation_limit_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R05](scripting_lifecycle_followup.md) | [`test_scripting_receiver_execute_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R06](scripting_lifecycle_followup.md) | [`test_scripting_receiver_execute_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R07](scripting_lifecycle_followup.md) | [`test_scripting_receiver_compile_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R08](scripting_lifecycle_followup.md) | [`test_scripting_receiver_compile_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R09](scripting_lifecycle_followup.md) | [`test_scripting_receiver_verify_program_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R10](scripting_lifecycle_followup.md) | [`test_scripting_receiver_verify_program_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R11](scripting_lifecycle_followup.md) | [`test_scripting_receiver_execute_program_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R12](scripting_lifecycle_followup.md) | [`test_scripting_receiver_execute_program_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R13](scripting_lifecycle_followup.md) | [`test_scripting_receiver_serialize_program_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R14](scripting_lifecycle_followup.md) | [`test_scripting_receiver_serialize_program_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R15](scripting_lifecycle_followup.md) | [`test_scripting_receiver_deserialize_program_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R16](scripting_lifecycle_followup.md) | [`test_scripting_receiver_deserialize_program_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R17](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_last_diagnostic_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R18](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_last_diagnostic_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R19](scripting_lifecycle_followup.md) | [`test_scripting_receiver_find_native_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R20](scripting_lifecycle_followup.md) | [`test_scripting_receiver_find_native_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R21](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_native_name_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R22](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_native_name_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R23](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_native_manifest_hash_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R24](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_native_manifest_hash_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R25](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_operation_limit_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R26](scripting_lifecycle_followup.md) | [`test_scripting_receiver_get_operation_limit_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R27](scripting_lifecycle_followup.md) | [`test_scripting_receiver_invoke_native_id_fresh`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-R28](scripting_lifecycle_followup.md) | [`test_scripting_receiver_invoke_native_id_destroyed`](../../Test/Test/test_scripting_engine_lifecycle.cpp) | Windows, Linux |
| [SCR-S01](scripting_source_followup.md) | [`test_scripting_source_null_compile`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S02](scripting_source_followup.md) | [`test_scripting_source_null_execute`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S03](scripting_source_followup.md) | [`test_scripting_source_exact_bytes`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S04](scripting_source_followup.md) | [`test_scripting_source_exact_literal`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S05](scripting_source_followup.md) | [`test_scripting_source_exact_instructions`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S06](scripting_source_followup.md) | [`test_scripting_source_exact_locals`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S07](scripting_source_followup.md) | [`test_scripting_source_exact_arguments`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S08](scripting_source_followup.md) | [`test_scripting_source_zero_limit`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S09](scripting_source_followup.md) | [`test_scripting_source_first_allocation`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S10](scripting_source_followup.md) | [`test_scripting_source_literal_overflow`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S16](scripting_source_followup.md) | [`test_scripting_source_null_program`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S17](scripting_source_followup.md) | [`test_scripting_source_null_result`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S18](scripting_source_followup.md) | [`test_scripting_source_excess_bytes`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S19](scripting_source_followup.md) | [`test_scripting_source_excess_literal`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S20](scripting_source_followup.md) | [`test_scripting_source_excess_instructions`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S21](scripting_source_followup.md) | [`test_scripting_source_excess_locals`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S22](scripting_source_followup.md) | [`test_scripting_source_excess_arguments`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S23](scripting_source_followup.md) | [`test_scripting_source_excess_limit`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S24](scripting_source_followup.md) | [`test_scripting_source_growth_failure`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S25](scripting_source_followup.md) | [`test_scripting_source_reuse_capacity`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S26](scripting_source_followup.md) | [`test_scripting_source_duplicate`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S27](scripting_source_followup.md) | [`test_scripting_source_missing_equals`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S28](scripting_source_followup.md) | [`test_scripting_source_missing_semicolon`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S29](scripting_source_followup.md) | [`test_scripting_source_null_diagnostic`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S30](scripting_source_followup.md) | [`test_scripting_source_runtime_diagnostic`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S31](scripting_source_followup.md) | [`test_scripting_source_replace_diagnostic`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCR-S32](scripting_source_followup.md) | [`test_scripting_source_reset_diagnostic`](../../Test/Test/test_scripting_source.cpp) | Windows, Linux |
| [SCRN-C01](scripting_native_followup.md) | [`test_scripting_native_script_context`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-C02](scripting_native_followup.md) | [`test_scripting_native_script_failure`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-I01](scripting_native_followup.md) | [`test_scripting_native_null_arguments`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-I02](scripting_native_followup.md) | [`test_scripting_native_null_result`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-I03](scripting_native_followup.md) | [`test_scripting_native_excess_arguments`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-I04](scripting_native_followup.md) | [`test_scripting_native_unknown_id`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-I05](scripting_native_followup.md) | [`test_scripting_native_direct_context`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-I06](scripting_native_followup.md) | [`test_scripting_native_direct_failure`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-L01](scripting_native_followup.md) | [`test_scripting_native_borrowed_name`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-L02](scripting_native_followup.md) | [`test_scripting_native_unknown_name`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-L03](scripting_native_followup.md) | [`test_scripting_native_zero_length`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-L04](scripting_native_followup.md) | [`test_scripting_native_null_lookup`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-L05](scripting_native_followup.md) | [`test_scripting_native_null_lookup_id`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-L06](scripting_native_followup.md) | [`test_scripting_native_null_name_output`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-M01](scripting_native_followup.md) | [`test_scripting_native_manifest_empty`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-M02](scripting_native_followup.md) | [`test_scripting_native_manifest_single`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-R01](scripting_native_followup.md) | [`test_scripting_native_register_null_name`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-R02](scripting_native_followup.md) | [`test_scripting_native_register_empty_name`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-R03](scripting_native_followup.md) | [`test_scripting_native_register_null_callback`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-R04](scripting_native_followup.md) | [`test_scripting_native_register_null_id`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-R05](scripting_native_followup.md) | [`test_scripting_native_registry_capacity`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V01](scripting_native_followup.md) | [`test_scripting_native_value_null`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V02](scripting_native_followup.md) | [`test_scripting_native_value_integer`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V03](scripting_native_followup.md) | [`test_scripting_native_value_string`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V04](scripting_native_followup.md) | [`test_scripting_native_value_false`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V05](scripting_native_followup.md) | [`test_scripting_native_value_null_target`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V06](scripting_native_followup.md) | [`test_scripting_native_value_integer_target`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V07](scripting_native_followup.md) | [`test_scripting_native_value_string_target`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V08](scripting_native_followup.md) | [`test_scripting_native_value_boolean_target`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V09](scripting_native_followup.md) | [`test_scripting_native_value_missing_data`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V10](scripting_native_followup.md) | [`test_scripting_native_value_oversized`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V11](scripting_native_followup.md) | [`test_scripting_native_value_empty_string`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
| [SCRN-V12](scripting_native_followup.md) | [`test_scripting_native_value_max_string`](../../Test/Test/test_scripting_native_values.cpp) | Windows, Linux |
