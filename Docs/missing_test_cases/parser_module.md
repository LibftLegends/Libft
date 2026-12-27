# Parser module static test coverage audit

[Parser owner states draft registrations](parser_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

## Scope and status rules

This audit maps public declarations in `Libft/Modules/Parser/document_backend.hpp` and `dom.hpp` to lifecycle owners, implementation state, and actual FT_TEST bodies across `Libft/Test/Test`. Statuses are COVERED, STRENGTHEN, MISSING, or PROVISIONAL. No code/tests/builds were changed. Each MISSING row below is one independently runnable, normal supported scenario. Rows use ordinary errors and deterministic test-only allocation hooks; no exploit or vulnerability reproduction fixtures are proposed.

## Public declarations and lifecycle owners

| Public type / declaration group | Lifecycle ownership/state | Public overloads / operations | Existing FT_TEST sources |
|---|---|---|---|
| `ft_document_source` / `ft_document_sink` abstract bases | Own optional `pt_recursive_mutex*`; `_initialised_state` 0/1/2. Base initialize/destroy and safety, lock/unlock are shared by derived backends. | `initialize`, `destroy`, `enable_thread_safety`, `disable_thread_safety`, `is_thread_safe`, `lock`, `unlock`, virtual `read_all` / `write_all`. | `test_parser_document_backend.cpp`; base-reference virtual lifecycle/lock test. |
| `ft_file_document_source` / `_sink` | Inherit base state/mutex; own `_path` `ft_string`; override init/destroy. | `initialize`, `destroy`, `set_path`, `get_path`, `read_all` / `write_all`. | Same backend test file. |
| `ft_memory_document_source` / `_sink` | Inherit base state/mutex; source borrows data pointer/length; sink borrows storage pointer. They inherit base `initialize`; override `destroy`. | `destroy`, set/get data or storage, read/write. | Same backend test file. |
| `ft_http_document_source` / `_sink` (`NETWORKING_HAS_OPENSSL`) | Inherit base state/mutex; own endpoint strings and SSL flag; override init/destroy. | `initialize`, `destroy`, `configure` (host/path/SSL/port), endpoint getters, read/write. | Same backend test file under OpenSSL and transport-test compile guards. |
| `ft_dom_node` | Lifecycle class: owns strings, child/attribute vectors, optional recursive mutex, state. | initialize/destroy, safety/lock, type/name/value accessors and setters, children, attributes, child lookup. | `test_parser_dom.cpp`. |
| `ft_dom_document` | Lifecycle class: owns root pointer and optional mutex/state. | initialize/destroy, safety/lock, set/replace/get root, clear. | `test_parser_dom.cpp`; bridge tests also use documents. |
| `ft_dom_validation_report` | Lifecycle class: owns errors vector, mutex/state, valid flag, `_last_error`. | initialize/destroy, safety/lock, get error/string, reset, mark valid/invalid, valid/errors, add error. | `test_parser_dom.cpp`. |
| `ft_dom_schema` | Lifecycle class: owns rule vector, mutex/state, `_last_error`. | initialize/destroy, safety/lock, error/string, add rule, validate. | `test_parser_dom.cpp`. |
| `ft_dom_schema_rule`, `ft_dom_validation_error` | Value structs with member `ft_string`s; no class `_initialised_state` or mutex. Public initialize/destroy helpers are member-value lifecycle, not class state-machine rows. | schema rule copy/move initialize + destroy; validation error copy initialize + destroy. | exercised indirectly in schema tests; no dedicated lifecycle FT_TEST. |
| Free DOM/bridge helpers | No owned class lifecycle state. | `ft_dom_find_path`; JSON/XML/YAML conversion bridge functions declared in module bridge headers. | `test_parser_dom.cpp` conversion and path tests. |

Special copy/move constructors and assignment are explicitly deleted for lifecycle classes. Historical “DOM/report/schema move/copy” cases are not applicable to those special members; do not infer missing tests for deleted APIs. `ft_dom_schema_rule` has separate `initialize` overloads, but its contract is a value record without its own state byte and should be audited independently if that surface is in scope.

## Current FT_TEST evidence and deterministic failures

- `test_dom_node_destroy_releases_storage_and_allows_reinitialization` asserts initialized node content is cleaned and reinitializes with empty value/attributes (`test_parser_dom.cpp:97–114`). `test_dom_node_attribute_growth_failure_keeps_keys_and_values_aligned` proves a CMA cap causes `FT_ERR_NO_MEMORY`, arrays stay aligned, and retry/update succeeds (`:70–94`).
- `test_dom_schema_reuses_report_and_validates_existing_rules_without_allocating` proves report reuse and validation success (`test_parser_dom.cpp:182–211`). `test_dom_schema_propagates_diagnostic_allocation_failure` uses `cma_set_alloc_limit(1)`, checks schema/report errors and retry (`:213–234`). Missing/type mismatch reports are asserted in neighboring schema FT_TESTs.
- `test_parser_document_backends_share_lifecycle_and_lock_through_base_references` uses memory source/sink via base references, enables safety, locks/unlocks, destroys, asserts safety false, reinitializes, and checks reset payload pointers/length (`test_parser_document_backend.cpp:50–83`).
- `test_parser_file_document_backend_adopts_binary_data_and_preserves_output_on_failure` covers binary NUL/CRLF payloads, output preservation on CMA allocation failure, successful retry, empty write/read and file I/O error, then destroy/reinitialize/path reset (`test_parser_document_backend.cpp:85–142`).
- `test_parser_memory_backends_preserve_binary_storage_on_failure` asserts counted embedded-NUL read, null+nonzero read/write argument errors, and storage preservation (`test_parser_document_backend.cpp:144–166`).
- OpenSSL configuration coverage (`test_parser_http_backend_configuration_preserves_previous_endpoint_on_failure`) verifies invalid empty endpoint outcomes, configuration rollback on allocation cap, invalid sink pointer/length and destroy/reinitialize reset (`test_parser_document_backend.cpp:168–198`). Conditional transport tests cover binary payloads, callback failure/output preservation, endpoint-copy allocation failure and retry (`:248–end`).
- For mutex setup failure, `pt_recursive_mutex_fail_native_allocation_for_test` is declared in `Libft/Modules/PThread/pthread_internal.hpp` and consumed once by `pthread_recursive_mutex.cpp`. This is a deterministic ordinary failure seam; no Parser lifecycle owner currently has a test asserting wrapper cleanup and retry through this hook.
- The backend classes' borrowed pointer fields are non-owning: memory source `set_data` and memory sink `set_storage` only store pointers (`parser_document_backend.cpp`). Keep caller-owned storage alive through read/write; no lifetime violation fixture is needed.

## Accepted missing cases

Each row names one uncovered postcondition. Existing assertions are marked covered below and are not restated as gaps. In particular, node empty initialization plus destroy/reinitialization is covered by PAR-73; initialized backend cleanup/safety/reinitialization by PAR-74/80 and the file/HTTP backend tests; binary and ordinary backend failures by PAR-86/87; and DOM/schema allocation failures and report reuse by PAR-83.

| ID | Status | Historical alias | Exact uncovered postcondition |
|---|---|---|---|
| PR-L01 | MISSING | PAR-75 | The source-verified `ft_dom_node::get_type()` guard aborts on a default, uninitialized node; exercise it with a live local node through the supported lifecycle-abort test harness. Empty initialization and destroyed-node cleanup/reuse are covered by PAR-73. |
| PR-L02 | MISSING | PAR-76 | `ft_dom_document::initialize()` leaves `get_root()==nullptr` before any root is installed. |
| PR-L03 | STRENGTHEN | PAR-76 | In `test_dom_schema_reports_missing_required_nodes` (`test_parser_dom.cpp:263–267`), assert that destroying the populated document leaves test-visible `_root==nullptr` and `_initialised_state==FT_CLASS_STATE_DESTROYED`; public `get_root()` aborts in destroyed state. The body already calls `destroy()`, so this strengthens its assertions. |
| PR-L04 | STRENGTHEN | PAR-77 | In `test_dom_schema_reports_missing_required_nodes` (`test_parser_dom.cpp:263–267`), assert that destroying the populated report clears its diagnostic vector and leaves it destroyed. The body already calls `destroy()`, so this strengthens its assertions. |
| PR-L05 | STRENGTHEN | PAR-78 | In `test_dom_schema_reports_missing_required_nodes` (`test_parser_dom.cpp:263–267`), assert that destroying the schema with rules clears its rule vector and leaves it destroyed. The body already calls `destroy()`, so this strengthens its assertions. |
| PR-L06 | MISSING | PAR-76 | An initialized, destroyed `ft_dom_document` can be initialized again and starts with `_root==nullptr`. |
| PR-L07 | MISSING | PAR-76 | Destruction of a default `ft_dom_document` completes silently under the documented destructor contract. Existing test bodies instantiate this class initialized, so they do not witness the default-state case. |
| PR-L08 | MISSING | PAR-77 | After report destruction, `get_error()` remains valid and reports the stored diagnostic state under the `_last_error` contract. |
| PR-L09 | MISSING | PAR-77 | After report destruction, `get_error_str()` remains valid and reports the stored diagnostic state under the `_last_error` contract. |
| PR-L10 | MISSING | PAR-78 | After schema destruction, `get_error()` remains valid and reports the stored diagnostic state under the `_last_error` contract. |
| PR-L11 | MISSING | PAR-78 | After schema destruction, `get_error_str()` remains valid and reports the stored diagnostic state under the `_last_error` contract. |
| PR-B10 | MISSING | PAR-79 | `ft_file_document_source::destroy()` on an uninitialized instance returns success and preserves uninitialized state. |
| PR-B11 | MISSING | PAR-79 | `ft_file_document_sink::destroy()` on an uninitialized instance returns success and preserves uninitialized state. |
| PR-B12 | MISSING | PAR-79 | `ft_memory_document_source::destroy()` on an uninitialized instance returns success and preserves uninitialized state. |
| PR-B13 | MISSING | PAR-79 | `ft_memory_document_sink::destroy()` on an uninitialized instance returns success and preserves uninitialized state. |
| PR-B14 | MISSING | PAR-79 | Conditional OpenSSL `ft_http_document_source::destroy()` on an uninitialized instance returns success and preserves uninitialized state; no transport request is needed. |
| PR-B15 | MISSING | PAR-79 | Conditional OpenSSL `ft_http_document_sink::destroy()` on an uninitialized instance returns success and preserves uninitialized state; no transport request is needed. |
| PR-B16 | MISSING | PAR-79 | `ft_file_document_source::destroy()` on an already-destroyed instance returns success and preserves destroyed state. |
| PR-B17 | MISSING | PAR-79 | `ft_file_document_sink::destroy()` on an already-destroyed instance returns success and preserves destroyed state. |
| PR-B18 | MISSING | PAR-79 | `ft_memory_document_source::destroy()` on an already-destroyed instance returns success and preserves destroyed state. |
| PR-B19 | MISSING | PAR-79 | `ft_memory_document_sink::destroy()` on an already-destroyed instance returns success and preserves destroyed state. |
| PR-B20 | MISSING | PAR-79 | Conditional OpenSSL `ft_http_document_source::destroy()` on an already-destroyed instance returns success and preserves destroyed state; no transport request is needed. |
| PR-B21 | MISSING | PAR-79 | Conditional OpenSSL `ft_http_document_sink::destroy()` on an already-destroyed instance returns success and preserves destroyed state; no transport request is needed. |
| PR-B22 | COVERED | PAR-79 | Backend initialized-state cleanup, including reset and reinitialization, is asserted by PAR-74/80 and the file/HTTP backend tests; memory backends share the base lifecycle. |
| PR-TS22 | MISSING | PAR-81 | Initialized `ft_dom_node` with owned content: after `destroy()`, assert `_mutex==nullptr` and owned content is cleaned. This checks final state only; no ordering claim is made. |
| PR-TS23 | MISSING | PAR-81 | Initialized `ft_dom_document` with owned root: after `destroy()`, assert `_mutex==nullptr` and test-visible `_root==nullptr`. This checks final state only; no ordering claim is made. |
| PR-TS24 | MISSING | PAR-81 | Initialized `ft_dom_validation_report` with a diagnostic: after `destroy()`, assert `_mutex==nullptr` and errors are cleared. This checks final state only; no ordering claim is made. |
| PR-TS25 | MISSING | PAR-81 | Initialized `ft_dom_schema` with a rule: after `destroy()`, assert `_mutex==nullptr` and rules are cleared. This checks final state only; no ordering claim is made. |
| PR-F26 | MISSING | PAR-91 | Base source mutex outer allocation succeeds but inner native mutex allocation fails: expect `FT_ERR_NO_MEMORY`, null `_mutex`, false safety, then successful retry. |
| PR-F27 | MISSING | PAR-91 | Base sink mutex outer allocation succeeds but inner native mutex allocation fails: expect `FT_ERR_NO_MEMORY`, null `_mutex`, false safety, then successful retry. |
| PR-F28 | MISSING | PAR-91 | DOM node mutex outer allocation succeeds but inner native mutex allocation fails: expect rollback, usable node, then successful retry. |
| PR-F29 | MISSING | PAR-91 | DOM document mutex outer allocation succeeds but inner native mutex allocation fails: expect rollback, root unchanged, then successful retry. |
| PR-F30 | MISSING | PAR-91 | Validation report mutex outer allocation succeeds but inner native mutex allocation fails: expect rollback, diagnostics unchanged, then successful retry. |
| PR-F31 | MISSING | PAR-91 | Schema mutex outer allocation succeeds but inner native mutex allocation fails: expect rollback, rules unchanged, then successful retry. |
| PR-F32 | MISSING | PAR-91 | Base source outer `pt_recursive_mutex` allocation fails through the CMA-backed nothrow `new`: expect `FT_ERR_NO_MEMORY`, null `_mutex`, false safety, then successful retry after setting the cap below `sizeof(pt_recursive_mutex)` and resetting the allocation limit. |
| PR-F33 | MISSING | PAR-91 | Base sink outer `pt_recursive_mutex` allocation fails through the CMA-backed nothrow `new`: expect `FT_ERR_NO_MEMORY`, null `_mutex`, false safety, then successful retry after setting the cap below `sizeof(pt_recursive_mutex)` and resetting the allocation limit. |
| PR-F34 | MISSING | PAR-91 | DOM node outer `pt_recursive_mutex` allocation fails through the CMA-backed nothrow `new`: expect null `_mutex`, false safety, usable node, then successful retry after setting the cap below `sizeof(pt_recursive_mutex)` and resetting the allocation limit. |
| PR-F35 | MISSING | PAR-91 | DOM document outer `pt_recursive_mutex` allocation fails through the CMA-backed nothrow `new`: expect null `_mutex`, false safety, root unchanged, then successful retry after setting the cap below `sizeof(pt_recursive_mutex)` and resetting the allocation limit. |
| PR-F36 | MISSING | PAR-91 | Validation report outer `pt_recursive_mutex` allocation fails through the CMA-backed nothrow `new`: expect null `_mutex`, false safety, diagnostics unchanged, then successful retry after setting the cap below `sizeof(pt_recursive_mutex)` and resetting the allocation limit. |
| PR-F37 | MISSING | PAR-91 | Schema outer `pt_recursive_mutex` allocation fails through the CMA-backed nothrow `new`: expect null `_mutex`, false safety, rules unchanged, then successful retry after setting the cap below `sizeof(pt_recursive_mutex)` and resetting the allocation limit. |

PR-F26..31 test inner native-allocation failure; PR-F32..37 test outer mutex-object allocation failure. Each group covers six distinct mutex owners: base source, base sink, DOM node, DOM document, validation report, and schema. The outer failure is deterministic because the global nothrow `new` overload delegates to CMA and can be rejected with `cma_set_alloc_limit`; the inner failure uses `pt_recursive_mutex_fail_native_allocation_for_test` at `std::malloc(sizeof(std::mutex))`. Backend subclasses share the base source/sink mutex owners. Assert failure rollback and retry only; do not add separate destroy/reinitialize assertions already covered elsewhere.

## Historical reconciliation, held scope, and counts

Historical Parser IDs are `PAR-73..PAR-91` in `Libft/Docs/missing_test_case_count.md` (19 rows). `PAR-73`, `74`, `80`, and `83..87` retain covered evidence; the uncovered portions of `PAR-75..79` and `PAR-81` are replaced by the exact rows above. `PAR-91` is upgraded from provisional to twelve deterministic mutex-setup tests covering the outer wrapper and inner native allocation for each owner. `PAR-82` is N/A for deleted document/node/schema/report special members; value-struct overloads remain separately scoped. `PAR-88..90` remain held MISSING rows, not accepted in this sweep: their broad allocation/boundary claims still need reachable-site and expected ordinary-behavior review. No path-escape or exploit-style fixtures are proposed.

Source-visible allocation census for the held sweep: Parser code has six outer `new (std::nothrow) pt_recursive_mutex()` sites, each with a deterministic CMA rejection path; two direct `cma_malloc` sites (file-source read buffer and memory-sink storage); and one outer `new (std::nothrow) ft_string()` site for DOM attribute lookup. The recursive mutex has one inner native `std::malloc(sizeof(std::mutex))` expression reached by the six owners. `ft_string` and vector internals add nested allocation paths; this census does not claim to count those dependency-level sites exhaustively.

**Accepted count:** 36 independently runnable missing postcondition tests: PR-L01..02 and PR-L06..11 (8), PR-B10..21 (12), PR-TS22..25 (4), and PR-F26..37 (12). Three strengthening tasks (PR-L03..05) add assertions to an existing FT_TEST; PR-B22 is covered. Historical net is **+30 missing rows** after replacing six old MISSING parents (PAR-75..79 and PAR-81); the three old MISSING PAR-88..90 remain held and unchanged. Lifecycle/backend/safety moves from six old MISSING parents to 36 exact missing rows (**+30**); the other/failure bucket retains its three held rows. Thus 36 current missing rows minus six retired parents = **+30 net missing rows**; including the three preserved held rows gives 39 current MISSING rows versus 9 historical MISSING rows (+30 total). The three strengthening rows are tracked separately and are not included in the net missing count.

| Bucket | Covered aliases/rows retained | Strengthen | Accepted missing | Held/provisional | Total accounted |
|---|---:|---:|---:|---:|
| Lifecycle/backend/safety (`PAR-73..82` mapped) | 4 | 3 | 36 | 0 | 43 |
| Other/failure/boundary (`PAR-83..91` mapped) | 5 | 0 | 0 | 3 | 8 |
| **Current accounted rows** | **9** | **3** | **36** | **3 held** | **51** |

The count is static documentation only; HTTP rows are conditional on supported OpenSSL builds. No build/test execution was performed.
