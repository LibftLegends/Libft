# `ft_logger` lifecycle test checklist

[Logger lifetime failures draft registrations](logger_lifetime_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger transitions draft registrations](logger_transition_drafts.md) are awaiting compilation and execution. The original audit follows.

Count-only checklist for the current `ft_logger` public lifecycle contract and directly related failure transitions. Each MISSING row is intended to be one independently runnable `FT_TEST`; the suggested assertions in a row establish one method/state behavior. This audit inspected the class declaration and implementation and searched every logger-prefixed test file, including the control, async, file, network, syslog, context, sink, and lock-contention prefixes. Test names are not treated as evidence without matching body assertions.

No source or test files were changed, and no builds or tests were run.

## Status meanings

- **COVERED**: a named existing `FT_TEST` body asserts the behavior.
- **MISSING**: the API contract or implementation makes a stable, observable behavior concrete, and no matching body assertion was found.
- **PROVISIONAL**: the gap depends on a contract choice, unverified body path, or a deterministic failure seam not currently available.

One row is one test case. Assertions that verify the same transition or outcome may stay in that test. For example, a destroy/reinitialize test can assert a new active instance and absence of stale global registration together. The existing **LOG-L10** lineage is kept for that single behavior; do not add a second copy of it under “no-op destroy.”

## Public lifecycle surface

Declaration: `Libft/Modules/Logger/logger.hpp`, class `ft_logger`. Implementation: `Libft/Modules/Logger/logger.cpp`. The class has `_initialised_state`, `_mutex`, `_thread_safe_enabled`, logging flags, and an atomic error code.

| Public method/state | Source behavior relevant to the checklist |
|---|---|
| Default constructor | Sets state uninitialized, null mutex, false flags, success error. |
| Destructor | Calls `destroy()` and discards its result. |
| `initialize()` | Aborts if already initialized; otherwise resets local fields/error and sets initialized. |
| `initialize(path, max_size, level)` | Calls base initialize; if file setup fails, saves the error, calls `release_instance(FT_FALSE)`, restores the error, and returns the setup error. |
| `initialize(const ft_logger&)` | Self-copy is a no-op; uninitialized source aborts; destroyed source propagates destroyed state; live source replaces destination and copies safety/logging flags/error. |
| `initialize(ft_logger&&)` / `move(ft_logger&)` | Self-move is a no-op; uninitialized source aborts; destination is released if live; global registration, mutex and flags transfer; source becomes destroyed. `move` forwards to this overload. |
| `destroy()` | Calls `release_instance(FT_TRUE)`. Uninitialized/destroyed objects return success unchanged. Live global logger detaches and closes shared runtime; owned mutex is disabled; flags reset; object becomes destroyed. |
| `enable_thread_safety()` | For uninitialized or destroyed state returns `FT_ERR_NOT_INITIALISED`. On live state creates and initializes recursive mutex; repeated enable succeeds. |
| `disable_thread_safety()` | With no mutex returns success and sets thread-safety false; with mutex destroys/deletes it, then clears fields. |
| `is_thread_safe()` | Reports whether `_mutex` is non-null and clears error; implementation has no lifecycle-state guard. |
| `get_error()` / `get_error_str()` | Abort only in uninitialized state; destroyed state is valid under the authoritative `Libft/AGENTS.md` error contract. |

## Existing body evidence

The matching test inventory contains 87 `FT_TEST` registrations across the logger-prefixed files. The following are the lifecycle-relevant body matches; other logger tests cover emission/configuration features without establishing additional lifecycle transitions.

