# Time owners and synchronization results

All 44 accepted owner cases and TIME-SYNC-01 plus the 21 additional sleep and benchmark cases passed on Windows and Linux. TIME-OWN-34 remains covered by the original destroy test and receives no additional credit.

The stopped loop fixtures use the real event loop. Test-only clock and dispatch hooks check saturated deadlines, timeout clamping and the second clock read. TIME-SB-01 stays outside the planned count. TIME-SB-04 through 06 refer to the owner cases for invalid samples and overflow.

## Verification

The Windows Time filter passed 339/339. WSL passed 256/256 linked Time tests with the current mutex sources, Time owners and an existing archive for unchanged dependencies. See build/regression_20261219/sleep_windows.log and sleep_linux.log.

Point, duration and calendar fixtures cover null inputs, disabled locks, repeated enable and disable operations, failed locks and native mutex initialization retries. The local calendar case checks all nine fields and reacquires the original mutex after lock rejection. The existing lock-cycle test already asserted successful acquisition. Its new name describes that check.

The Timer and FPS cases distinguish wrapper allocation failure from native initialization failure. They capture owned slots before the controller cleanup and check recovery. Other fixtures cover self-copy, self-move, scope cleanup, null async and active clock arguments, nonfinite benchmark samples and count overflow.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [TIME-OWN-01](time_owners.md) | [`test_time_owner_point_null_enable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-02](time_owners.md) | [`test_time_owner_duration_null_enable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-03](time_owners.md) | [`test_time_owner_info_null_enable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-04](time_owners.md) | [`test_time_owner_point_repeat_enable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-05](time_owners.md) | [`test_time_owner_duration_repeat_enable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-06](time_owners.md) | [`test_time_owner_info_repeat_enable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-07](time_owners.md) | [`test_time_owner_point_disabled_lock`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-08](time_owners.md) | [`test_time_owner_duration_disabled_lock`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-09](time_owners.md) | [`test_time_owner_info_disabled_lock`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-10](time_owners.md) | [`test_time_owner_point_lock_failure`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-11](time_owners.md) | [`test_time_owner_duration_lock_failure`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-12](time_owners.md) | [`test_time_owner_info_lock_failure`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-13](time_owners.md) | [`test_time_owner_point_native_failure`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-14](time_owners.md) | [`test_time_owner_duration_native_failure`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-15](time_owners.md) | [`test_time_owner_info_native_failure`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-16](time_owners.md) | [`test_time_owner_point_null_safety`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-17](time_owners.md) | [`test_time_owner_duration_null_safety`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-18](time_owners.md) | [`test_time_owner_info_null_safety`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-19](time_owners.md) | [`test_time_owner_point_null_lock`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-20](time_owners.md) | [`test_time_owner_duration_null_lock`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-21](time_owners.md) | [`test_time_owner_info_null_lock`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-22](time_owners.md) | [`test_time_owner_clock_null_stop`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-23](time_owners.md) | [`test_time_owner_clock_null_restart`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-24](time_owners.md) | [`test_time_owner_clock_null_report`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-25](time_owners.md) | [`test_time_owner_sleep_null_complete`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-26](time_owners.md) | [`test_time_owner_sleep_null_remaining`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-27](time_owners.md) | [`test_time_owner_sleep_null_poll`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-28a](time_owners.md) | [`test_time_owner_benchmark_nan`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-28b](time_owners.md) | [`test_time_owner_benchmark_infinity`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-29](time_owners.md) | [`test_time_owner_benchmark_overflow`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-30](time_owners.md) | [`test_time_owner_timer_copy_live`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-31](time_owners.md) | [`test_time_owner_timer_copy_self`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-32](time_owners.md) | [`test_time_owner_timer_move_self`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-33](time_owners.md) | [`test_time_owner_timer_scope_release`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-35](time_owners.md) | [`test_time_owner_fps_scope_release`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-36](time_owners.md) | [`test_time_owner_fps_fresh_destructor`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-37](time_owners.md) | [`test_time_owner_point_repeat_disable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-38](time_owners.md) | [`test_time_owner_duration_repeat_disable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-39](time_owners.md) | [`test_time_owner_info_repeat_disable`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
| [TIME-OWN-40](time_owners.md) | [`test_time_owner_clock_null_resume`](../../Test/Test/test_time_owner_inputs.cpp) | Windows, Linux |
| [TIME-OWN-41](time_owners.md) | [`test_time_owner_timer_native_retry`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-42](time_owners.md) | [`test_time_owner_fps_native_retry`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-43](time_owners.md) | [`test_time_owner_timer_wrapper_retry`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-OWN-44](time_owners.md) | [`test_time_owner_fps_wrapper_retry`](../../Test/Test/test_time_owner_lifecycle.cpp) | Windows, Linux |
| [TIME-SB-02](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_remaining_expired`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-03](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_poll_stopped`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-07](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_source_preserves_snapshot`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-08](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_snapshot_preserves_data`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-09a](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_sample_count`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-09b](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_average_ms`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-09c](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_jitter_ms`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-09d](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_minimum_ms`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-09e](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_maximum_ms`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-09f](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_error`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-09g](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_error_message`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-10](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_poll_expired`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-11](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_deadline_saturation`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-12](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_remaining_saturation`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-13](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_timeout_clamp`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-14](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_before_deadline`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-15](time_sleep_benchmark_followup.md) | [`test_time_async_boundary_at_deadline`](../../Test/Test/test_time_async_boundaries.cpp) | Windows, Linux |
| [TIME-SB-16](time_sleep_benchmark_followup.md) | [`test_time_benchmark_null_add`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-17](time_sleep_benchmark_followup.md) | [`test_time_benchmark_fresh_snapshot`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-18](time_sleep_benchmark_followup.md) | [`test_time_benchmark_single_sample_jitter`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SB-19](time_sleep_benchmark_followup.md) | [`test_time_benchmark_rejected_sample_jitter`](../../Test/Test/test_time_benchmark_boundaries.cpp) | Windows, Linux |
| [TIME-SYNC-01](time_synchronization_followup.md) | [`test_time_owner_local_lock_failure`](../../Test/Test/test_time_owner_locks.cpp) | Windows, Linux |
