# Time calendar results

TAR-15 through TAR-32 passed on Windows and Linux. Together with [TAR-01 through TAR-14](lifecycle_implementation_batch_2000.md#time_arithmetic_followup-14), this covers all 32 arithmetic rows.

## Verification

Both focused runs passed 20/20 after initially passing 18/19. See build/regression_20261219/calendar_windows.log and calendar_linux.log. The WSL build compiled the current calendar and native conversion sources and used an existing archive for unchanged dependencies. The fixtures count native UTC breakdowns and reverse conversions and restore both hook tables after each case.

Two additional regressions in [test_time_calendar.cpp](../../Test/Test/test_time_calendar.cpp) cover the lower bound of tm_year. Previously the full year fit in int32_t but subtracting 1900 could overflow. [time_relative.cpp](../../Modules/Time/time_relative.cpp) now checks the year relative to 1900 before adding the base year. The first representable January reaches reverse conversion. The preceding December saturates to INT64_MIN without conversion. Neither extra case reduces the planned backlog.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [TAR-15](time_arithmetic_followup.md) | [`test_time_calendar_floor_month_breakdown_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-16](time_arithmetic_followup.md) | [`test_time_calendar_ceiling_month_breakdown_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-17](time_arithmetic_followup.md) | [`test_time_calendar_floor_quarter_breakdown_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-18](time_arithmetic_followup.md) | [`test_time_calendar_ceiling_quarter_breakdown_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-19](time_arithmetic_followup.md) | [`test_time_calendar_positive_months_breakdown_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-20](time_arithmetic_followup.md) | [`test_time_calendar_negative_months_breakdown_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-21](time_arithmetic_followup.md) | [`test_time_calendar_positive_months_conversion_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-22](time_arithmetic_followup.md) | [`test_time_calendar_negative_months_conversion_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-23](time_arithmetic_followup.md) | [`test_time_calendar_max_quarters`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-24](time_arithmetic_followup.md) | [`test_time_calendar_min_quarters`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-25](time_arithmetic_followup.md) | [`test_time_calendar_max_years`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-26](time_arithmetic_followup.md) | [`test_time_calendar_min_years`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-27](time_arithmetic_followup.md) | [`test_time_calendar_max_months`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-28](time_arithmetic_followup.md) | [`test_time_calendar_min_months`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-29](time_arithmetic_followup.md) | [`test_time_calendar_floor_month_conversion_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-30](time_arithmetic_followup.md) | [`test_time_calendar_floor_quarter_conversion_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-31](time_arithmetic_followup.md) | [`test_time_calendar_ceiling_month_conversion_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
| [TAR-32](time_arithmetic_followup.md) | [`test_time_calendar_next_month_conversion_failure`](../../Test/Test/test_time_calendar.cpp) | Windows, Linux |