| Existing test body | Assertions actually found | Status and limits |
|---|---|---|
| `test_ft_logger_constructor_enables_thread_safety` in `Libft/Test/Test/test_logger_control.cpp` | Calls `initialize()`, then asserts `is_thread_safe()==false` and `get_error()==FT_ERR_SUCCESS`. | **COVERED** for ordinary initialization and its initial safety flag. Despite its name, it does not assert constructor state or constructor-enabled safety. |
| `test_ft_logger_prepare_thread_safety_idempotent` in `test_logger_control.cpp` | After initialize: false; enable→true; repeated enable→true; disable→false; enable again→true, with successful status/error checks. | **COVERED** normal initialized toggle and repeat-enable idempotence. Does not cover disable twice or setup failure. |
| `test_logger_global_registration_survives_move` in `test_logger_control.cpp` | Initializes source; enables safety; registers global; moves into a fresh destination; checks destination safety and global logging forwarding; destroys destination and observes global API logging disabled. | **COVERED** registered-source transfer, destination global behavior and global detach on destroy. Does not test self-move, destroyed source, or initialized destination replacement. |
| `test_logger_copy_and_move_preserve_shared_sinks` in `test_logger_control.cpp` | Initializes source, copy destination and move destination; source is safety-enabled/global; copies into initialized copy and verifies safety copied and destroying the copy leaves shared runtime usable; moves source into already initialized destination and verifies global logging still routes; destroys destination. | **COVERED** live copy into initialized destination, live move into initialized destination, copied safety state, shared runtime survival and successful teardown. It does not assert source state after move or failed copy/move rollback. |
| `test_logger_failed_configuration_preserves_existing_runtime` in `test_logger_control.cpp` | Adds a working global sink; calls configured initialize with empty path; asserts non-success return and error; proves existing sink still receives logging. | **COVERED** deterministic configured-file setup failure, error propagation, and preservation of pre-existing runtime. It does not assert failed object state or same-object retry. |
| `test_logger_global_logging_during_logger_replacement` in `test_logger_control.cpp` | Repeatedly initializes/registers/destroys 256 logger objects while another thread uses global helpers; checks completion and final global flag. | **COVERED** ordinary repeated create/register/destroy under concurrent global helper calls. It does not assert repeated destroy on the same instance, or same-instance reinitialize. |
| `test_logger_shutdown_preserves_replacement_sinks` in `test_logger_async_logging.cpp` | Destroys original registered logger while a callback blocks; installs replacement logger/sink during drain; checks drain/start behavior and sink survival. | **COVERED** registered destruction/runtime drain with replacement sink behavior. Does not exercise global-lock or runtime-close error injection. |
| `test_logger_emission_reports_first_sink_failure_and_continues` in `test_logger_control.cpp` | A failing callback returns `FT_ERR_IO`, a later callback still receives output; errors are queried, then sinks are removed. | **COVERED** callback failure propagation and continued sink delivery, not native file-write failure. |
| `test_logger_rotate_fstat_failure_sets_errno` and `test_logger_rotate_rename_failure_reopens_file` in `test_logger_file.cpp` | Exercise rotation `fstat` failure and rename failure/reopen behavior. | **COVERED** these specific file-rotation failure sites. They do not prove failure handling for a native file write after logger setup or `ft_logger` lifecycle rollback. |
| `test_logger_configuration_reports_operation_errors` in `test_logger_control.cpp` | On a live instance, checks errors for invalid file/rotation/remote/context/query operations and successful async-metrics recovery. | **COVERED** listed active-instance operation errors; not lifecycle initialization or destroy state. |

Direct search across logger-prefixed tests found no body asserting `ft_logger::initialize()` twice, self-copy/self-move, uninitialized-source aborts, destroyed-source propagation, fresh/repeated destroy, destroy/reinitialize on one instance, destroyed-state error queries, or uninitialized error-accessor aborts. The logger context guard's many `initialize(copy/move)` tests concern `ft_log_context_guard`, not `ft_logger`; they do not count for this class.

## Confirmed uncovered cases

Each row below merits a separate `FT_TEST`. When a row mentions expected behavior, that behavior follows `logger.cpp` or the explicit lifecycle/error contract in `Libft/AGENTS.md`; no matching logger test body was found.

