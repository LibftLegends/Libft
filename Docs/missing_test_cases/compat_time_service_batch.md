# Time and service regression results

All 26 time cases and 10 service cases passed on their target platforms. Of these 36 registrations, 20 ran on both Windows and Ubuntu, eight on Windows only and eight on Ubuntu only. The existing PID test now verifies that zero capacity preserves both the first byte and the length sentinel. It adds no new registration.

## Isolation and cleanup

- The Windows runner starts a [fresh counter child](../../Test/Test/test_cmp_time_counter_child.hpp) for each simulated counter or frequency case. Each child checks how often native queries ran as well as the exact output or preserved sentinel. The child exits before running the suite or cleaning the parent's files. The production frequency cache is unchanged.
- The [Linux clock cases](../../Test/Test/test_cmp_time_clock.cpp) verify the ordered RAW and MONOTONIC fallback, errors without fallback, the first nanosecond beyond signed range and conversion to whole microseconds.
- The [service fixture](../../Test/Test/test_cmp_service_signals.cpp) installs temporary signal dispositions and restores the originals during cleanup. Failure cases check rollback before fixture cleanup. They exercise registration failures without sending real console-control events.
- The [working-directory check](../../Test/Test/test_cmp_service_directory.cpp) records the observed path, restores the starting directory and then checks the result.

The unfiltered Windows suite passed **18,340/18,340** (build/regression_20261219/native_ts_batch_all_complete.log) with 1,423 linked test objects. This verifies the 28 new Windows time and service registrations alongside all older tests.

## Verification

- Clock-only runs passed 18/18 on Windows and 19/19 on Ubuntu through WSL. Expanded groups passed 40/40 and 35/35 respectively.
- Named reruns passed 29/29 on each platform, including the strengthened PID case.
- Production time and service sources passed syntax checks on both platforms with test hooks disabled. Logs under build/regression_20261219 include clock_first.log, cmp_time_linux.log, time_service_windows.log, cmp_time_service_linux.log, ts_windows_names.log and ts_linux_names.log.

## Strengthened test

| Case | Registration |
| --- | --- |
| CSV-S01 | [`test_cmp_service_pid_line_preserves_output_and_truncation`](../../Test/Test/test_compatebility_system_error_mapping.cpp) |

## New cases

