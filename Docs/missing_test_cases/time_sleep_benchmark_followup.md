# Time sleep, async wait, and benchmark follow-up

All [66 owner, synchronization, sleep and benchmark cases](time_owner_batch.md) passed on Windows and Linux.

Static inventory of synchronous/async sleep and `t_time_benchmark` against the
current implementations, `time_owners.md`, related Time ledgers, and registered
`FT_TEST` bodies. No source, tests, builds, or WSL commands were changed or run.
Each proposed registration below is one isolated scenario and therefore one
`FT_TEST` body.

## Verified deterministic cases

| ID | Proposed FT_TEST scenario | Setup and assertions | Evidence and status |
|---|---|---|---|
| TIME-SB-01 | Scripted `time_sleep` maximum-seconds chunk boundary | Install a test-only scripted sleeper that records milliseconds and returns immediately. Call `time_sleep(UINT32_MAX)`. Assert every recorded request is in `[1, UINT32_MAX - 1]`, the first request is exactly `UINT32_MAX - 1`, the accumulated requests equal `uint64_t(UINT32_MAX) * 1000`, and the script completed without a real wait. | **MISSING; requires seam.** `time_sleep` multiplies seconds in `uint64_t` and caps chunks at `UINT_MAX`, which is `UINT32_MAX` on Windows. `pt_thread_sleep` forwards to `cmp_thread_sleep`, and the Windows implementation passes the value directly to `Sleep(milliseconds)`. Windows defines `INFINITE` as `0xFFFFFFFF`, so the current maximum chunk can block indefinitely. Use a finite maximum of `UINT32_MAX - 1` for the expected boundary. No scripted sleeper or focused synchronous `time_sleep` FT_TEST exists. A `time_sleep_ms` test would be a separate API contract and is not included here. |
| TIME-SB-02 | Remaining-time query with an already-expired deadline | Set a noncompleted sleep state's deadline to `INT64_MIN` and call only `time_async_sleep_remaining_ms`. Assert zero and completed state. Clear the event loop. | **MISSING.** The deadline and completion flag are public. This isolates remaining-time publication from the poll wrapper. |
| TIME-SB-03 | Async poll propagates a stopped-loop error | Initialize an event loop, set its public `stopping` field to `FT_TRUE` in the single-threaded fixture, and create a valid noncompleted sleep state with positive remaining time. Call `time_async_sleep_poll`; assert `FT_ERR_IO`, then clear the loop. | **MISSING.** `event_loop_run` returns a negative result when `event_loop_wait_impl` sees `stopping`, and `time_async_sleep_poll` maps any negative result to `FT_ERR_IO`. Current async tests do not assert this error-mapping branch. The state and event-loop fields allow deterministic setup without sleeping; ensure the state deadline remains in the future so polling reaches the loop. |
| TIME-SB-04 | Benchmark rejects NaN without changing accumulated statistics | Add a known finite sample, capture its snapshot, then add quiet NaN. Assert `FT_ERR_INVALID_ARGUMENT`, unchanged count/average/min/max/jitter, and stored error `FT_ERR_INVALID_ARGUMENT`. | **MISSING; already listed as TIME-OWN-28a.** Preserve this ID as a cross-reference, not a second registration. NaN reaches the unordered `!(duration_ms >= 0.0)` check before `isfinite`; the negative finite test does not cover it. |
| TIME-SB-05 | Benchmark rejects positive infinity without changing accumulated statistics | Add a known finite sample, capture its snapshot, then add positive infinity. Assert `FT_ERR_INVALID_ARGUMENT`, unchanged statistics/count, and stored error `FT_ERR_INVALID_ARGUMENT`. | **MISSING; already listed as TIME-OWN-28b.** Preserve this ID as a cross-reference, not a second registration. Positive infinity passes the nonnegative comparison and reaches the `isfinite` rejection branch. |
| TIME-SB-06 | Benchmark sample counter overflow preserves accumulator | Seed an initialized benchmark with `sample_count == numeric_limits<ft_size_t>::max()` and consistent finite statistics, then add finite zero. Assert `FT_ERR_OUT_OF_RANGE`, unchanged count/statistics, and stored error. | **MISSING; already listed as TIME-OWN-29.** Preserve this ID as a cross-reference, not a second registration. The public struct permits deterministic setup of the explicit overflow guard. |
| TIME-SB-07 | Benchmark null input rejection leaves output snapshot untouched | Fill a snapshot with distinct sentinel values, call `time_benchmark_snapshot(nullptr, &snapshot)`, and assert false plus all snapshot fields unchanged. | **MISSING.** The null benchmark guard returns before writes. The owners ledger notes null guards and false-snapshot output preservation, but has no standalone row for null benchmark with a valid output. Keep separate from null output, which cannot verify an output postcondition. |
| TIME-SB-08 | Benchmark null output rejection | Initialize a benchmark with one valid sample, call `time_benchmark_snapshot(&benchmark, nullptr)`, and assert false and unchanged benchmark count/statistics/error. | **MISSING.** Explicit second-pointer null branch; no assertion-bearing benchmark test calls snapshot with a null output. |
| TIME-SB-09a | Count getter with null benchmark | Require zero. | Dedicated null guard. |
| TIME-SB-09b | Average getter with null benchmark | Require zero. | Dedicated null guard. |
| TIME-SB-09c | Jitter getter with null benchmark | Require zero. | Dedicated null guard. |
| TIME-SB-09d | Minimum getter with null benchmark | Require zero. | Dedicated null guard. |
| TIME-SB-09e | Maximum getter with null benchmark | Require zero. | Dedicated null guard. |
| TIME-SB-09f | Error getter with null benchmark | Require `FT_ERR_INVALID_ARGUMENT`. | Dedicated null guard. |
| TIME-SB-09g | Error-message getter with null benchmark | Require the text from `ft_strerror(FT_ERR_INVALID_ARGUMENT)`. | Dedicated null guard. |
| TIME-SB-10 | Poll a noncompleted state with an already-expired deadline | Set deadline to `INT64_MIN`. Set an initialized loop to stopped so entering the loop would yield an error. Require success and completed state. | Isolates poll's early success branch with a state that begins incomplete. |
| TIME-SB-11 | Async initialization where delay plus clock exceeds `INT64_MAX` | Script monotonic milliseconds as 1, use `INT64_MAX` as delay, and assert saturated deadline and incomplete state. | Needs a module-scoped monotonic seam. |
| TIME-SB-12 | Async remaining time where deadline minus clock exceeds `INT64_MAX` | Script monotonic milliseconds as -2, use `INT64_MAX` as deadline, and assert saturated remaining time and incomplete state. | Needs a module-scoped monotonic seam. |
| TIME-SB-13 | Async poll dispatches a ready event with more than `INT32_MAX` milliseconds remaining | Script the clock at zero and the event-loop result as positive. Require exactly one call with `INT32_MAX`, `FT_ERR_TIMEOUT`, and incomplete state. | Needs clock and event-loop seams. Covers the clamped timeout and nonzero success from the loop. |
| TIME-SB-14 | Async poll runs the loop with no event and time remains | Script clock values 100 then 105, deadline 110, and one zero loop result. Require a 10 ms request, `FT_ERR_TIMEOUT`, and incomplete state. | Needs clock and event-loop seams. |
| TIME-SB-15 | Async poll runs the loop with no event and reaches its deadline | Script clock values 100 then 110, deadline 110, and one zero loop result. Require a 10 ms request, `FT_ERR_SUCCESS`, and completed state. | Needs clock and event-loop seams. |
| TIME-SB-16 | Add a finite benchmark sample through a null accumulator pointer | Require `FT_ERR_INVALID_ARGUMENT`. | Dedicated add-sample null guard. |
| TIME-SB-17 | Snapshot freshly initialized benchmark with no samples | Require success and all five fields zero. | Existing success snapshots have samples. |
| TIME-SB-18 | Query jitter after exactly one valid nonzero sample | Require zero. | Single sample does not enter variance division. |
| TIME-SB-19 | Query jitter with known nonzero variance after a rejected sample | Establish nonzero jitter with two valid samples, add a negative sample, then require the jitter getter's zero sentinel. | A valid snapshot may still expose statistics; this case targets the getter's error branch. |

## Ledger corrections and count boundary

- `time_owners.md` already owns TIME-OWN-25/26/27 (async null query/poll cases)
  and TIME-OWN-28a/28b/29 (benchmark NaN, infinity, and overflow). This sheet
  references but does not add those registrations to its count.
- **21 accepted ordinary registrations**. This includes five async outcomes (TIME-SB-11–15) with specified clock/loop seams. TIME-SB-01 remains separate as a provisional Windows regression pending confirmation of the sleep seam in the compatibility layer.
- Existing negative-sample reset is a suitable place to assert the cleared mean, squared deviation and extrema too. The reset case already counts as covered.
