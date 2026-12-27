# Time display and allocation results

The 11 display and two formatter allocation cases passed on Windows and Linux.

The unfiltered Windows suite passed **18,896/18,896** (build/regression_20261219/time_display_batch_all_complete.log) with 1,460 linked test objects, including all older tests, 100 planned Time cases and two additional calendar boundaries. This run preceded the owner and synchronization batch.

## Verification

The Windows Time filter passed 273/273 and WSL passed 176/176 linked Time tests. See build/regression_20261219/display_windows.log and display_linux.log. WSL used the current interval, calendar, formatting and lock sources with an existing archive for unchanged dependencies.

The calendar uses pt_mutex. TDB-02 injects a failure on that mutex, restores the override and checks a successful lock before teardown. Output tests compare the truncated bytes, terminator and guard. Both native UTC implementations rejected the maximum signed timestamp. Interval and duration tests inspect allocation attempts and live slots before controller cleanup. The RFC3339 and duration tests verify exact output after retry. No production changes were required.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [TDB-01](time_display_boundary_followup.md) | [`test_time_display_null_calendar`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-02](time_display_boundary_followup.md) | [`test_time_display_lock_failure`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-03](time_display_boundary_followup.md) | [`test_time_display_empty_format`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-04](time_display_boundary_followup.md) | [`test_time_display_day_truncated`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-05](time_display_boundary_followup.md) | [`test_time_display_null_offset_buffer`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-06](time_display_boundary_followup.md) | [`test_time_display_zero_offset_capacity`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-07](time_display_boundary_followup.md) | [`test_time_display_short_offset_buffer`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-08](time_display_boundary_followup.md) | [`test_time_display_first_endpoint_failure`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-09](time_display_boundary_followup.md) | [`test_time_display_second_endpoint_failure`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-10](time_display_boundary_followup.md) | [`test_time_display_interval_wrapper_failure`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TDB-11](time_display_boundary_followup.md) | [`test_time_display_interval_buffer_failure`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TIME-FMT-01](time_formatter_allocation.md) | [`test_time_display_rfc3339_wrapper_retry`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
| [TIME-FMT-02](time_formatter_allocation.md) | [`test_time_display_duration_buffer_retry`](../../Test/Test/test_time_display_boundaries.cpp) | Windows, Linux |
