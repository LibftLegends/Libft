# Analytics lifecycle argument follow-up

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

Static reconciliation of the Analytics class and public APIs against every
registered Analytics test body and `Docs/missing_test_cases/analytics.md`.
This slice is limited to lifecycle-class arguments, owner transitions and
thread-safety evidence. No source, tests, builds, or shared rollups were
changed or run.

## Exporter lifecycle-class argument cases

`analytics_session` is passed as a `const analytics_session &` argument to
`analytics_export_frame_json`, `analytics_export_trace_json`, and
`analytics_export_frame_csv`. Under the clarified lifecycle argument contract,
an ordinary class argument in UNINITIALISED or DESTROYED state must abort even
when valid empty input would skip the nested region lookup. Each row is one
independent state/method case. Use the existing `test_expect_sigabrt_signal`
death-test helper in a child, with an initialized output string and otherwise
valid empty input. No errno or return status is observable on the expected
SIGABRT path.

| ID | Exact fixture and call | Expected result and current source behavior |
| --- | --- | --- |
| AN-LA-EFJ-U | Fresh default-constructed `analytics_session`; initialized `ft_string` output containing `preserved`; zeroed `analytics_frame_statistics` (`breakdown_count == 0`). In the child call `analytics_export_frame_json(session, frame, &output)`. | Expect SIGABRT for the UNINITIALISED session argument. Current code skips `get_region_name` because the breakdown is empty, serializes an empty frame, and returns success. This is a source/contract mismatch. |
| AN-LA-EFJ-D | Initialize then destroy the session; keep initialized sentinel output and zeroed frame. Call the same JSON exporter in the child. | Expect SIGABRT for the DESTROYED session argument. Current code also skips session lookup and returns success. |
| AN-LA-ETJ-U | Fresh default-constructed session; initialized sentinel output; call `analytics_export_trace_json(session, nullptr, 0U, &output)` in the child. | A null event pointer with zero count is valid empty input. Expect SIGABRT for the UNINITIALISED session argument. Current code emits `[]` and returns success. |
| AN-LA-ETJ-D | Initialize then destroy the session; initialized sentinel output; call `analytics_export_trace_json(session, nullptr, 0U, &output)` in the child. | Expect SIGABRT for the DESTROYED session argument. Current code emits `[]` and returns success. |
| AN-LA-EFC-U | Fresh default-constructed session; initialized sentinel output; zeroed frame with `breakdown_count == 0`. Call `analytics_export_frame_csv(session, frame, &output)` in the child. | Expect SIGABRT for the UNINITIALISED session argument. Current code skips region lookup, writes the CSV header, and returns success. |
| AN-LA-EFC-D | Initialize then destroy the session; initialized sentinel output and zeroed frame. Call the same CSV exporter in the child. | Expect SIGABRT for the DESTROYED session argument. Current code also skips region lookup and returns success. |

Keep the output string initialized in all six fixtures. `ft_string *output` is
the serializer destination, and `analytics_commit_output` explicitly rejects
an uninitialized destination; no output-initializing exception makes it safe
to pass an uninitialized output here. This slice does not add output-state
cross-products. A nonempty frame/event currently reaches
`analytics_session::get_region_name` and returns `FT_ERR_INVALID_ARGUMENT`
for either invalid session state, but that status is also a discrepancy under
the clarified contract; the empty fixtures isolate the bypass that otherwise
returns ordinary success.

The three existing exporter test bodies—
`test_analytics_exporters_are_transactional_and_valid` and
`test_analytics_exporters_preserve_full_width_unsigned_values`—use an
initialized session. Their malformed-region cases check transactional output
preservation, not lifecycle state. Neither Analytics test file contains a
death assertion for an exporter receiving an UNINITIALISED or DESTROYED
session. The registered Analytics inventory is 38 tests total: 36 in
`test_analytics.cpp` and 2 in `test_analytics_accounting.cpp`.

## Owner transitions and thread-safety reconciliation

There is no Analytics `initialize(const analytics_session &)`, move helper,
copy/move assignment, or class-to-class ownership transfer API. The copy and
move constructors and assignments are deleted. Configuration and scope/flow
tokens are plain structs; `analytics_flow_token` holds a non-owning raw session
pointer, so a token must not outlive the session object. The existing
`test_analytics_cross_thread_flow_exports_trace_event` covers a token begun
and ended while its session remains initialized. A post-destroy token call is
not counted here because no contract promises token invalidation or reuse
semantics across session generations; a dangling pointer after the session
object itself ends is not a safe fixture.

`analytics_session` embeds `std::mutex`, atomics, exporter synchronization,
and an optional worker thread; it has no `enable_thread_safety`,
`disable_thread_safety`, or `is_thread_safe` helpers. Therefore no separate
thread-safety-helper lifecycle rows apply. Existing registered evidence
includes:

- `test_analytics_concurrent_producers_and_exporter_drain`: two producer
  threads publish while the persistent exporter drains, then destroy joins
  and flushes before the session leaves scope.
- `test_analytics_manual_flush_waits_for_worker_buffer_ownership`: a blocked
  exporter callback, nested flush, concurrent manual flush, queue-full result,
  and complete shutdown are checked.
- `test_analytics_runtime_shutdown_waits_for_active_scope`: runtime shutdown
  closes admission and waits for an active worker scope before the session is
  destroyed.
- `test_analytics_runtime_gate_closes_scope_admission` and
  `test_analytics_runtime_burst_preserves_enclosing_application_scope` cover
  post-shutdown admission and runtime/application scope coexistence.

The existing `analytics.md` already lists missing AN-L5u/AN-L5a destroy
no-op cases, AN-L6 successful destroy/reinitialize, and AN-L7b
runtime-register-after-shutdown. This follow-up adds no duplicate transition
rows. It confirms the existing owner evidence in
`test_analytics_initialize_allocation_failure_leaves_destroyed_state`
exercises failed-initialize cleanup and retry only; it does not replace AN-L6.

## Count

This follow-up adds **6 incremental MISSING cases**: three exporter methods in
UNINITIALISED state and the same three in DESTROYED state. Added to the **11
MISSING cases** already counted in `analytics.md`, the Analytics ledger now
describes **17 MISSING cases**. The existing **3 PROVISIONAL** cases remain
unchanged. Owner-transition and thread-safety evidence adds zero cases in this
slice because the relevant transitions are already listed in `analytics.md`
or covered by current registrations.
