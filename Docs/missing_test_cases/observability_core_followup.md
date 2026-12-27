# Observability counter, context and trace hook cases

**All cases on this page passed.** See the [Observability results](observability_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

The [core implementation](../../Modules/Observability/observability.cpp) and [public contract](../../Modules/Observability/observability.hpp) establish these outcomes. The [error context](../../Test/Test/test_observability_error_context.cpp) and [file trace](../../Test/Test/test_observability_file_counters.cpp) bodies already assert basic set/clear and callback delivery. Other existing counter bodies assert their modules' valid counts. The two existing accepted cases OBS-01 and OBS-L6 remain in [the initial ledger](observability.md).

For trace replacement and clearing, keep function pointers and fixture storage alive until the original emitter joins. Use explicit barrier or condition-variable events for callback entry and setter completion, without sleeps as the assertion. The documented behavior permits an in-flight call to finish after a hook is removed. Counter totals should be asserted after joining producers, consistent with the separate atomic field contract. Seed and restore global state while the fixture owns it exclusively.

| ID | Independent case | Exact outcome |
|---|---|---|
| OBS-OC-01 | Clear null error context | Call the void reset with a null pointer. Confirm ordinary return and no callback. |
| OBS-OC-02 | Null optional error resource | Fill an error context with valid module/operation and detail but a null resource. Require success, exact borrowed detail pointer and null resource. |
| OBS-OC-03 | Null optional error detail | Fill an error context with valid module/operation and resource but a null detail. Require success, exact borrowed resource pointer and null detail. |
| OBS-OC-04 | Empty optional error resource | Supply a valid empty C string as resource and a valid detail. Require success and retained non-null empty resource pointer. |
| OBS-OC-05 | Empty optional error detail | Supply a valid empty C string as detail and a valid resource. Require success and retained non-null empty detail pointer. |
| OBS-OC-06 | Invalid error module leaves existing fields unchanged | Seed a context with successfully initialized ordinary fields, then pass a null module. Require the exact invalid-argument status and bytewise-equivalent field values. |
| OBS-OT-01 | Null trace event | Install a callback and emit with null event. Require FT_ERR_INVALID_ARGUMENT and no callback. |
| OBS-OT-02 | Emit before any hook is installed | Clear the hook and emit a fully formed ordinary event. Require FT_ERR_SUCCESS without delivery. |
| OBS-OT-03 | Clear an installed hook | Install a counting callback, deliver one ordinary event, clear and emit again. Require the callback count remains one. |
| OBS-OT-04 | Set the hook to null | Install a callback, replace it through the public setter using null, and verify a valid emit succeeds with zero callback invocations. |
| OBS-OT-05 | Replace a hook while a previous callback is in flight | Use a blocked old callback and a separately coordinated replacement. Verify replacement returns before the old callback is released, a later event reaches only the new callback, and the original call finishes normally. |
| OBS-OT-06 | Clear a hook while a previous callback is in flight | Use a blocked old callback, clear it from another thread and signal completion before releasing the callback. Require a later event does not invoke it and the original call can finish. |
| OBS-OT-07 | Callback clears its own registration | Let one callback clear the hook, then return. Require ordinary completion and a later emit produces no callback. |
| OBS-OT-08 | Optional null event resource | Emit a valid event with null resource. Assert the callback sees that exact event and null field. |
| OBS-OT-09 | Optional empty event resource | Emit a valid event with a non-null empty resource string. Verify the callback observes the same non-null pointer. |
| OBS-CT-01 | Unknown module record request | Use the representable enum value zero. Require FT_ERR_INVALID_ARGUMENT and unchanged real module counters. |
| OBS-CT-02 | Unknown module query request | Use the representable enum value zero and a seeded output. Require FT_ERR_INVALID_ARGUMENT and all output fields unchanged. |
| OBS-CT-03 | Unknown module reset request | Seed one valid module with activity and reset the representable unknown module zero. Require FT_ERR_INVALID_ARGUMENT and unchanged real module counters. |
| OBS-CT-04 | Failure records partial read and write counts | Record an operation with FT_FALSE and nonzero read and write bytes. Query after completion and assert one failure plus both byte totals. |
| OBS-CT-05 | Concurrent increments settle at exact totals | Use two finite workers on one module with distinct bounded increments. Join both before reading and assert exact operations, success/failure and byte totals. A concurrent sample is not promised to be a transaction. |

**Count.** 20 additional cases, including five trace hook lifecycle cases (OBS-OT-03 through OBS-OT-07). The other 15 cases are ordinary. These resolve historical held MISSING parents OBS-L7 and OBS-O2 into specific rows. The net increase from this slice is 18.
