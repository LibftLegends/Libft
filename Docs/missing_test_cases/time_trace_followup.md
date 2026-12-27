# Time trace follow-up audit

All [13 accepted trace cases](time_trace_batch.md) passed on Windows and Linux. The audit below describes the earlier baseline.

Static audit of [time_trace.cpp](../../Modules/Time/time_trace.cpp) against the current assertion-bearing [`test_time_trace.cpp`](../../Test/Test/test_time_trace.cpp), the Time API README, and existing Time missing-test ledgers. Every proposed row is one independent `FT_TEST`. No source or tests were changed or run.

## Existing evidence and boundaries

The three current bodies establish a successful duration and instant event session, rejection of `end_session` while an event remains open followed by successful close, and JSON escaping across successive events. They do not directly assert inactive-session calls, file-open failure recovery, duplicate-session handling, or allocation rollback. The source currently maps null event strings to empty JSON fields, but the README does not define whether null event fields are a supported API input; that contract is held out of the accepted count.

The implementation owns one process-global `FILE*`, active flag, first-event flag, event stack, and reusable serialization string. Session begin opens with `fopen("w")`, writes and flushes the header, then commits active state; failures opening/writing/flushing the header are separate branches. Event serialization catches `std::bad_alloc` before writing. `end_event` pops its frame before serialization, so a serialization allocation failure consumes that event. A successful event is flushed. Session close writes the footer then closes the stream. There is no time-trace-specific stdio hook or public access to the stream.

## Verified standalone cases

| ID | Independent input / transition | Required observation | Evidence / seam |
|---|---|---|---|
| TTR-01 | `time_trace_begin_session(nullptr)` while inactive | False; a later valid begin/end succeeds. | Null path guard. Keep retry and cleanup in the same `FT_TEST`; assert only after restoring global session state. |
| TTR-02 | Begin at a path under a nonexistent parent directory | False; a subsequent valid session succeeds. | Deterministic Windows `fopen` failure without permissions or device assumptions; the test addresses open failure recovery only. The inactive event entrypoints are handled by TTR-05–07. |
| TTR-03 | Start session at path A, attempt another begin at path B, then emit one instant event and end | Second begin false; original session remains usable and produces a complete event document at A; B is not created. | Active-session guard precedes any replacement/open; distinct from ordinary duplicate lifecycle rejection. |
| TTR-04 | Call `time_trace_end_session()` while inactive | False; later valid begin/end succeeds. | Dedicated end-session inactive branch, outside TTR-02's recovery sequence. |
| TTR-05 | Call `time_trace_begin_event("x", "y")` while inactive | False; later session can be opened and closed. | Dedicated begin-event inactive branch. |
| TTR-06 | Call `time_trace_end_event()` while inactive | False; later session can be opened and closed. | Dedicated end-event inactive branch. |
| TTR-07 | Call `time_trace_instant_event("x", "y")` while inactive | False; later session can be opened and closed. | Dedicated instant-event inactive branch. |
| TTR-08 | In an active empty session, call `time_trace_end_event()` | False; then `end_session()` succeeds and output has an empty `traceEvents` array. | Empty-stack branch distinct from inactive end-event. |
| TTR-09 | In an active session, begin event with a name long enough to require a `std::string` heap allocation; confirm the target allocation in the controller record and fail it | `begin_event` false; after ending the CMA controller, end-session succeeds and serialized array is empty. | `frame.name = name` is the first heap-backed string allocation for this fixture; target with the existing `test_cma_failure_controller` fail-next allocate operation. Verify one allocation attempt before controller cleanup. |
| TTR-10 | Same as TTR-09, but use short name and category long enough to require a `std::string` heap allocation | `begin_event` false; empty trace and successful close. | Isolates `frame.category = category`; the short name is confirmed allocation-free by the controller attempt count. |
| TTR-11 | Active session; short name/category that fit without heap allocation; fail next CMA-backed allocation during first `g_trace_stack.push_back` | `begin_event` false; stack remains empty, end-session succeeds, output array empty. | With allocation-free name and category inputs, frame construction is allocation-free and the vector's first insertion is the intended allocation. Use controller fail-next and confirm the single attempted allocation. |
| TTR-12 | Active session; instant event with long name; fail next CMA-backed allocation during serialization | Instant call false and writes no partial event; end the controller, retry successfully, close, and assert exactly one occurrence of the event name in output. | Event line construction allocates in `g_trace_line`; raw `fwrite` occurs only after the serialization try block completes. Test verifies retry and no partial output. |
| TTR-13 | Active session; begin a duration event with short strings; fail next allocation while `end_event` serializes | `end_event` false; after controller cleanup, `end_session()` succeeds and output array is empty; a second `end_event()` returns false. | Event frame vector capacity is already established by begin; short frame strings are moved out. `end_event` pops before `time_trace_write_event`, so failure consumes the event. This records current output ownership explicitly. |

For TTR-09–13, use the existing `test_cma_failure_controller` fixture in `test_cma_failure_injection.hpp`. Start it before arming fail-next, do no fixture/controller allocation between arming and the target call, capture the result and attempt count, then end the controller before file reads or assertions. Do not leave an armed global allocation failure active during stream cleanup, file reading, or assertion diagnostics. Give each case its own path and close/remove files after capture. On failure paths, check the exact output document after the session is closed; do not infer JSON validity from a false result alone.

## Held stdio failures and non-contracts

The following require a scoped stdio seam. Each ID identifies one operation to fail. Record calls so cleanup can be verified without using devices, permissions or disk exhaustion.

| Held ID | Injection point | Assertions to verify |
|---|---|---|
| TTR-H01 | Header write after successful open | Begin fails, closes the stream once and permits a fresh session. |
| TTR-H02 | Header flush after successful write | Begin fails, closes the stream once and permits a fresh session. |
| TTR-H03 | Event write after successful begin | Emit returns false. Use a zero-byte scripted write to check that the next valid first event retains its delimiter state. |
| TTR-H04 | Event flush after a complete write | Emit returns false. Inspect publication state and settle the retry contract because the bytes can already be in the stream. |
| TTR-H05 | Footer write on end | End fails, closes the stream once and permits a fresh session. |
| TTR-H06 | Close after a successful footer write | End fails and clears active state. The fake close should release its stream while reporting failure. |

The open-failure case TTR-02 is directly testable using a missing parent directory and does not stand in for later stdio failures. No errno assertion is proposed: the current functions only cast error constants to void in several paths and do not publish a consistent queryable error result. Do not assert cross-thread behavior or concurrent session calls: globals have no synchronization contract.

## Count

**13 proposed missing registrations** (TTR-01–13), each one test case. **6 stdio failure branches held** for lack of a safe seam; they are not included in the count. The current successful writes, escaping, and unbalanced-close behavior remain covered by the three existing tests.





