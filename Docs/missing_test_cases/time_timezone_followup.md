# Time timezone wrapper follow-up

All [22 clock and seven timezone cases](time_clock_batch.md) passed on Windows and Linux.

This static review adds seven ordinary cases for [timezone wrappers](../../Modules/Time/time_timezone.cpp). The [existing tests](../../Test/Test/test_time_timezone.cpp) verify ordinary conversion, a missing output pointer, signed overflow in both directions, and agreement with the local calendar. The cases below use scripted compatibility results where platform calendar behavior would vary.

| ID | Independent fixture and required outcome |
|---|---|
| TTZ-01 | Request only the numeric offset, with scripted local-time conversion and reverse conversion producing an exact nonzero minute offset. Require success and the expected value. The existing local-offset test requests both outputs. |
| TTZ-02 | Request only daylight-saving status from a scripted calendar with positive `tm_isdst`. Require true and no reverse conversion attempt. |
| TTZ-03 | Fail local calendar conversion after receiving a valid timestamp. Require false, both caller outputs unchanged, and no reverse conversion attempt. |
| TTZ-04 | Allow local calendar conversion, then script a failed reverse conversion with a populated error indicator. Require false and both output sentinels unchanged. |
| TTZ-05 | Script a successful reverse conversion whose epoch result is minus one. Seed a stale caller error before the call. Require success and the exact offset derived from the scripted epochs, with the daylight-saving output committed. The source currently checks errno after `cmp_timegm` without clearing stale caller state. Distinguish the successful minus-one result from TTZ-04 and scope errno changes to the fixture. |
| TTZ-06 | Convert epoch zero with source offset `INT32_MIN` and target offset `INT32_MAX`. Require success and exactly 257698037700 seconds. This checks that subtraction widens before scaling. |
| TTZ-07 | Reverse the two offset extremes from the previous case, with epoch zero. Require success and exactly -257698037700 seconds. |

These are offset arithmetic and error-publication cases. They do not treat an extreme integer offset as a valid real-world timezone. Native conversion-failure details remain covered by the [compatibility inventory](compat_time_and_service.md).
