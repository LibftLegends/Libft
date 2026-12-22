# SCMA handle accessor lifecycle test count

**Implemented and passed on Linux, 2026-12-18** — SACC-L04, L11, L13–15, L17, L41–43 and L45. [Results and fixes](../review_checkpoint.md#scma-accessor-tests) supersede the historical findings below.

The [accessor and proxy follow-up](scma_accessor_proxy_followup.md) admits SACC-L11, SACC-L43 and SACC-L45 as contract regressions and documents additional lifecycle guards. Counts below describe the earlier audit.

Scope: public lifecycle and lifecycle-state behavior of `scma_handle_accessor<T>` only. Proxies and ordinary binding/read/write/access cases are excluded; their existing `ACC-*` rows remain in `allocators.md`. This is a source and test-body review. No source, test, or build files were changed; no tests/builds were run.

## Source contract and test evidence

The implementation is inline in `Modules/SCMA/SCMA.hpp`. Default construction sets the handle sentinel and state to uninitialised. `initialize()` rejects an already initialized object by lifecycle abort, then calls `scma_mutex_lock`; a lock error sets destroyed state and `FT_ERR_SYS_MUTEX_LOCK_FAILED`. `initialize(handle)` calls that initializer, then binds; invalid or stale binding destroys the accessor and restores the binding error. `destroy()` is a no-op success unless initialized; a mutex lock error leaves the object initialized, while success clears the handle and marks destroyed. The destructor calls `destroy()` only for initialized state and preserves the prior thread-local error. `move()` self-move is success; an uninitialized source aborts; a destroyed source propagates destroyed state; an initialized source transfers handle/state and becomes destroyed.

The deterministic lock override `pt_recursive_mutex_lock_override_error_code` is available and is used by `test_scma_mutex_failure.cpp`. Thus lock-failure branches in accessor `initialize()` and `destroy()` are reachable on native Windows. Current accessor-specific evidence includes `test_scma_accessor_destructor_survives_mutex_lock_failure`, which reaches destructor cleanup with the override set but does not assert the surviving accessor state/error (the object is being destructed). The generic `test_scma_initialize_mutex_lock_failure` covers SCMA runtime initialization, not the accessor method and is not duplicate accessor evidence.

## Stable lifecycle cases

| ID | One behavior to assert in one runnable `FT_TEST` | Status | Existing evidence / residual |
|---|---|---|---|
| SACC-L01 | Default construction starts uninitialised. | PROVISIONAL | Constructor source sets the uninitialised state. `test_scma_accessor_uninitialised_is_initialised_aborts` and related default-object guard bodies show uninitialised use aborts, but none directly asserts `_initialised_state` before initialization. Do not duplicate those guard cases as evidence of a separate explicit-state assertion. |
| SACC-L02 | `initialize()` succeeds from uninitialised state and yields initialized/unbound. | COVERED | `test_scma_accessor_initialize_destroy_reinitialize_success`; assertions include `is_initialised()`. |
| SACC-L03 | `initialize()` on initialized object aborts. | COVERED | `test_scma_accessor_initialize_twice_aborts`. |
| SACC-L04 | `initialize()` lock failure yields destroyed state/error; after clearing failure, initialization retries. | MISSING | Source branch is deterministic via lock override. No accessor-specific body asserts rollback and retry. |
| SACC-L05 | `initialize(handle)` with active handle succeeds bound. | COVERED | `test_scma_accessor_initialize_with_handle_binds`. |
| SACC-L06 | `initialize(handle)` with invalid handle returns error and leaves the accessor destroyed, permitting plain initialize. | COVERED for returned error and retry | `test_scma_accessor_initialize_invalid_handle_sets_error_and_unbinds`; add a direct destroyed-state assertion before retry. |
| SACC-L07 | `initialize(handle)` with inactive/stale handle destroys partial initialization and permits later initialization. | DRAFTED | `test_scma_accessor_initialize_with_inactive_handle_leaves_destroyed_state`; registered/body inspected, unrun. |
| SACC-L08 | `destroy()` on uninitialized object succeeds. | COVERED | `test_scma_accessor_uninitialised_destroy_returns_success`. |
| SACC-L09 | `destroy()` on initialized object clears handle and enters destroyed state. | COVERED | `test_scma_accessor_initialize_destroy_reinitialize_success` checks destroy and cleared handle fields. |
| SACC-L10 | Repeated `destroy()` on destroyed object succeeds. | COVERED | `test_scma_accessor_destroy_is_idempotent_in_uninitialised_and_destroyed_states`. |
| SACC-L11 | `destroy()` mutex-lock failure reports error and leaves initialized state usable for retry. | PROVISIONAL | Production returns early and retains initialized state, while `Libft/AGENTS.md` requires cleanup to continue after failure. Resolve the contract/implementation discrepancy before specifying a test result. |
| SACC-L12 | `initialize()` succeeds after successful destroy. | COVERED | `test_scma_accessor_initialize_destroy_reinitialize_success`. |
| SACC-L13 | `move()` transfers initialized source into uninitialized destination; source becomes destroyed. | MISSING | No live-source move assertion found. |
| SACC-L14 | `move()` transfers initialized source into initialized destination after replacing destination state. | MISSING | No live-source/initialized-destination assertion found. |
| SACC-L15 | Self-`move()` succeeds and leaves initialized handle/state intact. | MISSING | Implementation has a special self path; no accessor self-move test found. |
| SACC-L16 | `move()` from destroyed source into initialized destination propagates destroyed state/error and destination can reinitialize. | DRAFTED | `test_scma_accessor_move_from_destroyed_source_propagates_destroyed_state`; registered/body inspected, unrun. |
| SACC-L17 | `move()` from destroyed source into uninitialized destination propagates destroyed state/error. | MISSING | Existing drafted move case uses an initialized destination; no uninitialized-destination case found. |
| SACC-L18 | `move()` from uninitialized source aborts. | DRAFTED | `test_scma_accessor_move_from_uninitialised_source_aborts`; registered/body inspected, unrun. |
| SACC-L19 | `get_error()` is valid in destroyed state and returns retained operation error. | COVERED | `test_scma_accessor_destroyed_state_allows_error_queries`. |
| SACC-L20 | `get_error_str()` is valid in destroyed state and describes retained operation error. | COVERED | Same body checks the error string; retained as a distinct method behavior. |
| SACC-L21 | `get_error()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_get_error_aborts`. |
| SACC-L22 | `get_error_str()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_get_error_str_aborts`. |
| SACC-L23 | Destructor tolerates uninitialized object without abort. | COVERED | `test_scma_accessor_uninitialised_destructor_tolerates_object`. |
| SACC-L24 | Destructor attempts cleanup after lock failure and remains non-aborting. | COVERED | `test_scma_accessor_destructor_survives_mutex_lock_failure`; asserts no abort, not internal destroyed/initialized state after object lifetime. |
| SACC-L25 | Copy construction remains deleted. | COVERED | `test_scma_accessor_copy_constructor_deleted`. |
| SACC-L26 | Move construction remains deleted. | COVERED | `test_scma_accessor_move_constructor_deleted`. |
| SACC-L27 | `is_initialised()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_is_initialised_aborts`. |
| SACC-L28 | `is_initialised()` on destroyed state aborts. | COVERED | `test_scma_accessor_is_initialised_after_destroy_aborts`. |
| SACC-L29 | `bind()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_bind_aborts`. |
| SACC-L30 | `bind()` on destroyed state aborts. | COVERED | `test_scma_accessor_bind_after_destroy_aborts`. |
| SACC-L31 | `is_bound()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_is_bound_aborts`. |
| SACC-L32 | `is_bound()` on destroyed state aborts. | COVERED | `test_scma_accessor_is_bound_after_destroy_aborts`. |
| SACC-L33 | `get_handle()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_get_handle_aborts`. |
| SACC-L34 | `get_handle()` on destroyed state aborts. | COVERED | `test_scma_accessor_get_handle_after_destroy_aborts`. |
| SACC-L35 | `enable_thread_safety()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_enable_thread_safety_aborts`. |
| SACC-L36 | `enable_thread_safety()` on destroyed state aborts. | COVERED | `test_scma_accessor_enable_thread_safety_after_destroy_aborts`. |
| SACC-L37 | `disable_thread_safety()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_disable_thread_safety_aborts`. |
| SACC-L38 | `disable_thread_safety()` on destroyed state aborts. | COVERED | `test_scma_accessor_disable_thread_safety_after_destroy_aborts`. |
| SACC-L39 | `is_thread_safe()` on uninitialized state aborts. | COVERED | `test_scma_accessor_uninitialised_is_thread_safe_aborts`. |
| SACC-L40 | `is_thread_safe()` on destroyed state aborts. | COVERED | `test_scma_accessor_is_thread_safe_after_destroy_aborts`. |
| SACC-L41 | `move()` from initialized source into destroyed destination transfers state and handle. | MISSING | No live-source/destroyed-destination assertion found. |
| SACC-L42 | `move()` from destroyed source into destroyed destination leaves destination destroyed and propagates error. | MISSING | No destroyed-source/destroyed-destination assertion found. |
| SACC-L43 | Self-`move()` on uninitialized accessor follows lifecycle source-state requirements. | PROVISIONAL — contract mismatch | Implementation returns success at the self-check before testing source state. `AGENTS.md` requires an uninitialized source to invoke the lifecycle abort helper before the self-move no-op rule. Keep as an unresolved contract/implementation discrepancy; do not freeze current behavior as expected. |
| SACC-L44 | Self-`move()` on destroyed accessor preserves the appropriate state/error result. | PROVISIONAL | Implementation sets `_last_error` to success at the self-check, while move paths normally propagate source error. Confirm whether self no-op requires preserving prior error or permits clearing it before counting a test. |
| SACC-L45 | Move into initialized destination when its `destroy()` lock fails leaves destination in the contract-required state and source unchanged. | PROVISIONAL — contract mismatch | `destroy()` reports lock failure while retaining initialized state; `move()` returns that error without committing the source. `AGENTS.md` says any copy/move failure leaves destination destroyed. Confirm this contract applies to the accessor, then assert destination state and preserved source. |

## Count and deduplication

- **45** independently assertable lifecycle/state behaviors: **30 COVERED, 3 DRAFTED, 8 MISSING, 4 PROVISIONAL**.
- The three DRAFTED registrations are retained as unrun: SACC-L07, SACC-L16, SACC-L18. They are existing worktree tests, not newly proposed cases.
- The seven confirmed missing scenarios are SACC-L04, SACC-L13, SACC-L14, SACC-L15, SACC-L17, SACC-L41, and SACC-L42. SACC-L11 is provisional because the documented lifecycle contract and implementation disagree on cleanup after lock failure.
- Provisional rows are SACC-L01, SACC-L11, SACC-L43, SACC-L44, and SACC-L45. L11 and L45 are failure-state discrepancies; L43 is an explicit self-move contract/implementation discrepancy.
- `allocators.md` rows ACC-01–ACC-13 summarize overlapping accessor lifecycle and state-guard behaviors. Use this file's SACC IDs as the atomic lifecycle ledger and do not add ACC row totals again. ACC-14 onward concerns binding/operations/proxies, outside this scope. Generic SCMA/runtime tests are not accessor-specific coverage.
- Some current FT_TEST bodies bundle multiple lifecycle transitions (notably first/repeated destroy and reinitialize). Preserve one behavior per new runnable FT_TEST when any draft is refined; a sequence may remain setup for its target assertion, and multiple assertions about that one operation's resulting state may stay together.

## Residual

The deterministic mutex override proves accessor initialize/destroy lock-failure tests are feasible, but neither result-state/retry test exists. A failed destination destroy during `move()` retains initialized state in implementation, conflicting with the general move-failure rule if it applies here. Self-move on an uninitialized source also conflicts with the documented uninitialized-source guard because the implementation checks self first. Destroyed self-move error propagation is unresolved. The default state's field value is source-confirmed but only inferred from existing abort-guard tests, not directly asserted. Current source has no fallible owned mutex inside the accessor; optional thread-safety toggles global SCMA safety and are state-guarded. Other lock-error cases for ordinary `bind`, query, and read/write operations are functional API coverage, not lifecycle cases here. No native-Windows tests were executed in this review.
