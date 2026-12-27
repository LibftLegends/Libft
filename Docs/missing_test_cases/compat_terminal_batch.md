# Terminal mode, width and write regression results

All 30 planned registrations passed on their target platforms. Eleven ran on both Windows and Ubuntu, 11 on Windows only and eight on Ubuntu only. The two strengthened ReadLine cases are excluded from the new case count.

## Write status correction

Before the fix, Windows passed 20/23 and Ubuntu passed 17/20. CTI-24 and CTI-25 received a generic I/O error because the [write adapter](../../Modules/Compatebility/Compatebility_write.cpp) reconstructed a status from errno. CTI-26 reached the write callback with a negative descriptor. The adapter now uses the explicit status from su_write_with_error and rejects a negative descriptor before nonempty writes. Empty requests retain their existing behavior.

## Terminal fixtures

The [mode tests](../../Test/Test/test_cmp_terminal_mode.cpp) use controlled calls to check native flags, activation and retry after failed restoration. The [width fixture](../../Test/Test/test_cmp_terminal_width_fixture.hpp) supplies known window dimensions and native failures independently of the public default of 80 columns. The Windows real-console test now reports whether it ran and checks the success of both native mode queries before comparing bits.

The unfiltered Windows suite passed **18,362/18,362** (build/regression_20261219/native_term_batch_all_complete.log) with 1,426 linked test objects. This verifies the 22 new Windows terminal registrations alongside all older tests. A combined rerun of [mapped storage and system queries](compat_mapped_query_batch.md), [time and service](compat_time_service_batch.md) and terminal I/O passed 92/92 in a separate Windows console with the real-console case enabled and 83/83 on Ubuntu. Together these covered 110 distinct new cases and five strengthened tests. Five macOS cases remain pending native execution. See combined_mq_ts_terminal.log and combined_mq_ts_terminal_linux.log in the same build folder.

## Verification

- The expanded groups passed 66/66 on Windows and 24/24 on Ubuntu through WSL. The named checks reported 24/24 on Windows and 20/20 on Ubuntu.
- The ordinary Windows run includes a conditional success for the real-console test. Diagnostic output explicitly reported SKIP. A separate hidden Windows console with FT_TEST_READLINE_REAL_CONSOLE enabled reported RUN and passed 1/1.
- Production syntax checks passed on both platforms without test callbacks. Logs in build/regression_20261219 include terminal_before.log, terminal_before_failures.log, cmp_terminal_linux_before.log, terminal_after.log, cmp_terminal_linux_fixed.log, terminal_windows_names.log, terminal_linux_names.log and terminal_real_console.log.

## Strengthened tests

| Case | Registration |
| --- | --- |
| CTI-S01 | [`test_readline_raw_mode_repeated_enable_preserves_console_settings`](../../Test/Test/test_readline_raw_mode.cpp) |
| CTI-S02 | [`test_readline_terminal_width_matches_current_platform_width_or_falls_back`](../../Test/Test/test_readline_terminal_width.cpp) |

## New cases

