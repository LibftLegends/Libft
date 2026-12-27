# Time arithmetic and calendar failures

All [18 remaining calendar cases](time_calendar_batch.md) passed on Windows and Linux, plus two extra year boundary tests.

The [third implementation batch](lifecycle_implementation_batch_2000.md#time_arithmetic_followup-14) lists 14 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

This static audit adds 32 ordinary cases for [fixed-unit and calendar arithmetic](../../Modules/Time/time_relative.cpp). The [existing arithmetic tests](../../Test/Test/test_time_relative.cpp) establish ordinary positive/negative rounding, day addition saturation, minute rounding saturation, and successful month, quarter and leap-day operations. Each row here is one input and one independently runnable case.

## Fixed-unit boundaries

| ID | Input | Required return |
|---|---|---|
| TAR-01 | `time_add_seconds(INT64_MAX, 1)` | `INT64_MAX` |
| TAR-02 | `time_add_seconds(INT64_MIN, -1)` | `INT64_MIN` |
| TAR-03 | `time_add_minutes(INT64_MAX, 1)` | `INT64_MAX` |
| TAR-04 | `time_add_minutes(INT64_MIN, -1)` | `INT64_MIN` |
| TAR-05 | `time_add_hours(INT64_MAX, 1)` | `INT64_MAX` |
| TAR-06 | `time_add_hours(INT64_MIN, -1)` | `INT64_MIN` |
| TAR-07 | `time_add_weeks(INT64_MAX, 1)` | `INT64_MAX` |
| TAR-08 | `time_add_weeks(INT64_MIN, -1)` | `INT64_MIN` |
| TAR-09 | `time_floor_to_hour(INT64_MIN)` | `INT64_MIN` |
| TAR-10 | `time_floor_to_day(INT64_MIN)` | `INT64_MIN` |
| TAR-11 | `time_floor_to_week(INT64_MIN)` | `INT64_MIN` |
| TAR-12 | `time_ceiling_to_hour(INT64_MAX)` | `INT64_MAX` |
| TAR-13 | `time_ceiling_to_day(INT64_MAX)` | `INT64_MAX` |
| TAR-14 | `time_ceiling_to_week(INT64_MAX)` | `INT64_MAX` |

## Calendar conversion failures

Use the known timestamp 1709208000 and the thread-local `cmp_gmtime_override_for_test` for UTC breakdown failures. Record that the exact override was consumed and reset it before assertions. The reverse conversion cases require their own scoped `cmp_timegm` seam, recording the conversion attempt, calendar fields and resulting errno. They allow UTC breakdown before injecting failure.

| ID | Independent call or fault | Required outcome |
|---|---|---|
| TAR-15 | Fail UTC breakdown in `time_floor_to_month`. | Return original timestamp without reverse conversion. |
| TAR-16 | Fail UTC breakdown in `time_ceiling_to_month`. | Return original timestamp without reverse conversion. |
| TAR-17 | Fail UTC breakdown in `time_floor_to_quarter`. | Return original timestamp without reverse conversion. |
| TAR-18 | Fail UTC breakdown in the floor step of `time_ceiling_to_quarter`. | Return original timestamp and skip quarter advance. |
| TAR-19 | Fail UTC breakdown in `time_add_months` with a positive offset. | Return `INT64_MAX`. |
| TAR-20 | Fail UTC breakdown in `time_add_months` with a negative offset. | Return `INT64_MIN`. |
| TAR-21 | Allow UTC breakdown for a positive month offset, then have `cmp_timegm` return minus one with a nonzero error. | Return `INT64_MAX` after exactly one reverse conversion attempt. |
| TAR-22 | Allow UTC breakdown for a negative month offset and fail reverse conversion in the same way. | Return `INT64_MIN`. |
| TAR-23 | Call `time_add_quarters` with the signed maximum offset. | Clamp to `INT64_MAX` at the factor-of-three conversion before calendar lookup. |
| TAR-24 | Call `time_add_quarters` with the signed minimum offset. | Clamp to `INT64_MIN` before calendar lookup. |
| TAR-25 | Call `time_add_years` with the signed maximum offset. | Clamp to `INT64_MAX` at the factor-of-twelve conversion before calendar lookup. |
| TAR-26 | Call `time_add_years` with the signed minimum offset. | Clamp to `INT64_MIN` before calendar lookup. |
| TAR-27 | Call `time_add_months` with a valid start and the signed maximum month offset. | Return `INT64_MAX` because the intermediate year is out of range. No reverse conversion is attempted. |
| TAR-28 | Call `time_add_months` with a valid start and the signed minimum month offset. | Return `INT64_MIN` after rejecting the intermediate year. |
| TAR-29 | Allow UTC breakdown then fail reverse conversion in `time_floor_to_month`. | Return the original timestamp. |
| TAR-30 | Allow UTC breakdown then fail reverse conversion in `time_floor_to_quarter`. | Return the original timestamp. |
| TAR-31 | Fail the first reverse conversion in `time_ceiling_to_month`. | Return the original timestamp with no second conversion. |
| TAR-32 | Allow the floor conversion in `time_ceiling_to_month` for a non-boundary timestamp, then fail the next-month conversion. | Return the original timestamp after observing both conversion calls. |

The intermediate calendar-year validation checks the full year before subtracting the base year for `tm_year`. Validate the converted field's representability before that subtraction. The exact negative representation limit remains a separate contract issue from the already guarded large-offset cases above.
