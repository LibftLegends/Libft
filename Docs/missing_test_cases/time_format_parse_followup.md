# Time parsing and display follow-up

**Time update.** All [228 original Time cases](time_parser_batch.md) are resolved. All 364 Time tests passed on Windows and Linux, including the strengthened FLC-14 self-copy and self-move checks. Earlier findings below describe the audit baseline.

Static review of public Time parsing, formatting, relative display, and interval APIs against their current implementations and assertion-bearing `FT_TEST` bodies. Read alongside [`time_owners.md`](time_owners.md) and [`time_formatter_allocation.md`](time_formatter_allocation.md); this sheet adds only standalone deterministic cases not already listed there. No source or tests were changed or run.

## Existing body evidence

`test_time_parse.cpp` covers pre-epoch rejection, lowercase `z` for ISO-8601, complete timestamp fields and output preservation on malformed strings, UTC conversion failure preservation, and one UTC custom parse. `test_time_parse_offsets.cpp` covers equivalent positive and negative ISO offsets plus out-of-range hours/minutes. `test_time_rfc3339_duration.cpp` covers RFC3339 UTC/offset equivalence, timezone `Z` and `+05:30`, fractional and negative durations, unsupported year units and empty `PT`, successful formatting round-trip, zero/negative duration display, and the `INT64_MIN` formatter result. `test_time_interval.cpp` covers endpoint formatting/parsing, both duration placements, subsecond duration rejection, and a long left component. Relative display has future, past, zero, and `INT64_MAX` cases.

The `time_format_rfc3339` and `time_format_duration` allocation failures remain owned exclusively by TIME-FMT-01/02. Timer, active-clock, owner, and allocation candidates already in `time_owners.md` are excluded here.

## Standalone deterministic candidates

Each ID below is one independently runnable input/transition. For multi-call cases, reset output sentinels before each input and capture each result separately.

