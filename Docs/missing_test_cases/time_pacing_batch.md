# Timer, frame pacing and wall clock results

All 17 ordinary operation cases, four lifecycle cases and six wall clock cases passed on Windows and Linux.

## Verification

The initial runs passed 259/260 and 157/158 respectively. TWL-05 found that ft_time_format could write a date after calendar conversion failed. Both platforms now return null and preserve the caller buffer. The public time_local signature is unchanged. The new internal time_try_local reports success to the formatter.

The Windows Time filter passed 260/260. WSL passed 158/158 linked Time registrations using current timer, FPS and test sources with an existing archive for unchanged dependencies. See build/regression_20261219/wall_windows.log and wall_linux.log. Both older tests previously registered as test_time_timer_add_time_requires_running_timer remain in the suite. The 100 ms case now has its own name, test_time_timer_rejects_100ms_before_start.

The fixtures use thread-local samples and record each sleep request without blocking. The 4,294,967,296 ms wait splits into 4,294,967,294 and 2 ms. At 60 FPS the tests distinguish a ten-millisecond sleep from a fractional remainder and check the stored timestamp. Lock rejection is scoped to the target call. The lifecycle tests track wrapper allocations and check mutex identity, usability and release. Production compilation passed with the test hooks disabled.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [TOP-01](time_timer_operation_followup.md) | [`test_time_pacing_start_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-02](time_timer_operation_followup.md) | [`test_time_pacing_update_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-03](time_timer_operation_followup.md) | [`test_time_pacing_add_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-04](time_timer_operation_followup.md) | [`test_time_pacing_remove_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-05](time_timer_operation_followup.md) | [`test_time_pacing_sleep_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-06](time_timer_operation_followup.md) | [`test_time_pacing_negative_add`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-07](time_timer_operation_followup.md) | [`test_time_pacing_negative_remove`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-08](time_timer_operation_followup.md) | [`test_time_pacing_partial_remove`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-09](time_timer_operation_followup.md) | [`test_time_pacing_add_after_deadline`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-10](time_timer_operation_followup.md) | [`test_time_pacing_sleep_chunks`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-11](time_timer_operation_followup.md) | [`test_time_pacing_exact_deadline`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-12](time_timer_operation_followup.md) | [`test_time_pacing_get_rate_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-13](time_timer_operation_followup.md) | [`test_time_pacing_set_rate_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-14](time_timer_operation_followup.md) | [`test_time_pacing_frame_lock`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-15](time_timer_operation_followup.md) | [`test_time_pacing_frame_truncation`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-16](time_timer_operation_followup.md) | [`test_time_pacing_fractional_remainder`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-17](time_timer_operation_followup.md) | [`test_time_pacing_minimum_rate`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-L01](time_timer_operation_followup.md) | [`test_time_pacing_timer_reenable`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-L02](time_timer_operation_followup.md) | [`test_time_pacing_timer_disable`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-L03](time_timer_operation_followup.md) | [`test_time_pacing_fps_reenable`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TOP-L04](time_timer_operation_followup.md) | [`test_time_pacing_fps_disable`](../../Test/Test/test_time_pacing.cpp) | Windows, Linux |
| [TWL-01](time_wall_clock_followup.md) | [`test_time_wall_clock_seconds`](../../Test/Test/test_time_wall_clock.cpp) | Windows, Linux |
| [TWL-02](time_wall_clock_followup.md) | [`test_time_wall_clock_exact_capacity`](../../Test/Test/test_time_wall_clock.cpp) | Windows, Linux |
| [TWL-03](time_wall_clock_followup.md) | [`test_time_wall_clock_one_byte`](../../Test/Test/test_time_wall_clock.cpp) | Windows, Linux |
| [TWL-04](time_wall_clock_followup.md) | [`test_time_wall_clock_failed_seconds`](../../Test/Test/test_time_wall_clock.cpp) | Windows, Linux |
| [TWL-05](time_wall_clock_followup.md) | [`test_time_wall_clock_failed_calendar`](../../Test/Test/test_time_wall_clock.cpp) | Windows, Linux |
| [TWL-06](time_wall_clock_followup.md) | [`test_time_wall_clock_preserves_calendar`](../../Test/Test/test_time_wall_clock.cpp) | Windows, Linux |
