# Time clock boundaries and failures

All [22 clock and seven timezone cases](time_clock_batch.md) passed on Windows and Linux.

This static review adds 22 ordinary cases for [active clocks](../../Modules/Time/time_active_clock.cpp), [high-resolution time](../../Modules/Time/time_high_resolution.cpp), and [clock translation](../../Modules/Time/time_monotonic_translate.cpp). It also specifies two existing-body corrections. The [Time owner inventory](time_owners.md) retains the earlier null and lifecycle cases.

## Active clock and high-resolution reads

Use a fixture-local result script at the compatibility read boundary. Count every clock query and timestamp delivered. Set the accumulator and running state explicitly for branch tests, and record them before and after the call. A native clock's elapsed time is not needed for these assertions.

| ID | Independent call or failure | Required outcome |
|---|---|---|
| TCK-01 | Start an already running active clock. | True, with no second query and no change to stored start or accumulated time. |
| TCK-02 | Stop an already stopped clock with a nonzero accumulator. | True, no query and no mutation. |
| TCK-03 | Start a stopped clock while the compatibility read fails. | False and unchanged start, running and accumulator fields. |
| TCK-04 | Stop a running clock while the compatibility read fails. | False and unchanged running state, so a later valid read can stop it. |
| TCK-05 | Resume a paused clock while the compatibility read fails. | False with the paused accumulator and state intact. This is the resume wrapper's failure propagation. |
| TCK-06 | Restart a running clock while the compatibility read fails. | False without clearing the previous accumulator or start point. |
| TCK-07 | Report a running clock while the compatibility read fails. | Return the stored accumulator and leave every field unchanged. |
| TCK-08 | Stop a running clock whose stored accumulator is two below the unsigned maximum, with three elapsed microseconds. | Saturate at `UINT64_MAX`, clear the start field and mark stopped. |
| TCK-09 | Report a running clock with the same saturation condition. | Return `UINT64_MAX` while the stored accumulator and running state remain unchanged. |
| TCK-10 | Fail the native high-resolution read with a valid output object containing a sentinel. | False and unchanged nanoseconds. This is the Time wrapper's publication check across a separate native adapter case. |
| TCK-11 | Subtract high-resolution points at the signed bounds in forward order. | Clamp to `INT64_MAX`. |
| TCK-12 | Subtract the same points in reverse order. | Clamp to `INT64_MIN`. |
| TCK-13 | Convert a reversed 1.5-second interval to seconds. | Return exactly `-1.5` using two explicitly constructed nanosecond points. |

Two existing tests can be made deterministic. In `test_time_high_resolution_diff_seconds_tracks_elapsed_time`, use a fixed forward interval and assert the exact conversion instead of a one-sided lower bound. In `test_time_active_clock_restart_and_independent_clocks`, supply scripted clock values and assert an exact new start and a separate unaffected clock instead of requiring a live elapsed-time inequality.

## Wall-clock translation

The existing overflow body exercises positive overflow on final addition in both directions. The additions below isolate subtraction failure, negative final addition overflow, and anchor behavior. For a failed translation, initialize the entire output to a sentinel and verify it survives. These checks use explicit signed values at the arithmetic API boundary.

| ID | Independent input | Required outcome |
|---|---|---|
| TCK-14 | Monotonic point at maximum and anchor at minus one. | Positive delta subtraction overflow returns false before wall-time addition. |
| TCK-15 | Monotonic point at minimum and anchor at one. | Negative delta subtraction overflow returns false. |
| TCK-16 | Finite monotonic delta of minus one and wall anchor at minimum. | Negative final addition overflow returns false. |
| TCK-17 | Wall input at maximum and wall anchor at minus one. | Positive delta subtraction overflow returns false before monotonic addition. |
| TCK-18 | Wall input at minimum and wall anchor at one. | Negative delta subtraction overflow returns false. |
| TCK-19 | Finite wall delta of minus one and monotonic anchor at minimum. | Negative final addition overflow returns false. |
| TCK-20 | Script the monotonic readings as 10 and 15 with a wall reading of 30 between them. | Require exact monotonic midpoint 12, wall anchor 30, default mutex metadata, and the monotonic/wall/monotonic query order. |
| TCK-21 | Script the two monotonic samples so their positive difference exceeds the signed range. | Return false with both output values unchanged. A fixture-local monotonic seam is needed. |
| TCK-22 | Script an exact signed-maximum difference between the monotonic samples. | Return false and no output mutation at the explicitly rejected representable endpoint, separate from subtraction overflow. |

The source does not define a public policy for a clock sample that moves backward, or a wall-clock API failure after native clock acquisition. These cases do not infer one.