| Plan | Regression | Native coverage |
| --- | --- | --- |
| [CTI-01](compat_terminal_io.md) | [`test_cmp_terminal_contract_inactive`](../../Test/Test/test_cmp_terminal_mode.cpp) | Both |
| [CTI-02](compat_terminal_io.md) | [`test_cmp_terminal_contract_no_output`](../../Test/Test/test_cmp_terminal_mode.cpp) | Both |
| [CTI-03](compat_terminal_io.md) | [`test_cmp_terminal_contract_handle_invalid`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-04](compat_terminal_io.md) | [`test_cmp_terminal_contract_handle_error`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-05](compat_terminal_io.md) | [`test_cmp_terminal_contract_query_invalid`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-06](compat_terminal_io.md) | [`test_cmp_terminal_contract_query_error`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-07](compat_terminal_io.md) | [`test_cmp_terminal_contract_apply_invalid`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-08](compat_terminal_io.md) | [`test_cmp_terminal_contract_apply_error`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-09](compat_terminal_io.md) | [`test_cmp_terminal_contract_restore_handle`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-10](compat_terminal_io.md) | [`test_cmp_terminal_contract_restore_mode`](../../Test/Test/test_cmp_terminal_mode.cpp) | Windows |
| [CTI-11](compat_terminal_io.md) | [`test_cmp_terminal_contract_not_tty`](../../Test/Test/test_cmp_terminal_mode.cpp) | Ubuntu |
| [CTI-12](compat_terminal_io.md) | [`test_cmp_terminal_contract_getattr`](../../Test/Test/test_cmp_terminal_mode.cpp) | Ubuntu |
| [CTI-13](compat_terminal_io.md) | [`test_cmp_terminal_contract_setattr`](../../Test/Test/test_cmp_terminal_mode.cpp) | Ubuntu |
| [CTI-14](compat_terminal_io.md) | [`test_cmp_terminal_contract_restore_attributes`](../../Test/Test/test_cmp_terminal_mode.cpp) | Ubuntu |
| [CTI-15](compat_terminal_io.md) | [`test_cmp_terminal_contract_retry_attributes`](../../Test/Test/test_cmp_terminal_mode.cpp) | Ubuntu |
| [CTI-16](compat_terminal_io.md) | [`test_cmp_terminal_contract_repeated_enable`](../../Test/Test/test_cmp_terminal_mode.cpp) | Ubuntu |
| [CTI-17](compat_terminal_io.md) | [`test_cmp_terminal_contract_width_null`](../../Test/Test/test_cmp_terminal_width.cpp) | Both |
| [CTI-18](compat_terminal_io.md) | [`test_cmp_terminal_contract_width_visible`](../../Test/Test/test_cmp_terminal_width.cpp) | Windows |
| [CTI-19](compat_terminal_io.md) | [`test_cmp_terminal_contract_width_output_missing`](../../Test/Test/test_cmp_terminal_width.cpp) | Windows |
| [CTI-20](compat_terminal_io.md) | [`test_cmp_terminal_contract_width_info_failure`](../../Test/Test/test_cmp_terminal_width.cpp) | Windows |
| [CTI-21](compat_terminal_io.md) | [`test_cmp_terminal_contract_width_ioctl`](../../Test/Test/test_cmp_terminal_width.cpp) | Ubuntu |
| [CTI-22](compat_terminal_io.md) | [`test_cmp_terminal_contract_width_ioctl_failure`](../../Test/Test/test_cmp_terminal_width.cpp) | Ubuntu |
| [CTI-23](compat_terminal_io.md) | [`test_cmp_terminal_contract_zero_columns`](../../Test/Test/test_cmp_terminal_width.cpp) | Both |
| [CTI-24](compat_terminal_io.md) | [`test_cmp_terminal_contract_write_null`](../../Test/Test/test_cmp_terminal_write.cpp) | Both |
| [CTI-25](compat_terminal_io.md) | [`test_cmp_terminal_contract_write_range`](../../Test/Test/test_cmp_terminal_write.cpp) | Both |
| [CTI-26](compat_terminal_io.md) | [`test_cmp_terminal_contract_write_bad_descriptor`](../../Test/Test/test_cmp_terminal_write.cpp) | Both |
| [CTI-27](compat_terminal_io.md) | [`test_cmp_terminal_contract_write_failure`](../../Test/Test/test_cmp_terminal_write.cpp) | Both |
| [CTI-28](compat_terminal_io.md) | [`test_cmp_terminal_contract_write_success`](../../Test/Test/test_cmp_terminal_write.cpp) | Both |
| [CTI-29](compat_terminal_io.md) | [`test_cmp_terminal_contract_write_optional`](../../Test/Test/test_cmp_terminal_write.cpp) | Both |
| [CTI-30](compat_terminal_io.md) | [`test_cmp_terminal_contract_write_empty`](../../Test/Test/test_cmp_terminal_write.cpp) | Both |
