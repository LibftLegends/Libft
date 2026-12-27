# Analytics session lifecycle-state inventory

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

Static inventory of the public `analytics_session` receiver methods and the
public APIs that take an `analytics_session *`. Reconciled with the lifecycle
rules in `Libft/AGENTS.md`, `analytics.hpp` / `analytics.cpp`, all 38 current
Analytics `FT_TEST` registrations, `analytics.md`, and
`analytics_lifecycle_argument_followup.md`. No source, tests, builds, or shared
rollups were changed or run when these cases were specified. The [module review](analytics_module_review.md) links the initialized-state cases.

## Explicit lifecycle exceptions and known transition rows

- `destroy()` in UNINITIALISED or DESTROYED state is an explicit success/no-op
  exception under AGENTS. Its two missing tests are already counted as
  AN-L5u and AN-L5a in `analytics.md`; they are not duplicated below.
- `initialize()` and `initialize(config)` may initialize UNINITIALISED or
  DESTROYED destinations. Fresh initialization is widely covered; retry after
  failed initialization is covered by
  `test_analytics_initialize_allocation_failure_leaves_destroyed_state`.
  Successful destroy-then-reinitialize is already missing as AN-L6.
- AGENTS requires `initialize()` to abort when the receiver is already
  INITIALISED. The two overloads currently return `FT_ERR_INVALID_STATE`
  instead. Each overload has an independent receiver-state gap below.
- Analytics exposes no `get_error()` / `get_error_str()` or `_last_error`
  channel. `get_export_error()` is a documented asynchronous diagnostic and
  is treated separately from ordinary initialized-state operations.
- The class embeds `std::mutex`, atomics, drain synchronization, and an
  optional worker; it has no optional thread-safety helper API. No
  enable/disable/is-thread-safe lifecycle matrix applies.

## Public receiver operations requiring INITIALISED state

Under the selected lifecycle contract, ordinary public receiver operations
that require an initialized session must abort when called on an
UNINITIALISED or DESTROYED receiver. Use valid, non-null ordinary arguments
and sentinel outputs so the lifecycle guard is the first relevant condition.
Use the [native lifecycle fixture](errno_diagnostic_cases.md) to verify
termination and the guard's diagnostic context.
Each row denotes one independently registered case. U means default uninitialized and D means explicitly destroyed with the C++ object still alive.

