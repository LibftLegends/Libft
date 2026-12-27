# Logger async worker, metrics, and remote health follow-up

[Logger workers draft registrations](logger_worker_drafts.md) are awaiting compilation and execution. The original audit follows.

This is an incremental body audit of asynchronous queue metrics and remote health worker behavior. It complements [`logger.md`](logger.md), whose accepted slice remains focused on `ft_logger` lifecycle and file write failure. No source or test files were changed, and no builds or tests were run. The nine logger-prefixed test files currently contain 87 `FT_TEST` registrations; this file records only additional cases found in this bounded scope.

## Status and counting

- **COVERED** rows name a body whose assertions verify the stated outcome.
- **MISSING** rows have a deterministic fixture and one independently runnable assertion target.
- **PROVISIONAL** rows require a contract decision or unproven failure seam and are excluded from counts.

All network behavior below uses an in-process `s_network_sink::send_function` fixture. It does not open a socket or contact a remote host. The scheduled-probe fixture likewise counts calls to its fake send function. No live target or exploit behavior is involved.

## Existing body evidence

| Existing `FT_TEST` | Verified assertions and coverage boundary |
|---|---|
| `test_logger_async_backpressure_metrics` (`test_logger_control.cpp`) | With async worker disabled and queue limit 2, enqueues four messages, checks pending is exactly 2, dropped is at least 2, and peak is at least pending. Covers enqueue-time backpressure; does not cover lowering the limit after messages are queued or resetting metrics with a nonempty queue. |
| `test_logger_async_worker_delivers_separate_bursts_before_shutdown` (`test_logger_async_logging.cpp`) | Delivers two distinct bursts of 48; checks exact delivery count, zero pending after each burst, nonzero peak, zero dropped, and pending never exceeds peak while polling. |
| `test_logger_worker_can_request_stop_and_be_restarted` (`test_logger_async_logging.cpp`) | The first async sink callback disables its own worker; an external stop/start then delivers a second message, and the final count is 2. Covers callback-requested async stop and restart. |
| `test_logger_async_metrics_lock_blocks_until_release` (`test_logger_control.cpp`) | Holds the metrics mutex, calls `ft_log_get_async_metrics(&metrics)` from a second thread, and checks success after release and at least 40 ms blocked. Covers metrics lock serialization, not counter reset/queue trimming. |
| `test_logger_remote_health_wakes_when_interval_changes` (`test_logger_network.cpp`) | Registers a fake send callback, starts the health worker at interval 3600, observes the immediate first probe, changes interval to 1, observes a second probe within three seconds, then stops. Covers initial probe and rescheduling an idle worker after interval change. |
| `test_logger_remote_health_serializes_concurrent_worker_controls` (`test_logger_network.cpp`) | Two threads each perform eight enable/disable pairs; joins both and issues a final disable. Covers concurrent controller serialization, without asserting an in-flight probe drain. |
| `test_logger_remote_health_probe_records_success` (`test_logger_network.cpp`) | A successful fake send yields `ft_logger::probe_remote_health() == FT_ERR_SUCCESS`; readback checks one reachable entry, `last_error == FT_ERR_SUCCESS`, matching host/port/transport, and nonzero `last_check`. After removal, status readback reports zero entries. |
| `test_logger_remote_health_probe_records_failure` (`test_logger_network.cpp`) | A fake send returning `-1` on call 1 makes the class probe return and store `FT_ERR_SOCKET_SEND_FAILED`; the global API returns `-1`, with one unreachable record and matching host/port/transport and nonzero check time. |
| `test_logger_remote_health_probe_handles_removed_sink` (`test_logger_network.cpp`) | Fake send removes its own sink. Global probe returns `-1`; readback has zero entries; a subsequent empty probe returns 0. |
| `test_logger_remote_health_probe_keeps_other_sinks_intact` (`test_logger_network.cpp`) | First fake sink removes itself during probe while a second succeeds. The call returns `-1`, but status readback retains exactly the healthy sink, its address metadata, reachable state, and success error. A subsequent probe returns 0. |
| `test_logger_remote_health_restarts_for_reused_registration_address` (`test_logger_network.cpp`) | Removing and re-adding the same sink object creates fresh health state: new record is unreachable, `last_check == 0`, and `last_error == FT_ERR_INVALID_STATE`. |
| `test_logger_remote_health_enable_toggle` / `test_logger_remote_health_interval_updates` (`test_logger_network.cpp`) | Exercise repeated enable/disable and interval setter calls, but assert no result; these bodies do not independently establish scheduled probe behavior. |
| `test_logger_remote_health_get_requires_capacity` (`test_logger_network.cpp`) | After two fake successful probes, a one-entry output buffer returns `FT_ERR_INTERNAL` from the global wrapper and sets required `status_count >= 2`, while preserving the provided first output entry. A null output pointer with capacity zero succeeds and reports exactly two. |

The logger checklist's existing configuration test also checks `ft_logger::get_async_metrics(ft_nullptr)` and `ft_logger::get_remote_health(ft_nullptr, 0, ft_nullptr)` return `FT_ERR_INVALID_ARGUMENT`. It does not establish direct C API null-argument behavior.

## Incremental MISSING rows

Each row is one test registration. Exact direct API return codes below follow the current implementation; void setters have no return code to assert.

