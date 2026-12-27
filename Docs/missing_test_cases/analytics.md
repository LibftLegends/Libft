# Analytics public API and test-body audit

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

The [broader Analytics review](analytics_module_review.md) gives the current module totals. The provisional stream and startup rows here are expanded in the [native failure-stage checklist](analytics_exporter_io_followup.md). The earlier exact buffer-maximum candidate is accepted as AN-SO-03 in the [session operations checklist](analytics_session_operations_followup.md).

Count-only audit of `analytics_session`, its runtime registration/scope API, output initialization and current exported queue behavior. This expands `AN-L5`–`AN-O2` from `tmp/libft_perf_review/missing-tests-count-services.md` and the atomic rows `AN-L5a`–`AN-O3a` in `tmp/libft_perf_review/missing-tests-atomic-math-services.md`. It preserves those aliases and distinguishes confirmed uncovered cases from policy or seam questions.

No source, test, or build files were changed. No builds, tests, or WSL commands were run. The audit read `Libft/AGENTS.md`, `Libft/Modules/Analytics/README.md`, `analytics.hpp`, `analytics.cpp`, and both `Libft/Test/Test/test_analytics.cpp` and `test_analytics_accounting.cpp`. These are all Analytics-prefixed test bodies found under `Libft/Test`.

## Public owner and lifecycle cases

`analytics_session` is the sole resource-owning class. It owns fixed region/sample storage, dynamically allocated export buffers, optional primary/world `FILE*` handles, and an optional exporter thread. Unlike classes using the common thread-safety helper API, it embeds `std::mutex`, `std::condition_variable`, and exporter synchronization and exposes no `enable_thread_safety`/`disable_thread_safety` helpers. Its mutable operations lock internally; no separate helper lifecycle case is applicable.

| ID | Status | One-test behavior | Body evidence / reason |
|---|---|---|---|
| AN-L5u | MISSING | Call `destroy()` on a fresh, never-initialized session; it returns success and leaves the object uninitialized. | `Libft/AGENTS.md` requires destroy on uninitialized objects to be a success no-op. No Analytics body calls `destroy()` before successful or failed initialization. New distinct case; not in the parent accepted slice yet. |
| AN-L5a | MISSING | Initialize a session, destroy it, then call `destroy()` again; both calls succeed and destroyed state remains stable. | `Libft/AGENTS.md` requires destroy on already-destroyed objects to be a success no-op. No Analytics body calls destroy twice. This is separate from AN-L5u fresh uninitialized destroy. Parent alias: `AN-L5` → AN-L5a. |
| AN-L6 | MISSING | Destroy a successfully initialized session, initialize the same object again, then verify clean region/queue state and successful publish/flush. | No successful-destroy/reinitialize body found. `test_analytics_initialize_allocation_failure_leaves_destroyed_state` covers only failed initialization followed by retry. Parent alias: `AN-L6` → former split `AN-L6a/AN-L6b`; merged because clean-state assertions validate the same reuse behavior. |
| AN-L7b | MISSING | Register a new session with the runtime after `analytics_runtime_shutdown()` and verify runtime scopes reach that new session. | README explicitly says to call shutdown before installing another session. `test_analytics_runtime_shutdown_waits_for_active_scope` and `test_analytics_runtime_gate_closes_scope_admission` each shut down and destroy; no later registration occurs. Parent alias: grouped `AN-L7` → AN-L7b. |

**Covered lifecycle evidence:**

- `test_analytics_initialize_allocation_failure_leaves_destroyed_state` asserts `FT_ERR_NO_MEMORY`, `FT_CLASS_STATE_DESTROYED`, then initializes and destroys successfully.
- `test_analytics_manual_flush_waits_for_worker_buffer_ownership` explicitly calls `start_exporter()` once and synchronizes a callback/flush wait. The implementation’s `start_exporter_internal()` rejects duplicate starts, but no direct duplicate-start body was found. This is not included as a MISSING count because repeat-start policy is not documented.
- `test_analytics_runtime_shutdown_waits_for_active_scope` proves shutdown closes admission and waits until an admitted runtime scope ends.
- `test_analytics_runtime_gate_closes_scope_admission` proves a new runtime scope after shutdown is inactive and ends successfully.
- `test_analytics_runtime_registration_rejects_duplicate` proves a second registration while the runtime session remains active returns `FT_ERR_ALREADY_INITIALISED`.

## Capacity and configuration validation

