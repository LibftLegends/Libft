# Buffer regression results

All **219 planned cases** (106 lifecycle and 113 ordinary) have registrations. The original [operation list](buffer.md) also identifies BUF-OP-22a and BUF-OP-22b individually but omits them from its 30-case subtotal. Those signed-varint failures bring the index to **221**. Provisional contracts remain separate.

The [earlier batch](lifecycle_implementation_batch_1000.md) supplied 91 registrations. This batch adds 128 planned cases, both signed-varint cases and five splits of existing tests, for **135 new runtime registrations**. BMR-C01 and BMR-C02 are compile-time checks and contribute zero runtime registrations.

## Verification

The full Windows suite including legacy tests passed **17,203/17,203** (buffer_all_complete.log). The increase from 16,866 comprises 174 Analytics, 28 Command and 135 Buffer registrations.

The Windows focused run passed **264/267** before the fixes and **267/267** afterward (buffer_owner_first.log and buffer_owner_after.log in build/regression_20261219). Destroying a fresh buffer now preserves its uninitialized state. A failed source lock during copy initialization or move leaves a fresh destination destroyed with no owned storage. The production implementation passed syntax checking with test hooks disabled.

## Existing registrations

The earlier FND-06b fixture separates fresh and destroyed receivers. Six further corrections cover forced relocation, fixed-capacity rejection, cursor and payload retention on shrink, sized-writer rollback, world-delta rejection before writing, and clear retaining capacity and mode. Three writer splits and two self-transfer splits are outside the case index.

- `test_buffer_byte_buffer_self_append_keeps_source_after_growth`
- `test_buffer_byte_buffer_self_prepend_preserves_cursor_and_failure`
- `test_buffer_byte_buffer_shrink_to_fit_reduces_capacity`
- `test_buffer_byte_buffer_lifecycle_guards_invalid_state_operations`
- `test_buffer_byte_buffer_sized_append_commits_only_complete_writes`
- `test_game_world_delta_snapshot_append_preserves_prefix_and_cursor`
- `test_voxel_generation_config_loads_legacy_ore_records`

## Case index

