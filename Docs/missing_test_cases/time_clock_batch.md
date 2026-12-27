# Clock and timezone results

All 22 clock and seven timezone cases passed on both platforms. Two older tests now use exact scripted samples for independent active clocks and a fixed forward interval for high resolution seconds. These corrections do not change the remaining count.

The unfiltered Windows suite passed **18,856/18,856** (build/regression_20261219/time_clock_batch_all_complete.log) with 1,457 linked test objects, including all older tests, 60 planned Time cases and two additional calendar boundaries. This run used the original Windows linker settings before the timer and FPS batch.

## Verification

The Windows Time filter passed 233/233 registrations with 232 distinct names. Two existing tests in test_time_timer.cpp and test_time_fps_timer.cpp share the name test_time_timer_add_time_requires_running_timer. All new names are unique. WSL passed 103/103 linked Time cases with the current clock, timezone, calendar and trace sources and an existing archive for unchanged dependencies. See build/regression_20261219/timezone_windows.log and timezone_linux.log.

Test builds can substitute the active clock compatibility read and the monotonic samples used to compute a wall anchor. Production builds call the original functions directly. The native high resolution error and timezone cases use the existing thread-local compatibility hooks. The reverse conversion already clears errno, so the valid minus-one timestamp succeeds even with a stale caller error.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [TCK-01](time_clock_boundary_followup.md) | [`test_time_clock_boundary_start_unchanged`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-02](time_clock_boundary_followup.md) | [`test_time_clock_boundary_stop_unchanged`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-03](time_clock_boundary_followup.md) | [`test_time_clock_boundary_start_failure`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-04](time_clock_boundary_followup.md) | [`test_time_clock_boundary_stop_failure`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-05](time_clock_boundary_followup.md) | [`test_time_clock_boundary_resume_failure`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-06](time_clock_boundary_followup.md) | [`test_time_clock_boundary_restart_failure`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-07](time_clock_boundary_followup.md) | [`test_time_clock_boundary_report_failure`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-08](time_clock_boundary_followup.md) | [`test_time_clock_boundary_stop_saturates`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-09](time_clock_boundary_followup.md) | [`test_time_clock_boundary_report_saturates`](../../Test/Test/test_time_active_clock.cpp) | Windows, Linux |
| [TCK-10](time_clock_boundary_followup.md) | [`test_time_clock_boundary_failed_counter`](../../Test/Test/test_time_high_resolution.cpp) | Windows, Linux |
| [TCK-11](time_clock_boundary_followup.md) | [`test_time_clock_boundary_clamp_int64_max`](../../Test/Test/test_time_high_resolution.cpp) | Windows, Linux |
| [TCK-12](time_clock_boundary_followup.md) | [`test_time_clock_boundary_clamp_int64_min`](../../Test/Test/test_time_high_resolution.cpp) | Windows, Linux |
| [TCK-13](time_clock_boundary_followup.md) | [`test_time_clock_boundary_reverse_seconds`](../../Test/Test/test_time_high_resolution.cpp) | Windows, Linux |
| [TCK-14](time_clock_boundary_followup.md) | [`test_time_clock_boundary_to_wall_positive_delta`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-15](time_clock_boundary_followup.md) | [`test_time_clock_boundary_to_wall_negative_delta`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-16](time_clock_boundary_followup.md) | [`test_time_clock_boundary_to_wall_addition_underflow`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-17](time_clock_boundary_followup.md) | [`test_time_clock_boundary_from_wall_positive_delta`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-18](time_clock_boundary_followup.md) | [`test_time_clock_boundary_from_wall_negative_delta`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-19](time_clock_boundary_followup.md) | [`test_time_clock_boundary_from_wall_addition_underflow`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-20](time_clock_boundary_followup.md) | [`test_time_clock_boundary_anchor_midpoint`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-21](time_clock_boundary_followup.md) | [`test_time_clock_boundary_anchor_overflow`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TCK-22](time_clock_boundary_followup.md) | [`test_time_clock_boundary_anchor_endpoint`](../../Test/Test/test_time_monotonic_point.cpp) | Windows, Linux |
| [TTZ-01](time_timezone_followup.md) | [`test_time_timezone_offsets_offset_only`](../../Test/Test/test_time_timezone_offsets.cpp) | Windows, Linux |
| [TTZ-02](time_timezone_followup.md) | [`test_time_timezone_offsets_dst_only`](../../Test/Test/test_time_timezone_offsets.cpp) | Windows, Linux |
| [TTZ-03](time_timezone_followup.md) | [`test_time_timezone_offsets_local_failure`](../../Test/Test/test_time_timezone_offsets.cpp) | Windows, Linux |
| [TTZ-04](time_timezone_followup.md) | [`test_time_timezone_offsets_epoch_failure`](../../Test/Test/test_time_timezone_offsets.cpp) | Windows, Linux |
| [TTZ-05](time_timezone_followup.md) | [`test_time_timezone_offsets_valid_negative_epoch`](../../Test/Test/test_time_timezone_offsets.cpp) | Windows, Linux |
| [TTZ-06](time_timezone_followup.md) | [`test_time_timezone_offsets_maximum_difference`](../../Test/Test/test_time_timezone_offsets.cpp) | Windows, Linux |
| [TTZ-07](time_timezone_followup.md) | [`test_time_timezone_offsets_minimum_difference`](../../Test/Test/test_time_timezone_offsets.cpp) | Windows, Linux |