The existing `test_analytics_configuration_capacity_and_world_transitions` sets frame and trace reserves to `1`, buffer count to `4`, and proves queue overflow count behavior. It does not test the configured maxima. `test_analytics_scope_batch_validates_all_regions_before_recording` uses an out-of-range ID in a batch and verifies no partial recording; it does not fill the region registry or call `register_region` at capacity. `test_analytics_overflow_policies_preserve_buffer_ownership` covers both drop-oldest and fail-session runtime behaviors, not invalid enum validation at initialization.

| ID | Status | One-test behavior | Body evidence / source contract |
|---|---|---|---|
| AN-O1a | MISSING | Accept exactly `FT_ANALYTICS_MAX_REGIONS` successful region registrations, then reject the next registration without modifying the last valid ID/result. | `register_region` checks `_region_count >= FT_ANALYTICS_MAX_REGIONS` and returns `FT_ERR_INVALID_ARGUMENT`; no test reaches this registration bound. Atomic-ledger alias `AN-O1a` (previously provisional). |
| AN-O1b | MISSING | Initialize with `buffer_count == FT_ANALYTICS_MAX_EXPORT_BUFFER_COUNT + 1U`; expect `FT_ERR_INVALID_ARGUMENT` and destroyed state. | `initialize(config)` validates the maximum of 8. Existing configuration test uses 4 only. Atomic-ledger alias `AN-O1b` (previously provisional). |
| AN-O1c | MISSING | Initialize with `reserved_frame_exports == FT_ANALYTICS_MAX_QUEUED_FRAME_EXPORTS + 1U`; expect `FT_ERR_INVALID_ARGUMENT` and destroyed state. | Source validates max 128; existing tests use the default maximum or reserve 1. Atomic-ledger AN-O1 expansion. |
| AN-O1d | MISSING | Initialize with `reserved_trace_events == FT_ANALYTICS_MAX_QUEUED_TRACE_EVENTS + 1U`; expect `FT_ERR_INVALID_ARGUMENT` and destroyed state. | Source validates max 1024; existing tests use the default maximum or reserve 1. Atomic-ledger AN-O1 expansion. |
| AN-O1e | MISSING | Reject an out-of-range `analytics_overflow_policy` value during initialization and assert destroyed state. | Source validates enum values through `FAIL_SESSION`; existing tests only use valid policies. This is separate from queue-full policy behavior. |

These are one FT_TEST each. `AN-O1b`–`d` are rejection-only cases; default `analytics_session_config` construction sets frame and trace capacities to their maxima, and existing initialization bodies exercise those defaults successfully. `AN-O1a`–`e` replace the former two-row grouped-cap proposal while preserving its lineage.

| AN-O1f | PROPOSED — HELD FROM COUNT | Initialize with exactly `FT_ANALYTICS_MAX_EXPORT_BUFFER_COUNT` buffers and assert success. | Existing tests use buffer counts 2, 3, or 4; default configuration uses 3. No exact-at-8 success assertion found. Kept outside current MISSING/PROVISIONAL totals pending parent review. |

## Output initialization and native failures

`initialize(config)` opens the primary output after buffer allocation. If the primary open fails, it frees export buffers and sets destroyed state. If world-output open fails after primary open, it closes the primary file, frees buffers, nulls the primary handle, and sets destroyed state. A path under a nonexistent parent directory is a deterministic native `fopen` failure on Windows and does not rely on POSIX-only devices. No existing Analytics test configures a path that fails to open.

| ID | Status | One-test behavior | Exact failure target / body evidence |
|---|---|---|---|
| AN-I1 | MISSING | Primary output `fopen` failure returns `FT_ERR_FILE_OPEN_FAILED`, leaves the session destroyed and retryable; then a valid config initializes. | Exact target is `std::fopen(configuration.output_path, "wb")` in `analytics_session::initialize(config)`. No Analytics body asserts this branch. |
| AN-I2 | MISSING | World output `fopen` failure after a successfully opened primary output returns `FT_ERR_FILE_OPEN_FAILED`, releases the primary file/buffers, leaves destroyed state and allows retry. | Exact target is the second `std::fopen(configuration.world_output_path, "wb")` branch and cleanup of `_output_file`. No Analytics body asserts this branch. |
| AN-O2a | PROVISIONAL | Native record write failure is propagated to `get_export_error()`/`flush_exports()` with a defined recovery result. | Source uses `std::fwrite` in `analytics_write_file`; no portable deterministic write hook for Analytics `FILE*` found. Existing `test_analytics_trace_file_export_does_not_allocate_from_cma` tests successful serialization under CMA allocation denial, not write failure. Parent alias `AN-O2a`. |
| AN-O2b | PROVISIONAL | Native `fflush`/`fclose` failure during `destroy()` is reported while cleanup completes and a later session remains usable. | `destroy()` checks both `fflush` and `fclose`, but no portable deterministic failure seam for these native stream operations was found. Existing Analytics bodies do not inject either failure. Parent alias `AN-O2b`. |
| AN-O2c | PROVISIONAL | Exporter thread start failure during configured initialization or explicit `start_exporter()` leaves a documented recoverable session state. | `std::thread` construction failure is caught as a native exception, but no deterministic thread-creation failure seam or explicit retry contract is documented. Not counted as MISSING. |