| Case | Registration | Batch |
| --- | --- | --- |
| BMR-01 | [`test_buffer_slice_empty_at_end`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BMR-02 | [`test_buffer_slice_past_end_zero`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| BMR-03 | [`test_buffer_shrink_exact_no_reallocation`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| BMR-04 | [`test_buffer_shrink_fixed`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BMR-05 | [`test_buffer_self_append_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| BMR-06 | [`test_buffer_self_prepend_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| BMR-L01 | [`test_buffer_initialize_locked_source_into_live`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BMR-L02 | [`test_buffer_move_locked_source_into_live`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BSR-01 | [`test_buffer_append_u16_be_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-02 | [`test_buffer_append_u16_le_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-03 | [`test_buffer_append_u32_be_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-04 | [`test_buffer_append_u32_le_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-05 | [`test_buffer_append_u64_be_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-06 | [`test_buffer_append_u64_le_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-07 | [`test_buffer_read_u16_be_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-08 | [`test_buffer_read_u16_le_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-09 | [`test_buffer_read_u32_be_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-10 | [`test_buffer_read_u32_le_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-11 | [`test_buffer_read_u64_be_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-12 | [`test_buffer_read_u64_le_literal`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-13 | [`test_buffer_append_varuint64_zero`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-14 | [`test_buffer_read_varuint64_zero`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-15 | [`test_buffer_append_varuint64_maximum`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-16 | [`test_buffer_read_varuint64_maximum`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-17 | [`test_buffer_append_varint64_minimum`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-18 | [`test_buffer_read_varint64_minimum`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-19 | [`test_buffer_append_varint64_maximum`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-20 | [`test_buffer_read_varint64_maximum`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-21 | [`test_buffer_append_varint64_positive_boundary`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-22 | [`test_buffer_read_varint64_positive_boundary`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-23 | [`test_buffer_append_varint64_sign_extension`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-24 | [`test_buffer_read_varint64_sign_extension`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-25 | [`test_buffer_read_u8_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-26 | [`test_buffer_read_u16_be_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-27 | [`test_buffer_read_u16_le_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-28 | [`test_buffer_read_u32_be_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-29 | [`test_buffer_read_u32_le_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-30 | [`test_buffer_read_u64_be_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-31 | [`test_buffer_read_u64_le_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-32 | [`test_buffer_read_varuint64_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-33 | [`test_buffer_read_varint64_null_result`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-34 | [`test_buffer_varuint64_lock_failure`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-35 | [`test_buffer_varint64_lock_failure`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-36 | [`test_buffer_varuint64_exhausted_allocated`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-37 | [`test_buffer_varint64_exhausted_allocated`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-38 | [`test_buffer_sized_append_null_writer`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-39 | [`test_buffer_sized_append_empty`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-40 | [`test_buffer_sized_append_lock_failure`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BSR-41 | [`test_buffer_sized_append_overflow`](../../Test/Test/test_buffer_serialization.cpp) | Buffer |
| BUF-G01-D | [`test_buffer_buf_g01_d_reserve`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G01-U | [`test_buffer_buf_g01_u_reserve`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G02-D | [`test_buffer_buf_g02_d_clear`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G02-U | [`test_buffer_buf_g02_u_clear`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G03-D | [`test_buffer_buf_g03_d_set_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G03-U | [`test_buffer_buf_g03_u_set_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G04-D | [`test_buffer_buf_g04_d_consume`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G04-U | [`test_buffer_buf_g04_u_consume`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G05-D | [`test_buffer_buf_g05_d_append_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G05-U | [`test_buffer_buf_g05_u_append_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G06-D | [`test_buffer_buf_g06_d_prepend_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G06-U | [`test_buffer_buf_g06_u_prepend_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G07-D | [`test_buffer_buf_g07_d_read`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G07-U | [`test_buffer_buf_g07_u_read`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G08-D | [`test_buffer_buf_g08_d_shrink_to_fit`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G08-U | [`test_buffer_buf_g08_u_shrink_to_fit`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G09-D | [`test_buffer_buf_g09_d_view`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G09-U | [`test_buffer_buf_g09_u_view`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G10-D | [`test_buffer_buf_g10_d_overwrite_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G10-U | [`test_buffer_buf_g10_u_overwrite_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G11-D | [`test_buffer_buf_g11_d_read_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G11-U | [`test_buffer_buf_g11_u_read_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G12-D | [`test_buffer_buf_g12_d_read_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G12-U | [`test_buffer_buf_g12_u_read_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G13-D | [`test_buffer_buf_g13_d_find`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G13-U | [`test_buffer_buf_g13_u_find`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G14-D | [`test_buffer_buf_g14_d_peek`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G14-U | [`test_buffer_buf_g14_u_peek`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G15-D | [`test_buffer_buf_g15_d_skip`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G15-U | [`test_buffer_buf_g15_u_skip`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G16-D | [`test_buffer_buf_g16_d_slice`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G16-U | [`test_buffer_buf_g16_u_slice`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G17-D | [`test_buffer_buf_g17_d_data`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G17-U | [`test_buffer_buf_g17_u_data`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G18-D | [`test_buffer_buf_g18_d_size`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G18-U | [`test_buffer_buf_g18_u_size`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G19-D | [`test_buffer_buf_g19_d_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G19-U | [`test_buffer_buf_g19_u_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G20-D | [`test_buffer_buf_g20_d_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G20-U | [`test_buffer_buf_g20_u_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G21-D | [`test_buffer_buf_g21_d_remaining`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G21-U | [`test_buffer_buf_g21_u_remaining`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G22-D | [`test_buffer_buf_g22_d_is_fixed_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G22-U | [`test_buffer_buf_g22_u_is_fixed_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G23-D | [`test_buffer_buf_g23_d_enable_thread_safety`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G23-U | [`test_buffer_buf_g23_u_enable_thread_safety`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G24-D | [`test_buffer_buf_g24_d_is_thread_safe`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G24-U | [`test_buffer_buf_g24_u_is_thread_safe`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G25-D | [`test_buffer_buf_g25_d_ft_byte_buffer_append_sized`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G25-U | [`test_buffer_buf_g25_u_ft_byte_buffer_append_sized`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G26-U | [`test_buffer_buf_g26_u_get_error`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G27-U | [`test_buffer_buf_g27_u_get_error_str`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G28-D | [`test_buffer_buf_g28_d_reset_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G28-U | [`test_buffer_buf_g28_u_reset_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G29-D | [`test_buffer_buf_g29_d_append_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G29-U | [`test_buffer_buf_g29_u_append_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G30-D | [`test_buffer_buf_g30_d_append_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G30-U | [`test_buffer_buf_g30_u_append_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G31-D | [`test_buffer_buf_g31_d_append_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G31-U | [`test_buffer_buf_g31_u_append_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G32-D | [`test_buffer_buf_g32_d_append_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G32-U | [`test_buffer_buf_g32_u_append_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G33-D | [`test_buffer_buf_g33_d_append_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G33-U | [`test_buffer_buf_g33_u_append_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G34-D | [`test_buffer_buf_g34_d_append_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G34-U | [`test_buffer_buf_g34_u_append_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G35-D | [`test_buffer_buf_g35_d_append_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G35-U | [`test_buffer_buf_g35_u_append_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G36-D | [`test_buffer_buf_g36_d_append_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G36-U | [`test_buffer_buf_g36_u_append_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G37-D | [`test_buffer_buf_g37_d_append_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G37-U | [`test_buffer_buf_g37_u_append_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G38-D | [`test_buffer_buf_g38_d_read_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G38-U | [`test_buffer_buf_g38_u_read_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G39-D | [`test_buffer_buf_g39_d_read_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G39-U | [`test_buffer_buf_g39_u_read_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G40-D | [`test_buffer_buf_g40_d_read_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G40-U | [`test_buffer_buf_g40_u_read_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G41-D | [`test_buffer_buf_g41_d_read_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G41-U | [`test_buffer_buf_g41_u_read_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G42-D | [`test_buffer_buf_g42_d_read_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G42-U | [`test_buffer_buf_g42_u_read_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G43-D | [`test_buffer_buf_g43_d_read_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G43-U | [`test_buffer_buf_g43_u_read_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G44-D | [`test_buffer_buf_g44_d_read_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-G44-U | [`test_buffer_buf_g44_u_read_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) | Earlier |
| BUF-LC-01 | [`test_buffer_destructor_releases_resources`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-02 | [`test_buffer_initialize_capacity_no_memory_retry`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-03 | [`test_buffer_initialize_reader_no_memory_retry`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-04 | [`test_buffer_buf_lc_04_copy_uninitialised_source`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) | Earlier |
| BUF-LC-05 | [`test_buffer_initialize_locked_source_into_fresh`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-06 | [`test_buffer_copy_storage_failure`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-07 | [`test_buffer_move_locked_source_into_fresh`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-08 | [`test_buffer_fresh_destroy_preserves_state`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-09 | [`test_buffer_buf_lc_09_initialize_twice_with_capacity`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) | Earlier |
| BUF-LC-10 | [`test_buffer_initialize_reader_twice`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-LC-11 | [`test_buffer_buf_lc_11_rvalue_uninitialised_source`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) | Earlier |
| BUF-LC-12 | [`test_buffer_buf_lc_12_fresh_default`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) | Earlier |
| BUF-OP-01a | [`test_buffer_reserve_grows`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-01b | [`test_buffer_reserve_within_capacity`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-02 | [`test_buffer_reserve_fixed_rejected`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-04 | [`test_buffer_position_past_size`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-05 | [`test_buffer_consume_past_remaining`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-06 | [`test_buffer_append_null`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-07 | [`test_buffer_append_null_empty`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-08 | [`test_buffer_append_overflow`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-09 | [`test_buffer_append_fresh_source`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-10 | [`test_buffer_append_destroyed_source`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-11 | [`test_buffer_prepend_fresh_source`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-12 | [`test_buffer_prepend_destroyed_source`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-13 | [`test_buffer_prepend_other_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| BUF-OP-14 | [`test_buffer_read_null`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-15 | [`test_buffer_read_null_empty`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-16 | [`test_buffer_read_too_long`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-17 | [`test_buffer_view_null`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-18 | [`test_buffer_view_beyond`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-20 | [`test_buffer_view_end_empty`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-22a | [`test_buffer_varint64_unterminated`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-22b | [`test_buffer_varint64_too_long`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-23 | [`test_buffer_find_null_needle`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-24 | [`test_buffer_peek_null_empty`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-25 | [`test_buffer_peek_beyond`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-26 | [`test_buffer_peek_too_long`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-27 | [`test_buffer_peek_end_empty`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-28 | [`test_buffer_skip_too_far`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-29 | [`test_buffer_slice_self`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-30 | [`test_buffer_slice_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| BUF-OP-31a | [`test_buffer_slice_into_fresh`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-31b | [`test_buffer_slice_into_destroyed`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-32 | [`test_buffer_shrink_empty_frees_storage`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-OP-P1a | [`test_buffer_append_lock_first`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-OP-P1b | [`test_buffer_append_lock_after_no_mutex`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-OP-P1c | [`test_buffer_append_lock_second_releases_first`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-OP-P2a | [`test_buffer_prepend_lock_first`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-OP-P2b | [`test_buffer_prepend_lock_after_no_mutex`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-OP-P2c | [`test_buffer_prepend_lock_second_releases_first`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-QE-01 | [`test_buffer_missing_needle_error_string`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| BUF-TS-01 | [`test_buffer_disable_without_mutex`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-TS-02 | [`test_buffer_native_mutex_allocation_retry`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-TS-03 | [`test_buffer_enable_twice_same_mutex`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-TS-P2 | [`test_buffer_wrapper_allocation_retry`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| BUF-XF-01 | [`test_buffer_lock_failure_reserve`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-02 | [`test_buffer_lock_failure_append`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-03 | [`test_buffer_lock_failure_read`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-04 | [`test_buffer_lock_failure_consume`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-05 | [`test_buffer_lock_failure_set_read_position`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-06 | [`test_buffer_lock_failure_overwrite_u32_le`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-07 | [`test_buffer_lock_failure_find`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-08 | [`test_buffer_lock_failure_peek`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-09 | [`test_buffer_lock_failure_skip`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-10 | [`test_buffer_lock_failure_view`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-11 | [`test_buffer_lock_failure_shrink_to_fit`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-12 | [`test_buffer_lock_failure_slice`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-13 | [`test_buffer_lock_failure_append_buffer`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-15 | [`test_buffer_lock_failure_prepend_buffer`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-16 | [`test_buffer_lock_failure_clear`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| BUF-XF-17 | [`test_buffer_lock_failure_reset_read_position`](../../Test/Test/test_buffer_lock_failures.cpp) | Buffer |
| FND-06l.1 | [`test_buffer_fnd_06l_1_move_uninitialised_source`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) | Earlier |
| FND-06l.2 | [`test_buffer_self_move_preserves_resources`](../../Test/Test/test_buffer_owner_failures.cpp) | Buffer |
| FND-07b.1 | [`test_buffer_reserve_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| FND-07c.1 | [`test_buffer_append_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| FND-07d.1 | [`test_buffer_append_other_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| FND-07e.1 | [`test_buffer_shrink_allocation_failure_retry`](../../Test/Test/test_buffer_storage_rollback.cpp) | Buffer |
| FND-08a.1 | [`test_buffer_truncated_u8`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08a.2 | [`test_buffer_truncated_u16_be`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08a.3 | [`test_buffer_truncated_u16_le`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08a.4 | [`test_buffer_truncated_u32_be`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08a.5 | [`test_buffer_truncated_u32_le`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08a.6 | [`test_buffer_truncated_u64_be`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08a.7 | [`test_buffer_truncated_u64_le`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08b.1 | [`test_buffer_varuint64_unterminated`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
| FND-08b.2 | [`test_buffer_varuint64_too_long`](../../Test/Test/test_buffer_operation_boundaries.cpp) | Buffer |
