# Time parser and module reconciliation

All 25 parser cases passed. The inputs cover malformed timezone offsets, the exact signed minimum duration, both overflow directions, duration grammar, interval guards, long interval allocation failure and legacy format buffer guards.

The unfiltered Windows suite passed **18,987/18,987** (build/regression_20261219/time_parser_batch_all_complete.log) with 1,466 linked test objects, including all older tests and all 364 Time registrations across 33 test sources.

## Verification

The Windows and WSL Time runs passed **364/364 each**. Both logs contain exactly the same 364 distinct names from all 33 Time test files. The named Time group includes those files and the allocation helper. Both runs included the old tests, including the strengthened [FPS self-copy and self-move test](../../Test/Test/test_time_fps.cpp) for FLC-14. It now checks the rate, frame duration and timestamp after each operation. See build/regression_20261219/parser_windows.log and parser_linux.log. WSL rebuilt all Time sources and used an existing archive for unchanged dependencies.

## Original inventory

| Evidence | Original cases resolved |
| --- | ---: |
| [Trace](time_trace_batch.md) | 13 |
| [Calendar](time_calendar_batch.md) and [fixed units](lifecycle_implementation_batch_2000.md#time_arithmetic_followup-14) | 18 + 14 |
| [Clocks and timezone](time_clock_batch.md) | 29 |
| [Timer, FPS and wall clock](time_pacing_batch.md) | 27 |
| [Display](time_display_batch.md) | 13 |
| [Owners, synchronization, sleep and benchmarks](time_owner_batch.md) | 66 |
| Parser rows below | 25 |
| [Timer and FPS lifecycle](time_timer_fps_lifecycle.md) | 23 |
| **Total** | **228** |

The [first lifecycle batch](lifecycle_implementation_batch_2026-12.md) included 28 Time registrations. The original 23 rows consisted of 15 transitions, five FPS guards and three obsolete safe-state requirements. The [lifecycle contract](time_timer_fps_lifecycle.md) replaced those three with eight individual abort checks. All 28 passed. The checkpoint subtracts five excess registration credits so that the original 228-case scope receives exactly 228 credits. This reconciliation also excludes the two supplemental calendar limits and FLC-14 from the planned total. Held cases such as the six trace stream failures remain outside the scope.

## Parser cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [TIME-PRF-01](time_format_parse_followup.md) | [`test_time_parser_offset_compact`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-02](time_format_parse_followup.md) | [`test_time_parser_offset_hour_only`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-03](time_format_parse_followup.md) | [`test_time_parser_offset_minute_character`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-04](time_format_parse_followup.md) | [`test_time_parser_offset_tail`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-05](time_format_parse_followup.md) | [`test_time_parser_offset_hour_range`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-06](time_format_parse_followup.md) | [`test_time_parser_offset_minute_range`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-07](time_format_parse_followup.md) | [`test_time_parser_offset_null_input`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-08](time_format_parse_followup.md) | [`test_time_parser_offset_null_output`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-09](time_format_parse_followup.md) | [`test_time_parser_duration_minimum`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-10](time_format_parse_followup.md) | [`test_time_parser_duration_positive_overflow`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-11](time_format_parse_followup.md) | [`test_time_parser_duration_negative_overflow`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-12](time_format_parse_followup.md) | [`test_time_parser_duration_repeated_hour`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-13](time_format_parse_followup.md) | [`test_time_parser_duration_fractional_minute`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-14](time_format_parse_followup.md) | [`test_time_parser_duration_dangling_decimal`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-15](time_format_parse_followup.md) | [`test_time_parser_duration_mixed_week`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-16](time_format_parse_followup.md) | [`test_time_parser_interval_null_input`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-17](time_format_parse_followup.md) | [`test_time_parser_interval_null_start`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-18](time_format_parse_followup.md) | [`test_time_parser_interval_null_end`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-19](time_format_parse_followup.md) | [`test_time_parser_interval_missing_separator`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-20](time_format_parse_followup.md) | [`test_time_parser_interval_empty_start`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-21](time_format_parse_followup.md) | [`test_time_parser_interval_empty_end`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-22](time_format_parse_followup.md) | [`test_time_parser_interval_two_durations`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-23](time_format_parse_followup.md) | [`test_time_parser_format_null_buffer`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-24](time_format_parse_followup.md) | [`test_time_parser_format_zero_capacity`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
| [TIME-PRF-25](time_format_parse_followup.md) | [`test_time_parser_interval_long_left_allocation`](../../Test/Test/test_time_parser_boundaries.cpp) | Windows, Linux |
