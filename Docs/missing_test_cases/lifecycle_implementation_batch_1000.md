# Second lifecycle implementation batch

This batch adds 1,000 individual registrations in 51 test files. Each registration has one design ID. The source ledgers retain their original audit wording. The table below supersedes the missing status for the listed IDs only.

The campus commit `7be2c2f1` added 433 and removed six `FT_TEST` declarations under `Test/Test`. Its Basic, Errno, CMA and SCMA work and the [earlier local batch](lifecycle_implementation_batch_2026-12.md) are excluded. The five provisional destroyed-source map cases MAP-G31-D through MAP-G35-D remain open. UMAP-LC-015 is also deferred because its original abort expectation conflicts with the destroyed-source propagation contract.

| Module | Registrations |
|---|---:|
| Buffer | 91 |
| CPP_class | 99 |
| Template | 515 |
| Math | 295 |

## Verification

On 2026-12-19 the focused native Windows run passed **1,001/1,001**, including these 1,000 registrations and the runner's cleanup check. Of the new tests, 894 exercise abort paths and 106 check successful lifecycle behavior. A separate run passed **19/19**, including 18 existing vector tests and the same cleanup check.

VEC-009 reproduced a missing source guard before the fix. Vector copy initialization now rejects an uninitialized source before changing the destination. VEC-010 checks that a destroyed source propagates its state and that the destination can subsequently initialize.

The MinGW C++17 focused executable compiled the batch as one translation unit, with current CMA sources, Errno internals, the runner and cached Windows test archives for remaining dependencies. Both executables ran from the Test directory with successful test output hidden. A clean full-suite build and non-Windows runs remain unverified.

The [guard fixture](../../Test/Test/test_lifecycle_guard_fixture.hpp) prepares owners before signal capture. Destroyed-state cases check both initialization and destruction. The Windows signal helper detects termination by SIGABRT without asserting the diagnostic text. Successful transfer cases inspect destination and source separately.

## [buffer](buffer.md) (91)