**Covered output behavior:**

- `test_analytics_exporters_are_transactional_and_valid` and `test_analytics_exporters_preserve_full_width_unsigned_values` exercise in-memory serialization output and validation.
- `test_analytics_libft_owns_file_exporter_and_copies_region_names` covers configured JSONL output and copied region names.
- `test_analytics_frame_export_interval_samples_file_output` and `test_analytics_exports_slow_frames_between_periodic_samples` cover selected file records and cadence behavior.
- `test_analytics_world_output_is_separate_from_menu_output`, `test_analytics_world_only_output_starts_exporter`, and `test_analytics_world_classification_is_captured_at_scope_start` cover output routing/classification.
- `test_analytics_trace_file_export_does_not_allocate_from_cma` proves a successful file write with CMA allocation prohibited.
- These successes do not cover the separate native `fwrite`, `fflush`, or `fclose` error paths.

## Confirmed counts and lineage

- **MISSING: 11 independent cases:** lifecycle 4 (`AN-L5u`, `AN-L5a`, `AN-L6`, `AN-L7b`); capacity/configuration boundaries 5 (`AN-O1a`–`AN-O1e`); deterministic primary/world output-open failures 2 (`AN-I1/I2`).
- **PROVISIONAL: 3:** native record write failure (`AN-O2a`), stream flush/close failure (`AN-O2b`), exporter thread start failure (`AN-O2c`).
- **COVERED:** failed-init allocation recovery and runtime shutdown/wait/gate/duplicate-registration cases listed above.

Previous aggregate lineage: the atomic ledger had AN-L5a and AN-L6a/b as 3 MISSING, and AN-L7a/b plus AN-O1a/b and AN-O2a/b as 6 PROVISIONAL. Current audit promotes repeated destroy by the authoritative AGENTS rule, promotes register-after-shutdown by explicit README guidance, expands capacity into actual independent field limits, and combines AN-L6a/b into one test behavior. It adds two deterministic, distinct native open-failure cases. Fresh-object destroy is now distinct from repeated destroy. Repeated runtime shutdown remains provisional because no repeatability policy is stated. The exact buffer-count-at-cap success candidate AN-O1f is held outside the current count pending parent review. The parent’s baseline `AN-O3` (recording allocates no CMA memory after initialization) remains COVERED; its test body is `test_analytics_recording_does_not_allocate_after_initialization`.

## Unresolved scope and contract mismatches

1. `analytics_runtime_shutdown()` always closes the gate, waits for zero active scopes, clears the runtime pointer, and returns success, so it is implementation-idempotent. The README requires shutdown before registration but does not state whether repeated shutdown must be accepted. Keep repeated stopped-state shutdown as a policy candidate, not a counted MISSING case.
2. `analytics_runtime_register_regions()` registers runtime regions sequentially and can return on a failed `register_region()` before publishing the runtime session. There is no documented rollback guarantee for partial registration when the supplied session lacks room. Preserve as a contract question until rollback expectations are selected.
3. Native `fwrite` / `fflush` / `fclose` failures have real source paths, but no portable test injection seam was identified. Do not use CMA failures, successful file output, POSIX `/dev/full`, or directory-open failure as evidence for those distinct native stream failures.
4. Region registration rejects a full registry with `FT_ERR_INVALID_ARGUMENT`, not `FT_ERR_FULL`; the cap test should assert the actual source contract unless the API error policy is changed separately.
5. Export callback and trace callback executions occur outside `_mutex`; exporter-buffer ownership is guarded separately. `test_analytics_concurrent_producers_and_exporter_drain` and `test_analytics_manual_flush_waits_for_worker_buffer_ownership` cover producer/drain coordination, while `test_analytics_manual_flush_waits_for_worker_buffer_ownership` exercises the callback reentrant flush return. No separate missing callback concurrency case is counted without a specific contract gap.
6. Scope/frame/flow helpers are free functions with thread-local fallback state; worker-frame, concurrent producer, flow, clock regression, scope nesting, overflow, and world-start capture cases exist. This audit does not count every invalid argument/state cross-product.