| ID | Method or overload | Current U/D source outcome | Current registered test evidence |
| --- | --- | --- | --- |
| AN-SL-R01-U | `start_exporter()` | Returns `FT_ERR_NOT_INITIALISED`. | No U/D receiver call. |
| AN-SL-R01-D | `start_exporter()` | Returns `FT_ERR_NOT_INITIALISED`. | No U/D receiver call. |
| AN-SL-R02-U | `set_world_active(FT_TRUE)` | Returns `FT_ERR_NOT_INITIALISED`. | Transition tests call it only while initialized. |
| AN-SL-R02-D | `set_world_active(FT_TRUE)` | Returns `FT_ERR_NOT_INITIALISED`. | Transition tests call it only while initialized. |
| AN-SL-R03-U | `register_region("valid", "test", &region_id)` | Returns `FT_ERR_INVALID_ARGUMENT`; valid output ID is not written. | Capacity test and all region registrations use initialized sessions. |
| AN-SL-R03-D | `register_region("valid", "test", &region_id)` | Returns `FT_ERR_INVALID_ARGUMENT`; valid output ID is not written. | Capacity test and all region registrations use initialized sessions. |
| AN-SL-R04-U | `set_export_callback(valid_callback, user_data)` | Returns `FT_ERR_NOT_INITIALISED`. | Callbacks are configured only on initialized sessions. |
| AN-SL-R04-D | `set_export_callback(valid_callback, user_data)` | Returns `FT_ERR_NOT_INITIALISED`. | Callbacks are configured only on initialized sessions. |
| AN-SL-R05-U | `set_trace_callback(valid_callback, user_data)` | Returns `FT_ERR_NOT_INITIALISED`. | Callback registration appears only on initialized sessions. |
| AN-SL-R05-D | `set_trace_callback(valid_callback, user_data)` | Returns `FT_ERR_NOT_INITIALISED`. | Callback registration appears only on initialized sessions. |
| AN-SL-R06-U | `set_enabled(FT_FALSE)` | Returns `FT_ERR_NOT_INITIALISED`. | Disable behavior is tested only after initialization. |
| AN-SL-R06-D | `set_enabled(FT_FALSE)` | Returns `FT_ERR_NOT_INITIALISED`. | Disable behavior is tested only after initialization. |
| AN-SL-R07-U | `record_scope(0U, 1U, 1U)` | Returns `FT_ERR_INVALID_ARGUMENT`. | Statistics bodies use registered regions on initialized sessions. |
| AN-SL-R07-D | `record_scope(0U, 1U, 1U)` | Returns `FT_ERR_INVALID_ARGUMENT`. | Statistics bodies use registered regions on initialized sessions. |
| AN-SL-R08-U | `record_scope_batch(ids, inclusive, exclusive, 1U)` with valid arrays and ID 0 | Returns `FT_ERR_NOT_INITIALISED`. | Batch validation and accounting tests use initialized sessions. |
| AN-SL-R08-D | `record_scope_batch(ids, inclusive, exclusive, 1U)` with valid arrays and ID 0 | Returns `FT_ERR_NOT_INITIALISED`. | Batch validation and accounting tests use initialized sessions. |
| AN-SL-R09-U | `note_dropped_scope()` | Returns `FT_ERR_NOT_INITIALISED`. | No U/D call. |
| AN-SL-R09-D | `note_dropped_scope()` | Returns `FT_ERR_NOT_INITIALISED`. | No U/D call. |
| AN-SL-R10-U | `get_region_statistics(0U, &statistics)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel struct. | Statistics output is queried only after registration/recording. |
| AN-SL-R10-D | `get_region_statistics(0U, &statistics)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel struct. | Statistics output is queried only after registration/recording. |
| AN-SL-R11-U | `get_region_name(0U, &name)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel pointer. | Region-name query uses an initialized file-export session. |
| AN-SL-R11-D | `get_region_name(0U, &name)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel pointer. | Region-name query uses an initialized file-export session. |
| AN-SL-R12-U | `get_region_percentile(0U, 50U, &nanoseconds)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel integer. | Percentile bodies use initialized sessions and registered regions. |
| AN-SL-R12-D | `get_region_percentile(0U, 50U, &nanoseconds)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel integer. | Percentile bodies use initialized sessions and registered regions. |
| AN-SL-R13-U | `publish_frame(frame)` | Delegates to the explicit overload, which returns `FT_ERR_NOT_INITIALISED`. | All frame publishes use initialized sessions. |
| AN-SL-R13-D | `publish_frame(frame)` | Delegates to the explicit overload, which returns `FT_ERR_NOT_INITIALISED`. | All frame publishes use initialized sessions. |
| AN-SL-R14-U | `publish_frame(frame, FT_FALSE)` | Returns `FT_ERR_NOT_INITIALISED`. | All explicit-classification frame publishes use initialized sessions. |
| AN-SL-R14-D | `publish_frame(frame, FT_FALSE)` | Returns `FT_ERR_NOT_INITIALISED`. | All explicit-classification frame publishes use initialized sessions. |
| AN-SL-R15-U | `get_latest_frame(&frame)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel frame. | Latest-frame reads are made only while initialized. |
| AN-SL-R15-D | `get_latest_frame(&frame)` | Returns `FT_ERR_INVALID_ARGUMENT` before writing the sentinel frame. | Latest-frame reads are made only while initialized. |
| AN-SL-R16-U | `publish_trace(event)` | Delegates to the explicit overload, which returns `FT_ERR_NOT_INITIALISED`. | All trace publishes use initialized sessions. |
| AN-SL-R16-D | `publish_trace(event)` | Delegates to the explicit overload, which returns `FT_ERR_NOT_INITIALISED`. | All trace publishes use initialized sessions. |
| AN-SL-R17-U | `publish_trace(event, FT_FALSE)` | Returns `FT_ERR_NOT_INITIALISED`. | Explicit-classification trace publishes use initialized sessions. |
| AN-SL-R17-D | `publish_trace(event, FT_FALSE)` | Returns `FT_ERR_NOT_INITIALISED`. | Explicit-classification trace publishes use initialized sessions. |
| AN-SL-R18-U | `flush_exports()` | Drain path returns `FT_ERR_NOT_INITIALISED`. | Flush calls occur on initialized sessions, including worker shutdown. |
| AN-SL-R18-D | `flush_exports()` | Drain path returns `FT_ERR_NOT_INITIALISED`. | Flush calls occur on initialized sessions, including worker shutdown. |

These are **18 method/overload pairs and 36 receiver-state cases**. Source
returns statuses rather than aborting for all 36; each is a source/contract
mismatch under the selected lifecycle rule. Argument guards for null pointers,
bad region IDs, or invalid array/count combinations are excluded: those belong
to the ordinary Analytics API audit.

## INITIALISED receiver passed to initialize

AGENTS explicitly requires initialize to abort when the receiver is already
INITIALISED. Use a valid default config and run each invocation in a
`test_expect_sigabrt_signal` child after one successful initialization; the
child call should be the only state-invalid operation.

| ID | Call | Current source behavior | Test evidence |
| --- | --- | --- | --- |
| AN-SL-I01 | `session.initialize()` on an initialized session | Delegates to the config overload and returns `FT_ERR_INVALID_STATE`; it does not abort. | No double-initialize assertion in either Analytics test file. |
| AN-SL-I02 | `session.initialize(valid_configuration)` on an initialized session | Returns `FT_ERR_INVALID_STATE`; it does not abort. | All configuration initialization bodies use fresh or destroyed sessions. |

These are **2 additional receiver-state cases**. The D-state successful
reinitialization case remains AN-L6; it is not an error/abort case.

## Free functions with `analytics_session *` arguments

These pointer arguments are separate from class receiver methods. Use a
non-null live C++ object whose lifecycle state is UNINITIALISED or DESTROYED;
the pointer itself must not dangle. The lifecycle argument rule requires an
abort before method-specific fallback or status handling.
For `analytics_runtime_register_regions`, first shut down the runtime so its
gate is closed and no previous session is registered. Plain scalar inputs and
output tokens must otherwise be valid. End operations that also require a
thread-local frame/scope have that precondition called out below.

| ID | Function and fixture | Current source behavior / evidence |
| --- | --- | --- |
| AN-SL-P01-U | `analytics_runtime_register_regions(&session)` with runtime shut down | Iterates through `register_region`; first call returns `FT_ERR_INVALID_ARGUMENT`. Registered runtime bodies use initialized sessions. |
| AN-SL-P01-D | `analytics_runtime_register_regions(&session)` with runtime shut down | Iterates through `register_region`; first call returns `FT_ERR_INVALID_ARGUMENT`. Registered runtime bodies use initialized sessions. |
| AN-SL-P02-U | `analytics_begin_frame(&session, 1U)` | `is_enabled()` is false and it returns `FT_ERR_INVALID_ARGUMENT`; no Analytics test passes U/D session. |
| AN-SL-P02-D | `analytics_begin_frame(&session, 1U)` | `is_enabled()` is false and it returns `FT_ERR_INVALID_ARGUMENT`; no Analytics test passes U/D session. |
| AN-SL-P03-U | `analytics_end_frame(&session)` | Without an active thread frame, returns `FT_ERR_INVALID_STATE` before any session method. There is no U/D body; this row also records precedence over the separate no-active-frame status. |
| AN-SL-P03-D | `analytics_end_frame(&session)` | Without an active thread frame, returns `FT_ERR_INVALID_STATE` before any session method. There is no U/D body; this row also records precedence over the separate no-active-frame status. |
| AN-SL-P04-U | `analytics_end_thread_frame(&session)` | Without an active thread frame, returns `FT_ERR_INVALID_STATE` before any session method. There is no U/D body; active thread-frame setup is possible only while the same session is initialized, so U-state precedence should be tested in an isolated child. |
| AN-SL-P04-D | `analytics_end_thread_frame(&session)` | Without an active thread frame, returns `FT_ERR_INVALID_STATE` before any session method. There is no U/D body; active thread-frame setup is possible only while the same session is initialized, so U-state precedence should be tested in an isolated child. |
| AN-SL-P05-U | `analytics_begin_scope(&session, 0U)` | Computes a timestamp and delegates; `_at` returns `FT_ERR_INVALID_STATE` because `is_enabled()` is false. No U/D call exists. |
| AN-SL-P05-D | `analytics_begin_scope(&session, 0U)` | Computes a timestamp and delegates; `_at` returns `FT_ERR_INVALID_STATE` because `is_enabled()` is false. No U/D call exists. |
| AN-SL-P06-U | `analytics_begin_scope_at(&session, 0U, 1U)` | Returns `FT_ERR_INVALID_STATE` before thread-scope mutation. No U/D call exists. |
| AN-SL-P06-D | `analytics_begin_scope_at(&session, 0U, 1U)` | Returns `FT_ERR_INVALID_STATE` before thread-scope mutation. No U/D call exists. |
| AN-SL-P07-U | `analytics_end_scope(&session)` | With no current scope, delegates to `_at`, which returns `FT_ERR_INVALID_STATE`. No U/D call exists. |
| AN-SL-P07-D | `analytics_end_scope(&session)` | With no current scope, delegates to `_at`, which returns `FT_ERR_INVALID_STATE`. No U/D call exists. |
| AN-SL-P08-U | `analytics_end_scope_at(&session, 1U)` | With no current scope, returns `FT_ERR_INVALID_STATE`. A DESTROYED fixture can start a scope, destroy the still-live object, then call this in a child; an UNINITIALISED fixture has no valid active-scope setup, so its lifecycle-guard precedence needs isolated child evidence. |
| AN-SL-P08-D | `analytics_end_scope_at(&session, 1U)` | With no current scope, returns `FT_ERR_INVALID_STATE`. A DESTROYED fixture can start a scope, destroy the still-live object, then call this in a child; an UNINITIALISED fixture has no valid active-scope setup, so its lifecycle-guard precedence needs isolated child evidence. |
| AN-SL-P09-U | `analytics_begin_flow(&session, 1U, 0U, &token)` with initialized token storage | Returns `FT_ERR_INVALID_ARGUMENT` because `is_enabled()` is false; token is not written. No U/D call exists. |
| AN-SL-P09-D | `analytics_begin_flow(&session, 1U, 0U, &token)` with initialized token storage | Returns `FT_ERR_INVALID_ARGUMENT` because `is_enabled()` is false; token is not written. No U/D call exists. |

These are **9 function/state pairs and 18 pointer-argument cases**. The
AN-SL-P03/04 and P07/08 cases have additional thread-local activity
preconditions; where that precondition cannot be established on an
UNINITIALISED object without violating lifecycle rules, keep that setup
ambiguity visible rather than fabricating state. `analytics_end_flow(token)`
is not in this pointer-argument set: its direct argument is the plain
`analytics_flow_token` struct, and no generation/invalidation contract is
documented for a token spanning session destruction/reinitialization.

## Exporter output object U/D cases

The three public exporters take an `ft_string *output` destination. Use an
initialized session and valid empty input to reach the output commit stage:
an empty frame for JSON/CSV or `(events == nullptr, event_count == 0)` for trace
JSON. Test UNINITIALISED output directly; for DESTROYED output, initialize a
sentinel string and destroy it first. Keep the `analytics_session` initialized
so its separate argument state does not confound the output result.

| ID | Exporter | Current source behavior | Contract classification |
| --- | --- | --- | --- |
| AN-SL-O01-U | `analytics_export_frame_json(session, empty_frame, &output)` | `analytics_commit_output` returns `FT_ERR_INVALID_ARGUMENT` when `output->is_initialised() == FT_FALSE`; it does not abort or initialize the destination. | Require abort before temporary serialization or output mutation. |
| AN-SL-O01-D | `analytics_export_frame_json(session, empty_frame, &output)` | `analytics_commit_output` returns `FT_ERR_INVALID_ARGUMENT` when `output->is_initialised() == FT_FALSE`; it does not abort or initialize the destination. | Require abort before temporary serialization or output mutation. |
| AN-SL-O02-U | `analytics_export_trace_json(session, nullptr, 0U, &output)` | Same `FT_ERR_INVALID_ARGUMENT` output guard. | Require abort before temporary serialization or output mutation. |
| AN-SL-O02-D | `analytics_export_trace_json(session, nullptr, 0U, &output)` | Same `FT_ERR_INVALID_ARGUMENT` output guard. | Require abort before temporary serialization or output mutation. |
| AN-SL-O03-U | `analytics_export_frame_csv(session, empty_frame, &output)` | Same `FT_ERR_INVALID_ARGUMENT` output guard. | Require abort before temporary serialization or output mutation. |
| AN-SL-O03-D | `analytics_export_frame_csv(session, empty_frame, &output)` | Same `FT_ERR_INVALID_ARGUMENT` output guard. | Require abort before temporary serialization or output mutation. |

These are **6 independent output lifecycle cases**. Each exporter writes into
a caller-initialized string. The implementation expressly rejects an inactive
output, so the contract requiring initialized lifecycle arguments applies.
Verify the guard runs at the public boundary before temporary allocation.
The six session-reference cases remain in the
[separate argument inventory](analytics_lifecycle_argument_followup.md).

## Configured clock query

Session time can invoke a borrowed configuration callback. The process-wide
clock already has a separate entry point that takes no session.

| ID | Independent call and required outcome |
|---|---|
| AN-SL-C01-U | Call `session.now_nanoseconds()` on a default uninitialized session. Require lifecycle abort. |
| AN-SL-C01-D | Configure a clock with a live callback probe, initialize and destroy the session, then call `session.now_nanoseconds()`. Require lifecycle abort before invoking the retired callback. Keep the probe alive and make any callback invocation distinguishable from the expected termination. |

## Query methods and sentinel/status ambiguity

The remaining 11 public receiver methods are read-only queries without a
consistent initialized-state contract. Current source either reads an atomic,
returns a clock value, reads counters under the mutex, or supplies a zero
sentinel. No Analytics test calls these on U/D receivers. Except where noted,
keep them **held from required-abort counts** until each query's intended
availability is specified.

| Query methods | Current U/D behavior | Classification |
| --- | --- | --- |
| `is_world_active()`; `is_enabled()` | Read atomics; default values are false. `destroy()` clears enabled but does not reset world classification. | State-independent query is plausible, but post-destroy classification semantics are undocumented. Hold. |
| `should_capture_trace(frame_number)` | Uses trace interval; zero is normalized locally to one. | Reads a default or last initialized interval without state validation. Hold. |
| `get_export_error()` | Reads the stored asynchronous export status. README documents it as a diagnostic; current tests read it on an initialized failed-export session. | Treat as a diagnostic exception, but U/D result semantics are not separately asserted. Do not count as ordinary operation. |
| `get_dropped_scope_count()`, `get_dropped_trace_count()`, `get_dropped_frame_export_count()` | Return counter fields under `_mutex`; no state guard. Destroy does not clear all counters. | Diagnostic/counter values after destroy have no documented reset or sentinel rule. Hold. |
| `get_export_queue_depth()` | Returns `_completed_buffer_count` under `_mutex`, without a state guard. | Queue depth after destroy is unspecified by docs. Hold. |
| `get_oldest_export_queue_age_nanoseconds()` | Returns `0U` when state is not initialized, buffers are null, or queue is empty. | Explicit source sentinel, but no registered U/D assertion or public state contract. Hold as a source-defined sentinel candidate. |
| `get_active_frame_count()`, `get_active_trace_count()` | Return `0U` when state is not initialized or export buffers are null. | Explicit source sentinel, but no registered U/D assertion or public state contract. Hold as source-defined sentinel candidates. |

The query section contains **11 methods and 22 untested U/D state combinations**,
all held from the required-abort count. The only documented exception in this
group is the asynchronous diagnostic purpose of `get_export_error()`; exact
pre-init/post-destroy values remain open.

## Test-body reconciliation and counts

The current inventory is 38 registrations: 36 in `test_analytics.cpp` and 2
in `test_analytics_accounting.cpp`. All observed ordinary receiver operations
are called on initialized sessions. No receiver method is called in U/D state
except `destroy()` as part of cleanup; no double-initialize case exists. The
failed-initialize test reads the DESTROYED state and retries initialization,
but makes no ordinary receiver call while DESTROYED. Exporter bodies use
initialized sessions and initialized output strings. Runtime and worker tests
keep the session alive and initialized until shutdown/join completes.

| Slice | Count | Status |
| --- | ---: | --- |
| Required ordinary receiver U/D cases | 36 | Missing under selected lifecycle contract; current code returns statuses instead of aborting. |
| `initialize` called on I receiver | 2 | Missing; current code returns `FT_ERR_INVALID_STATE` rather than aborting. |
| Free `analytics_session *` argument U/D cases | 18 | Missing under selected argument contract; each uses a live object pointer. |
| Exporter `ft_string *` output U/D cases | 6 | Missing under the argument contract; the destination is caller-initialized. |
| Configured session clock receiver U/D cases | 2 | Missing under the ordinary receiver contract. |
| Other query receiver U/D combinations | 22 | Held as diagnostics, source sentinels, or contract ambiguity. |
| Prior exporter `analytics_session&` argument cases | 6 | Counted in `analytics_lifecycle_argument_followup.md`; not included again above. |
| Existing `destroy()` U/D no-op cases | 2 | Already counted as AN-L5u / AN-L5a in `analytics.md`; not duplicated. |

This document adds **64 individual lifecycle cases**. The 22 other query
combinations remain held while their inactive-state semantics are
reconciled. The earlier exporter and owner transition rows retain their
existing IDs.
