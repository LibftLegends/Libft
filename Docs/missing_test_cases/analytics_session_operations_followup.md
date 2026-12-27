# Analytics session and instrumentation operations

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

Each row specifies one independently registered case. Use initialized sessions for ordinary operations and seeded outputs for rejected calls. Existing [Analytics tests](../../Test/Test/test_analytics.cpp) cover nested timing, valid frame and trace capture, clock regression, rolling windows, queue overflow policies, and runtime admission and shutdown. [Accounting tests](../../Test/Test/test_analytics_accounting.cpp) cover invalid percentile selection and zero-duration records. The checks below target different source paths in [analytics.cpp](../../Modules/Analytics/analytics.cpp).

| ID | Independent case and expected result |
|---|---|
| AN-SO-01 | Pass null to `analytics_default_session_config` and require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-02 | Seed every configuration field, including both paths, clock callback and context, with nondefaults. The configuration helper must overwrite them all with the named default values declared by the Analytics constructor and described by the README. |
| AN-SO-03 | Initialize with exactly FT_ANALYTICS_MAX_EXPORT_BUFFER_COUNT. Observe the actual eight-buffer allocation and verify successful teardown. This accepts the held AN-O1f candidate. |
| AN-SO-04 | Initialize with zero buffer count. Verify the allocation request uses FT_ANALYTICS_EXPORT_BUFFER_COUNT and leaves a usable session. |
| AN-SO-05 | Initialize with zero frame reserve and an otherwise ordinary configuration. With one spare buffer and no active worker, fill the active frame buffer to the default maximum and verify the next frame rotates that full buffer without loss. |
| AN-SO-06 | Initialize with zero trace reserve and a separate small frame reserve. Fill the active trace buffer to the default maximum and verify the next trace rotates it without loss. |
| AN-SO-07 | Initialize with zero trace cadence under a controlled clock, record a trace on an odd-numbered frame, and verify default every-frame trace capture. |
| AN-SO-08 | Initialize with zero frame export cadence and disabled slow-frame override, publish an odd-numbered frame, and verify default every-frame summary export. |
| AN-SO-09 | Supply an out-of-range output format with a valid private output path. Require FT_ERR_INVALID_ARGUMENT before opening the file, with ownership left in destroyed state. Current initialization accepts the value and writes data without the documented format's framing. |
| AN-SO-10 | Register a null name with a seeded output ID. Require FT_ERR_INVALID_ARGUMENT, preserved ID, and no consumed registration slot. |
| AN-SO-11 | Register a valid name with a null ID output. Require FT_ERR_INVALID_ARGUMENT and no consumed slot. |
| AN-SO-12 | Register a name whose ordinary string length equals its fixed name capacity. Require FT_ERR_INVALID_ARGUMENT, preserved ID and reuse of the slot by a short valid name. |
| AN-SO-13 | Register an overlong category with a valid name. Require FT_ERR_INVALID_ARGUMENT, preserved ID and reuse of the slot after a valid retry. |
| AN-SO-14 | Register a valid name with null category and verify the resulting ID resolves to the copied name. |
| AN-SO-15 | Record a single scope using a region ID outside the registered range. Require FT_ERR_INVALID_ARGUMENT and unchanged neighboring region counters. The existing invalid-batch case covers a different entry point. |
| AN-SO-16 | Pass a positive batch count and null region-ID array, with both time arrays valid. Require FT_ERR_INVALID_ARGUMENT with no added scopes. |
| AN-SO-17 | Pass a positive batch count and null inclusive-time array, with valid IDs and exclusive times. Require FT_ERR_INVALID_ARGUMENT with no added scopes. |
| AN-SO-18 | Pass a positive batch count and null exclusive-time array, with valid IDs and inclusive times. Require FT_ERR_INVALID_ARGUMENT with no added scopes. |
| AN-SO-19 | Pass zero count with all three batch arrays null. Require FT_ERR_SUCCESS and unchanged counters. |
| AN-SO-20 | Pass a count one above FT_ANALYTICS_MAX_THREAD_EVENTS with properly sized valid arrays. Require FT_ERR_INVALID_ARGUMENT and no recorded subset. |
| AN-SO-21 | Request statistics for an unregistered region with a seeded statistics result. Require FT_ERR_INVALID_ARGUMENT and preserved result. |
| AN-SO-22 | Request the name of an unregistered region with a seeded pointer result. Require FT_ERR_INVALID_ARGUMENT and preserved pointer. |
| AN-SO-23 | Request a supported percentile for an unregistered region with a seeded time result. Require FT_ERR_INVALID_ARGUMENT and preserved result. |
| AN-SO-24 | Query the latest frame before any publication. Require FT_ERR_EMPTY and a seeded frame left unchanged. |
| AN-SO-25 | Queue a completed buffer at a positive exact time through a manual clock, then set the clock slightly earlier. Require queue age zero and unchanged queued data. Existing coverage checks positive elapsed time. |
| AN-SO-26 | Set runtime sample rate to zero with an active session and the rate already set to one. Require FT_ERR_INVALID_ARGUMENT, then verify successive ordinary runtime scopes remain admitted during an active frame. Restore runtime registration and rate in fixture cleanup. |
| AN-SO-27 | Begin a runtime scope with region COUNT and a seeded token. Require FT_ERR_INVALID_ARGUMENT, reset inactive token and no admitted scope left behind. |
| AN-SO-28 | Pass null to `analytics_runtime_scope_end` and require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-29 | Pass null to `analytics_now_nanoseconds` and require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-30 | Call `analytics_end_frame` while a legitimate scope remains open. Require FT_ERR_INVALID_STATE, then close the scope, end the same frame and verify the scope is accounted once. |
| AN-SO-31 | Call `analytics_end_thread_frame` while a legitimate scope remains open. Require FT_ERR_INVALID_STATE, then close the scope, end the same worker frame and verify the scope is accounted once. |
| AN-SO-32 | Call `analytics_begin_flow` with flow ID zero, a valid region and initialized session. Require FT_ERR_INVALID_ARGUMENT and unchanged token. |
| AN-SO-33 | Call `analytics_begin_flow` with a positive flow ID and unregistered region. Require FT_ERR_INVALID_ARGUMENT and unchanged token. |
| AN-SO-34 | Configure one export buffer and no worker. Publish one frame to a capture callback, flush, and verify exactly one delivery and capacity available for the next frame. The accepted configuration currently leaves no spare slot to rotate into and reports successful flush without delivering the frame. |
| AN-SO-35 | Configure one export buffer and a private JSONL file with the worker running. Publish one frame, destroy the session, and verify the completed file contains the frame. This checks worker shutdown's final drain rather than an explicit flush. |
| AN-SO-36 | Fill one initialized session until it has enough space for a proper prefix of the runtime regions but fewer slots than COUNT. Failed runtime registration must leave the ordinary region namespace unchanged, verified by allocating the next ID in the same session. Current registration consumes the prefix one region at a time. |
| AN-SO-37 | Failing runtime registration for insufficient region capacity must leave admission closed. After failure, install an adequate initialized session without shutting down the failed registration first and verify an admitted runtime scope on the replacement session. |
| AN-SO-38 | Call `get_region_statistics` with a registered region and null result. Require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-39 | Call `get_region_name` with a registered region and null result. Require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-40 | Call `get_region_percentile` with a populated region, a supported percentile and null result. Require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-41 | Call `get_latest_frame` with a published frame and null result. Require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-42 | Call `analytics_runtime_register_regions` with null while the global runtime gate is shut and require FT_ERR_INVALID_ARGUMENT. |
| AN-SO-43 | Pass a valid runtime region and null token to `analytics_runtime_scope_begin` during an initialized and registered session's active frame. Require FT_ERR_INVALID_ARGUMENT and successful runtime shutdown afterward. |
| AN-SO-44 | Use a runtime sample rate of two and an active frame with otherwise valid instrumented regions. Two consecutive attempts must admit one scope regardless of the initial thread-local sample-counter parity. End any admitted token and restore default rate on exit. |
| AN-SO-45 | Begin the same initialized session's frame twice on one thread. Use a manual clock and distinct frame IDs. The second call must return FT_ERR_INVALID_STATE and ending the original frame must publish its original ID and duration. |
| AN-SO-46 | Fill exactly FT_ANALYTICS_MAX_SCOPE_DEPTH with valid nested scopes. The next begin must return FT_ERR_INVALID_STATE and permit all previously admitted scopes to close in LIFO order. |
| AN-SO-47 | With a frame active and no admitted scope, call `analytics_end_scope_at` at a valid ordinary timestamp. Require FT_ERR_INVALID_STATE and verify the frame remains closable. |
| AN-SO-48 | Fill all thread-local frame slots with distinct initialized sessions. Require FT_ERR_FULL on a further distinct session, and success for that session after a previously admitted frame ends. Use a dedicated test thread and close all admitted frames. |

For AN-SO-34 and AN-SO-35, one configured buffer is already accepted by the public initializer, so the regression preserves working output with that setting. For AN-SO-36, the expected rollback preserves the caller-owned region registry when runtime installation fails. The paired AN-SO-37 independently verifies the gate and session publication behavior.

**Count.** 48 ordinary cases. AN-SO-09 and AN-SO-34 through AN-SO-36 require source corrections. Native execution is pending.
