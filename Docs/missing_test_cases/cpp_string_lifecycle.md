# Atomic `ft_string` copy and move checklist

[CPP_class string transfers draft registrations](cpp_class_string_transfers_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: explicit copy/move initialization, `move(ft_string&)`, and the enabled copy/move assignment operators, with their source/destination lifecycle states and failure sites. Constructor-based copy/move is deleted and therefore has no runtime scenario. One row is one independently runnable outcome. Older FT_TEST bodies count as coverage when their assertions establish that outcome, even if the body contains other assertions.

Production reviewed: `Libft/Modules/CPP_class/class_string.hpp`, `cpp_class_string_constructors.cpp`, and `cpp_class_string_methods.cpp`. Contract reviewed: `Libft/AGENTS.md` lifecycle sections “Copy/move style initialization” and “Copy/move safety rules,” plus its ft_string assignment exception. Test bodies reviewed: `test_cpp_class_string_constructors_and_operators.cpp`, `test_cpp_class_string_lifecycle_abort.cpp`, `test_cpp_class_string_assignment.cpp`, `test_cpp_class_string_operator_edges.cpp`, `test_cpp_class_string_allocation_failure_paths.cpp`, and `test_cpp_class_string_mutex_failure_paths.cpp`. Mutex hook reachability checked against `PThread/recursive_mutex.hpp` and `pthread_recursive_lock_mutex.cpp`.

## Countable checklist totals

| Scope | COVERED | UNCOVERED (stable missing) | STRENGTHEN EXISTING | HELD FOR REVIEW | PROVISIONAL | PENDING INJECTION | CONTRACT AMBIGUITY | CONTRACT MISMATCH | Total |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Copy `initialize(const ft_string&)` | 3 | 8 | 0 | 1 | 0 | 1 | 1 | 0 | 14 |
| Move `initialize(ft_string&&)` | 3 | 6 | 1 | 1 | 0 | 1 | 1 | 0 | 13 |
| Direct `move(ft_string&)` | 1 | 6 | 0 | 4 | 0 | 1 | 0 | 4 | 16 |
| Copy assignment | 3 | 3 | 0 | 3 | 0 | 1 | 0 | 4 | 14 |
| Move assignment | 3 | 2 | 1 | 3 | 0 | 1 | 0 | 3 | 13 |
| **Combined** | **13** | **25** | **2** | **12** | **0** | **5** | **2** | **11** | **70** |

`UNCOVERED (stable missing)` means the case is testable with current fixtures/hooks and no inspected body asserts its outcome; these are the pin-ready missing cases. `STRENGTHEN EXISTING` means the operation is already executed in an FT_TEST body and the missing postcondition can be asserted by extending that same body. `HELD FOR REVIEW` cases need contract reconciliation or disjoint fixture design before counting them as stable missing tests. `PENDING INJECTION` means no available deterministic hook can select that branch (for example mutex destruction or the second of two enabled locks). `CONTRACT MISMATCH` identifies behavior where implementation conflicts with AGENTS; `CONTRACT AMBIGUITY` means AGENTS does not settle the expected behavior.

## Pin-ready stable missing IDs

These are the 25 independently runnable cases currently classified `UNCOVERED (stable missing)`: STR-CI03, STR-CI04, STR-CI06, STR-CI07, STR-CI08, STR-CI09, STR-CI11, STR-CI12; STR-MI04, STR-MI05, STR-MI06, STR-MI07, STR-MI08, STR-MI11; STR-M01, STR-M02, STR-M04, STR-M05, STR-M06, STR-M07; STR-CA05, STR-CA10, STR-CA11; STR-MA06, STR-MA11.

## Copy initialization: `initialize(const ft_string&)`

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| STR-CI01 | UNINITIALISED source aborts. | **COVERED** — `test_ft_string_copy_ctor_from_uninitialised_source_aborts` in `test_cpp_class_string_lifecycle_abort.cpp` calls this overload and expects SIGABRT. |
| STR-CI02 | INITIALISED source copied into UNINITIALISED destination; destination has same bytes and INITIALISED state. | **COVERED** — `test_cpp_class_string_initialize_copy_move_paths` asserts successful copy and exact `alpha` value. |
| STR-CI03 | INITIALISED empty source copied into UNINITIALISED destination; result is initialized empty string. | **UNCOVERED** — existing copy cases use nonempty source. |
| STR-CI04 | INITIALISED source copied into DESTROYED destination; destination is reinitialized with source bytes. | **UNCOVERED** — no exact copy-init receiver state case found. |
| STR-CI05 | INITIALISED source copied into INITIALISED destination; old bytes replaced by source bytes. | **COVERED** — `test_cpp_class_string_initialize_replaces_existing_destination`. |
| STR-CI06 | Copy initialization from self succeeds and preserves bytes, capacity, state, and mutex ownership. | **UNCOVERED** — production has `this == &other` early return; no direct assertion. |
| STR-CI07 | DESTROYED source copied into UNINITIALISED destination; destination becomes DESTROYED and inherits source error. | **UNCOVERED** — explicit source-state branch in `cpp_class_string_constructors.cpp`; no matching body. |
| STR-CI08 | DESTROYED source copied into DESTROYED destination; destination remains DESTROYED and inherits source error. | **UNCOVERED** — no matching body. |
| STR-CI09 | DESTROYED source copied into INITIALISED destination; initialized destination is destroyed, then DESTROYED state/error propagate. | **UNCOVERED** — no matching body. |
| STR-CI10 | Successful copy propagates a non-success source `_last_error` to destination. | **HELD FOR REVIEW** — per-object storage currently makes this testable, but AGENTS requires thread-local storage, and the behavior conflicts with initialize's receiver diagnostic write ordering if that contract is enforced. |
| STR-CI11 | Source mutex lock failure returns lock error, leaves source bytes/state unchanged, and leaves destination DESTROYED. | **UNCOVERED** — one initialized source mutex lock is directly injectable with `pt_recursive_mutex_lock_override_error_code`; no copy-init body uses it. |
| STR-CI12 | CMA allocation failure copying a nonempty source returns `FT_ERR_NO_MEMORY`, leaves source intact, and destination DESTROYED; retry succeeds. | **UNCOVERED** — copy calls `cma_malloc(other._capacity + 1)`. `test_cpp_class_string_substr_failure_returns_null` proves the controller can fail `TEST_CMA_FAILURE_ALLOCATE`, but no copy-init body injects this exact site; neighboring append/assign tests inject REALLOCATE instead. |
| STR-CI13 | Replacing INITIALISED destination whose thread-safety cleanup returns an error returns that error and leaves destination DESTROYED. | **PENDING INJECTION** — `initialize` calls `destroy` and returns cleanup error; no deterministic recursive-mutex destroy error hook/test identified. |
| STR-CI14 | Copying from live source with mutex enabled has the documented destination mutex state. | **CONTRACT AMBIGUITY** — AGENTS does not specify whether copy initialization copies thread-safety policy; the existing test enables source mutex but does not check destination mutex. Resolve the contract before adding this case. |

## Move initialization: `initialize(ft_string&&)`

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| STR-MI01 | UNINITIALISED source aborts. | **COVERED** — `test_ft_string_move_ctor_from_uninitialised_source_aborts`. |
| STR-MI02 | INITIALISED source moved into UNINITIALISED destination; destination receives source bytes. | **COVERED** — `test_cpp_class_string_initialize_copy_move_paths` asserts successful move initialization and destination `alpha`. |
| STR-MI03 | After successful move initialization, source remains INITIALISED and empty with cleared data/capacity. | **STRENGTHEN EXISTING** — `test_cpp_class_string_initialize_copy_move_paths` already performs move initialization of `source_value` into `moved_value`; add assertions for `source_value.is_initialised()`, `source_value.size() == 0`, `source_value._data == ft_nullptr`, and `source_value._capacity == 0` there. |
| STR-MI04 | INITIALISED source moved into DESTROYED destination; destination reinitializes with source bytes. | **UNCOVERED** — no exact move-init state case found. |
| STR-MI05 | INITIALISED source moved into INITIALISED destination; old destination value is replaced and source is emptied. | **UNCOVERED** — no matching move-initialize replacement body. |
| STR-MI06 | Move initialization from self succeeds and preserves value/state. | **UNCOVERED** — explicit `this == &other` branch has no dedicated body. |
| STR-MI07 | DESTROYED source moved into UNINITIALISED destination; destination becomes DESTROYED and inherits source error. | **UNCOVERED** — source branch explicitly propagates destroyed state/error. |
| STR-MI08 | DESTROYED source moved into DESTROYED destination; destination remains DESTROYED and inherits source error. | **UNCOVERED** |
| STR-MI09 | DESTROYED source moved into INITIALISED destination; old destination is destroyed and DESTROYED state/error propagate. | **COVERED** — `test_ft_string_explicit_move_from_destroyed_source_propagates_state` in `test_cpp_class_string_operator_edges.cpp` calls `destination.move(source)`. Since this branch delegates to `initialize(ft_string&&)` for the destroyed source, the fixture proves destination cleanup, destroyed-state propagation, and successful reinitialization retry. |
| STR-MI10 | Successful move initialization propagates non-success source `_last_error`. | **HELD FOR REVIEW** — per-object storage currently makes this testable, but AGENTS requires thread-local storage, and the behavior conflicts with initialize's receiver diagnostic write ordering if that contract is enforced. |
| STR-MI11 | Underlying move lock failure returns the lock error, leaves source unchanged, and leaves destination DESTROYED after rollback. | **UNCOVERED** — single source-mutex lock failure is selectable with `pt_recursive_mutex_lock_override_error_code`; no initialize-move body uses it. |
| STR-MI12 | Replacing initialized destination whose thread-safety cleanup fails returns that cleanup error and leaves destination DESTROYED. | **PENDING INJECTION** — no deterministic mutex destroy failure injection identified. |
| STR-MI13 | Move initialization's mutex policy for an enabled source and receiver is explicit and preserved as documented. | **CONTRACT AMBIGUITY** — `move_buffer` transfers only bytes/length/capacity; `move` leaves each object's mutex pointer in place. AGENTS does not specify whether this is the intended policy. |

## Direct `move(ft_string&)`

The contract says UNINITIALISED source aborts, self move succeeds without mutation, DESTROYED source is allowed for propagation and leaves destination DESTROYED, destinations may be UNINITIALISED/DESTROYED/INITIALISED, and failed moves leave destination DESTROYED. Production checks UNINITIALISED source, checks self, propagates DESTROYED source through move initialization, initializes a fresh destination before taking locks, then moves the buffer.

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| STR-M01 | INITIALISED source to self succeeds without changing bytes/state. | **UNCOVERED** — no direct `value.move(value)` assertion; assignment self paths do not call the public move method. |
| STR-M02 | UNINITIALISED source aborts. | **UNCOVERED** — lifecycle tests assert uninitialized source for initialize/move assignment, not direct `move`. |
| STR-M03 | DESTROYED source to initialized destination propagates DESTROYED state to destination. | **COVERED** — `test_ft_string_explicit_move_from_destroyed_source_propagates_state` in `test_cpp_class_string_operator_edges.cpp` directly calls `destination.move(source)` from a DESTROYED source and verifies the destination becomes uninitialized/not live, then retries initialization. |
| STR-M04 | DESTROYED source to uninitialized destination propagates DESTROYED state to destination. | **UNCOVERED** — same explicit allowance; no direct move body. |
| STR-M05 | INITIALISED source to UNINITIALISED destination transfers bytes; destination is initialized, source remains initialized empty. | **UNCOVERED** — direct method path has no body. |
| STR-M06 | INITIALISED source to DESTROYED destination transfers bytes and initializes destination. | **UNCOVERED** |
| STR-M07 | INITIALISED source to INITIALISED destination replaces old bytes and empties source. | **UNCOVERED** |
| STR-M08 | Source-only mutex lock failure leaves source unchanged and returns lock error. | **HELD FOR REVIEW** — overlaps the failure/rollback contract represented by STR-M12/M13; a disjoint assertion set is needed before counting as an independent missing case. |
| STR-M09 | Destination-only mutex lock failure leaves destination unchanged and returns lock error. | **HELD FOR REVIEW** — overlaps the failure/rollback contract represented by STR-M12/M13; a disjoint assertion set is needed before counting as an independent missing case. |
| STR-M10 | Both mutexes enabled: first ordered mutex lock failure returns error without moving either string. | **HELD FOR REVIEW** — first-lock failure is selectable, but separate from M11's unavailable second-lock injection; decide whether this deserves an independent case or folds into rollback mismatch coverage. |
| STR-M11 | Both mutexes enabled: second ordered mutex lock failure releases first lock and leaves both values unchanged. | **PENDING INJECTION** — current constant override fails the first lock every time; an independently selectable second-lock fault seam is not present. |
| STR-M12 | Direct move lock failure from UNINITIALISED receiver leaves receiver DESTROYED as lifecycle contract requires. | **CONTRACT MISMATCH** — `move` initializes destination before taking the source lock and returns on lock failure without destroying it; receiver remains INITIALISED-empty. |
| STR-M13 | Direct move lock failure from INITIALISED receiver leaves receiver DESTROYED as lifecycle contract requires. | **CONTRACT MISMATCH** — implementation returns lock error with destination still INITIALISED and its old buffer intact. |
| STR-M14 | Direct move lock failure leaves source unchanged and retry succeeds. | **HELD FOR REVIEW** — could duplicate M08/M09 source-preservation assertions; retain separately only if a retry outcome is required beyond their per-failure state assertions. |
| STR-M15 | Successful direct move into an INITIALISED receiver sets receiver `get_error()` to `FT_ERR_SUCCESS`. | **CONTRACT MISMATCH** — the callable-method `_last_error` contract requires a write on every exit; the initialized-receiver success path returns `move_buffer` without calling `set_error`. No direct-move FT_TEST asserts diagnostic state. |
| STR-M16 | Direct move lock failure sets receiver `get_error()` to the returned lock error. | **CONTRACT MISMATCH** — each lock-error return in `move` returns the error without calling `set_error`; receiver diagnostic is left stale. The lock override can reach a single lock failure, but no direct-move FT_TEST checks the diagnostic. |

## Copy assignment: `operator=(const ft_string&)`

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| STR-CA01 | UNINITIALISED source aborts. | **COVERED** — `test_ft_string_copy_assign_from_uninitialised_source_aborts`. |
| STR-CA02 | INITIALISED source assigned to INITIALISED destination copies value. | **COVERED** — `test_cpp_class_string_copy_and_move_assignment`. |
| STR-CA03 | INITIALISED source assigned to UNINITIALISED destination must not initialize it under AGENTS assignment rule. | **CONTRACT MISMATCH** — implementation delegates to `initialize(other)`, which initializes destination. No matching test. |
| STR-CA04 | INITIALISED source assigned to DESTROYED destination leaves it DESTROYED under the caller-initializes-first rule. | **CONTRACT MISMATCH** — the ft_string copy-assignment exception permits value semantics; it does not override AGENTS' rule that assignment must not initialize an inactive destination. Implementation delegates to `initialize(other)` and revives it. |
| STR-CA05 | Copy self-assignment of initialized object preserves bytes and succeeds. | **UNCOVERED** — early self branch exists; no exact assertion found. |
| STR-CA06 | DESTROYED source assigned to UNINITIALISED destination yields DESTROYED destination and successful assignment error state. | **HELD FOR REVIEW** — destroyed-source propagation requires DESTROYED destination, while AGENTS requires assignment not to implicitly initialize an inactive receiver; expected misuse semantics need clarification. |
| STR-CA07 | DESTROYED source assigned to DESTROYED destination remains DESTROYED. | **HELD FOR REVIEW** — same destroyed-source versus inactive-receiver contract interaction as CA06. |
| STR-CA08 | DESTROYED source assigned to INITIALISED destination destroys destination and leaves it DESTROYED. | **COVERED** — `test_ft_string_operator_assign_copy_from_destroyed_source_succeeds` in `test_cpp_class_string_operator_edges.cpp` asserts success and that destination is no longer initialized. |
| STR-CA09 | Copy assignment of a source with non-success error state propagates source error. | **HELD FOR REVIEW** — per-object storage currently makes this testable, but AGENTS requires thread-local storage, and assignment delegates to initialize which writes receiver diagnostic before source propagation. |
| STR-CA10 | Source mutex lock failure during assignment preserves source and leaves destination DESTROYED. | **UNCOVERED** — delegated copy-initialize lock path is selectable with the recursive-mutex override; no assignment test targets it. |
| STR-CA11 | Copy allocation failure during assignment preserves source and leaves destination DESTROYED. | **UNCOVERED** — copy assignment delegates into copy-init allocation site; no matching body. |
| STR-CA12 | Destination cleanup failure during assignment is honored and destination is DESTROYED. | **PENDING INJECTION** — no deterministic mutex destroy failure seam/body. |
| STR-CA13 | Assignment from DESTROYED source propagates its `_last_error` to DESTROYED destination. | **CONTRACT MISMATCH** — AGENTS requires source error-state propagation; implementation sets destination error to `FT_ERR_SUCCESS`. |
| STR-CA14 | Copy self-assignment on an UNINITIALISED object rejects the inactive receiver. | **CONTRACT MISMATCH** — AGENTS requires callers to initialize before assignment; implementation returns success at its self-pointer branch before validating state. |

## Move assignment: `operator=(ft_string&&)`

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| STR-MA01 | UNINITIALISED source aborts. | **COVERED** — `test_ft_string_move_assign_from_uninitialised_source_aborts`. |
| STR-MA02 | INITIALISED source assigned to INITIALISED destination transfers value. | **COVERED** — `test_cpp_class_string_copy_and_move_assignment` checks destination content. |
| STR-MA03 | After successful move assignment, source remains initialized and empty. | **STRENGTHEN EXISTING** — `test_cpp_class_string_copy_and_move_assignment` already performs move assignment of `temporary_value` into `right_value`; add assertions for `temporary_value.is_initialised()`, `temporary_value.size() == 0`, `temporary_value._data == ft_nullptr`, and `temporary_value._capacity == 0` after assignment. |
| STR-MA04 | INITIALISED source assigned to UNINITIALISED destination must not initialize it under AGENTS assignment rule. | **CONTRACT MISMATCH** — implementation delegates to `initialize(std::move(other))`, which initializes destination. |
| STR-MA05 | INITIALISED source assigned to DESTROYED destination leaves it DESTROYED under the caller-initializes-first rule. | **CONTRACT MISMATCH** — the ft_string move-assignment exception permits value semantics; it does not override AGENTS' rule that assignment must not initialize an inactive destination. Implementation delegates to `initialize(std::move(other))` and revives it. |
| STR-MA06 | Move self-assignment of initialized object preserves bytes and succeeds. | **UNCOVERED** — source-level self branch has no matching body. |
| STR-MA07 | DESTROYED source assigned to UNINITIALISED destination yields DESTROYED destination. | **HELD FOR REVIEW** — destroyed-source propagation requires DESTROYED destination, while AGENTS requires assignment not to implicitly initialize an inactive receiver; expected misuse semantics need clarification. |
| STR-MA08 | DESTROYED source assigned to DESTROYED destination remains DESTROYED. | **HELD FOR REVIEW** — same destroyed-source versus inactive-receiver contract interaction as MA07. |
| STR-MA09 | DESTROYED source assigned to INITIALISED destination destroys destination and leaves it DESTROYED. | **COVERED** — `test_ft_string_operator_assign_move_from_destroyed_source_succeeds` in `test_cpp_class_string_operator_edges.cpp` asserts success and that destination is no longer initialized. |
| STR-MA10 | Move assignment propagates non-success source error state on successful move. | **HELD FOR REVIEW** — per-object storage currently makes this testable, but AGENTS requires thread-local storage, and assignment delegates to initialize which writes receiver diagnostic before source propagation. |
| STR-MA11 | Source mutex lock failure during assignment preserves source and leaves destination DESTROYED. | **UNCOVERED** — delegated move-init lock site is selectable with the recursive-mutex override; no assignment-specific failure body. |
| STR-MA12 | Destination cleanup failure during move assignment is honored and leaves destination DESTROYED. | **PENDING INJECTION** — no mutex destroy failure injection seam/body. |
| STR-MA13 | Move assignment from DESTROYED source propagates its `_last_error` to DESTROYED destination. | **CONTRACT MISMATCH** — AGENTS requires source error-state propagation; implementation sets destination error to `FT_ERR_SUCCESS`. |

## Source/implementation contract mismatches

- `Libft/AGENTS.md` says assignment/value operations must not implicitly initialize an uninitialized lifecycle object. Both `operator=(const ft_string&)` and `operator=(ft_string&&)` delegate to `initialize(...)` for a live source, which initializes an uninitialized destination. Decide whether to change implementation or document a narrow ft_string assignment exception; then add one test for each overload if contract remains strict.
- AGENTS explicitly allows DESTROYED sources for copy/move propagation and requires the destination to become DESTROYED; direct `ft_string::move` implements that propagation. However, on lock errors it can leave destination initialized (fresh receiver) or initialized with its old value (initialized receiver), contrary to the rule that failed copy/move paths leave destination DESTROYED. Those two failure outcomes remain contract mismatches.
- The ft_string copy/move assignment exception allows value-semantic operators; it does not exempt them from the general rule that assignment must not implicitly initialize an inactive destination. The live-source to UNINITIALISED and live-source to DESTROYED cases are therefore tracked as mismatches, while the initialized-destination success cases remain covered.
- AGENTS asks copy/move source state to propagate. Copy/move initialization does propagate `get_error()` for successful source state and destroyed-source branches; assignment destroyed-source branches set destination error to success. No current body checks non-success source error propagation for these overloads.
- AGENTS' `_last_error Contract` also says the diagnostic is `static thread_local`; `ft_string` currently declares `_last_error` as a per-object field. With current per-object storage, CI10/MI10-style source-diagnostic propagation can be tested using `source.set_error(code)` and `destination.get_error()`. If the thread-local requirement is enforced, current copy/move initialize ordering (`this->initialize()` before `other.get_error()`) would overwrite the shared diagnostic before it can be propagated. Resolve this contract interaction before pinning source-error cases as stable expected behavior.
- Direct `ft_string::move` returns the move or lock status but does not call `set_error` on the normal initialized-receiver success path or its lock-error exits. STR-M15/M16 capture this separate callable-method diagnostic mismatch; the move-initialize wrapper does set its own diagnostic after `move` returns.

## Failure-injection reachability and limits

| Failure site | Reachability / current evidence |
|---|---|
| Copy initialization CMA allocation | Reachable: copy allocates with `cma_malloc(other._capacity + 1)`. `test_cpp_class_string_substr_failure_returns_null` injects `TEST_CMA_FAILURE_ALLOCATE` and proves the allocate hook; `test_cpp_class_string_append_reports_allocation_failure` and `...assign_reports_allocation_failure` inject `TEST_CMA_FAILURE_REALLOCATE`, which is not the copy-init allocation site. No copy-init body currently injects it. |
| Copy initialization source mutex lock | Reachable: test build exposes `pt_recursive_mutex_lock_override_error_code` and `pt_recursive_mutex_lock_if_not_null` consumes it. No copy-init body injects it. |
| Move source/destination mutex lock | Reachable for a single chosen lock with the global recursive lock override; no string move body currently does so. |
| Move second lock while both source and destination mutexes exist | Not independently reachable with current constant override because the first actual lock always fails. A null first mutex is not an acquisition; the test must prove the first lock succeeded before forcing the second to fail. Needs fail-on-Nth-lock seam or selected-mutex wrapper. |
| Destination thread-safety mutex destruction during replacement | No deterministic recursive mutex destroy error hook located. Do not count ordinary allocation failure or lock override as this cleanup failure. |
| String subcall initialization after fresh state reset | `initialize()` itself performs no allocation; for copy overload, the only fallible work after source lock is allocation. For move overload, delegated `move` has mutex lock failure sites but no buffer allocation. |

## Alias and callable-guard evidence

- The lifecycle overload source guards are directly invoked by `test_ft_string_copy_ctor_from_uninitialised_source_aborts`, `test_ft_string_move_ctor_from_uninitialised_source_aborts`, `test_ft_string_copy_assign_from_uninitialised_source_aborts`, and `test_ft_string_move_assign_from_uninitialised_source_aborts` in `test_cpp_class_string_lifecycle_abort.cpp`. Despite “ctor” in the names, those bodies call `initialize(const ft_string&)`, `initialize(ft_string&&)`, or assignment; the C++ copy/move constructors are deleted.
- Self aliases for lifecycle methods remain separate obligations: STR-CI06 (copy initialize), STR-MI06 (move initialize), STR-M01 (direct move), STR-CA05/CA14 (copy assignment on initialized/uninitialized receiver), and STR-MA06 (move assignment on initialized receiver). No existing body directly calls these self forms.
- `test_cpp_class_string_self_append_preserves_source`, `test_cpp_class_string_self_append_reuses_reserved_storage`, `test_cpp_class_string_raw_append_rebases_a_slice_when_growing`, `test_cpp_class_string_raw_assign_supports_overlap_and_preserves_failed_destination`, and `test_cpp_class_string_raw_assign_rebases_alias_after_growth` cover append/assign alias cases. They are different methods and are not counted as copy/move lifecycle coverage.
- Cross-prefix lifecycle evidence in `test_cpp_class_string_operator_edges.cpp` covers STR-M03 and STR-MI09 through `test_ft_string_explicit_move_from_destroyed_source_propagates_state`, and STR-CA08/STR-MA09 through `test_ft_string_operator_assign_copy_from_destroyed_source_succeeds` and `test_ft_string_operator_assign_move_from_destroyed_source_succeeds`, respectively.
- `test_cpp_class_string_proxy_assignment_can_retry_after_copy_failure` uses `operator=(const ft_string_proxy&)`; it does not cover `operator=(const ft_string&)` allocation failure or the copy-initialize `cma_malloc` site.

No source, test, or build files were changed; this file is the requested durable checklist. No tests/builds were run.