| Plan | Regression | Native coverage |
| --- | --- | --- |
| [CSV-01](compat_time_and_service.md) | [`test_cmp_service_contract_null_directory`](../../Test/Test/test_cmp_service_directory.cpp) | Both |
| [CSV-02](compat_time_and_service.md) | [`test_cmp_service_contract_empty_directory`](../../Test/Test/test_cmp_service_directory.cpp) | Both |
| [CSV-03](compat_time_and_service.md) | [`test_cmp_service_contract_change_directory`](../../Test/Test/test_cmp_service_directory.cpp) | Both |
| [CSV-04](compat_time_and_service.md) | [`test_cmp_service_contract_pid_no_length`](../../Test/Test/test_cmp_service_directory.cpp) | Both |
| [CSV-05](compat_time_and_service.md) | [`test_cmp_service_contract_interrupt`](../../Test/Test/test_cmp_service_signals.cpp) | Both |
| [CSV-06](compat_time_and_service.md) | [`test_cmp_service_contract_context`](../../Test/Test/test_cmp_service_signals.cpp) | Both |
| [CSV-07](compat_time_and_service.md) | [`test_cmp_service_contract_restore_interrupt`](../../Test/Test/test_cmp_service_signals.cpp) | Both |
| [CSV-08](compat_time_and_service.md) | [`test_cmp_service_contract_replacement`](../../Test/Test/test_cmp_service_signals.cpp) | Both |
| [CSV-09](compat_time_and_service.md) | [`test_cmp_service_contract_term_rollback`](../../Test/Test/test_cmp_service_signals.cpp) | Both |
| [CSV-10](compat_time_and_service.md) | [`test_cmp_service_contract_console_rollback`](../../Test/Test/test_cmp_service_signals.cpp) | Windows |
| [CTM-01](compat_time_and_service.md) | [`test_cmp_time_contract_localtime_null_input`](../../Test/Test/test_cmp_time_conversion.cpp) | Both |
| [CTM-02](compat_time_and_service.md) | [`test_cmp_time_contract_localtime_null_output`](../../Test/Test/test_cmp_time_conversion.cpp) | Both |
| [CTM-03](compat_time_and_service.md) | [`test_cmp_time_contract_gmtime_null_input`](../../Test/Test/test_cmp_time_conversion.cpp) | Both |
| [CTM-04](compat_time_and_service.md) | [`test_cmp_time_contract_gmtime_null_output`](../../Test/Test/test_cmp_time_conversion.cpp) | Both |
| [CTM-05](compat_time_and_service.md) | [`test_cmp_time_contract_localtime_error`](../../Test/Test/test_cmp_time_conversion.cpp) | Both |
| [CTM-06](compat_time_and_service.md) | [`test_cmp_time_contract_gmtime_error`](../../Test/Test/test_cmp_time_conversion.cpp) | Both |
| [CTM-07](compat_time_and_service.md) | [`test_cmp_time_contract_localtime_zero_error`](../../Test/Test/test_cmp_time_conversion.cpp) | Ubuntu |
| [CTM-08](compat_time_and_service.md) | [`test_cmp_time_contract_gmtime_zero_error`](../../Test/Test/test_cmp_time_conversion.cpp) | Ubuntu |
| [CTM-09](compat_time_and_service.md) | [`test_cmp_time_contract_day_null`](../../Test/Test/test_cmp_time_day.cpp) | Both |
| [CTM-10](compat_time_and_service.md) | [`test_cmp_time_contract_filetime`](../../Test/Test/test_cmp_time_day.cpp) | Windows |
| [CTM-11](compat_time_and_service.md) | [`test_cmp_time_contract_gettimeofday`](../../Test/Test/test_cmp_time_day.cpp) | Ubuntu |
| [CTM-12](compat_time_and_service.md) | [`test_cmp_time_contract_day_error_native`](../../Test/Test/test_cmp_time_day.cpp) | Ubuntu |
| [CTM-13](compat_time_and_service.md) | [`test_cmp_time_contract_day_error_zero`](../../Test/Test/test_cmp_time_day.cpp) | Ubuntu |
| [CTM-14](compat_time_and_service.md) | [`test_cmp_time_contract_high_null`](../../Test/Test/test_cmp_time_clock.cpp) | Both |
| [CTM-15](compat_time_and_service.md) | [`test_cmp_time_contract_counter_failed`](../../Test/Test/test_cmp_time_clock.cpp) | Windows |
| [CTM-16](compat_time_and_service.md) | [`test_cmp_time_contract_frequency_failed`](../../Test/Test/test_cmp_time_clock.cpp) | Windows |
| [CTM-17](compat_time_and_service.md) | [`test_cmp_time_contract_zero_frequency`](../../Test/Test/test_cmp_time_clock.cpp) | Windows |
| [CTM-18](compat_time_and_service.md) | [`test_cmp_time_contract_integral_scale`](../../Test/Test/test_cmp_time_clock.cpp) | Windows |
| [CTM-19](compat_time_and_service.md) | [`test_cmp_time_contract_fractional_scale`](../../Test/Test/test_cmp_time_clock.cpp) | Windows |
| [CTM-20](compat_time_and_service.md) | [`test_cmp_time_contract_scale_overflow`](../../Test/Test/test_cmp_time_clock.cpp) | Windows |
| [CTM-21](compat_time_and_service.md) | [`test_cmp_time_contract_raw_fallback`](../../Test/Test/test_cmp_time_clock.cpp) | Ubuntu |
| [CTM-22](compat_time_and_service.md) | [`test_cmp_time_contract_raw_failure`](../../Test/Test/test_cmp_time_clock.cpp) | Ubuntu |
| [CTM-23](compat_time_and_service.md) | [`test_cmp_time_contract_timespec_overflow`](../../Test/Test/test_cmp_time_clock.cpp) | Ubuntu |
| [CTM-24](compat_time_and_service.md) | [`test_cmp_time_contract_active_null`](../../Test/Test/test_cmp_time_clock.cpp) | Both |
| [CTM-25](compat_time_and_service.md) | [`test_cmp_time_contract_active_failed`](../../Test/Test/test_cmp_time_clock.cpp) | Both |
| [CTM-26](compat_time_and_service.md) | [`test_cmp_time_contract_active_fraction`](../../Test/Test/test_cmp_time_clock.cpp) | Both |