| ID | API / single input | Proposed assertions | Evidence and overlap decision |
|---|---|---|---|
| TIME-PRF-01 | `time_parse_timezone_offset("+0530", &offset)` | False; sentinel unchanged. | Exact-shape guard; no standalone malformed body. MISSING. |
| TIME-PRF-02 | `time_parse_timezone_offset("+05", &offset)` | False; sentinel unchanged. | Exact-shape guard; no standalone malformed body. MISSING. |
| TIME-PRF-03 | `time_parse_timezone_offset("+05:3x", &offset)` | False; sentinel unchanged. | Digit guard; no standalone malformed body. MISSING. |
| TIME-PRF-04 | `time_parse_timezone_offset("+05:30tail", &offset)` | False; sentinel unchanged. | Trailing-character guard; no standalone malformed body. MISSING. |
| TIME-PRF-05 | `time_parse_timezone_offset("+24:00", &offset)` | False; sentinel unchanged. | Hour range guard; timestamp offset tests do not directly call this entrypoint. MISSING. |
| TIME-PRF-06 | `time_parse_timezone_offset("+05:60", &offset)` | False; sentinel unchanged. | Minute range guard; timestamp offset tests do not directly call this entrypoint. MISSING. |
| TIME-PRF-07 | `time_parse_timezone_offset(nullptr, &offset)` | False; sentinel unchanged. | Null-text guard; no matching body. MISSING. |
| TIME-PRF-08 | `time_parse_timezone_offset("Z", nullptr)` | False. | Null-output guard; no matching body. MISSING. |
| TIME-PRF-09 | `time_parse_duration("-P106751991167DT7H12M55.808S", &duration)` | True; milliseconds equals `INT64_MIN`. | Formatter outputs this exact minimum, but parser magnitude/sign conversion is not exercised. MISSING. |
| TIME-PRF-10 | `time_parse_duration("P106751991167DT7H12M55.808S", &duration)` | False; duration fields remain at sentinels. | Magnitude is `INT64_MAX+1`, rejected for positive sign before commit. MISSING. |
| TIME-PRF-11 | `time_parse_duration("-P106751991167DT7H12M55.809S", &duration)` | False; duration fields remain at sentinels. | Magnitude is `INT64_MAX+2`, rejected for negative sign before commit. MISSING. |
| TIME-PRF-12 | `time_parse_duration("PT1H1H", &duration)` | False; output fields unchanged. | Duplicate-hour designator guard; current invalid tests do not cover it. MISSING. |
| TIME-PRF-13 | `time_parse_duration("PT1.5M", &duration)` | False; output fields unchanged. | Fraction allowed only with seconds; explicit guard. MISSING. |
| TIME-PRF-14 | `time_parse_duration("PT1.S", &duration)` | False; output fields unchanged. | Confirmed: after `.`, `time_parse_duration_read_fraction` requires at least one digit and returns false. MISSING. |
| TIME-PRF-15 | `time_parse_duration("P1WT1H", &duration)` | False; output fields unchanged. | Confirmed: `T` rejects when `saw_weeks` is already true. MISSING. |
| TIME-PRF-16 | `time_parse_interval(nullptr, &start, &end, &duration)` | False; all outputs unchanged. | Null-text guard; no interval null body. MISSING. |
| TIME-PRF-17 | `time_parse_interval("1970-01-01T00:00:00Z/1970-01-01T01:00:00Z", nullptr, &end, &duration)` | False; `end` and duration unchanged. | Null-start guard; no matching body. MISSING. |
| TIME-PRF-18 | `time_parse_interval("1970-01-01T00:00:00Z/1970-01-01T01:00:00Z", &start, nullptr, &duration)` | False; `start` and duration unchanged. | Null-end guard; no matching body. MISSING. |
| TIME-PRF-19 | `time_parse_interval("1970-01-01T00:00:00Z", &start, &end, &duration)` | False; all outputs unchanged. | Missing-separator guard. MISSING. |
| TIME-PRF-20 | `time_parse_interval("/1970-01-01T00:00:00Z", &start, &end, &duration)` | False; all outputs unchanged. | Empty-left-component guard. MISSING. |
| TIME-PRF-21 | `time_parse_interval("1970-01-01T00:00:00Z/", &start, &end, &duration)` | False; all outputs unchanged. | Empty-right-component guard. MISSING. |
| TIME-PRF-22 | `time_parse_interval("PT1H/PT2H", &start, &end, &duration)` | False; all outputs unchanged. | Both-duration guard. MISSING. |
| TIME-PRF-23 | `ft_time_format(nullptr, 1U)` | Null return. | Null-buffer guard precedes clock read and writes; no body. MISSING. |
| TIME-PRF-24 | `ft_time_format(buffer, 0U)` | Null return; supplied sentinel bytes unchanged. | Zero-size guard precedes clock read and writes; no body. MISSING. |
| TIME-PRF-25 | `time_parse_interval("PT0000000000000000000000000000000000000000" "00000000000000000000000000000000000000000000000000000000000000000002H/1970-01-01T02:00:00Z", &start, &end, &duration)` with the first CMA allocation forced to fail | Seed all outputs. Begin `test_cma_failure_controller`, configure `test_cma_failure_controller_fail_next(..., TEST_CMA_FAILURE_ALLOCATE)`, call the parser, record result/attempts/slots/output sentinels, end controller, then assert false, exactly one allocation attempt, zero live slots before cleanup, and unchanged outputs. | The duration text has more than 63 characters before `/`, selecting the heap-backed left copy. Confirmed source route: `long_left_buffer.reset(new (std::nothrow) char[left_text_length + 1U])`; the global nothrow `operator new[]` calls `cma_malloc`, so the existing CMA failure-controller `ALLOCATE` operation is the appropriate deterministic seam. No other parser branch before this allocation allocates. The existing long-left success body does not test allocation failure. MISSING. |

## Count and exclusions

Proposed new standalone registrations: **25** (TIME-PRF-01–25). The former grouped cases have been split into one exact input per ID. The dangling-decimal candidate is verified against the fraction reader and the week-plus-time candidate against the `saw_weeks` transition. TIME-PRF-25 replaces the earlier assumption that no deterministic interval allocation seam exists: array nothrow-new is CMA-backed and controllable through the existing allocation-failure controller. No current-clock success assertion or timing-sensitive test is proposed.
