# Time Timer/FPS follow-up audit

**Time update.** All [228 original Time cases](time_parser_batch.md) are resolved. All 364 Time tests passed on Windows and Linux, including the strengthened FLC-14 self-copy and self-move checks. Earlier findings below describe the audit baseline.

Static follow-up to [`time_timer_fps_lifecycle.md`](time_timer_fps_lifecycle.md) and [`time_owners.md`](time_owners.md), checked against the current Timer/FPS headers, implementations, and assertion-bearing `FT_TEST` bodies. No source, tests, or builds were changed or run.

## Verified outstanding registrations

The lifecycle sheet's **23** unique cases remain valid against the current bodies: FGU-01–05 and FLC-01–13, FLC-15–17. FLC-14 is strengthen-existing. This includes direct successful `initialize(std::move(source))` calls for each type; current direct calls only demonstrate uninitialized-source aborts.

The owner sheet's **10** uncovered registrations remain distinct from those 23: TIME-OWN-30–33, 35–36, and 41–44. In particular, its deterministic payload copy/self operations, thread-safe destructor ownership, default FPS destructor, and the two separate mutex allocation failure layers are not established by the current FT_TEST bodies.

Together these references identify **33 distinct missing registrations**. This document does not restate their full test recipes, to keep the prior ledgers authoritative and avoid duplicate case entries.

## Ledger correction

`time_owners.md` line 17 says FPS “destroyed-source transitions” are covered, but the inspected bodies do not call either `time_fps::initialize(source)` or `time_fps::move(source)` with a DESTROYED source. The only destroyed-state source transition body is for `time_timer`. The FPS cases remain FLC-10a/10b and FLC-12a/12b: copy or move from a destroyed FPS source to a fresh or initialized destination. The FPS self-copy and self-move evidence in `test_time_fps_destroy_is_idempotent_and_allows_reinitialization` uses the empty initialized value, as FLC-14 already records.

## Deterministic time coverage boundary

Current timer completion/restart tests use `time_sleep_ms` and elapsed-time thresholds. The implementation uses `steady_clock` directly and exposes `_start_time` and `_duration_ms` only in test builds; there is no clock injection seam in these files. If adding deterministic timer boundary coverage, set a controlled old `_start_time` and explicit non-running/running fields before calling `update`, `add_time`, or `remove_time`, then assert the result and resulting `_running`/duration state. Avoid assertions on elapsed durations from a live clock. No extra FPS sleep-duration test is recommended: `sleep_to_next_frame` has no injectable clock or sleeper, and asserting wall-time thresholds would be nondeterministic. Existing timer sleep tests are not grounds for adding timing-threshold variants.
