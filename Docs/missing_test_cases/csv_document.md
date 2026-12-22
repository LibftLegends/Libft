# `ft_csv_document` lifecycle and guard test cases

The [third implementation batch](lifecycle_implementation_batch_2000.md#csv_document-42) lists 42 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

## Scope and counting rule

This ledger expands the temporary CSV atomic-format rows into distinct public callable/state cases. `COVERED` means an existing FT_TEST body asserts the behavior; `STRENGTHEN` means a relevant body directly exercises the API and outcome but omits important postconditions; `MISSING` means no such body was found, even when ordinary-path behavior is covered elsewhere. `PROVISIONAL` marks a proposed case blocked by a confirmed implementation mismatch or uncertain expected path. Implementation mismatches are called out separately. No production code, tests, builds, or test runs were changed.

Reviewed `Libft/Modules/CSV/csv.hpp`, `csv.cpp`, `Libft/AGENTS.md`, all FT_TEST bodies in `Libft/Test/Test/test_csv.cpp`, and `ft_csv_document` references across `Libft/Test`. Only `test_csv.cpp` contains the class in FT_TEST; `benchmark_csv.cpp` and `check_csv_grammar.cpp` are standalone and were not credited. CSV grammar coverage is broad, but no current body asserts lifecycle guards, destroy/reinitialize state, copy/move state, or destructor cleanup. The test file invokes `destroy()` as cleanup, which proves invocation only.

`ft_csv_document` has `_initialised_state` and owns three lifecycle `ft_vector` members. Generic AGENTS lifecycle rules apply; CSV has no `enable_thread_safety`, mutex, `is_thread_safe`, or other public safety-control method, so the former PAR-64 safety applicability row is not a test case. `get_error()` and `get_error_str()` use the uninitialized-only abort helper, so state 1 queries are expected to return the current thread-local diagnostic; `destroy()` itself sets that diagnostic to success.

The state-abort harness is `test_expect_sigabrt_signal` in `Libft/Test/test_internal.hpp`. On POSIX it uses a child process; on Windows it captures the abort signal and `siglongjmp`s. Keep fixtures caller-owned outside the callback on Windows and avoid non-trivial automatic objects whose cleanup could be bypassed. For operation guards, provide valid indexes, pointers, output strings, sink, and file before callback entry so the state guard is the first behavior under test.

## Lifecycle and initializer transitions

| ID | Status | Callable/state transition | Expected assertion and current evidence |
|---|---|---|---|
| CSVL-01 | STRENGTHEN | `initialize()` state 0 → 2 | success; empty rows, default comma delimiter, no header. `test_csv_document_rejects_unclosed_quote` and `test_csv_document_rejects_malformed_quotes` call no-argument initialize at `Libft/Test/Test/test_csv.cpp:204,215`; neither asserts `row_count()==0`, comma delimiter, or no header before replacement. Strengthen existing fixtures with those default-state assertions. |
| CSVL-02 | MISSING | `initialize()` state 1 → 2 | success; clean empty reusable document. No destroy/reinitialize sequence. |
| CSVL-03 | MISSING | `initialize()` state 2 → abort | `csv.cpp:210–220` uses `errno_abort_lifecycle`; no abort assertion. |
| CSVL-04 | MISSING | `destroy()` state 0 → 0 | success and remains safely destroyable. Existing teardown destroys only initialized documents. |
| CSVL-05 | MISSING | `destroy()` state 1 → 1 | repeated destroy success/idempotence. Existing teardown calls once only. |
| CSVL-06 | STRENGTHEN | `destroy()` state 2 → 1 | clears fields/row metadata, restores comma/no-header defaults, and then guarded read aborts. `Libft/Test/Test/test_csv.cpp` has explicit `destroy()` cleanup calls but none asserts state 1, empty/default metadata, or the subsequent operational abort. Strengthen an existing cleanup fixture. |
| CSVL-07 | MISSING | destructor from state 0 | silent no-op, no tracked allocation/free delta. No destructor-focused FT_TEST. |
| CSVL-08 | MISSING | destructor from state 1 | no double free; no destructor-focused FT_TEST. |
| CSVL-09 | MISSING | destructor from state 2 with rows | releases owned field storage; no destructor-focused FT_TEST. |
| CSVL-10 | COVERED | `initialize(content)` state 0 → 2 | ordinary content setup is followed by row/field assertions in `test_csv_document_round_trip_string`, `test_csv_document_handles_empty_input`, and other bodies. This covers successful content initialization only. |
| CSVL-11 | MISSING | `initialize(content)` state 1 → 2 | after explicit destroy, valid content must create a clean document; no such sequence. |
| CSVL-12 | MISSING | `initialize(content)` state 2 → 2 | valid content replaces the prior dataset. Current tests use state 2 followed by malformed/invalid content, not successful replacement with old/new field comparison. |
| CSVL-13 | COVERED | `initialize(source)` state 0 → 2 | `test_csv_document_reads_from_backend` asserts rows/fields after successful memory-source initialization. |
| CSVL-14 | MISSING | `initialize(source)` state 1 → 2 | after destroy, valid source can initialize cleanly; no such sequence. |
| CSVL-15 | MISSING | `initialize(source)` state 2 → 2 | valid source replaces prior dataset; no replacement assertion. |
| CSVL-16 | COVERED | `initialize_from_file()` state 0 → 2 | `test_csv_document_reads_from_file` and `test_csv_document_handles_empty_file` assert usable results after file initialization. |
| CSVL-17 | MISSING | `initialize_from_file()` state 1 → 2 | after destroy, valid file initializes cleanly; no such sequence. |
| CSVL-18 | MISSING | `initialize_from_file()` state 2 → 2 | valid file replaces prior content. No old/new replacement assertion. |
| CSVL-19 | MISSING | malformed content initialization state 0 → error/state 1 | `test_csv_document_rejects_malformed_quotes` and `test_csv_document_rejects_unclosed_quote` assert `FT_ERR_INVALID_OPERATION`, but do not assert failed-init state or retry. `csv.cpp:287–309` initializes, parses, and destroys on parse failure. Existing malformed-input bodies start from state 2, not state 0. |
| CSVL-20 | STRENGTHEN | malformed content initialization state 2 → error/state 1 | `test_csv_document_rejects_malformed_quotes` and `test_csv_document_rejects_unclosed_quote` in `Libft/Test/Test/test_csv.cpp:193–219` start from state 2, assert the parse error, then destroy; neither asserts the failure left state 1 or retry. Add the destroyed-state guard/retry to these existing fixtures. |
| CSVL-21 | MISSING | CMA failure during `parse_content()` | Start with state-0 receiver and valid one-character unquoted content `"a"`; arm `cma_set_alloc_limit(1)` (nonzero means allocation cap), then call content initialize. `csv_read_field` appends the nonquoted span: the local empty `ft_string` grows by `cma_realloc(nullptr, 3)` (2-byte minimum capacity plus terminator), so cap 1 deterministically returns `FT_ERR_NO_MEMORY`; assert state 1, reset cap exactly once, retry successfully. No CSV FT_TEST uses `test_cma_failure_controller` or `cma_set_alloc_limit`; site is `Libft/Modules/CSV/csv.cpp` `csv_read_field`/`parse_content`, with growth in `Libft/Modules/CPP_class/cpp_class_string_methods.cpp` append/reserve. |
| CSVL-22 | MISSING | `initialize(source)` read failure from state 0 | Use an initialized `ft_memory_document_source` configured with `set_data(ft_nullptr, 1)`; current backend body `test_parser_document_backend.cpp::test_parser_memory_backends_preserve_binary_storage_on_failure` proves this `read_all` error path. CSV method returns before starting its own initialization, so expected CSV state remains 0. No CSV body asserts this. |
| CSVL-23 | MISSING | `initialize(source)` read failure from state 2 | Method destroys the old CSV document before `source.read_all`; on the same deterministic read error, assert state 1 and retry. No CSV body. |
| CSVL-24 | STRENGTHEN | missing file initialization from state 0 | `test_csv_document_rejects_missing_file` in `Libft/Test/Test/test_csv.cpp` asserts `FT_ERR_FILE_OPEN_FAILED` on a default receiver but no state. Strengthen it with a pre-init guard (or distinct initialized-then-fail scenario) to establish the state-0 result. |
| CSVL-25 | MISSING | missing file initialization from state 2 | Method destroys old document before file read; assert state 1 and then reinitialize. Existing missing-file test uses a default receiver only. |
| CSVL-26 | MISSING | invalid delimiter content init from state 0 | Assert `FT_ERR_INVALID_ARGUMENT` and unchanged state 0. `csv.cpp:291–293` validates before init; no state assertion. |
| CSVL-27 | STRENGTHEN | invalid delimiter content init from state 2 | Assert old row data and state 2 remain intact. `test_csv_rejects_structural_delimiters` in `Libft/Test/Test/test_csv.cpp` checks only the returned error on initialized data; strengthen with old row/field and initialized-state assertions. |
| CSVL-28 | MISSING | null content init from state 0 | Valid delimiter followed by null content initializes members, parse rejects null, then `destroy()` leaves state 1; assert error, destroyed guard, and retry. No test. |
| CSVL-29 | MISSING | null file path init from state 0 | Assert `FT_ERR_INVALID_POINTER` and state remains 0; current code returns before allocating/read. No state test. |
| CSVL-30 | MISSING | null file path init from state 2 | Current overload destroys initialized destination before null-path validation; assert returned pointer error and state 1. No test. |
| CSVL-31 | ACCEPTED IN FOLLOW-UP | copy initialize into state 0 from state-2 source | Copy rows/header/delimiter and keep source unchanged. No document copy call in `test_csv.cpp`. |
| CSVL-32 | ACCEPTED IN FOLLOW-UP | copy initialize into state 1 from state-2 source | Reuse destroyed destination and verify copied content. No copy/reuse call. |
| CSVL-33 | ACCEPTED IN FOLLOW-UP | copy initialize into state 2 from state-2 source | Replace old fields, preserve source. No copy initialization call. |
| CSVL-34 | MISSING | copy initialize from state-0 source | Lifecycle abort through source guard at `csv.cpp:366–376`; no death-test wrapper. |
| CSVL-35 | ACCEPTED IN FOLLOW-UP | copy initialize from state-1 source | Destination state must propagate as destroyed; no test. Current code initializes all three vector members before setting document state 1 (`csv.cpp:387–393`), leaving member states initialized; a later document `initialize()` then reaches already-initialized vector initialization and aborts. Add test and fix this state inconsistency. |
| CSVL-36 | ACCEPTED IN FOLLOW-UP | copy initialize allocation failure into state-0 destination | `ft_vector::initialize(other)` reaches CMA reserve/copy sites; assert `FT_ERR_NO_MEMORY`, destination state 1, source intact, retry. No CSV allocation-failure body. |
| CSVL-37 | ACCEPTED IN FOLLOW-UP | copy initialize allocation failure replacing state-2 destination | Same reachable CMA failure after old destination is destroyed; assert state 1 and retry. No CSV test. |
| CSVL-38 | MISSING | self copy initialize in state 2 | successful no-op; source/destination data remains identical. No self-copy call. |
| CSVL-39 | MISSING | self copy initialize in state 1 | successful no-op remains destroyed; code returns on `this == &other` after source state check. No test. |
| CSVL-40 | MISSING | rvalue initialize into state 0 from state-2 source | transfer rows/header/delimiter; source becomes state 1 and can be reinitialized. No rvalue-init call. |
| CSVL-41 | MISSING | rvalue initialize into state 1 from state-2 source | transfer and permit destination reuse; no test. |
| CSVL-42 | MISSING | rvalue initialize into state 2 from state-2 source | old destination cleaned, new data transferred; no test. |
| CSVL-43 | MISSING | rvalue initialize from state-0 source | delegates to `move()` and must abort at source guard; no rvalue death test. |
| CSVL-44 | MISSING | rvalue initialize from state-1 source | destination state 1 and source diagnostic propagation; no test. |
| CSVL-45 | MISSING | self rvalue initialize in state 2 | successful no-op. No self-rvalue call. |
| CSVL-46 | MISSING | self rvalue initialize in state 1 | successful no-op remains destroyed; no test. |
| CSVL-47 | MISSING | explicit `move()` into state 0 from state-2 source | transfers fields and marks source destroyed; source can be initialized again. No explicit move call. |
| CSVL-48 | MISSING | explicit `move()` into state 1 from state-2 source | transfers to destroyed destination; no test. |
| CSVL-49 | MISSING | explicit `move()` into state 2 from state-2 source | replaces old destination; no test. |
| CSVL-50 | MISSING | explicit `move()` from state-0 source | abort through `csv.cpp:446–456`; no move death test. |
| CSVL-51 | MISSING | explicit `move()` from state-1 source | destination becomes destroyed; no test. |
| CSVL-52 | MISSING | self explicit move in state 2 | successful no-op. No self-move call. |
| CSVL-53 | MISSING | self explicit move in state 1 | successful no-op remains destroyed. No test. |

## Operational method guards

The 19 non-diagnostic operations below abort in states 0 and 1, directly or through immediate delegation. The two diagnostic methods instead abort only in state 0 and are valid in state 1. Existing CSV FT_TEST bodies use operations only after successful initialization; none tests invalid receiver state. Each overload/state is a separate case.

| ID | Status | Callable and receiver state | Source / FT_TEST evidence |
|---|---|---|---|
| CSVG-001 | MISSING | `row_count()` with receiver state 0 aborts | Guard at `csv.cpp:533–539`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string / test_csv_document_reads_from_backend`. |
| CSVG-002 | MISSING | `row_count()` with receiver state 1 aborts | Guard at `csv.cpp:533–539`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string / test_csv_document_reads_from_backend`. |
| CSVG-003 | MISSING | `column_count(row_index)` with receiver state 0 aborts | Guard at `csv.cpp:540–551`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string / test_csv_document_handles_custom_delimiter`. |
| CSVG-004 | MISSING | `column_count(row_index)` with receiver state 1 aborts | Guard at `csv.cpp:540–551`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string / test_csv_document_handles_custom_delimiter`. |
| CSVG-005 | MISSING | `has_header()` with receiver state 0 aborts | Guard at `csv.cpp:553–559`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-006 | MISSING | `has_header()` with receiver state 1 aborts | Guard at `csv.cpp:553–559`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-007 | MISSING | `delimiter()` with receiver state 0 aborts | Guard at `csv.cpp:560–565`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_handles_custom_delimiter`. |
| CSVG-008 | MISSING | `delimiter()` with receiver state 1 aborts | Guard at `csv.cpp:560–565`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_handles_custom_delimiter`. |
| CSVG-009 | MISSING | `get_row(row_index, column_count_out)` with receiver state 0 aborts | Guard at `csv.cpp:567–591`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-010 | MISSING | `get_row(row_index, column_count_out)` with receiver state 1 aborts | Guard at `csv.cpp:567–591`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-011 | MISSING | `get_field(row_index, column_index)` with receiver state 0 aborts | Guard at `csv.cpp:593–620`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string`. |
| CSVG-012 | MISSING | `get_field(row_index, column_index)` with receiver state 1 aborts | Guard at `csv.cpp:593–620`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string`. |
| CSVG-013 | MISSING | `get_field_by_name(row_index, column_name)` with receiver state 0 aborts | Guard at `csv.cpp:622–644`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-014 | MISSING | `get_field_by_name(row_index, column_name)` with receiver state 1 aborts | Guard at `csv.cpp:622–644`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-015 | MISSING | `get_header(column_index)` with receiver state 0 aborts | Guard at `csv.cpp:645–650 (delegates to has_header)`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string`. |
| CSVG-016 | MISSING | `get_header(column_index)` with receiver state 1 aborts | Guard at `csv.cpp:645–650 (delegates to has_header)`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string`. |
| CSVG-017 | MISSING | `get_int64(row_index, column_index)` with receiver state 0 aborts | Guard at `csv.cpp:652–671`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-018 | MISSING | `get_int64(row_index, column_index)` with receiver state 1 aborts | Guard at `csv.cpp:652–671`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-019 | MISSING | `get_int64(row_index, column_name)` with receiver state 0 aborts | Guard at `csv.cpp:672–691`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-020 | MISSING | `get_int64(row_index, column_name)` with receiver state 1 aborts | Guard at `csv.cpp:672–691`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-021 | MISSING | `get_double(row_index, column_index)` with receiver state 0 aborts | Guard at `csv.cpp:692–711`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-022 | MISSING | `get_double(row_index, column_index)` with receiver state 1 aborts | Guard at `csv.cpp:692–711`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-023 | MISSING | `get_double(row_index, column_name)` with receiver state 0 aborts | Guard at `csv.cpp:712–731`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-024 | MISSING | `get_double(row_index, column_name)` with receiver state 1 aborts | Guard at `csv.cpp:712–731`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-025 | MISSING | `get_uint64(row_index, column_index)` with receiver state 0 aborts | Guard at `csv.cpp:732–751`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_uint64_rejects_negative_and_overflow`. |
| CSVG-026 | MISSING | `get_uint64(row_index, column_index)` with receiver state 1 aborts | Guard at `csv.cpp:732–751`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_uint64_rejects_negative_and_overflow`. |
| CSVG-027 | MISSING | `get_uint64(row_index, column_name)` with receiver state 0 aborts | Guard at `csv.cpp:752–771`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-028 | MISSING | `get_uint64(row_index, column_name)` with receiver state 1 aborts | Guard at `csv.cpp:752–771`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-029 | MISSING | `get_bool(row_index, column_index)` with receiver state 0 aborts | Guard at `csv.cpp:772–791`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-030 | MISSING | `get_bool(row_index, column_index)` with receiver state 1 aborts | Guard at `csv.cpp:772–791`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-031 | MISSING | `get_bool(row_index, column_name)` with receiver state 0 aborts | Guard at `csv.cpp:792–811`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-032 | MISSING | `get_bool(row_index, column_name)` with receiver state 1 aborts | Guard at `csv.cpp:792–811`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_supports_header_lookup_typed_access_and_row_iteration`. |
| CSVG-033 | MISSING | `write_to_string(output)` with receiver state 0 aborts | Guard at `csv.cpp:812–928`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string`. |
| CSVG-034 | MISSING | `write_to_string(output)` with receiver state 1 aborts | Guard at `csv.cpp:812–928`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_round_trip_string`. |
| CSVG-035 | MISSING | `write_to_backend(sink)` with receiver state 0 aborts | Guard at `csv.cpp:929–949`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_writes_to_backend`. |
| CSVG-036 | MISSING | `write_to_backend(sink)` with receiver state 1 aborts | Guard at `csv.cpp:929–949`; no invalid-state FT_TEST. Normal state-2 use appears in `test_csv_document_writes_to_backend`. |
| CSVG-037 | MISSING | `write_to_file(file_path)` with receiver state 0 aborts | Guard at `csv.cpp:950–972`; no invalid-state FT_TEST. Normal state-2 use appears in `no CSV FT_TEST body currently calls this method`. |
| CSVG-038 | MISSING | `write_to_file(file_path)` with receiver state 1 aborts | Guard at `csv.cpp:950–972`; no invalid-state FT_TEST. Normal state-2 use appears in `no CSV FT_TEST body currently calls this method`. |
| CSVG-039 | MISSING | `get_error()` with receiver state 0 aborts | `csv.cpp:973–977` uses uninitialized-only helper; no death-test wrapper. |
| CSVG-040 | MISSING | `get_error()` with receiver state 1 returns current `_last_error` | `csv.cpp:973–977` permits destroyed state; no post-destroy diagnostic assertion. `destroy()` writes success. |
| CSVG-041 | MISSING | `get_error_str()` with receiver state 0 aborts | `csv.cpp:980–984` calls `errno_abort_if_uninitialised` directly; no death-test wrapper. |
| CSVG-042 | MISSING | `get_error_str()` with receiver state 1 returns current error string | `csv.cpp:980–984` directly allows destroyed state; no post-destroy diagnostic assertion. `destroy()` writes success. |






### Implementation, failure-site, and residual audit

The generic lifecycle rules in `Libft/AGENTS.md` apply. CSV exposes no thread-safety controls and its copy/move special members are deleted, so no toggles or C++ special-member cases are added; callable `initialize(copy)`, `initialize(rvalue)`, and `move()` remain distinct API paths. The test abort helper is `test_expect_sigabrt_signal` in `Libft/Test/test_internal.hpp`; Windows uses signal capture with `sigsetjmp/siglongjmp`, while non-Windows uses a subprocess. Keep setup storage caller-owned outside abort callbacks and avoid cleanup-dependent automatic objects.

Failure reachability:

- Default `initialize()` has no deterministic CMA seam: the three `ft_vector::initialize()` calls create empty vectors without allocations (`Libft/Template/vector.hpp:256`).
- CSVL-21 deterministically targets the first parse allocation. From U, initialize valid one-byte unquoted content `"a"` while `cma_set_alloc_limit(1)` is set. `csv_read_field` appends the nonquoted span; local empty `ft_string` capacity growth requests 3 bytes (minimum capacity 2 plus terminator) through `ft_string::reserve`/`cma_realloc`, at `Libft/Modules/CPP_class/cpp_class_string_methods.cpp`. The cap makes this request fail before vector growth. Expect `FT_ERR_NO_MEMORY`, document state D after cleanup, reset the cap once, then retry. No CSV FT_TEST uses `cma_set_alloc_limit` or `test_cma_failure_controller`.
- Backend read error is deterministic with initialized `ft_memory_document_source::set_data(ft_nullptr, 1)`; cross-prefix evidence is `Libft/Test/Test/test_parser_document_backend.cpp::test_parser_memory_backends_preserve_binary_storage_on_failure`. From U CSV stays U because it returns before initialization; from I it destroys first and stays D (CSVL-22/23).
- Missing-file and null-path errors happen before content initialization. From U they remain U; from I they destroy first and remain D (CSVL-24/25 and 29/30). Invalid delimiter validation precedes mutation, preserving U or I (CSVL-26/27). Null content passes delimiter validation, initializes vectors, fails in parsing, then cleanup leaves D (CSVL-28).
- Copy initialization from state-2 source is a confirmed source mismatch: `csv.cpp:387–395` initializes destination vectors, then `ft_vector::initialize(const&)` at `Libft/Template/vector.hpp:294` calls default initialize at line 256 and aborts because the receiver vector is already initialized. The [copy follow-up](csv_allocation_and_copy_followup.md) now counts CSVL-31–33 and CSVL-36–37 as regressions requiring implementation correction.
- Copy initialization from a destroyed source is inconsistent: `csv.cpp:387–393` initializes all member vectors then sets only parent document state to destroyed. Later document initialization reaches already-initialized child vectors. The copy follow-up now counts CSVL-35 as an intended-state regression requiring correction.
- Destructor resource-release cases require observable CMA allocation/free evidence. Use sufficiently many/long fields to exceed inline storage; empty/tiny documents can use inline storage and cannot demonstrate native freeing. No existing FT_TEST asserts this.
- `get_error()` (`csv.cpp:973–977`) and `get_error_str()` (`csv.cpp:980–984`) each call `errno_abort_if_uninitialised` directly: state U aborts, state D is valid. `destroy()` resets `_last_error` to success via `clear_unlocked` and its own completion (`csv.cpp:128–132,423–444`), so post-destroy diagnostic assertions should expect success/string for success.

Status is determined from assertions in FT_TEST bodies, not invocation alone. CSVL-01/06/20/24/27 are STRENGTHEN because existing fixtures exercise the API and direct result but omit state/data postconditions. No rows were drafted as FT_TESTs during the stopped batch.

#### Counts

| Category | COVERED | MISSING | STRENGTHEN | PROVISIONAL | Total |
|---|---:|---:|---:|---:|---:|
| Lifecycle (`CSVL-01..53`) | 3 | 39 | 5 | 6 | 53 |
| Operational/error guard (`CSVG-001..042`) | 0 | 42 | 0 | 0 | 42 |
| **All CSV rows** | **3** | **81** | **5** | **6** | **95** |

Historical parsing inventory rows PAR-56..64 are superseded by this detailed ledger; PAR-64 is excluded because no CSV safety-control method exists. Preserve `Libft/Docs/missing_test_case_count.md` as the root-reviewed historical aggregate; the pre-reconciliation temporary parsing report should not be used to derive current global totals.