| Design ID | Registration |
|---|---|
| BUF-G01-D | [`test_buffer_buf_g01_d_reserve`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G01-U | [`test_buffer_buf_g01_u_reserve`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G02-D | [`test_buffer_buf_g02_d_clear`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G02-U | [`test_buffer_buf_g02_u_clear`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G03-D | [`test_buffer_buf_g03_d_set_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G03-U | [`test_buffer_buf_g03_u_set_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G04-D | [`test_buffer_buf_g04_d_consume`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G04-U | [`test_buffer_buf_g04_u_consume`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G05-D | [`test_buffer_buf_g05_d_append_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G05-U | [`test_buffer_buf_g05_u_append_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G06-D | [`test_buffer_buf_g06_d_prepend_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G06-U | [`test_buffer_buf_g06_u_prepend_buffer`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G07-D | [`test_buffer_buf_g07_d_read`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G07-U | [`test_buffer_buf_g07_u_read`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G08-D | [`test_buffer_buf_g08_d_shrink_to_fit`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G08-U | [`test_buffer_buf_g08_u_shrink_to_fit`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G09-D | [`test_buffer_buf_g09_d_view`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G09-U | [`test_buffer_buf_g09_u_view`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G10-D | [`test_buffer_buf_g10_d_overwrite_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G10-U | [`test_buffer_buf_g10_u_overwrite_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G11-D | [`test_buffer_buf_g11_d_read_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G11-U | [`test_buffer_buf_g11_u_read_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G12-D | [`test_buffer_buf_g12_d_read_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G12-U | [`test_buffer_buf_g12_u_read_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G13-D | [`test_buffer_buf_g13_d_find`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G13-U | [`test_buffer_buf_g13_u_find`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G14-D | [`test_buffer_buf_g14_d_peek`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G14-U | [`test_buffer_buf_g14_u_peek`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G15-D | [`test_buffer_buf_g15_d_skip`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G15-U | [`test_buffer_buf_g15_u_skip`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G16-D | [`test_buffer_buf_g16_d_slice`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G16-U | [`test_buffer_buf_g16_u_slice`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G17-D | [`test_buffer_buf_g17_d_data`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G17-U | [`test_buffer_buf_g17_u_data`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G18-D | [`test_buffer_buf_g18_d_size`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G18-U | [`test_buffer_buf_g18_u_size`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G19-D | [`test_buffer_buf_g19_d_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G19-U | [`test_buffer_buf_g19_u_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G20-D | [`test_buffer_buf_g20_d_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G20-U | [`test_buffer_buf_g20_u_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G21-D | [`test_buffer_buf_g21_d_remaining`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G21-U | [`test_buffer_buf_g21_u_remaining`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G22-D | [`test_buffer_buf_g22_d_is_fixed_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G22-U | [`test_buffer_buf_g22_u_is_fixed_capacity`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G23-D | [`test_buffer_buf_g23_d_enable_thread_safety`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G23-U | [`test_buffer_buf_g23_u_enable_thread_safety`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G24-D | [`test_buffer_buf_g24_d_is_thread_safe`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G24-U | [`test_buffer_buf_g24_u_is_thread_safe`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G25-D | [`test_buffer_buf_g25_d_ft_byte_buffer_append_sized`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G25-U | [`test_buffer_buf_g25_u_ft_byte_buffer_append_sized`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G26-U | [`test_buffer_buf_g26_u_get_error`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G27-U | [`test_buffer_buf_g27_u_get_error_str`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G28-D | [`test_buffer_buf_g28_d_reset_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G28-U | [`test_buffer_buf_g28_u_reset_read_position`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G29-D | [`test_buffer_buf_g29_d_append_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G29-U | [`test_buffer_buf_g29_u_append_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G30-D | [`test_buffer_buf_g30_d_append_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G30-U | [`test_buffer_buf_g30_u_append_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G31-D | [`test_buffer_buf_g31_d_append_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G31-U | [`test_buffer_buf_g31_u_append_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G32-D | [`test_buffer_buf_g32_d_append_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G32-U | [`test_buffer_buf_g32_u_append_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G33-D | [`test_buffer_buf_g33_d_append_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G33-U | [`test_buffer_buf_g33_u_append_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G34-D | [`test_buffer_buf_g34_d_append_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G34-U | [`test_buffer_buf_g34_u_append_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G35-D | [`test_buffer_buf_g35_d_append_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G35-U | [`test_buffer_buf_g35_u_append_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G36-D | [`test_buffer_buf_g36_d_append_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G36-U | [`test_buffer_buf_g36_u_append_varuint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G37-D | [`test_buffer_buf_g37_d_append_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G37-U | [`test_buffer_buf_g37_u_append_varint64`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G38-D | [`test_buffer_buf_g38_d_read_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G38-U | [`test_buffer_buf_g38_u_read_u8`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G39-D | [`test_buffer_buf_g39_d_read_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G39-U | [`test_buffer_buf_g39_u_read_u16_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G40-D | [`test_buffer_buf_g40_d_read_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G40-U | [`test_buffer_buf_g40_u_read_u16_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G41-D | [`test_buffer_buf_g41_d_read_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G41-U | [`test_buffer_buf_g41_u_read_u32_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G42-D | [`test_buffer_buf_g42_d_read_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G42-U | [`test_buffer_buf_g42_u_read_u32_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G43-D | [`test_buffer_buf_g43_d_read_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G43-U | [`test_buffer_buf_g43_u_read_u64_be`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G44-D | [`test_buffer_buf_g44_d_read_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-G44-U | [`test_buffer_buf_g44_u_read_u64_le`](../../Test/Test/test_buffer_byte_buffer_public_guards.cpp) |
| BUF-LC-04 | [`test_buffer_buf_lc_04_copy_uninitialised_source`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) |
| BUF-LC-09 | [`test_buffer_buf_lc_09_initialize_twice_with_capacity`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) |
| BUF-LC-11 | [`test_buffer_buf_lc_11_rvalue_uninitialised_source`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) |
| BUF-LC-12 | [`test_buffer_buf_lc_12_fresh_default`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) |
| FND-06l.1 | [`test_buffer_fnd_06l_1_move_uninitialised_source`](../../Test/Test/test_buffer_byte_buffer_owner_transitions.cpp) |

## [cpp_big_number_public_guards](cpp_big_number_public_guards.md) (72)

| Design ID | Registration |
|---|---|
| BNG-02 | [`test_cpp_class_bng_02_assign_base_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-03 | [`test_cpp_class_bng_03_assign_base_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-04 | [`test_cpp_class_bng_04_append_digit_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-05 | [`test_cpp_class_bng_05_append_digit_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-06 | [`test_cpp_class_bng_06_append_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-07 | [`test_cpp_class_bng_07_append_unsigned_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-08 | [`test_cpp_class_bng_08_append_unsigned_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-09 | [`test_cpp_class_bng_09_trim_leading_zeros_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-10 | [`test_cpp_class_bng_10_trim_leading_zeros_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-11 | [`test_cpp_class_bng_11_reduce_to_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-12 | [`test_cpp_class_bng_12_reduce_to_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-13 | [`test_cpp_class_bng_13_clear_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-14 | [`test_cpp_class_bng_14_clear_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-17 | [`test_cpp_class_bng_17_empty_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-19 | [`test_cpp_class_bng_19_is_negative_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-21 | [`test_cpp_class_bng_21_is_positive_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-23 | [`test_cpp_class_bng_23_to_string_base_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-24 | [`test_cpp_class_bng_24_to_string_base_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-25 | [`test_cpp_class_bng_25_enable_thread_safety_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-27 | [`test_cpp_class_bng_27_disable_thread_safety_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-29 | [`test_cpp_class_bng_29_is_thread_safe_owner_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-31 | [`test_cpp_class_bng_31_add_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-32 | [`test_cpp_class_bng_32_add_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-33 | [`test_cpp_class_bng_33_add_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-34 | [`test_cpp_class_bng_34_add_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-35 | [`test_cpp_class_bng_35_subtract_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-36 | [`test_cpp_class_bng_36_subtract_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-37 | [`test_cpp_class_bng_37_subtract_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-38 | [`test_cpp_class_bng_38_subtract_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-39 | [`test_cpp_class_bng_39_multiply_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-40 | [`test_cpp_class_bng_40_multiply_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-41 | [`test_cpp_class_bng_41_multiply_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-42 | [`test_cpp_class_bng_42_multiply_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-43 | [`test_cpp_class_bng_43_divide_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-44 | [`test_cpp_class_bng_44_divide_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-45 | [`test_cpp_class_bng_45_divide_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-46 | [`test_cpp_class_bng_46_divide_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-47 | [`test_cpp_class_bng_47_remainder_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-48 | [`test_cpp_class_bng_48_remainder_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-49 | [`test_cpp_class_bng_49_remainder_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-50 | [`test_cpp_class_bng_50_remainder_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-51 | [`test_cpp_class_bng_51_equal_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-52 | [`test_cpp_class_bng_52_equal_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-53 | [`test_cpp_class_bng_53_equal_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-54 | [`test_cpp_class_bng_54_equal_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-55 | [`test_cpp_class_bng_55_unequal_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-56 | [`test_cpp_class_bng_56_unequal_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-57 | [`test_cpp_class_bng_57_unequal_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-58 | [`test_cpp_class_bng_58_unequal_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-59 | [`test_cpp_class_bng_59_less_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-60 | [`test_cpp_class_bng_60_less_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-61 | [`test_cpp_class_bng_61_less_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-62 | [`test_cpp_class_bng_62_less_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-63 | [`test_cpp_class_bng_63_less_equal_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-64 | [`test_cpp_class_bng_64_less_equal_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-65 | [`test_cpp_class_bng_65_less_equal_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-66 | [`test_cpp_class_bng_66_less_equal_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-67 | [`test_cpp_class_bng_67_greater_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-68 | [`test_cpp_class_bng_68_greater_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-69 | [`test_cpp_class_bng_69_greater_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-70 | [`test_cpp_class_bng_70_greater_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-71 | [`test_cpp_class_bng_71_greater_equal_left_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-72 | [`test_cpp_class_bng_72_greater_equal_left_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-73 | [`test_cpp_class_bng_73_greater_equal_right_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-74 | [`test_cpp_class_bng_74_greater_equal_right_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-75 | [`test_cpp_class_bng_75_mod_pow_base_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-76 | [`test_cpp_class_bng_76_mod_pow_base_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-77 | [`test_cpp_class_bng_77_mod_pow_exponent_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-78 | [`test_cpp_class_bng_78_mod_pow_exponent_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-79 | [`test_cpp_class_bng_79_mod_pow_modulus_uninitialised`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-80 | [`test_cpp_class_bng_80_mod_pow_modulus_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |
| BNG-84 | [`test_cpp_class_bng_84_assign_owner_destroyed`](../../Test/Test/test_cpp_class_big_number_public_guards.cpp) |

## [cpp_string_mutation_guards](cpp_string_mutation_guards.md) (27)

| Design ID | Registration |
|---|---|
| CSG-01 | [`test_cpp_class_string_csg_01_append_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-02 | [`test_cpp_class_string_csg_02_append_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-03 | [`test_cpp_class_string_csg_03_append_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-04 | [`test_cpp_class_string_csg_04_append_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-05 | [`test_cpp_class_string_csg_05_append_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-06 | [`test_cpp_class_string_csg_06_append_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-07 | [`test_cpp_class_string_csg_07_append_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-08 | [`test_cpp_class_string_csg_08_append_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-09 | [`test_cpp_class_string_csg_09_append_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-10 | [`test_cpp_class_string_csg_10_append_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-11 | [`test_cpp_class_string_csg_11_append_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-12 | [`test_cpp_class_string_csg_12_assign_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-13 | [`test_cpp_class_string_csg_13_assign_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-14 | [`test_cpp_class_string_csg_14_assign_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-15 | [`test_cpp_class_string_csg_15_assign_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-16 | [`test_cpp_class_string_csg_16_assign_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-17 | [`test_cpp_class_string_csg_17_assign_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-18 | [`test_cpp_class_string_csg_18_assign_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-19 | [`test_cpp_class_string_csg_19_assign_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-20 | [`test_cpp_class_string_csg_20_clear_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-21 | [`test_cpp_class_string_csg_21_clear_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-22 | [`test_cpp_class_string_csg_22_erase_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-23 | [`test_cpp_class_string_csg_23_erase_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-24 | [`test_cpp_class_string_csg_24_resize_length_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-25 | [`test_cpp_class_string_csg_25_resize_length_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-26 | [`test_cpp_class_string_csg_26_push_back_uninitialised`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |
| CSG-27 | [`test_cpp_class_string_csg_27_push_back_destroyed`](../../Test/Test/test_cpp_class_string_mutation_public_guards.cpp) |

## [math_linear_algebra_public_guards](math_linear_algebra_public_guards.md) (151)

| Design ID | Registration |
|---|---|
| MLAG-001 | [`test_math_vector2_mlag_001_get_x_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-002 | [`test_math_vector2_mlag_002_get_y_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-003 | [`test_math_vector2_mlag_003_get_y_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-004 | [`test_math_vector2_mlag_004_length_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-005 | [`test_math_vector2_mlag_005_length_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-006 | [`test_math_vector2_mlag_006_normalize_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-007 | [`test_math_vector2_mlag_007_normalize_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-008 | [`test_math_vector2_mlag_008_enable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-009 | [`test_math_vector2_mlag_009_enable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-010 | [`test_math_vector2_mlag_010_disable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-011 | [`test_math_vector2_mlag_011_disable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-012 | [`test_math_vector2_mlag_012_is_thread_safe_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-013 | [`test_math_vector2_mlag_013_is_thread_safe_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-014 | [`test_math_vector2_mlag_014_get_error_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-015 | [`test_math_vector2_mlag_015_get_error_str_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-016 | [`test_math_vector2_mlag_016_add_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-017 | [`test_math_vector2_mlag_017_add_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-018 | [`test_math_vector2_mlag_018_add_operand_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-019 | [`test_math_vector2_mlag_019_add_operand_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-020 | [`test_math_vector2_mlag_020_subtract_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-021 | [`test_math_vector2_mlag_021_subtract_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-022 | [`test_math_vector2_mlag_022_subtract_operand_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-023 | [`test_math_vector2_mlag_023_subtract_operand_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-024 | [`test_math_vector2_mlag_024_dot_receiver_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-025 | [`test_math_vector2_mlag_025_dot_receiver_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-026 | [`test_math_vector2_mlag_026_dot_operand_uninitialised`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-027 | [`test_math_vector2_mlag_027_dot_operand_destroyed`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-028 | [`test_math_vector3_mlag_028_get_x_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-029 | [`test_math_vector3_mlag_029_get_x_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-030 | [`test_math_vector3_mlag_030_get_y_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-031 | [`test_math_vector3_mlag_031_get_y_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-032 | [`test_math_vector3_mlag_032_get_z_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-033 | [`test_math_vector3_mlag_033_get_z_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-034 | [`test_math_vector3_mlag_034_get_components_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-035 | [`test_math_vector3_mlag_035_get_components_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-036 | [`test_math_vector3_mlag_036_length_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-037 | [`test_math_vector3_mlag_037_normalize_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-038 | [`test_math_vector3_mlag_038_normalize_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-039 | [`test_math_vector3_mlag_039_enable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-040 | [`test_math_vector3_mlag_040_enable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-041 | [`test_math_vector3_mlag_041_disable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-042 | [`test_math_vector3_mlag_042_disable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-043 | [`test_math_vector3_mlag_043_is_thread_safe_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-044 | [`test_math_vector3_mlag_044_is_thread_safe_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-045 | [`test_math_vector3_mlag_045_get_error_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-046 | [`test_math_vector3_mlag_046_get_error_str_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-047 | [`test_math_vector3_mlag_047_add_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-048 | [`test_math_vector3_mlag_048_add_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-049 | [`test_math_vector3_mlag_049_add_operand_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-050 | [`test_math_vector3_mlag_050_add_operand_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-051 | [`test_math_vector3_mlag_051_subtract_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-052 | [`test_math_vector3_mlag_052_subtract_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-053 | [`test_math_vector3_mlag_053_subtract_operand_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-054 | [`test_math_vector3_mlag_054_subtract_operand_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-055 | [`test_math_vector3_mlag_055_dot_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-056 | [`test_math_vector3_mlag_056_dot_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-057 | [`test_math_vector3_mlag_057_dot_operand_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-058 | [`test_math_vector3_mlag_058_dot_operand_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-059 | [`test_math_vector3_mlag_059_cross_receiver_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-060 | [`test_math_vector3_mlag_060_cross_receiver_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-061 | [`test_math_vector3_mlag_061_cross_operand_uninitialised`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-062 | [`test_math_vector3_mlag_062_cross_operand_destroyed`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-063 | [`test_math_vector4_mlag_063_get_x_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-064 | [`test_math_vector4_mlag_064_get_x_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-065 | [`test_math_vector4_mlag_065_get_y_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-066 | [`test_math_vector4_mlag_066_get_y_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-067 | [`test_math_vector4_mlag_067_get_z_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-068 | [`test_math_vector4_mlag_068_get_z_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-069 | [`test_math_vector4_mlag_069_get_w_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-070 | [`test_math_vector4_mlag_070_get_w_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-071 | [`test_math_vector4_mlag_071_length_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-072 | [`test_math_vector4_mlag_072_length_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-073 | [`test_math_vector4_mlag_073_normalize_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-074 | [`test_math_vector4_mlag_074_normalize_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-075 | [`test_math_vector4_mlag_075_enable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-076 | [`test_math_vector4_mlag_076_enable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-077 | [`test_math_vector4_mlag_077_disable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-078 | [`test_math_vector4_mlag_078_disable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-079 | [`test_math_vector4_mlag_079_is_thread_safe_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-080 | [`test_math_vector4_mlag_080_is_thread_safe_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-081 | [`test_math_vector4_mlag_081_get_error_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-082 | [`test_math_vector4_mlag_082_get_error_str_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-083 | [`test_math_vector4_mlag_083_add_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-084 | [`test_math_vector4_mlag_084_add_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-085 | [`test_math_vector4_mlag_085_add_operand_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-086 | [`test_math_vector4_mlag_086_add_operand_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-087 | [`test_math_vector4_mlag_087_subtract_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-088 | [`test_math_vector4_mlag_088_subtract_receiver_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-089 | [`test_math_vector4_mlag_089_subtract_operand_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-090 | [`test_math_vector4_mlag_090_subtract_operand_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-091 | [`test_math_vector4_mlag_091_dot_receiver_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-092 | [`test_math_vector4_mlag_092_dot_operand_uninitialised`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-093 | [`test_math_vector4_mlag_093_dot_operand_destroyed`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-094 | [`test_math_matrix2_mlag_094_invert_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-095 | [`test_math_matrix2_mlag_095_invert_receiver_destroyed`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-096 | [`test_math_matrix2_mlag_096_enable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-097 | [`test_math_matrix2_mlag_097_enable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-098 | [`test_math_matrix2_mlag_098_disable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-099 | [`test_math_matrix2_mlag_099_disable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-100 | [`test_math_matrix2_mlag_100_is_thread_safe_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-101 | [`test_math_matrix2_mlag_101_is_thread_safe_receiver_destroyed`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-102 | [`test_math_matrix2_mlag_102_get_error_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-103 | [`test_math_matrix2_mlag_103_get_error_str_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-104 | [`test_math_matrix2_mlag_104_multiply_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-105 | [`test_math_matrix2_mlag_105_multiply_receiver_destroyed`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-106 | [`test_math_matrix2_mlag_106_multiply_operand_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-107 | [`test_math_matrix2_mlag_107_multiply_operand_destroyed`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-108 | [`test_math_matrix2_mlag_108_transform_receiver_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-109 | [`test_math_matrix2_mlag_109_transform_operand_uninitialised`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-110 | [`test_math_matrix2_mlag_110_transform_operand_destroyed`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-111 | [`test_math_matrix3_mlag_111_invert_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-112 | [`test_math_matrix3_mlag_112_enable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-113 | [`test_math_matrix3_mlag_113_enable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-114 | [`test_math_matrix3_mlag_114_disable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-115 | [`test_math_matrix3_mlag_115_disable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-116 | [`test_math_matrix3_mlag_116_is_thread_safe_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-117 | [`test_math_matrix3_mlag_117_is_thread_safe_receiver_destroyed`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-118 | [`test_math_matrix3_mlag_118_get_error_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-119 | [`test_math_matrix3_mlag_119_get_error_str_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-120 | [`test_math_matrix3_mlag_120_multiply_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-121 | [`test_math_matrix3_mlag_121_multiply_receiver_destroyed`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-122 | [`test_math_matrix3_mlag_122_multiply_operand_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-123 | [`test_math_matrix3_mlag_123_multiply_operand_destroyed`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-124 | [`test_math_matrix3_mlag_124_transform_receiver_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-125 | [`test_math_matrix3_mlag_125_transform_receiver_destroyed`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-126 | [`test_math_matrix3_mlag_126_transform_operand_uninitialised`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-127 | [`test_math_matrix3_mlag_127_transform_operand_destroyed`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-128 | [`test_math_matrix4_mlag_128_invert_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-129 | [`test_math_matrix4_mlag_129_invert_receiver_destroyed`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-130 | [`test_math_matrix4_mlag_130_enable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-131 | [`test_math_matrix4_mlag_131_enable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-132 | [`test_math_matrix4_mlag_132_disable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-133 | [`test_math_matrix4_mlag_133_disable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-134 | [`test_math_matrix4_mlag_134_is_thread_safe_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-135 | [`test_math_matrix4_mlag_135_is_thread_safe_receiver_destroyed`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-136 | [`test_math_matrix4_mlag_136_get_error_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-137 | [`test_math_matrix4_mlag_137_get_error_str_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-138 | [`test_math_matrix4_mlag_138_multiply_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-139 | [`test_math_matrix4_mlag_139_multiply_operand_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-140 | [`test_math_matrix4_mlag_140_multiply_operand_destroyed`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-141 | [`test_math_matrix4_mlag_141_transform_receiver_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-142 | [`test_math_matrix4_mlag_142_transform_receiver_destroyed`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-143 | [`test_math_matrix4_mlag_143_transform_operand_uninitialised`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-144 | [`test_math_matrix4_mlag_144_transform_operand_destroyed`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-145 | [`test_math_vector2_mlag_145_initialize_receiver_live`](../../Test/Test/test_math_vector2_public_guards.cpp) |
| MLAG-149 | [`test_math_vector3_mlag_149_initialize_receiver_live`](../../Test/Test/test_math_vector3_public_guards.cpp) |
| MLAG-153 | [`test_math_vector4_mlag_153_initialize_receiver_live`](../../Test/Test/test_math_vector4_public_guards.cpp) |
| MLAG-157 | [`test_math_matrix2_mlag_157_initialize_receiver_live`](../../Test/Test/test_math_matrix2_public_guards.cpp) |
| MLAG-161 | [`test_math_matrix3_mlag_161_initialize_receiver_live`](../../Test/Test/test_math_matrix3_public_guards.cpp) |
| MLAG-165 | [`test_math_matrix4_mlag_165_initialize_receiver_live`](../../Test/Test/test_math_matrix4_public_guards.cpp) |
| MLAG-169 | [`test_math_quaternion_mlag_169_initialize_receiver_live`](../../Test/Test/test_math_quaternion_public_guards.cpp) |

## [math_owners](math_owners.md) (115)

| Design ID | Registration |
|---|---|
| MATH-LA-01 | [`test_math_vector2_math_la_01_destroy_fresh`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-02 | [`test_math_vector3_math_la_02_destroy_fresh`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-03 | [`test_math_vector4_math_la_03_destroy_fresh`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-04 | [`test_math_matrix2_math_la_04_destroy_fresh`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-06 | [`test_math_matrix4_math_la_06_destroy_fresh`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-07 | [`test_math_quaternion_math_la_07_destroy_fresh`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-09 | [`test_math_vector3_math_la_09_destroy_twice`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-10 | [`test_math_vector4_math_la_10_destroy_twice`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-100 | [`test_math_vector3_math_la_100_self_copy_uninitialised`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-101 | [`test_math_vector4_math_la_101_self_copy_uninitialised`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-102 | [`test_math_matrix2_math_la_102_self_copy_uninitialised`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-103 | [`test_math_matrix3_math_la_103_self_copy_uninitialised`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-104 | [`test_math_matrix4_math_la_104_self_copy_uninitialised`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-105 | [`test_math_quaternion_math_la_105_self_copy_uninitialised`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-106 | [`test_math_vector2_math_la_106_self_move_destroyed`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-107 | [`test_math_vector3_math_la_107_self_move_destroyed`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-108 | [`test_math_vector4_math_la_108_self_move_destroyed`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-109 | [`test_math_matrix2_math_la_109_self_move_destroyed`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-11 | [`test_math_matrix2_math_la_11_destroy_twice`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-110 | [`test_math_matrix3_math_la_110_self_move_destroyed`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-111 | [`test_math_matrix4_math_la_111_self_move_destroyed`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-112 | [`test_math_quaternion_math_la_112_self_move_destroyed`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-113 | [`test_math_vector2_math_la_113_self_rvalue_destroyed`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-114 | [`test_math_vector3_math_la_114_self_rvalue_destroyed`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-115 | [`test_math_vector4_math_la_115_self_rvalue_destroyed`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-116 | [`test_math_matrix2_math_la_116_self_rvalue_destroyed`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-117 | [`test_math_matrix3_math_la_117_self_rvalue_destroyed`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-118 | [`test_math_matrix4_math_la_118_self_rvalue_destroyed`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-119 | [`test_math_quaternion_math_la_119_self_rvalue_destroyed`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-12 | [`test_math_matrix3_math_la_12_destroy_twice`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-120 | [`test_math_vector2_math_la_120_self_copy_destroyed`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-121 | [`test_math_vector3_math_la_121_self_copy_destroyed`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-122 | [`test_math_vector4_math_la_122_self_copy_destroyed`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-123 | [`test_math_matrix2_math_la_123_self_copy_destroyed`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-124 | [`test_math_matrix3_math_la_124_self_copy_destroyed`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-125 | [`test_math_matrix4_math_la_125_self_copy_destroyed`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-126 | [`test_math_quaternion_math_la_126_self_copy_destroyed`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-13 | [`test_math_matrix4_math_la_13_destroy_twice`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-14 | [`test_math_quaternion_math_la_14_destroy_twice`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-15 | [`test_math_vector2_math_la_15_self_copy`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-16 | [`test_math_vector3_math_la_16_self_copy`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-17 | [`test_math_vector4_math_la_17_self_copy`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-18 | [`test_math_matrix2_math_la_18_self_copy`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-19 | [`test_math_matrix3_math_la_19_self_copy`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-20 | [`test_math_matrix4_math_la_20_self_copy`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-21 | [`test_math_quaternion_math_la_21_self_copy`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-22 | [`test_math_vector2_math_la_22_self_rvalue`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-23 | [`test_math_vector3_math_la_23_self_rvalue`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-24 | [`test_math_vector4_math_la_24_self_rvalue`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-25 | [`test_math_matrix2_math_la_25_self_rvalue`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-26 | [`test_math_matrix3_math_la_26_self_rvalue`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-27 | [`test_math_matrix4_math_la_27_self_rvalue`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-28 | [`test_math_quaternion_math_la_28_self_rvalue`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-29 | [`test_math_vector2_math_la_29_source_move_uninitialised`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-30 | [`test_math_vector3_math_la_30_source_move_uninitialised`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-31 | [`test_math_vector4_math_la_31_source_move_uninitialised`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-32 | [`test_math_matrix2_math_la_32_source_move_uninitialised`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-33 | [`test_math_matrix3_math_la_33_source_move_uninitialised`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-34 | [`test_math_matrix4_math_la_34_source_move_uninitialised`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-35 | [`test_math_quaternion_math_la_35_source_move_uninitialised`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-36 | [`test_math_vector2_math_la_36_self_move_uninitialised`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-37 | [`test_math_vector3_math_la_37_self_move_uninitialised`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-38 | [`test_math_vector4_math_la_38_self_move_uninitialised`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-39 | [`test_math_matrix2_math_la_39_self_move_uninitialised`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-40 | [`test_math_matrix3_math_la_40_self_move_uninitialised`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-41 | [`test_math_matrix4_math_la_41_self_move_uninitialised`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-43 | [`test_math_vector2_math_la_43_replace_live_copy`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-44 | [`test_math_vector3_math_la_44_replace_live_copy`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-45 | [`test_math_vector4_math_la_45_replace_live_copy`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-46 | [`test_math_matrix2_math_la_46_replace_live_copy`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-47 | [`test_math_matrix3_math_la_47_replace_live_copy`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-48 | [`test_math_matrix4_math_la_48_replace_live_copy`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-49 | [`test_math_quaternion_math_la_49_replace_live_copy`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-50 | [`test_math_vector2_math_la_50_replace_live_rvalue`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-52 | [`test_math_vector4_math_la_52_replace_live_rvalue`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-53 | [`test_math_matrix2_math_la_53_replace_live_rvalue`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-54 | [`test_math_matrix3_math_la_54_replace_live_rvalue`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-55 | [`test_math_matrix4_math_la_55_replace_live_rvalue`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-56 | [`test_math_quaternion_math_la_56_replace_live_rvalue`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-57 | [`test_math_vector2_math_la_57_destroyed_destination_move`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-58 | [`test_math_vector3_math_la_58_destroyed_destination_move`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-59 | [`test_math_vector4_math_la_59_destroyed_destination_move`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-60 | [`test_math_matrix2_math_la_60_destroyed_destination_move`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-61 | [`test_math_matrix3_math_la_61_destroyed_destination_move`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-62 | [`test_math_matrix4_math_la_62_destroyed_destination_move`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-63 | [`test_math_quaternion_math_la_63_destroyed_destination_move`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-64 | [`test_math_vector2_math_la_64_destroyed_source_move`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-65 | [`test_math_vector3_math_la_65_destroyed_source_move`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-66 | [`test_math_vector4_math_la_66_destroyed_source_move`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-67 | [`test_math_matrix2_math_la_67_destroyed_source_move`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-68 | [`test_math_matrix3_math_la_68_destroyed_source_move`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-69 | [`test_math_matrix4_math_la_69_destroyed_source_move`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-70 | [`test_math_quaternion_math_la_70_destroyed_source_move`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-71 | [`test_math_vector2_math_la_71_destroyed_source_rvalue`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-72 | [`test_math_vector4_math_la_72_destroyed_source_rvalue`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-73 | [`test_math_matrix3_math_la_73_destroyed_source_rvalue`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-74 | [`test_math_quaternion_math_la_74_destroyed_source_rvalue`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-75 | [`test_math_vector3_math_la_75_destroyed_source_copy`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-76 | [`test_math_matrix2_math_la_76_destroyed_source_copy`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-77 | [`test_math_matrix4_math_la_77_destroyed_source_copy`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-85 | [`test_math_vector2_math_la_85_source_rvalue_uninitialised`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-86 | [`test_math_vector3_math_la_86_source_rvalue_uninitialised`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-87 | [`test_math_vector4_math_la_87_source_rvalue_uninitialised`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-88 | [`test_math_matrix2_math_la_88_source_rvalue_uninitialised`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-89 | [`test_math_matrix3_math_la_89_source_rvalue_uninitialised`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-90 | [`test_math_matrix4_math_la_90_source_rvalue_uninitialised`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-91 | [`test_math_quaternion_math_la_91_source_rvalue_uninitialised`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-92 | [`test_math_vector2_math_la_92_self_rvalue_uninitialised`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |
| MATH-LA-93 | [`test_math_vector3_math_la_93_self_rvalue_uninitialised`](../../Test/Test/test_math_vector3_owner_transitions.cpp) |
| MATH-LA-94 | [`test_math_vector4_math_la_94_self_rvalue_uninitialised`](../../Test/Test/test_math_vector4_owner_transitions.cpp) |
| MATH-LA-95 | [`test_math_matrix2_math_la_95_self_rvalue_uninitialised`](../../Test/Test/test_math_matrix2_owner_transitions.cpp) |
| MATH-LA-96 | [`test_math_matrix3_math_la_96_self_rvalue_uninitialised`](../../Test/Test/test_math_matrix3_owner_transitions.cpp) |
| MATH-LA-97 | [`test_math_matrix4_math_la_97_self_rvalue_uninitialised`](../../Test/Test/test_math_matrix4_owner_transitions.cpp) |
| MATH-LA-98 | [`test_math_quaternion_math_la_98_self_rvalue_uninitialised`](../../Test/Test/test_math_quaternion_owner_transitions.cpp) |
| MATH-LA-99 | [`test_math_vector2_math_la_99_self_copy_uninitialised`](../../Test/Test/test_math_vector2_owner_transitions.cpp) |

## [math_quaternion_guards](math_quaternion_guards.md) (29)

| Design ID | Registration |
|---|---|
| QG-01 | [`test_math_quaternion_qg_01_get_w_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-02 | [`test_math_quaternion_qg_02_get_x_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-03 | [`test_math_quaternion_qg_03_get_y_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-04 | [`test_math_quaternion_qg_04_get_z_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-05 | [`test_math_quaternion_qg_05_get_w_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-06 | [`test_math_quaternion_qg_06_get_x_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-07 | [`test_math_quaternion_qg_07_get_y_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-08 | [`test_math_quaternion_qg_08_get_z_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-09 | [`test_math_quaternion_qg_09_add_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-10 | [`test_math_quaternion_qg_10_add_operand_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-11 | [`test_math_quaternion_qg_11_add_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-12 | [`test_math_quaternion_qg_12_add_operand_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-13 | [`test_math_quaternion_qg_13_multiply_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-14 | [`test_math_quaternion_qg_14_multiply_operand_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-15 | [`test_math_quaternion_qg_15_multiply_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-16 | [`test_math_quaternion_qg_16_multiply_operand_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-17 | [`test_math_quaternion_qg_17_conjugate_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-18 | [`test_math_quaternion_qg_18_conjugate_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-19 | [`test_math_quaternion_qg_19_length_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-20 | [`test_math_quaternion_qg_20_length_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-21 | [`test_math_quaternion_qg_21_normalize_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-22 | [`test_math_quaternion_qg_22_enable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-23 | [`test_math_quaternion_qg_23_enable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-24 | [`test_math_quaternion_qg_24_disable_thread_safety_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-25 | [`test_math_quaternion_qg_25_disable_thread_safety_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-26 | [`test_math_quaternion_qg_26_is_thread_safe_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-27 | [`test_math_quaternion_qg_27_is_thread_safe_receiver_destroyed`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-28 | [`test_math_quaternion_qg_28_get_error_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |
| QG-29 | [`test_math_quaternion_qg_29_get_error_str_receiver_uninitialised`](../../Test/Test/test_math_quaternion_public_guards.cpp) |

## [template_circular_buffer](template_circular_buffer.md) (28)

| Design ID | Registration |
|---|---|
| CBUF-G01D | [`test_template_circular_buffer_cbuf_g01d_push_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G01U | [`test_template_circular_buffer_cbuf_g01u_push_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G02D | [`test_template_circular_buffer_cbuf_g02d_push_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G02U | [`test_template_circular_buffer_cbuf_g02u_push_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G03D | [`test_template_circular_buffer_cbuf_g03d_pop_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G03U | [`test_template_circular_buffer_cbuf_g03u_pop_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G04D | [`test_template_circular_buffer_cbuf_g04d_is_full_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G04U | [`test_template_circular_buffer_cbuf_g04u_is_full_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G05D | [`test_template_circular_buffer_cbuf_g05d_is_empty_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G05U | [`test_template_circular_buffer_cbuf_g05u_is_empty_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G06D | [`test_template_circular_buffer_cbuf_g06d_size_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G06U | [`test_template_circular_buffer_cbuf_g06u_size_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G07D | [`test_template_circular_buffer_cbuf_g07d_capacity_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G07U | [`test_template_circular_buffer_cbuf_g07u_capacity_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G08D | [`test_template_circular_buffer_cbuf_g08d_enable_thread_safety_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G08U | [`test_template_circular_buffer_cbuf_g08u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G09D | [`test_template_circular_buffer_cbuf_g09d_is_thread_safe_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G09U | [`test_template_circular_buffer_cbuf_g09u_is_thread_safe_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G10D | [`test_template_circular_buffer_cbuf_g10d_lock_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G10U | [`test_template_circular_buffer_cbuf_g10u_lock_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G11D | [`test_template_circular_buffer_cbuf_g11d_clear_destroyed`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G11U | [`test_template_circular_buffer_cbuf_g11u_clear_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G12U | [`test_template_circular_buffer_cbuf_g12u_get_error_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-G13U | [`test_template_circular_buffer_cbuf_g13u_get_error_str_uninitialised`](../../Test/Test/test_template_circular_buffer_public_guards.cpp) |
| CBUF-L01 | [`test_template_circular_buffer_cbuf_l01_initialize_twice`](../../Test/Test/test_template_circular_buffer_owner_transitions.cpp) |
| CBUF-L02 | [`test_template_circular_buffer_cbuf_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_circular_buffer_owner_transitions.cpp) |
| CBUF-L04 | [`test_template_circular_buffer_cbuf_l04_reinitialize_after_population`](../../Test/Test/test_template_circular_buffer_owner_transitions.cpp) |
| CBUF-L13 | [`test_template_circular_buffer_cbuf_l13_uninitialised_source`](../../Test/Test/test_template_circular_buffer_owner_transitions.cpp) |

## [template_deque](template_deque.md) (38)

| Design ID | Registration |
|---|---|
| DEQ-G01D | [`test_template_deque_deq_g01d_enable_thread_safety_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G01U | [`test_template_deque_deq_g01u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G02D | [`test_template_deque_deq_g02d_disable_thread_safety_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G02U | [`test_template_deque_deq_g02u_disable_thread_safety_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G03D | [`test_template_deque_deq_g03d_is_thread_safe_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G03U | [`test_template_deque_deq_g03u_is_thread_safe_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G04D | [`test_template_deque_deq_g04d_lock_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G04U | [`test_template_deque_deq_g04u_lock_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G05D | [`test_template_deque_deq_g05d_push_front_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G05U | [`test_template_deque_deq_g05u_push_front_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G06D | [`test_template_deque_deq_g06d_push_front_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G06U | [`test_template_deque_deq_g06u_push_front_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G07D | [`test_template_deque_deq_g07d_push_back_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G07U | [`test_template_deque_deq_g07u_push_back_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G08D | [`test_template_deque_deq_g08d_push_back_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G08U | [`test_template_deque_deq_g08u_push_back_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G09D | [`test_template_deque_deq_g09d_pop_front_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G09U | [`test_template_deque_deq_g09u_pop_front_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G10D | [`test_template_deque_deq_g10d_pop_back_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G10U | [`test_template_deque_deq_g10u_pop_back_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G11D | [`test_template_deque_deq_g11d_front_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G11U | [`test_template_deque_deq_g11u_front_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G12D | [`test_template_deque_deq_g12d_front_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G12U | [`test_template_deque_deq_g12u_front_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G13D | [`test_template_deque_deq_g13d_back_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G13U | [`test_template_deque_deq_g13u_back_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G14D | [`test_template_deque_deq_g14d_back_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G14U | [`test_template_deque_deq_g14u_back_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G15D | [`test_template_deque_deq_g15d_size_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G15U | [`test_template_deque_deq_g15u_size_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G16D | [`test_template_deque_deq_g16d_empty_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G16U | [`test_template_deque_deq_g16u_empty_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G17D | [`test_template_deque_deq_g17d_clear_destroyed`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-G17U | [`test_template_deque_deq_g17u_clear_uninitialised`](../../Test/Test/test_template_deque_public_guards.cpp) |
| DEQ-L01 | [`test_template_deque_deq_l01_initialize_twice`](../../Test/Test/test_template_deque_owner_transitions.cpp) |
| DEQ-L02 | [`test_template_deque_deq_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_deque_owner_transitions.cpp) |
| DEQ-L04 | [`test_template_deque_deq_l04_reinitialize_after_population`](../../Test/Test/test_template_deque_owner_transitions.cpp) |
| DEQ-L11 | [`test_template_deque_deq_l11_uninitialised_source`](../../Test/Test/test_template_deque_owner_transitions.cpp) |

## [template_event_emitter](template_event_emitter.md) (26)

| Design ID | Registration |
|---|---|
| EME-G01D | [`test_template_event_emitter_eme_g01d_enable_thread_safety`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G01U | [`test_template_event_emitter_eme_g01u_enable_thread_safety`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G02D | [`test_template_event_emitter_eme_g02d_is_thread_safe`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G02U | [`test_template_event_emitter_eme_g02u_is_thread_safe`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G03D | [`test_template_event_emitter_eme_g03d_lock`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G03U | [`test_template_event_emitter_eme_g03u_lock`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G04D | [`test_template_event_emitter_eme_g04d_unlock`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G04U | [`test_template_event_emitter_eme_g04u_unlock`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G05D | [`test_template_event_emitter_eme_g05d_on`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G05U | [`test_template_event_emitter_eme_g05u_on`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G06D | [`test_template_event_emitter_eme_g06d_emit`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G06U | [`test_template_event_emitter_eme_g06u_emit`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G07D | [`test_template_event_emitter_eme_g07d_remove_listener`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G07U | [`test_template_event_emitter_eme_g07u_remove_listener`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G08D | [`test_template_event_emitter_eme_g08d_size`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G08U | [`test_template_event_emitter_eme_g08u_size`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G09D | [`test_template_event_emitter_eme_g09d_empty`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G09U | [`test_template_event_emitter_eme_g09u_empty`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G10D | [`test_template_event_emitter_eme_g10d_clear`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G10U | [`test_template_event_emitter_eme_g10u_clear`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G11U | [`test_template_event_emitter_eme_g11u_get_error`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-G12U | [`test_template_event_emitter_eme_g12u_get_error_str`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-L01 | [`test_template_event_emitter_eme_l01_initialize_twice`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-L02 | [`test_template_event_emitter_eme_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-L04 | [`test_template_event_emitter_eme_l04_reinitialize_after_population`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |
| EME-L12 | [`test_template_event_emitter_eme_l12_uninitialised_source`](../../Test/Test/test_template_event_emitter_owner_transitions.cpp) |

## [template_future_value](template_future_value.md) (14)

| Design ID | Registration |
|---|---|
| VAF-G01D | [`test_template_future_value_vaf_g01d_enable_thread_safety_destroyed`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G01U | [`test_template_future_value_vaf_g01u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G02D | [`test_template_future_value_vaf_g02d_is_thread_safe_destroyed`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G02U | [`test_template_future_value_vaf_g02u_is_thread_safe_uninitialised`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G03D | [`test_template_future_value_vaf_g03d_lock_destroyed`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G03U | [`test_template_future_value_vaf_g03u_lock_uninitialised`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G04D | [`test_template_future_value_vaf_g04d_unlock_destroyed`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G04U | [`test_template_future_value_vaf_g04u_unlock_uninitialised`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G05U | [`test_template_future_value_vaf_g05u_get_error_uninitialised`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-G06U | [`test_template_future_value_vaf_g06u_get_error_str_uninitialised`](../../Test/Test/test_template_future_value_public_guards.cpp) |
| VAF-L01 | [`test_template_future_value_vaf_l01_initialize_twice`](../../Test/Test/test_template_future_value_owner_transitions.cpp) |
| VAF-L03 | [`test_template_future_value_vaf_l03_destroy_fresh_then_initialize`](../../Test/Test/test_template_future_value_owner_transitions.cpp) |
| VAF-L07 | [`test_template_future_value_vaf_l07_uninitialised_source`](../../Test/Test/test_template_future_value_owner_transitions.cpp) |
| VAF-L08 | [`test_template_future_value_vaf_l08_uninitialised_self`](../../Test/Test/test_template_future_value_owner_transitions.cpp) |

## [template_future_void](template_future_void.md) (14)

| Design ID | Registration |
|---|---|
| VFU-G01D | [`test_template_future_void_vfu_g01d_enable_thread_safety_destroyed`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G01U | [`test_template_future_void_vfu_g01u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G02D | [`test_template_future_void_vfu_g02d_is_thread_safe_destroyed`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G02U | [`test_template_future_void_vfu_g02u_is_thread_safe_uninitialised`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G03D | [`test_template_future_void_vfu_g03d_lock_destroyed`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G03U | [`test_template_future_void_vfu_g03u_lock_uninitialised`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G04D | [`test_template_future_void_vfu_g04d_unlock_destroyed`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G04U | [`test_template_future_void_vfu_g04u_unlock_uninitialised`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G05U | [`test_template_future_void_vfu_g05u_get_error_uninitialised`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-G06U | [`test_template_future_void_vfu_g06u_get_error_str_uninitialised`](../../Test/Test/test_template_future_void_public_guards.cpp) |
| VFU-L01 | [`test_template_future_void_vfu_l01_initialize_twice`](../../Test/Test/test_template_future_void_owner_transitions.cpp) |
| VFU-L03 | [`test_template_future_void_vfu_l03_destroy_fresh_then_initialize`](../../Test/Test/test_template_future_void_owner_transitions.cpp) |
| VFU-L07 | [`test_template_future_void_vfu_l07_uninitialised_source`](../../Test/Test/test_template_future_void_owner_transitions.cpp) |
| VFU-L08 | [`test_template_future_void_vfu_l08_uninitialised_self`](../../Test/Test/test_template_future_void_owner_transitions.cpp) |

## [template_graph](template_graph.md) (28)

| Design ID | Registration |
|---|---|
| GRF-G01D | [`test_template_graph_grf_g01d_add_vertex_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G01U | [`test_template_graph_grf_g01u_add_vertex_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G02D | [`test_template_graph_grf_g02d_add_vertex_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G02U | [`test_template_graph_grf_g02u_add_vertex_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G03D | [`test_template_graph_grf_g03d_add_edge_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G03U | [`test_template_graph_grf_g03u_add_edge_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G04D | [`test_template_graph_grf_g04d_bfs_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G04U | [`test_template_graph_grf_g04u_bfs_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G05D | [`test_template_graph_grf_g05d_dfs_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G05U | [`test_template_graph_grf_g05u_dfs_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G06D | [`test_template_graph_grf_g06d_neighbors_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G06U | [`test_template_graph_grf_g06u_neighbors_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G07D | [`test_template_graph_grf_g07d_size_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G07U | [`test_template_graph_grf_g07u_size_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G08D | [`test_template_graph_grf_g08d_empty_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G08U | [`test_template_graph_grf_g08u_empty_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G09D | [`test_template_graph_grf_g09d_clear_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G09U | [`test_template_graph_grf_g09u_clear_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G10D | [`test_template_graph_grf_g10d_enable_thread_safety_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G10U | [`test_template_graph_grf_g10u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G11D | [`test_template_graph_grf_g11d_is_thread_safe_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G11U | [`test_template_graph_grf_g11u_is_thread_safe_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G12D | [`test_template_graph_grf_g12d_lock_destroyed`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-G12U | [`test_template_graph_grf_g12u_lock_uninitialised`](../../Test/Test/test_template_graph_public_guards.cpp) |
| GRF-L01 | [`test_template_graph_grf_l01_initialize_twice`](../../Test/Test/test_template_graph_owner_transitions.cpp) |
| GRF-L02 | [`test_template_graph_grf_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_graph_owner_transitions.cpp) |
| GRF-L04 | [`test_template_graph_grf_l04_reinitialize_after_population`](../../Test/Test/test_template_graph_owner_transitions.cpp) |
| GRF-L12 | [`test_template_graph_grf_l12_uninitialised_source`](../../Test/Test/test_template_graph_owner_transitions.cpp) |

## [template_iterator](template_iterator.md) (18)

| Design ID | Registration |
|---|---|
| ITR-G01D | [`test_template_iterator_itr_g01d_increment`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G01U | [`test_template_iterator_itr_g01u_increment`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G02D | [`test_template_iterator_itr_g02d_compare_left`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G02U | [`test_template_iterator_itr_g02u_compare_left`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G03D | [`test_template_iterator_itr_g03d_compare_right`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G03U | [`test_template_iterator_itr_g03u_compare_right`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G04D | [`test_template_iterator_itr_g04d_dereference`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G04U | [`test_template_iterator_itr_g04u_dereference`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G05D | [`test_template_iterator_itr_g05d_arrow`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G05U | [`test_template_iterator_itr_g05u_arrow`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G06D | [`test_template_iterator_itr_g06d_enable_thread_safety`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G06U | [`test_template_iterator_itr_g06u_enable_thread_safety`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G07D | [`test_template_iterator_itr_g07d_lock`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-G07U | [`test_template_iterator_itr_g07u_lock`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-L01 | [`test_template_iterator_itr_l01_initialize_twice`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-L02 | [`test_template_iterator_itr_l02_initialize_live_with_argument`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-L03 | [`test_template_iterator_itr_l03_destroy_fresh_then_initialize`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |
| ITR-L10 | [`test_template_iterator_itr_l10_uninitialised_source`](../../Test/Test/test_template_iterator_owner_transitions.cpp) |

## [template_map](template_map.md) (43)

| Design ID | Registration |
|---|---|
| MAP-G03-D | [`test_template_map_map_g03_d_insert_unique_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G03-U | [`test_template_map_map_g03_u_insert_unique_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G06-D | [`test_template_map_map_g06_d_find_as_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G06-U | [`test_template_map_map_g06_u_find_as_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G07-D | [`test_template_map_map_g07_d_find_as_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G07-U | [`test_template_map_map_g07_u_find_as_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G08-D | [`test_template_map_map_g08_d_visit_value_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G08-U | [`test_template_map_map_g08_u_visit_value_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G09-D | [`test_template_map_map_g09_d_visit_value_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G09-U | [`test_template_map_map_g09_u_visit_value_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G10-D | [`test_template_map_map_g10_d_visit_values_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G10-U | [`test_template_map_map_g10_u_visit_values_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G11-D | [`test_template_map_map_g11_d_visit_entries_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G11-U | [`test_template_map_map_g11_u_visit_entries_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G12-D | [`test_template_map_map_g12_d_remove_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G12-U | [`test_template_map_map_g12_u_remove_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G13-D | [`test_template_map_map_g13_d_erase_value_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G13-U | [`test_template_map_map_g13_u_erase_value_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G14-D | [`test_template_map_map_g14_d_erase_at_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G14-U | [`test_template_map_map_g14_u_erase_at_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G15-D | [`test_template_map_map_g15_d_remove_transactional_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G15-U | [`test_template_map_map_g15_u_remove_transactional_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G16-D | [`test_template_map_map_g16_d_for_each_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G16-U | [`test_template_map_map_g16_u_for_each_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G17-D | [`test_template_map_map_g17_d_erase_if_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G17-U | [`test_template_map_map_g17_u_erase_if_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G26-D | [`test_template_map_map_g26_d_disable_thread_safety_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G26-U | [`test_template_map_map_g26_u_disable_thread_safety_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G27-D | [`test_template_map_map_g27_d_is_thread_safe_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G27-U | [`test_template_map_map_g27_u_is_thread_safe_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G28-D | [`test_template_map_map_g28_d_lock_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G28-U | [`test_template_map_map_g28_u_lock_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G29-D | [`test_template_map_map_g29_d_unlock_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G29-U | [`test_template_map_map_g29_u_unlock_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G30-D | [`test_template_map_map_g30_d_compare_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G30-U | [`test_template_map_map_g30_u_compare_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G31-U | [`test_template_map_map_g31_u_copy_from_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G32-U | [`test_template_map_map_g32_u_move_from_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G33-U | [`test_template_map_map_g33_u_move_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G34-U | [`test_template_map_map_g34_u_operator_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G35-U | [`test_template_map_map_g35_u_operator_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G36-D | [`test_template_map_map_g36_d_compare_destroyed`](../../Test/Test/test_template_map_public_guards.cpp) |
| MAP-G36-U | [`test_template_map_map_g36_u_compare_uninitialised`](../../Test/Test/test_template_map_public_guards.cpp) |

## [template_matrix](template_matrix.md) (38)

| Design ID | Registration |
|---|---|
| TMX-G01D | [`test_template_matrix_tmx_g01d_enable_thread_safety_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G01U | [`test_template_matrix_tmx_g01u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G02D | [`test_template_matrix_tmx_g02d_is_thread_safe_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G02U | [`test_template_matrix_tmx_g02u_is_thread_safe_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G03D | [`test_template_matrix_tmx_g03d_lock_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G03U | [`test_template_matrix_tmx_g03u_lock_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G04D | [`test_template_matrix_tmx_g04d_unlock_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G04U | [`test_template_matrix_tmx_g04u_unlock_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G05D | [`test_template_matrix_tmx_g05d_init_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G05U | [`test_template_matrix_tmx_g05u_init_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G06D | [`test_template_matrix_tmx_g06d_at_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G06U | [`test_template_matrix_tmx_g06u_at_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G07D | [`test_template_matrix_tmx_g07d_at_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G07U | [`test_template_matrix_tmx_g07u_at_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G08D | [`test_template_matrix_tmx_g08d_rows_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G08U | [`test_template_matrix_tmx_g08u_rows_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G09D | [`test_template_matrix_tmx_g09d_cols_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G09U | [`test_template_matrix_tmx_g09u_cols_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G10D | [`test_template_matrix_tmx_g10d_add_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G10U | [`test_template_matrix_tmx_g10u_add_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G11D | [`test_template_matrix_tmx_g11d_add_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G11U | [`test_template_matrix_tmx_g11u_add_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G12D | [`test_template_matrix_tmx_g12d_multiply_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G12U | [`test_template_matrix_tmx_g12u_multiply_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G13D | [`test_template_matrix_tmx_g13d_multiply_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G13U | [`test_template_matrix_tmx_g13u_multiply_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G14D | [`test_template_matrix_tmx_g14d_transpose_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G14U | [`test_template_matrix_tmx_g14u_transpose_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G15D | [`test_template_matrix_tmx_g15d_determinant_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G15U | [`test_template_matrix_tmx_g15u_determinant_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G16D | [`test_template_matrix_tmx_g16d_clear_destroyed`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G16U | [`test_template_matrix_tmx_g16u_clear_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G17U | [`test_template_matrix_tmx_g17u_get_error_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-G18U | [`test_template_matrix_tmx_g18u_get_error_str_uninitialised`](../../Test/Test/test_template_matrix_public_guards.cpp) |
| TMX-L01 | [`test_template_matrix_tmx_l01_initialize_twice`](../../Test/Test/test_template_matrix_owner_transitions.cpp) |
| TMX-L02 | [`test_template_matrix_tmx_l02_initialize_live_with_argument`](../../Test/Test/test_template_matrix_owner_transitions.cpp) |
| TMX-L03 | [`test_template_matrix_tmx_l03_destroy_fresh_then_initialize`](../../Test/Test/test_template_matrix_owner_transitions.cpp) |
| TMX-L13 | [`test_template_matrix_tmx_l13_uninitialised_source`](../../Test/Test/test_template_matrix_owner_transitions.cpp) |

## [template_optional](template_optional.md) (17)

| Design ID | Registration |
|---|---|
| OPT-G01D | [`test_template_optional_opt_g01d_has_value_destroyed`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G01U | [`test_template_optional_opt_g01u_has_value_uninitialised`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G02D | [`test_template_optional_opt_g02d_value_destroyed`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G02U | [`test_template_optional_opt_g02u_value_uninitialised`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G03D | [`test_template_optional_opt_g03d_value_destroyed`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G03U | [`test_template_optional_opt_g03u_value_uninitialised`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G04D | [`test_template_optional_opt_g04d_reset_destroyed`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G04U | [`test_template_optional_opt_g04u_reset_uninitialised`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G12U | [`test_template_optional_opt_g12u_get_error_uninitialised`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-G13U | [`test_template_optional_opt_g13u_get_error_str_uninitialised`](../../Test/Test/test_template_optional_public_guards.cpp) |
| OPT-L01 | [`test_template_optional_opt_l01_initialize_twice`](../../Test/Test/test_template_optional_owner_transitions.cpp) |
| OPT-L02 | [`test_template_optional_opt_l02_initialize_live_with_argument`](../../Test/Test/test_template_optional_owner_transitions.cpp) |
| OPT-L03 | [`test_template_optional_opt_l03_initialize_live_with_rvalue`](../../Test/Test/test_template_optional_owner_transitions.cpp) |
| OPT-L04 | [`test_template_optional_opt_l04_destroy_fresh_then_initialize`](../../Test/Test/test_template_optional_owner_transitions.cpp) |
| OPT-L06 | [`test_template_optional_opt_l06_reinitialize_after_population`](../../Test/Test/test_template_optional_owner_transitions.cpp) |
| OPT-L17 | [`test_template_optional_opt_l17_uninitialised_source`](../../Test/Test/test_template_optional_owner_transitions.cpp) |
| OPT-L18 | [`test_template_optional_opt_l18_uninitialised_self`](../../Test/Test/test_template_optional_owner_transitions.cpp) |

## [template_priority_queue](template_priority_queue.md) (38)

| Design ID | Registration |
|---|---|
| PQU-G01D | [`test_template_priority_queue_pqu_g01d_enable_thread_safety_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G01U | [`test_template_priority_queue_pqu_g01u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G02D | [`test_template_priority_queue_pqu_g02d_is_thread_safe_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G02U | [`test_template_priority_queue_pqu_g02u_is_thread_safe_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G03D | [`test_template_priority_queue_pqu_g03d_lock_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G03U | [`test_template_priority_queue_pqu_g03u_lock_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G04D | [`test_template_priority_queue_pqu_g04d_unlock_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G04U | [`test_template_priority_queue_pqu_g04u_unlock_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G05D | [`test_template_priority_queue_pqu_g05d_push_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G05U | [`test_template_priority_queue_pqu_g05u_push_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G06D | [`test_template_priority_queue_pqu_g06d_push_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G06U | [`test_template_priority_queue_pqu_g06u_push_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G07D | [`test_template_priority_queue_pqu_g07d_pop_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G07U | [`test_template_priority_queue_pqu_g07u_pop_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G08D | [`test_template_priority_queue_pqu_g08d_erase_if_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G08U | [`test_template_priority_queue_pqu_g08u_erase_if_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G09D | [`test_template_priority_queue_pqu_g09d_update_elements_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G09U | [`test_template_priority_queue_pqu_g09u_update_elements_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G10D | [`test_template_priority_queue_pqu_g10d_top_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G10U | [`test_template_priority_queue_pqu_g10u_top_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G11D | [`test_template_priority_queue_pqu_g11d_top_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G11U | [`test_template_priority_queue_pqu_g11u_top_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G12D | [`test_template_priority_queue_pqu_g12d_size_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G12U | [`test_template_priority_queue_pqu_g12u_size_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G13D | [`test_template_priority_queue_pqu_g13d_capacity_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G13U | [`test_template_priority_queue_pqu_g13u_capacity_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G14D | [`test_template_priority_queue_pqu_g14d_reserve_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G14U | [`test_template_priority_queue_pqu_g14u_reserve_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G15D | [`test_template_priority_queue_pqu_g15d_empty_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G15U | [`test_template_priority_queue_pqu_g15u_empty_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G16D | [`test_template_priority_queue_pqu_g16d_clear_destroyed`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G16U | [`test_template_priority_queue_pqu_g16u_clear_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G17U | [`test_template_priority_queue_pqu_g17u_get_error_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-G18U | [`test_template_priority_queue_pqu_g18u_get_error_str_uninitialised`](../../Test/Test/test_template_priority_queue_public_guards.cpp) |
| PQU-L01 | [`test_template_priority_queue_pqu_l01_initialize_twice`](../../Test/Test/test_template_priority_queue_owner_transitions.cpp) |
| PQU-L02 | [`test_template_priority_queue_pqu_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_priority_queue_owner_transitions.cpp) |
| PQU-L04 | [`test_template_priority_queue_pqu_l04_reinitialize_after_population`](../../Test/Test/test_template_priority_queue_owner_transitions.cpp) |
| PQU-L13 | [`test_template_priority_queue_pqu_l13_uninitialised_source`](../../Test/Test/test_template_priority_queue_owner_transitions.cpp) |

## [template_promise_value](template_promise_value.md) (8)

| Design ID | Registration |
|---|---|
| VAP-G01 | [`test_template_promise_value_vap_g01_set_value_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |
| VAP-G02 | [`test_template_promise_value_vap_g02_set_value_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |
| VAP-G03 | [`test_template_promise_value_vap_g03_get_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |
| VAP-G04 | [`test_template_promise_value_vap_g04_is_ready_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |
| VAP-G05 | [`test_template_promise_value_vap_g05_enable_thread_safety_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |
| VAP-G06 | [`test_template_promise_value_vap_g06_is_thread_safe_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |
| VAP-G07 | [`test_template_promise_value_vap_g07_lock_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |
| VAP-G08 | [`test_template_promise_value_vap_g08_unlock_destroyed`](../../Test/Test/test_template_promise_value_public_guards.cpp) |

## [template_promise_void](template_promise_void.md) (7)

| Design ID | Registration |
|---|---|
| VPR-G01 | [`test_template_promise_void_vpr_g01_set_value_destroyed`](../../Test/Test/test_template_promise_void_public_guards.cpp) |
| VPR-G02 | [`test_template_promise_void_vpr_g02_get_destroyed`](../../Test/Test/test_template_promise_void_public_guards.cpp) |
| VPR-G03 | [`test_template_promise_void_vpr_g03_is_ready_destroyed`](../../Test/Test/test_template_promise_void_public_guards.cpp) |
| VPR-G04 | [`test_template_promise_void_vpr_g04_enable_thread_safety_destroyed`](../../Test/Test/test_template_promise_void_public_guards.cpp) |
| VPR-G05 | [`test_template_promise_void_vpr_g05_is_thread_safe_destroyed`](../../Test/Test/test_template_promise_void_public_guards.cpp) |
| VPR-G06 | [`test_template_promise_void_vpr_g06_lock_destroyed`](../../Test/Test/test_template_promise_void_public_guards.cpp) |
| VPR-G07 | [`test_template_promise_void_vpr_g07_unlock_destroyed`](../../Test/Test/test_template_promise_void_public_guards.cpp) |

## [template_queue](template_queue.md) (14)

| Design ID | Registration |
|---|---|
| QUE-G01 | [`test_template_queue_que_g01_enable_thread_safety_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G02 | [`test_template_queue_que_g02_disable_thread_safety_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G03 | [`test_template_queue_que_g03_is_thread_safe_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G04 | [`test_template_queue_que_g04_lock_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G05 | [`test_template_queue_que_g05_unlock_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G06 | [`test_template_queue_que_g06_enqueue_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G07 | [`test_template_queue_que_g07_enqueue_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G08 | [`test_template_queue_que_g08_dequeue_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G09 | [`test_template_queue_que_g09_front_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G10 | [`test_template_queue_que_g10_front_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G11 | [`test_template_queue_que_g11_front_proxy_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G12 | [`test_template_queue_que_g12_size_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G13 | [`test_template_queue_que_g13_empty_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |
| QUE-G14 | [`test_template_queue_que_g14_clear_destroyed`](../../Test/Test/test_template_queue_public_guards.cpp) |

## [template_set](template_set.md) (28)

| Design ID | Registration |
|---|---|
| SET-G01D | [`test_template_set_set_g01d_enable_thread_safety_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G01U | [`test_template_set_set_g01u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G02D | [`test_template_set_set_g02d_is_thread_safe_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G02U | [`test_template_set_set_g02u_is_thread_safe_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G03D | [`test_template_set_set_g03d_lock_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G03U | [`test_template_set_set_g03u_lock_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G04D | [`test_template_set_set_g04d_unlock_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G04U | [`test_template_set_set_g04u_unlock_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G05D | [`test_template_set_set_g05d_insert_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G05U | [`test_template_set_set_g05u_insert_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G06D | [`test_template_set_set_g06d_insert_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G06U | [`test_template_set_set_g06u_insert_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G07D | [`test_template_set_set_g07d_find_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G07U | [`test_template_set_set_g07u_find_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G08D | [`test_template_set_set_g08d_find_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G08U | [`test_template_set_set_g08u_find_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G09D | [`test_template_set_set_g09d_remove_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G09U | [`test_template_set_set_g09u_remove_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G10D | [`test_template_set_set_g10d_size_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G10U | [`test_template_set_set_g10u_size_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G11D | [`test_template_set_set_g11d_empty_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G11U | [`test_template_set_set_g11u_empty_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G12D | [`test_template_set_set_g12d_clear_destroyed`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-G12U | [`test_template_set_set_g12u_clear_uninitialised`](../../Test/Test/test_template_set_public_guards.cpp) |
| SET-L01 | [`test_template_set_set_l01_initialize_twice`](../../Test/Test/test_template_set_owner_transitions.cpp) |
| SET-L02 | [`test_template_set_set_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_set_owner_transitions.cpp) |
| SET-L04 | [`test_template_set_set_l04_reinitialize_after_population`](../../Test/Test/test_template_set_owner_transitions.cpp) |
| SET-L09 | [`test_template_set_set_l09_uninitialised_source`](../../Test/Test/test_template_set_owner_transitions.cpp) |

## [template_stack](template_stack.md) (29)

| Design ID | Registration |
|---|---|
| STK-G01D | [`test_template_stack_stk_g01d_enable_thread_safety_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G01U | [`test_template_stack_stk_g01u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G02D | [`test_template_stack_stk_g02d_is_thread_safe_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G02U | [`test_template_stack_stk_g02u_is_thread_safe_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G03D | [`test_template_stack_stk_g03d_lock_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G03U | [`test_template_stack_stk_g03u_lock_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G04D | [`test_template_stack_stk_g04d_unlock_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G04U | [`test_template_stack_stk_g04u_unlock_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G05D | [`test_template_stack_stk_g05d_push_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G05U | [`test_template_stack_stk_g05u_push_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G06D | [`test_template_stack_stk_g06d_push_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G06U | [`test_template_stack_stk_g06u_push_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G07D | [`test_template_stack_stk_g07d_pop_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G07U | [`test_template_stack_stk_g07u_pop_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G08D | [`test_template_stack_stk_g08d_top_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G08U | [`test_template_stack_stk_g08u_top_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G09D | [`test_template_stack_stk_g09d_top_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G09U | [`test_template_stack_stk_g09u_top_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G10D | [`test_template_stack_stk_g10d_size_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G10U | [`test_template_stack_stk_g10u_size_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G11D | [`test_template_stack_stk_g11d_empty_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G11U | [`test_template_stack_stk_g11u_empty_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G12D | [`test_template_stack_stk_g12d_clear_destroyed`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-G12U | [`test_template_stack_stk_g12u_clear_uninitialised`](../../Test/Test/test_template_stack_public_guards.cpp) |
| STK-L01 | [`test_template_stack_stk_l01_initialize_twice`](../../Test/Test/test_template_stack_owner_transitions.cpp) |
| STK-L02 | [`test_template_stack_stk_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_stack_owner_transitions.cpp) |
| STK-L04 | [`test_template_stack_stk_l04_reinitialize_after_population`](../../Test/Test/test_template_stack_owner_transitions.cpp) |
| STK-L10 | [`test_template_stack_stk_l10_uninitialised_source`](../../Test/Test/test_template_stack_owner_transitions.cpp) |
| STK-L11 | [`test_template_stack_stk_l11_uninitialised_self`](../../Test/Test/test_template_stack_owner_transitions.cpp) |

## [template_string_view](template_string_view.md) (28)

| Design ID | Registration |
|---|---|
| TV-G01-D | [`test_template_string_view_tv_g01_d_data_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G01-U | [`test_template_string_view_tv_g01_u_data_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G02-D | [`test_template_string_view_tv_g02_d_size_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G02-U | [`test_template_string_view_tv_g02_u_size_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G03-D | [`test_template_string_view_tv_g03_d_empty_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G03-U | [`test_template_string_view_tv_g03_u_empty_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G04-D | [`test_template_string_view_tv_g04_d_operator_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G04-U | [`test_template_string_view_tv_g04_u_operator_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G05-D | [`test_template_string_view_tv_g05_d_compare_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G05-U | [`test_template_string_view_tv_g05_u_compare_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G06-D | [`test_template_string_view_tv_g06_d_substr_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G06-U | [`test_template_string_view_tv_g06_u_substr_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G07-D | [`test_template_string_view_tv_g07_d_substr_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G07-U | [`test_template_string_view_tv_g07_u_substr_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G08-D | [`test_template_string_view_tv_g08_d_enable_thread_safety_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G08-U | [`test_template_string_view_tv_g08_u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G09-D | [`test_template_string_view_tv_g09_d_is_thread_safe_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G09-U | [`test_template_string_view_tv_g09_u_is_thread_safe_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G10-D | [`test_template_string_view_tv_g10_d_lock_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G10-U | [`test_template_string_view_tv_g10_u_lock_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G11-U | [`test_template_string_view_tv_g11_u_get_error_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G12-U | [`test_template_string_view_tv_g12_u_get_error_str_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G13-D | [`test_template_string_view_tv_g13_d_compare_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G13-U | [`test_template_string_view_tv_g13_u_compare_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G14-D | [`test_template_string_view_tv_g14_d_substr_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G14-U | [`test_template_string_view_tv_g14_u_substr_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G15-D | [`test_template_string_view_tv_g15_d_substr_destroyed`](../../Test/Test/test_template_string_view_public_guards.cpp) |
| TV-G15-U | [`test_template_string_view_tv_g15_u_substr_uninitialised`](../../Test/Test/test_template_string_view_public_guards.cpp) |

## [template_trie](template_trie.md) (13)

| Design ID | Registration |
|---|---|
| TRI-G01D | [`test_template_trie_tri_g01d_insert_destroyed`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G01U | [`test_template_trie_tri_g01u_insert_uninitialised`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G02D | [`test_template_trie_tri_g02d_search_destroyed`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G02U | [`test_template_trie_tri_g02u_search_uninitialised`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G03D | [`test_template_trie_tri_g03d_enable_thread_safety_destroyed`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G03U | [`test_template_trie_tri_g03u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G04D | [`test_template_trie_tri_g04d_is_thread_safe_destroyed`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G04U | [`test_template_trie_tri_g04u_is_thread_safe_uninitialised`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G05D | [`test_template_trie_tri_g05d_lock_destroyed`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-G05U | [`test_template_trie_tri_g05u_lock_uninitialised`](../../Test/Test/test_template_trie_public_guards.cpp) |
| TRI-L01 | [`test_template_trie_tri_l01_initialize_twice`](../../Test/Test/test_template_trie_owner_transitions.cpp) |
| TRI-L02 | [`test_template_trie_tri_l02_destroy_fresh_then_initialize`](../../Test/Test/test_template_trie_owner_transitions.cpp) |
| TRI-L10 | [`test_template_trie_tri_l10_uninitialised_source`](../../Test/Test/test_template_trie_owner_transitions.cpp) |

## [template_unordered_map](template_unordered_map.md) (24)

| Design ID | Registration |
|---|---|
| UMAP-FIND-056C | [`test_template_unordered_map_umap_find_056c_find_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-FIND-056M | [`test_template_unordered_map_umap_find_056m_find_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-002 | [`test_template_unordered_map_umap_lc_002_initialize_live`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-014 | [`test_template_unordered_map_umap_lc_014_assignment_uninitialised`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-020 | [`test_template_unordered_map_umap_lc_020_assignment_uninitialised`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-033 | [`test_template_unordered_map_umap_lc_033_disable_thread_safety_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-036 | [`test_template_unordered_map_umap_lc_036_is_thread_safe_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-040 | [`test_template_unordered_map_umap_lc_040_lock_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-045 | [`test_template_unordered_map_umap_lc_045_unlock_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-048 | [`test_template_unordered_map_umap_lc_048_insert_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-060 | [`test_template_unordered_map_umap_lc_060_erase_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-064D | [`test_template_unordered_map_umap_lc_064d_erase_and_copy_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-064U | [`test_template_unordered_map_umap_lc_064u_erase_and_copy_uninitialised`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-069 | [`test_template_unordered_map_umap_lc_069_empty_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-073 | [`test_template_unordered_map_umap_lc_073_clear_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-077 | [`test_template_unordered_map_umap_lc_077_size_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-081 | [`test_template_unordered_map_umap_lc_081_bucket_count_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-088a | [`test_template_unordered_map_umap_lc_088a_get_error_uninitialised`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-090 | [`test_template_unordered_map_umap_lc_090_get_error_str_uninitialised`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-095 | [`test_template_unordered_map_umap_lc_095_end_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-097 | [`test_template_unordered_map_umap_lc_097_begin_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-099 | [`test_template_unordered_map_umap_lc_099_end_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-101 | [`test_template_unordered_map_umap_lc_101_at_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |
| UMAP-LC-108 | [`test_template_unordered_map_umap_lc_108_operator_destroyed`](../../Test/Test/test_template_unordered_map_public_guards.cpp) |

## [template_variant](template_variant.md) (26)

| Design ID | Registration |
|---|---|
| VAR-G01D | [`test_template_variant_var_g01d_emplace_int32_t_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G01U | [`test_template_variant_var_g01u_emplace_int32_t_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G02D | [`test_template_variant_var_g02d_holds_alternative_int32_t_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G02U | [`test_template_variant_var_g02u_holds_alternative_int32_t_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G03D | [`test_template_variant_var_g03d_get_int32_t_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G03U | [`test_template_variant_var_g03u_get_int32_t_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G04D | [`test_template_variant_var_g04d_get_int32_t_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G04U | [`test_template_variant_var_g04u_get_int32_t_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G05D | [`test_template_variant_var_g05d_visit_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G05U | [`test_template_variant_var_g05u_visit_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G06D | [`test_template_variant_var_g06d_reset_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G06U | [`test_template_variant_var_g06u_reset_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G07D | [`test_template_variant_var_g07d_enable_thread_safety_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G07U | [`test_template_variant_var_g07u_enable_thread_safety_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G08D | [`test_template_variant_var_g08d_disable_thread_safety_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G08U | [`test_template_variant_var_g08u_disable_thread_safety_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G09D | [`test_template_variant_var_g09d_is_thread_safe_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G09U | [`test_template_variant_var_g09u_is_thread_safe_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G10D | [`test_template_variant_var_g10d_lock_destroyed`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-G10U | [`test_template_variant_var_g10u_lock_uninitialised`](../../Test/Test/test_template_variant_public_guards.cpp) |
| VAR-L01 | [`test_template_variant_var_l01_initialize_twice`](../../Test/Test/test_template_variant_owner_transitions.cpp) |
| VAR-L02 | [`test_template_variant_var_l02_initialize_live_with_argument`](../../Test/Test/test_template_variant_owner_transitions.cpp) |
| VAR-L03 | [`test_template_variant_var_l03_destroy_fresh_then_initialize`](../../Test/Test/test_template_variant_owner_transitions.cpp) |
| VAR-L05 | [`test_template_variant_var_l05_reinitialize_after_population`](../../Test/Test/test_template_variant_owner_transitions.cpp) |
| VAR-L16 | [`test_template_variant_var_l16_uninitialised_source`](../../Test/Test/test_template_variant_owner_transitions.cpp) |
| VAR-L17 | [`test_template_variant_var_l17_uninitialised_self`](../../Test/Test/test_template_variant_owner_transitions.cpp) |

## [template_vector](template_vector.md) (36)

| Design ID | Registration |
|---|---|
| VEC-003 | [`test_template_vector_vec_003_initialize_live`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-009 | [`test_template_vector_vec_009_initialize_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-010 | [`test_template_vector_vec_010_initialize_destroyed_source`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-015 | [`test_template_vector_vec_015_move_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-027 | [`test_template_vector_vec_027_replace_from_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-028 | [`test_template_vector_vec_028_replace_from_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-029 | [`test_template_vector_vec_029_replace_from_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-030 | [`test_template_vector_vec_030_replace_from_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-033 | [`test_template_vector_vec_033_replace_from_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-034 | [`test_template_vector_vec_034_replace_from_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-035 | [`test_template_vector_vec_035_replace_from_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-036 | [`test_template_vector_vec_036_replace_from_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-041 | [`test_template_vector_vec_041_enable_thread_safety_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-042 | [`test_template_vector_vec_042_enable_thread_safety_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-053 | [`test_template_vector_vec_053_lock_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-054 | [`test_template_vector_vec_054_lock_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-055 | [`test_template_vector_vec_055_unlock_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-056 | [`test_template_vector_vec_056_unlock_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-058 | [`test_template_vector_vec_058_erase_at_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-059 | [`test_template_vector_vec_059_erase_at_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-060 | [`test_template_vector_vec_060_push_back_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-061 | [`test_template_vector_vec_061_push_back_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-062 | [`test_template_vector_vec_062_push_back_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-063 | [`test_template_vector_vec_063_push_back_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-064 | [`test_template_vector_vec_064_append_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-065 | [`test_template_vector_vec_065_append_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-066 | [`test_template_vector_vec_066_pop_back_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-067 | [`test_template_vector_vec_067_pop_back_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-091 | [`test_template_vector_vec_091_size_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-092 | [`test_template_vector_vec_092_size_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-093 | [`test_template_vector_vec_093_capacity_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-094 | [`test_template_vector_vec_094_capacity_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-095 | [`test_template_vector_vec_095_empty_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-096 | [`test_template_vector_vec_096_empty_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-097 | [`test_template_vector_vec_097_is_thread_safe_uninitialised`](../../Test/Test/test_template_vector_public_guards.cpp) |
| VEC-098 | [`test_template_vector_vec_098_is_thread_safe_destroyed`](../../Test/Test/test_template_vector_public_guards.cpp) |
