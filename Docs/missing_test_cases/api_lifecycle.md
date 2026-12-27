# API Lifecycle Surface Audit: Streaming Handler and Retry Policy

[API core owners draft registrations](api_core_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: read-only audit of api_streaming_handler and api_retry_policy, their lifecycle declarations/implementations, targeted FT_TEST bodies, and aliases in the historical count ledger. No tests/builds were run and no code was changed.

## Accepted count

| Case | Accepted status | Target behavior | Evidence |
|---|---|---|---|
| API-14 / API-14a | MISSING | api_streaming_handler::initialize() called in FT_CLASS_STATE_INITIALISED aborts through the lifecycle helper. | Modules/API/api_streaming_handler.cpp::initialize() checks state 2 and calls abort_lifecycle_error. Test/Test/test_api_http_plain.cpp has no duplicate-init FT_TEST. |
| API-15 / API-15a | MISSING | api_retry_policy::initialize() called in FT_CLASS_STATE_INITIALISED aborts through the lifecycle helper. | Modules/API/api_retry_policy.cpp::initialize() checks state 2 and calls helper. Test/Test/test_api_retry_circuit.cpp has no duplicate-init FT_TEST. |

Accepted count: **2 independent FT_TEST registrations** (one class/method/state site each). These are the two historical secondary MISSING rows, not additions beyond that baseline. The duplicate-init calls must be independent tests because each terminates via abort.

## Public lifecycle surface and ordinary results

### api_streaming_handler

Declaration: Modules/API/api.hpp, class starts at line 22. Implementation: Modules/API/api_streaming_handler.cpp.

| Public operation / source state | Observed behavior | Evidence / assertion coverage |
|---|---|---|
| Default constructor | Sets state uninitialized and callback/user/mutex fields null. | Constructor body; not itself a test scenario here. |
| initialize() from uninitialized or destroyed | Resets callback/user data, marks initialized, returns FT_ERR_SUCCESS. | Source. The cited tests assert successful ordinary init as setup, not the destroyed-state reset. |
| initialize() from initialized | Aborts via abort_lifecycle_error ("initialize called on initialised instance"). | Source; no FT_TEST asserts this abort. |
| initialize(const api_streaming_handler&) self-source | Returns success without changing object. | Source. No direct assertion found. |
| Copy initialize from uninitialized source | Aborts. | Source; no direct assertion found. |
| Copy initialize from destroyed source | Replaces initialized destination via destroy(), then propagates destroyed state and returns success (unless destination destroy fails first). | Source; no direct assertion found. |
| Copy initialize from initialized source | Snapshots callbacks/user data under source mutex; if destination is initialized, destroys it; then installs values and marks initialized. A source lock error is returned as an ordinary status. | Source; no direct copy-init FT_TEST found. |
| initialize(api_streaming_handler&&) / move() | Self-source is success. Uninitialized source aborts. Initialized destination is destroyed first; destroyed source propagates destroyed state; initialized source transfers callbacks, user data, and mutex, then source becomes destroyed. move() returns the status cast to uint32_t. | test_api_streaming_handler_move_transfers_callback_and_mutex asserts transfer, source no longer thread-safe, callback data, source reinitialize, and target destroy. It does not exercise initialized-source initialize(T&&) as a named overload assertion, though move() routes through it. |
| destroy() from uninitialized or destroyed | Returns FT_ERR_SUCCESS without cleanup. | Source; no dedicated direct assertion identified in targeted file. |
| destroy() from initialized | Disables thread safety, clears callbacks/user data, marks destroyed, returns teardown status. Cleanup/state transition still occur if mutex teardown returns an error. | Source; move test destroys target but does not assert state/callback clearing. |
| enable_thread_safety() / disable_thread_safety() from non-initialized | Abort through lifecycle guard. When initialized, repeated enable/disable are success; allocation/initialization can return ordinary failures. | Source; no guard tests found in targeted test file. |
| set_*, reset, callback invocation | No lifecycle abort guard in these bodies. Setters/reset have no ordinary status return; callback invocation reports ft_bool and may return false on lock failure. | Source; chunk tests exercise callback invocation after setup, not uninitialized/destroyed calls. Do not infer a lifecycle contract for these unguarded methods. |
| is_thread_safe() | Safe scalar query based on _mutex != nullptr, including before initialization. | Source; test uses it after move/reinitialize. |

### api_retry_policy

Declaration: Modules/API/api.hpp, class starts at line 72. Implementation: Modules/API/api_retry_policy.cpp.

| Public operation / source state | Observed behavior | Evidence / assertion coverage |
|---|---|---|
| Default constructor | Sets state uninitialized, values zero, mutex null. | Constructor body. |
| initialize() from uninitialized or destroyed | Clears all retry/circuit values, marks initialized, returns FT_ERR_SUCCESS. | Source; tests assert successful default init as setup, not specifically post-destroy reset. |
| initialize() from initialized | Aborts via abort_lifecycle_error ("initialize called on initialised instance"). | Source; no FT_TEST asserts this abort. |
| initialize(const api_retry_policy&) self-source | Returns success. | Source; no direct assertion. |
| Copy initialize from uninitialized source | Aborts. | Source; no direct assertion. |
| Copy initialize from destroyed source | Calls this->destroy(), then leaves destination destroyed and returns success. | Source; no direct assertion. |
| Copy initialize from initialized source | Calls destination destroy first (idempotent for uninitialized/destroyed), sets destination destroyed during copy, locks source, copies values, and marks initialized. Lock failure is returned as an ordinary status; source remains unchanged. | test_api_retry_policy_copy_and_move_release_owned_mutexes directly exercises initialized-source copy and checks values and thread-safety policy. It does not inject lock failure. |
| initialize(api_retry_policy&&) / move() | Self-source is success. Otherwise copy-initializes from source, then destroys source; if source destroy fails, destination is destroyed. move() returns uint32_t status. It does not transfer the mutex; copied destination is not thread-safe. | Same test exercises move into initialized/thread-safe destination, confirms destination old mutex gone, transferred values, source destroyed, then source reinitialized. No injected failure at move's source-destroy phase. |
| destroy() from uninitialized/destroyed | Returns success immediately. | Source; no specific direct double-destroy assertion located. |
| destroy() from initialized | Disables thread safety, clears values, marks destroyed, returns disable status. | Source. Retry-policy test calls reset, not destroy directly; destructor may perform implicit cleanup. |
| enable_thread_safety() / disable_thread_safety() from non-initialized | Abort through guard. When initialized, repeated enable/disable succeed; allocation/init errors return ordinary failure codes. | Source; no guard tests found in focused circuit test. |
| setters/getters/reset | No lifecycle guard. Setters/reset are void; getters return raw values or 0 if locking fails. Thus uninitialized/destroyed access is ordinary behavior in current implementation, not an abort contract. | Source; tests exercise initialized values and reset. Avoid promoting any lifecycle expectation without an explicit contract. |
| is_thread_safe() | Safe scalar query based on mutex pointer. | Source; asserted in copy/move test. |

## FT_TEST evidence checked

- test_api_http_plain.cpp::test_api_streaming_handler_move_transfers_callback_and_mutex is the directly relevant streaming lifecycle body. It verifies successful initialization, mutex transfer, callback operation after move, source thread-safety reset, source reinitialization, and target destroy. It contains no duplicate initialize() call on an initialized object and no destroyed-state call to the guarded methods.
- Other api_streaming_handler tests initialize handlers for chunk parsing/callback scenarios; these are ordinary setup, not lifecycle guard assertions.
- test_api_retry_circuit.cpp::test_api_retry_policy_copy_and_move_release_owned_mutexes verifies copy/move values and mutex state plus moved-from reinitialization. It does not call default initialize() twice, directly destroy twice, or assert lifecycle guards.
- Other retry-circuit tests initialize the policy for circuit/retry behavior; they do not assert duplicate-init guards.
- This was a targeted source/body audit, not a claim that every test file under Libft/Test has been exhaustively body-inspected. The historical secondary row is retained as MISSING because the named focused files contain no assertion and source confirms the abort path.

## Historical ledger aliases and count reconciliation

| Ledger identity | Meaning | Relationship |
|---|---|---|
| API-05 | Streaming handler move() transfers callback and mutex. | Already in the original API protocol ledger and marked COVERED. It is a different behavior from API-14 duplicate default initialization; do not merge or count it as evidence that API-14 is covered. |
| API-14 | Streaming handler default initialize() twice aborts. | Confirmed secondary addition; one missing registration. |
| API-15 | Retry policy default initialize() twice aborts. | Confirmed secondary addition; one missing registration. |
| NET-17 | ft_http_server::initialize() twice aborts. | Separate Networking lifecycle class and separate secondary addition; not an alias for API-14/15 or prior NET-01–NET-16. Existing HTTP-server request tests initialize for request handling but do not assert this guard. |
| API-01–13 / NET-01–16 | Earlier original baseline rows. | No exact same method/state duplicate-init behavior was found among their descriptions. They remain separate and retain their previous status. |

The arithmetic reconciles across the ledger sections: 743 baseline rows + 8 confirmed lifecycle additions - 1 known duplicate = 750 distinct grouped scenarios. API-14/15 are counted as existing confirmed additions exactly once; they are not re-added to the original API rows or to the separate covered move case API-05.

## Hold unresolved (not in accepted count)

- Whether duplicate-init aborts need a portable/native Windows helper-specific assertion form. Source behavior is clear; this audit did not validate the test harness mechanism.
- Whether API callers are contractually permitted to invoke unguarded setters/getters/callback helpers before initialize or after destroy. Current bodies show no guard, but implementation alone does not establish intended public contract.
- Whether direct FT_TEST coverage for all copy/move overload states exists outside the two focused files. The cited cases establish only the behaviors listed above.
- Any destruction, mutex-failure, or copy/move failure branch not listed as an explicit assertion above remains outside this accepted missing count pending a wider declaration/body review.

## Exact grouped-count lineage

The historical count ledger states these relationships explicitly:

| Stage | Lifecycle | Other | Total | Missing count implication |
|---|---:|---:|---:|---|
| Original 11-ledger baseline | 378 | 365 | 743 | Excludes the later eight secondary additions. |
| Add confirmed lifecycle rows | +8 | +0 | +8 | All eight are MISSING. API-14 and API-15 are two of these eight rows. |
| Raw rows after additions | 386 | 365 | 751 | The API-14/15 rows are now included. |
| Remove known duplicate FS-L-04 / COMP-C02 | -1 | 0 | -1 | This known duplicate is covered, not one of the missing additions. |
| Distinct original grouped snapshot | 385 | 365 | 750 | Rollup statuses: 239 MISSING, including the two API additions. |

The status subtotal confirms the lineage: lifecycle baseline after duplicate removal has 132 MISSING; the eight confirmed additions add 8 MISSING; other behavior has 99 MISSING. Thus 132 + 8 + 99 = **239 MISSING**. API-14 and API-15 are already included in that 239. They are outside the pre-addition 743-row baseline and must not be added again to the 750-scenario grouped total or 239-MISSING total. The count document describes 239/140 as pre-atomic-expansion grouped counts; no atomic split replacement is included here.

## Rule check against Libft/AGENTS.md

Both classes follow the lifecycle skeleton's relevant construction/assignment requirements in the inspected declarations: they define default constructors/destructors; delete copy and move constructors; delete copy and move assignment; provide explicit copy/move initialize overloads and the named move helper; and keep definitions in .cpp files. No API-module exception authorizing assignment was found in AGENTS.md, so the deleted assignments are the expected form. The move helper does not replace move assignment.

Lifecycle source behavior and existing test assertions are reported separately above. In particular, AGENTS.md's common abort requirements support treating initialize() on state INITIALISED as an abort-backed missing assertion; the targeted test search found no body asserting it. No change was made to source or test files.

## Grouping and unresolved-overload flags

The accepted two-case count is intentionally limited to the two separately named duplicate-default-initialize behaviors. It does not silently group the following state/overload candidates into those registrations:

- For each class, successful initialize() from UNINITIALISED and from DESTROYED are distinct entry states. Source permits both, but the focused test files use ordinary initialization mostly as setup; direct destroyed-to-initialized reset assertions were not established here.
- For each class, copy initialize has self-source, UNINITIALISED source abort, DESTROYED source propagation, and INITIALISED source replacement paths. These have different states and outcomes; targeted tests do not establish complete coverage.
- For each class, move initialize has self-source, UNINITIALISED source abort, DESTROYED source propagation, and INITIALISED source transfer/replacement paths. The streaming move test and retry copy/move test each cover only the specific behaviors described above.
- Destroy on UNINITIALISED, DESTROYED, and INITIALISED states are separate source paths. Existing focused bodies do not fully assert their result/state transitions.
- Thread-safety enable/disable guards and allocation/teardown failures are separate paths. They remain outside the accepted count pending test-body and contract review.
- The unguarded setters/getters/reset/callback paths must not be labeled lifecycle-safe solely because source has no guard. Their intended contract remains held unresolved.

These are audit flags, not additional confirmed missing rows. Promote only after matching the source behavior to the intended contract and checking all relevant FT_TEST bodies.


## Whole-test-tree owner census addendum (2026-12-07)

Whole `Libft/Test/Test` symbol/body search found relevant owner bodies only in `test_api_http_plain.cpp` and `test_api_retry_circuit.cpp`; API request/HTTP2 hits are setup or integration use, not lifecycle assertions. The accepted delta below adds individually named operation/state cases beyond API-14/API-15. It does not change any global rollup. No test/build/code run or edit was made; this remains a docs-only census.

### Newly accepted lifecycle cases

Each exact state/operation behavior below is one missing FT_TEST registration. Cases are per owner; IDs distinguish both owners and no grouped parent alias is retired.

| ID | Owner | Missing assertion | Source/body evidence |
|---|---|---|---|
| API-16 | `api_streaming_handler` | `initialize()` on a previously populated receiver after direct `destroy()` succeeds, returns to INITIALISED, and leaves callbacks/user data cleared. | `api_streaming_handler.cpp::initialize`; no body asserts reinitialize-after-direct-destroy reset. Existing moved-from reinitialization is a different sequence. |
| API-17 | `api_streaming_handler` | `enable_thread_safety()` aborts in UNINITIALISED. | Guarded method calls `abort_if_not_initialised`; no owner assertion. |
| API-18 | `api_streaming_handler` | `enable_thread_safety()` aborts in DESTROYED. | Same. |
| API-19 | `api_streaming_handler` | `disable_thread_safety()` aborts in UNINITIALISED. | Same. |
| API-20 | `api_streaming_handler` | `disable_thread_safety()` aborts in DESTROYED. | Same. |
| API-21 | `api_streaming_handler` | `initialize(copy)` self-source on initialized object returns success. | Self check precedes state validation; no direct assertion. |
| API-22 | `api_streaming_handler` | `initialize(copy)` with UNINITIALISED source aborts. | Explicit source guard; no direct assertion. |
| API-23 | `api_streaming_handler` | `initialize(copy)` with DESTROYED source propagates DESTROYED. | Explicit branch; no direct assertion. |
| API-24 | `api_streaming_handler` | `initialize(copy)` from initialized source replaces initialized destination and copies callback/user data. | Source body snapshots then destroys destination; no direct copy-init body. |
| API-25 | `api_streaming_handler` | `initialize(rvalue)` self-source on initialized object returns success. | Self check; direct move test calls named `move`, not overload. |
| API-26 | `api_streaming_handler` | `initialize(rvalue)` with UNINITIALISED source aborts. | Explicit source guard; no direct assertion. |
| API-27 | `api_streaming_handler` | `initialize(rvalue)` with DESTROYED source propagates DESTROYED. | Explicit branch; no direct assertion. |
| API-28 | `api_streaming_handler` | `initialize(rvalue)` transfers initialized source into initialized destination, replacing destination state. | Existing `move()` body covers transfer/release, but not named overload assertion. |
| API-29 | `api_streaming_handler` | Named `move()` self-source on initialized object returns success. | Routes to rvalue overload; no direct self-move assertion. |
| API-30 | `api_streaming_handler` | Named `move()` from UNINITIALISED source aborts. | Routes to guarded rvalue overload; no direct assertion. |
| API-31 | `api_streaming_handler` | Named `move()` from DESTROYED source propagates DESTROYED. | Routes to explicit branch; no direct assertion. |
| API-32 | `api_streaming_handler` | `destroy()` from UNINITIALISED is a successful no-op. | Explicit branch; no direct assertion. |
| API-33 | `api_streaming_handler` | `destroy()` from DESTROYED is a successful no-op. | Explicit branch; no direct assertion. |
| API-34 | `api_streaming_handler` | STRENGTHEN existing `test_api_streaming_handler_move_transfers_callback_and_mutex`: after `target.destroy()`, assert callbacks/user data cleared and state is DESTROYED. | That test already directly asserts successful destroy on initialized target with transferred mutex/callbacks. |
| API-35 | `api_retry_policy` | `initialize()` on a previously populated receiver after direct `destroy()` succeeds, returns to INITIALISED, and clears retry/circuit values. | `api_retry_policy.cpp::initialize`; no body asserts reinitialize-after-direct-destroy reset. Existing moved-from reinitialization is a different sequence. |
| API-36 | `api_retry_policy` | `enable_thread_safety()` aborts in UNINITIALISED. | Guarded method; no owner assertion. |
| API-37 | `api_retry_policy` | `enable_thread_safety()` aborts in DESTROYED. | Same. |
| API-38 | `api_retry_policy` | `disable_thread_safety()` aborts in UNINITIALISED. | Same. |
| API-39 | `api_retry_policy` | `disable_thread_safety()` aborts in DESTROYED. | Same. |
| API-40 | `api_retry_policy` | `initialize(copy)` self-source on initialized object returns success. | Self check; no direct assertion. |
| API-41 | `api_retry_policy` | `initialize(copy)` with UNINITIALISED source aborts. | Explicit source guard; no direct assertion. |
| API-42 | `api_retry_policy` | `initialize(copy)` with DESTROYED source propagates DESTROYED. | Explicit branch; no direct assertion. |
| API-43 | `api_retry_policy` | `initialize(copy)` from initialized source replaces initialized destination. | Existing body copies to an uninitialized destination only; no replacement assertion. |
| API-44 | `api_retry_policy` | `initialize(rvalue)` self-source on initialized object returns success. | Self check; no direct assertion. |
| API-45 | `api_retry_policy` | `initialize(rvalue)` with UNINITIALISED source aborts. | Copy initializer's source guard; no direct assertion. |
| API-46 | `api_retry_policy` | `initialize(rvalue)` with DESTROYED source propagates DESTROYED. | Copy initializer path; no direct assertion. |
| API-47 | `api_retry_policy` | `initialize(rvalue)` from initialized source replaces initialized destination and then destroys source. | Existing named `move()` body covers move into initialized destination, but no direct overload assertion. |
| API-48 | `api_retry_policy` | Named `move()` self-source on initialized object returns success. | Routes to rvalue overload; no direct self assertion. |
| API-49 | `api_retry_policy` | Named `move()` from UNINITIALISED source aborts. | Routes to copy initializer's source guard; no direct assertion. |
| API-50 | `api_retry_policy` | Named `move()` from DESTROYED source propagates DESTROYED. | Source destroy leaves destination destroyed; no direct assertion. |
| API-51 | `api_retry_policy` | `destroy()` from UNINITIALISED is a successful no-op. | Explicit branch; no direct assertion. |
| API-52 | `api_retry_policy` | `destroy()` from DESTROYED is a successful no-op. | Explicit branch; no direct assertion. |
| API-53 | `api_retry_policy` | `destroy()` from INITIALISED clears values/mutex and marks DESTROYED. | Existing tests rely on destructor/move cleanup; no direct owner destroy assertions. |

Newly accepted lifecycle cases: **37** (API-16–API-53 except API-34, which strengthens an existing registration). API-28 remains separately counted because `initialize(T&&)` is distinct from the existing named `move()` call covered by API-05. The lifecycle additions plus prior API-14/API-15 total **39 accepted registrations**, with one strengthening and no global grouped-rollup edit.

### Newly accepted mutex allocation/lock cases

| ID | Owner | Missing assertion | Failure path |
|---|---|---|---|
| API-54 | `api_streaming_handler` | Enable reports outer mutex-object allocation failure and leaves owner initialized/thread-safety disabled. | Global nothrow `operator new` delegates to `cma_malloc`; CMA allocation limit or exact-size failure controller can fail this allocation. |
| API-55 | `api_streaming_handler` | Enable reports inner native mutex allocation failure and leaves owner initialized/thread-safety disabled. | `pt_recursive_mutex_fail_native_allocation_for_test` is consumed in `pt_recursive_mutex::initialize`. |
| API-56 | `api_streaming_handler` | Copy initialization returns the injected source-lock error and leaves source unchanged. | Test-build `pt_recursive_mutex_lock_override_error_code`; destination state is intentionally not pinned because source lock occurs before destination cleanup, conflicting with shared failure-state guidance. |
| API-57 | `api_retry_policy` | Enable reports outer mutex-object allocation failure and leaves owner initialized/thread-safety disabled. | Nothrow `operator new` delegates to CMA. |
| API-58 | `api_retry_policy` | Enable reports inner native mutex allocation failure and leaves owner initialized/thread-safety disabled. | PThread test hook. |
| API-59 | `api_retry_policy` | Copy initialization returns the injected source-lock error, leaves source unchanged, and leaves destination DESTROYED. | Lock override; implementation destroys/marks destination before source lock. |

Newly accepted mutex failure cases: **6**. Total new API-specific accepted cases: **43** (37 lifecycle + 6 mutex failure), in addition to prior API-14/API-15 rows. Total accepted API-specific registrations are **45**, with API-34 counted as one strengthening rather than a new row. The already covered initialized-source named move behaviors remain excluded (streaming API-05; retry move in `test_api_retry_policy_copy_and_move_release_owned_mutexes`). The existing retry copy body covers initialized-source copy into an uninitialized destination only, not initialized destination replacement.

The `pt_recursive_mutex` inner failure hook is distinct from failure of the outer object allocation. Source unlock helper results are ignored, so no public unlock-error outcome is counted. No API body injects the lock override for these owners. Do not prescribe tests of unguarded setters/getters/reset/callback invocation in invalid states.

### Windows abort fixture note

`Libft/Test/test_internal.hpp::test_expect_sigabrt_signal` isolates aborts with `fork`/`waitpid` on POSIX. On Windows it temporarily installs process-wide signal handlers, captures stderr through a pipe, and uses `sigsetjmp`/`siglongjmp` in the same process; this is not child-process isolation. Keep each abort operation isolated in its own FT_TEST and avoid parallel/concurrent abort probes or batching multiple aborting operations in one body.