| ID | State/method | One-test assertion | Evidence / reason it is missing |
|---|---|---|---|
| LOG-L01 | initialized → `initialize()` | Second base initialization triggers lifecycle abort. | `logger.cpp` has the explicit already-initialized abort; no matching death test in logger-prefixed tests. |
| LOG-L02 | distinct uninitialized source → copy initialize | Copy initialization with a different uninitialized logger as source aborts. | Source guard in `initialize(const ft_logger&)`; no matching body. This must use two objects: the `this == &other` self-copy return precedes the state guard, so self-copy on an uninitialized object is a different behavior. |
| LOG-L03a | distinct uninitialized source → `initialize(ft_logger&&)` | Rvalue initialization with a different uninitialized logger as source aborts. | Source guard in `initialize(ft_logger&&)`; no matching body. Use two objects because self-move return precedes the source-state guard. |
| LOG-L03b | distinct uninitialized source → `move(ft_logger&)` | Explicit `move` with a different uninitialized logger as source aborts. | `move()` forwards to the rvalue initialization overload; no matching body for this public entry point. Keep it a separate registration from LOG-L03a. |
| LOG-L04 | live self-copy | `initialize(self)` succeeds without changing error, registration, safety, or logging behavior. | Self-identity fast path exists; no self-copy test. |
| LOG-L05 | live self-move | `move(self)` succeeds without losing registration, mutex, or logging state. | Move overload has a self-identity no-op; no self-move test. |
| LOG-L06 | destroyed copy source | Copy initialize from a destroyed source succeeds with destination in destroyed state. | Explicit destroyed-source branch; no matching body. **Local MISSING candidate, outside the parent accepted slice pending final QA:** copy `_last_error` propagation conflicts with the AGENTS contract. |
| LOG-L07 | destroyed move source | Move initialize from a destroyed source propagates destroyed state and leaves source in documented destroyed state. | Move implementation transfers state and resets source; no matching body. |
| LOG-L08a | fresh → `destroy()` | Destroy on a never-initialized logger returns success and leaves its uninitialized state unchanged. | `release_instance` early-return behavior; no direct fresh-destroy body assertion. |
| LOG-L08b | destroyed → `destroy()` | Destroy a logger twice after a successful initialized destroy; both calls return success and leave it destroyed. | `release_instance` early-return behavior; no direct repeated-destroy body assertion. This is distinct from fresh destroy and from LOG-L10 reinitialize. |
| LOG-L10 | destroyed → destroy then initialize | After a successful destroy, same instance can initialize and log; the new lifecycle is usable. | `initialize()` permits destroyed state; no same-instance sequence exists in the logger tests. This is the existing service-ledger LOG-L10 behavior. |
| LOG-L11 | fresh configured `initialize(path,...)` success | On a fresh, uninitialized logger, the configured overload successfully sets up the requested file/level and can emit to it. | Logger tests call the configured overload only with the empty-path failure. File tests exercise free configuration APIs, not this `ft_logger` overload. This must use a fresh object because the overload's base `initialize()` aborts when called on an already initialized instance. **Local MISSING candidate, outside the parent accepted slice pending final QA.** |
| LOG-L12 | uninitialized → `get_error()` | Error query aborts. | Required by `Libft/AGENTS.md`; no `ft_logger` uninitialized accessor death test found. |
| LOG-L13 | uninitialized → `get_error_str()` | Error string query aborts. | Separate public method required by same contract; no matching body. |
| LOG-L14 | destroyed → `get_error()` | After a successful destroy, `get_error()` is valid and reports the status published by that destroy (success in this case). | Required by `Libft/AGENTS.md`; no after-destroy `ft_logger` query assertion found. Do not expect a pre-destroy error to survive a successful destroy. |
| LOG-L15 | destroyed → `get_error_str()` | After a successful destroy, `get_error_str()` is valid and matches the status published by that destroy (success in this case). | Separate public method; no matching assertion. Do not expect stale pre-destroy text. |
| LOG-L16 | uninitialized → `enable_thread_safety()` | Verify the documented result and mutex state. | **PROVISIONAL, not included in the missing count.** The implementation returns `FT_ERR_NOT_INITIALISED`, while generic lifecycle guidance and the per-method contract need reconciliation before this expected behavior is a test requirement. |
| LOG-L17 | destroyed → `enable_thread_safety()` | Verify the documented result and mutex state. | **PROVISIONAL, not included in the missing count.** The implementation returns `FT_ERR_NOT_INITIALISED`; confirm destroyed-state behavior separately from the uninitialized case. |
| LOG-L18 | no mutex → `disable_thread_safety()` | Returns success, remains not thread-safe, and keeps instance usable. | Implementation has a no-mutex success branch; existing toggle test only disables after a successful enable. |
| LOG-O3a | live file sink → negative native write | A `su_set_write_syscall_hook` that returns a negative result causes `ft_logger` emission to report `FT_ERR_IO`; verify later registered sinks still run and reset the hook before cleanup. | New case from source review. `test_logger_file_sink_uses_system_utils_write` only uses a partial-positive hook and asserts eventual successful write; rotation tests cover `fstat`/rename failures, not file write failure. `logger_write_file_unlocked` maps a negative `su_write` result to `FT_ERR_IO`, and the hook is deterministic. |