| ID | Target and exact fixture | Assertion / expected result | Evidence and count treatment |
|---|---|---|---|
| LOG-W01 | `ft_log_set_async_queue_limit` trimming already queued messages. Disable async delivery; set limit 0; enqueue four messages through the test's `va_list` helper; then set limit 2. Query via `ft_log_get_async_metrics(&metrics)`. | The setter is void. Metrics call returns `FT_ERR_SUCCESS`; `pending_messages == 2`, `dropped_messages == 2`, and `peak_pending_messages == 4`. Restore queue limit and drain/clear remaining queued data during fixture cleanup. | **MISSING.** Existing backpressure test only rejects new messages at an already-full queue; source's setter explicitly dequeues and increments dropped count when reducing a positive limit below pending count. +1. |
| LOG-W02 | `ft_log_reset_async_metrics` while messages remain queued. Disable async delivery; set limit 0; enqueue three messages; call reset; read metrics before starting worker. | Reset is void. `ft_log_get_async_metrics(&metrics) == FT_ERR_SUCCESS`; `pending_messages == 3`, `peak_pending_messages == 3`, and `dropped_messages == 0`. Then drain/reset queue state in cleanup. | **MISSING.** Existing reset occurs before enqueue or after teardown; source resets peak to current pending and dropped to zero, preserving pending. This is separate from trim behavior. +1. |
| LOG-W03 | External `ft_log_enable_remote_health(FT_FALSE)` while the worker is inside a blocked fake `s_network_sink::send_function`. Use a condition-variable fixture: start at a long interval, wait until the immediate probe enters the callback, launch stop on another thread, verify stop has not returned while callback is held, release callback, join stop. | Stop is void; verify it returns only after the in-flight callback is released, then fake call count remains stable and a later explicit `ft_log_probe_remote_health() == 0` after sink removal. All traffic stays inside the fake callback. | **MISSING.** The README contract says active probe finishes before an external stop returns. Current scheduled test stops only after the fake callback completes; no body asserts drain/join against an in-flight probe. +1. |
| LOG-W04 | Worker callback requests its own remote health stop: a fake send callback invokes `ft_log_enable_remote_health(FT_FALSE)` once and returns success. Count callback invocations atomically; start worker with a long interval and wait for first call, then issue external disable to join; re-enable and verify a second startup call. | Stop/re-enable are void; assert exactly one call before restart and exactly two after restart, with no second call during the disabled period. Use condition-variable/atomic coordination and fake callback only. | **MISSING.** `logger_health_thread` detects its own worker identity and `ft_log_enable_remote_health(false)` requests stop without self-joining; current bodies cover external concurrent toggles and interval wakeups, but not a self-request from the health callback. +1. |
| LOG-W05 | Use an independent initialized message and a stopped worker with queue space. Call `logger_enqueue_prepared` in manual queue mode. Deny only the new queued-message wrapper request. | Require `FT_ERR_NO_MEMORY`, unchanged queue metrics, and no queued ownership. | Confirm the scoped CMA attempt. The earlier global Sink record is already made and stays independent of queue publication. |
| LOG-W06 | In a fresh runtime with no spare queue node, allow the wrapper and moved text, then deny only the first queue-node allocation. | Require `FT_ERR_NO_MEMORY`, released wrapper and moved buffer, unchanged pending metrics, and successful submission after reset. | Existing full-queue coverage rejects earlier than both allocation stages. |
| LOG-W07 | Queue one ordinary prepared message before worker start. Use a scoped create seam to deny only the worker's native create call. | Require worker not published, message still queued, and a later successful start delivers that message once. | The void public toggle exposes no direct failure status. Observe create call count and queue metrics. |
| LOG-W08 | Enable the target async-metrics output record's mutex and seed all counters. Force only that lock's error on direct metrics read. | Require `FT_ERR_INTERNAL` and unchanged caller outputs. After reset the same read succeeds. | Existing body blocks until a held mutex becomes available and does not inject error. |
| LOG-W09 | Register two callbacks. Let the first return an ordinary error for the first queued message only; count both callbacks for each message. | The worker stops dispatch of the first message before calling the later sink, reports the error to the registered logger, and dispatches the second message normally. | Existing synchronous callback-error coverage deliberately continues dispatch to the later sink. The worker uses the stop-on-error route. |

The assertions above use exact expected direct `ft_log_get_async_metrics` and `ft_log_probe_remote_health` results. They do not require a live network endpoint. Rows W03/W04 validate worker lifecycle behavior, while W01/W02 validate queued counter state transitions.

## Provisional API consistency question

`ft_log_get_async_metrics(ft_nullptr)` currently returns `FT_ERR_INTERNAL`, because the internal metrics lock helper treats a null metrics pointer as an internal error. The `ft_logger` wrapper explicitly rejects the same pointer with `FT_ERR_INVALID_ARGUMENT`, and existing tests assert only that wrapper behavior. Whether to require parity for the direct C API is an API-contract decision; do not count a test expecting `FT_ERR_INVALID_ARGUMENT` as confirmed until the intended code is settled. **PROVISIONAL; excluded.**

## Incremental totals and ledger routing

- This follow-up adds **nine MISSING registrations**, including three worker lifecycle cases (W03, W04 and W07) and six ordinary cases.
- Additional **PROVISIONAL: 1** direct async-metrics null-argument contract question; **COVERED evidence: 14 rows** listed above (two no-assert smoke tests remain explicitly bounded as such).
- The original `logger.md` accounts for the earlier lifecycle and file sink cases. These worker cases are additive.

## Sources checked

- `Libft/AGENTS.md`, including the authoritative error and thread-safety contracts.
- `Libft/Modules/Logger/logger_log_async.cpp`, `logger_log_async_metrics_thread_safety.cpp`, `logger_log_health.cpp`, `logger.cpp`, `logger.hpp`, and `Modules/Logger/README.md`.
- All 87 current `FT_TEST` registrations across the nine logger-prefixed files; focused bodies cited above in `test_logger_async_logging.cpp`, `test_logger_control.cpp`, and `test_logger_network.cpp`.
