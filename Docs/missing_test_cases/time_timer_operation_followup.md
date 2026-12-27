# Timer and FPS operation follow-up

All [27 timer, FPS and wall clock cases](time_pacing_batch.md) passed on Windows and Linux.

This static review adds 17 ordinary and four lifecycle cases for [Timer](../../Modules/Time/time_timer.cpp) and [FPS](../../Modules/Time/time_fps.cpp). The [existing lifecycle matrix](time_timer_fps_lifecycle.md) retains the source/destination abort and copy/move cases.

Use an initialized, already configured object for lock rejection. Enable safety before setting the override, allow the targeted public call only, and restore the override before assertions, inspection or teardown. For timing branches use a controlled steady-clock and sleeper seam. Record calls and logical elapsed time without waiting on the system clock.

| ID | Independent call or setup | Required outcome |
|---|---|---|
| TOP-01 | Fail the lock in `time_timer::start` with a different valid duration. | Existing duration, start timestamp and running flag stay intact. No clock query. |
| TOP-02 | Fail the lock in `time_timer::update` on a running timer. | Return minus one with unchanged state and no clock query. |
| TOP-03 | Fail the lock in `time_timer::add_time` with a valid positive increase. | Return minus one and retain the original duration and running state. |
| TOP-04 | Fail the lock in `time_timer::remove_time` with a valid positive decrease. | Return minus one and retain the original duration and running state. |
| TOP-05 | Fail the lock in `time_timer::sleep_remaining` on a running timer. | No sleeper call and unchanged state. |
| TOP-06 | Add a negative duration while the timer is running. | Return minus one and leave duration and running state intact. This is separate from rejecting a request on an inactive timer. |
| TOP-07 | Remove a negative duration while the timer is running. | Return minus one with the original duration and running state. |
| TOP-08 | Remove two milliseconds from a ten-millisecond timer with three elapsed. | Return five, store an eight-millisecond duration and remain running. The existing removal body forces expiration. |
| TOP-09 | Add two milliseconds to a five-millisecond timer with eight elapsed. | Store seven milliseconds, return zero, and mark the timer stopped because the adjusted deadline is still past. |
| TOP-10 | Sleep for a remaining duration of 4,294,967,296 milliseconds stored as `int64_t`. | The scripted sleeper receives `UINT32_MAX - 1` followed by two milliseconds. Neither request uses the Windows infinite-wait value. |
| TOP-11 | Call sleep remaining at the exact deadline. | No sleeper call, remaining state becomes inactive, and a later update reports the inactive sentinel. |
| TOP-12 | Fail the lock in `time_fps::get_frames_per_second` after configuring a nonzero rate. | Return zero while retaining the stored rate and frame duration. |
| TOP-13 | Fail the lock in `time_fps::set_frames_per_second` with a different valid rate. | Return `FT_ERR_INTERNAL` and preserve rate, duration and frame timestamp. |
| TOP-14 | Fail the lock in `time_fps::sleep_to_next_frame` with pacing enabled. | No sleep or frame timestamp change. |
| TOP-15 | At 60 frames per second, script six elapsed milliseconds before pacing. | Issue one ten-millisecond sleep after truncating the fractional remainder. Record the post-sleep clock read and verify the frame timestamp uses it. |
| TOP-16 | At 60 frames per second, script 16 elapsed milliseconds before pacing. | Remaining time is below one millisecond. Make no sleeper call and store the observed frame timestamp. |
| TOP-17 | Configure the minimum accepted rate, 24 frames per second. | Return success, store 24 and set the duration to `1000.0 / 24.0` within floating-point tolerance. |
| TOP-L01 | Enable safety again on an initialized Timer with an existing mutex. | Success with the same mutex identity, no new allocation and usable locking. |
| TOP-L02 | Disable safety directly on an initialized Timer with a live mutex. | Success, release of the wrapper allocation, null mutex, unchanged initialized state and retained timer data. |
| TOP-L03 | Enable safety again on an initialized FPS object with an existing mutex. | Success with same owner, no new allocation and usable locking. |
| TOP-L04 | Disable safety directly on an initialized FPS object with a live mutex. | Success, release of the wrapper allocation, null mutex, and unchanged rate and initialized state. |

Timer sleep completion after the sleeper returns is a separate API contract question because the current function defers final state observation to `update`. The cases above check the exact pre-sleep state and requested units.