**Note on IDs:** `LOG-L10` preserves the old service-ledger ID for destroy/reinitialize. Successful configured initialization and destroy/reinitialize are distinct overload/state outcomes.

## Provisional failure-site cases

These look like independent checks from source review, but require a deliberate failure seam or a finalized error/cleanup contract before promotion to MISSING. Keep them out of the confirmed-missing count for now.

| ID | Failure site | Candidate assertion | Why unresolved |
|---|---|---|---|
| LOG-P01 | Thread-safety mutex allocation failure during `enable_thread_safety()` | Returns `FT_ERR_NO_MEMORY`, keeps logger usable and not thread-safe; retry enables safety. | `new(std::nothrow)` path exists, but no logger-specific allocation hook/test body was found. |
| LOG-P02 | Recursive-mutex initialization failure during enable | Returns native setup error; frees partial mutex and permits retry. | No deterministic `pt_recursive_mutex::initialize()` failure seam found in logger tests. |
| LOG-P03 | Copy initialization fails while copying enabled thread-safety state | Destination ends destroyed, source remains unchanged; retry succeeds. | Relies on LOG-P01/P02 seam; current copy/move test only verifies successful safety copy. |
| LOG-P04 | Move initialization global-mutex lock failure | Source/destination/global registration remain coherent and retry can transfer. | `pthread_mutex_lock(&g_logger_mutex)` failure branch exists; no injectable seam identified. |
| LOG-P05 | Destroy global-mutex lock failure | Returns `FT_ERR_INTERNAL` and preserves/reports state according to contract. | Error path exists in `release_instance`; no failure hook, and cleanup contract for this global synchronization failure is not established by tests. |
| LOG-P06 | Destroy failure while disabling owned recursive mutex | Cleanup completes, fields/state are correct, first error is returned. | Mutex-destroy failure requires native failure injection; no logger test seam found. |
| LOG-P07 | Runtime close failure during destroy of registered logger | Error and global registration/runtime state are coherent; cleanup can be retried if promised. | `logger_begin_runtime_close` can report error; failure injection and retry contract were not located. |
| LOG-P08a | Sink registration allocation failure at registration-object allocation | Registration reports `FT_ERR_NO_MEMORY`, keeps existing registrations intact, and succeeds on retry. | `logger_add_sink_locked` allocates `s_log_sink_registration`; no deterministic allocation seam/body assertion found. Fixed capacity is not involved. |
| LOG-P08b | Sink registration allocation failure during registry growth | Registry reports allocation failure without losing prior registrations, then accepts a retry. | `g_sinks.push_back` reports its error; no deterministic growth-allocation seam/body assertion found. Distinct site from registration-object allocation. |
| LOG-P09 | Logger teardown with an in-flight producer | Producer and shutdown complete without lost/duplicated callback or stale access. | Current async tests cover in-flight sink callback and global replacement/drain, but not a deterministic producer-vs-`ft_logger::destroy()` race. Clarify whether the API promises concurrent direct instance operations; README asks callers to synchronize direct calls with lifecycle operations. |

## Strengthen an existing test (not an additional missing case)

| ID | Existing body | Assertion to strengthen | Count treatment |
|---|---|---|---|
| LOG-L09 | `test_logger_failed_configuration_preserves_existing_runtime` in `test_logger_control.cpp` | The current body uses an empty path and verifies failure reporting plus preservation of the old runtime. Also verify the failed logger's destroyed state and successful retry on the same instance, while keeping the existing runtime-preservation assertions. | Strengthen existing body; exclude from missing and provisional counts. |

## Dedupe and lineage

- The earlier grouped service ledger marked **LOG-L10** “destroy `ft_logger`, initialize the same instance, then prove fresh usable state without stale global pointer or sink registration.” That remains one confirmed missing case (LOG-L10 above). It is not the same behavior as fresh `destroy()` (LOG-L08a) or repeated destroy after destruction (LOG-L08b).
- The service ledger's **LOG-O3** was grouped as post-setup write/flush failure. Root/source review confirmed a deterministic `su_set_write_syscall_hook` seam and a missing negative file-write case. The confirmed new test is **LOG-O3a** below; no file-sink flush path was found, so retire the flush half. `test_logger_file_sink_uses_system_utils_write` only validates partial-positive writes.
- **LOG-O4** fixed sink-registry capacity is retired: source/test evidence does not establish a fixed cap. The provisional LOG-P08a/b cases concern allocation failures at actual allocation sites, not capacity, and remain unresolved until deterministic hooks are validated.
- A test of `ft_log_context_guard` copy/move/reinitialize does not cover `ft_logger` copy/move. Likewise, tests of the internal `s_log_field` and `s_log_sink` mutex helpers do not establish logger-owned mutex behavior.

## Count summary

- Parent accepted slice: 16 MISSING (15 lifecycle cases plus LOG-O3a) and 12 PROVISIONAL (10 failure-site candidates plus LOG-L16/L17). The local checklist has two further MISSING candidates, LOG-L06 and LOG-L11, held outside that slice pending final QA.
- Strengthen-existing rows: one, LOG-L09; it adds no unique test case to the denominator.
- Covered evidence table: nine entries, including individual methods and failure outcomes; these are excluded from missing totals.
- The previous method-level version had 18 missing and 9 provisional entries. Splitting fresh versus repeated destroy and rvalue initialization versus explicit `move` adds two unique registrations. Promoting the hooked negative file-write behavior from LOG-O3 adds one more confirmed missing registration. LOG-L09 strengthens the existing empty-path failure test and adds no new unique behavior; LOG-L10 keeps its historical reinitialize ID. Retiring fixed-capacity LOG-O4 removes that candidate; the two explicit allocation-site candidates replace it only provisionally. Subsequent contract/source QA moved LOG-L16/L17 to provisional and held LOG-L06/LOG-L11 outside the parent accepted slice pending final review.
- **Parent-ledger effect:** the prior durable 239-case baseline contains two Logger missing roots: historical LOG-L10 and LOG-O3. The bounded parent count accepts 16 unique Logger MISSING cases, including LOG-L10 and its replacement negative-write detail LOG-O3a; it also records LOG-L09 as a strengthen-existing item. LOG-L06 and LOG-L11 are local candidates pending final QA, not included in the parent total. LOG-O4's fixed-capacity assumption is retired. Do not add provisional allocation candidates or L09 to confirmed-missing totals.
- **Source/contract discrepancy to resolve while implementing LOG-L06:** `Libft/AGENTS.md` requires source `_last_error` propagation for copy/move state propagation. The destroyed-source branch of `initialize(const ft_logger&)` sets destination state to destroyed and returns without copying the source error. LOG-L06 should first assert the destroyed-state behavior; diagnostic propagation is a separate conformance question and must not be silently claimed covered.

## Sources inspected

- `Libft/AGENTS.md`, lifecycle and `_last_error` contracts.
- `Libft/Modules/Logger/logger.hpp`, `logger.cpp`, and `Modules/Logger/README.md`.
- All logger-prefix test files under `Libft/Test/Test`: `test_logger.cpp`, `test_logger_async_logging.cpp`, `test_logger_context_push_field.cpp`, `test_logger_control.cpp`, `test_logger_file.cpp`, `test_logger_lock_contention.cpp`, `test_logger_network.cpp`, `test_logger_sink.cpp`, and `test_logger_syslog.cpp`.
- Matching FT_TEST bodies cited inline in the evidence table.
