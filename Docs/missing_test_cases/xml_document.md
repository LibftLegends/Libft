# `xml_document` lifecycle and guard test cases

The [third implementation batch](lifecycle_implementation_batch_2000.md#xml_document-27) lists 27 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

## Scope and counting rules

Compared `Libft/Modules/XML/xml_document.hpp`, `xml_document.cpp`, `Libft/AGENTS.md`, and FT_TEST bodies across `Libft/Test/Test`, including `test_xml_document.cpp` and `test_xml_copy_move_deleted.cpp`. Statuses are disjoint: COVERED = assertion body verifies the outcome; STRENGTHEN = direct API/outcome exists but important postconditions are absent; MISSING = no such assertion; PROVISIONAL = contract or reachable expectation unresolved. No source, tests, or builds changed.

Lifecycle state is 0 uninitialized, 1 destroyed, 2 initialized. `xml_document` owns a root tree, optional recursive mutex, and thread-local `_last_error`. Copy/move constructors and assignment operators are deleted; explicit `initialize(copy)`, `initialize(rvalue)`, and `move()` are separate callable APIs. Failures before parsing preserve the current root. The current string parser clears it after acquiring the document lock and accepting the input pointer. Keep root ownership assertions distinct from return codes. Private state is exposed only under `LIBFT_TEST_BUILD`.

`test_expect_sigabrt_signal` in `Libft/Test/test_internal.hpp` uses Windows signal capture/sigsetjmp+siglongjmp and subprocess isolation on non-Windows. Keep setup storage outside Windows abort callbacks; provide valid arguments so state guard runs first.

The [broader module review](xml_module_review.md) links later cases, including exact child allocation, operation locks, native I/O, and bridge faults. Run native lifecycle abort cases using the [shared child fixture](errno_diagnostic_cases.md).

## Lifecycle and transfer cases

| ID | Status | Method/state | Assertion and actual FT_TEST evidence |
|---|---|---|---|
| XMLL-01 | COVERED | `initialize()` U→I | `test_xml_document_initialize_and_thread_guard` (`test_xml_document.cpp:17–27`) asserts successful initialize and safety false. |
| XMLL-02 | COVERED | `initialize()` D→I | `test_xml_document_initialize_after_destroy_succeeds` (`test_xml_document.cpp:29–37`) initializes, destroys, then successfully initializes same object. |
| XMLL-03 | MISSING | `initialize()` I→abort | `xml_document.cpp:950–958` aborts when state I; no double-init death test. |
| XMLL-04 | MISSING | `destroy()` U→U | `xml_document.cpp:1048–1050` returns success for non-I state; no direct state-0 destroy assertion. |
| XMLL-05 | MISSING | `destroy()` D→D/repeated | Same no-op branch; no repeat destroy assertion. |
| XMLL-06 | STRENGTHEN | `destroy()` I→D | Move test `test_xml_document_move_into_initialized_destination_preserves_source_thread_safety` (`test_xml_copy_move_deleted.cpp:65–94`) explicitly destroys and checks `get_error/get_error_str`, but not state/root reset or subsequent guarded-operation abort. Add these postconditions. |
| XMLL-07 | STRENGTHEN | `destroy()` I with safety enabled | `test_xml_document_copy_preserves_attributes_and_namespace_ownership` (`test_xml_copy_move_deleted.cpp:96–136`) enables source safety, then asserts `source.destroy()` success at line 118. Add post-destroy mutex-null, root-null/state, and resource assertions. |
| XMLL-08 | MISSING | destructor from U | Destructor calls destroy only for I (`xml_document.cpp:944–948`); no observable no-op assertion. |
| XMLL-09 | MISSING | destructor from D | No destructor/no-double-cleanup assertion. |
| XMLL-10 | MISSING | destructor from I with tree/mutex | No CMA/free delta or ownership witness proves destructor released tree and mutex. Use populated tree plus stats/observable ownership. |
| XMLL-11 | COVERED | copy initialize into U from I source | `test_xml_document_copy_preserves_attributes_and_namespace_ownership` (`test_xml_copy_move_deleted.cpp:96–136`) checks deep copy of names, namespaces, attributes and child structure; source safety enabled and copied document safety enabled. |
| XMLL-12 | COVERED | copy initialize into D from I source | `test_xml_document_copy_failure_destroys_destination_and_allows_retry` (`test_xml_copy_move_deleted.cpp:138–end`) fails a copy into I, asserts D, then successfully retries `destination.initialize(source)` with the same populated live source and checks copied payload. |
| XMLL-13 | COVERED | copy initialize into I from I source | In `test_xml_document_copy_failure_destroys_destination_and_allows_retry` (`test_xml_copy_move_deleted.cpp:169–172`), an initialized populated destination is replaced by copying an empty live source; assert success and null root. |
| XMLL-14 | MISSING | copy initialize from U source | `xml_document.cpp:961–968` aborts source U; no death test. |
| XMLL-15 | COVERED | copy initialize from D source | `test_xml_document_copy_failure_destroys_destination_and_allows_retry` (`test_xml_copy_move_deleted.cpp:138–end`) destroys source and asserts destination becomes state D after `initialize(source)`. |
| XMLL-16 | COVERED | copy allocation failure, I destination/I source | Same test forces `FT_ERR_NO_MEMORY`, checks destination D/root null, source root retained, then retries copy successfully. |
| XMLL-17 | MISSING | self copy in I | Source code returns success before other work (`xml_document.cpp:961–963`); no self-copy assertion. |
| XMLL-18 | MISSING | self copy in D | Same self branch; no destroyed self-copy assertion. |
| XMLL-19 | MISSING | rvalue initialize into U from I source | No test calls `initialize(xml_document&&)`; existing named `move()` coverage does not credit this alias. |
| XMLL-20 | MISSING | rvalue initialize into I from I source | Same rvalue alias untested. |
| XMLL-21 | MISSING | rvalue initialize from U source | Abort at `xml_document.cpp:1008–1015`; no death test. |
| XMLL-22 | MISSING | rvalue initialize from D source | `move()` path should propagate source D to destination D; no rvalue-source-D test. |
| XMLL-23A | MISSING | self rvalue initialize in I | `initialize(rvalue)` returns success when self (`xml_document.cpp:1008–1010`); no self-rvalue assertion. |
| XMLL-23B | MISSING | self rvalue initialize in D | Same self branch returns success before state changes; no destroyed self-rvalue assertion. |
| XMLL-24 | MISSING | named `move()` into U from I source | No named-move test with U destination. |
| XMLL-25 | COVERED | named `move()` into I from I source | `test_xml_document_move_into_initialized_destination_preserves_source_thread_safety` (`test_xml_copy_move_deleted.cpp:65–94`) replaces initialized destination, checks transferred root, destination safety false, and source reinitialize/destroy. |
| XMLL-26 | MISSING | named `move()` into D from I source | No move into previously destroyed destination. |
| XMLL-27 | MISSING | named `move()` from U source | `xml_document.cpp:1017–1025` aborts; no death test. |
| XMLL-28 | MISSING | named `move()` from D source | Copy/move failure test uses `destination.initialize(source)` from D, not named `move()`; no named-move source-D assertion. |
| XMLL-29A | MISSING | self named move in I | `move()` self branch is success/no-op (`xml_document.cpp:1017–1019`); no initialized self-move assertion. |
| XMLL-29B | MISSING | self named move in D | Same branch precedes state validation and returns success; no destroyed self-move assertion. |
| XMLL-30 | COVERED | thread safety enable/disable in I | `test_xml_document_initialize_and_thread_guard` (`test_xml_document.cpp:17–27`) checks false→disable success→enable success→true. |
| XMLL-31A | MISSING | repeated enable in I | Existing `_mutex` returns success (`xml_document.cpp:1431–1458`); no idempotence assertion. |
| XMLL-31B | MISSING | repeated disable in I | Null `_mutex` returns success (`xml_document.cpp:1460–1478`); no idempotence assertion. |

## Public state guards

Every operational method below requires state 2 and aborts in state 0 and state 1. `get_error()` and `get_error_str()` instead abort only in state 0 and are valid in state 1. Each method/state pair is a distinct case. Normal valid-state use in existing FT_TESTs does not cover the invalid-state guards.

| XMLG-001 | MISSING | `load_from_string(xml)` in state U aborts | Guard at `xml_document.cpp:1072`; valid-state evidence: `test_xml_document_load_from_string_invalid_inputs`; no invalid-state assertion. |
| XMLG-002 | MISSING | `load_from_string(xml)` in state D aborts | Guard at `xml_document.cpp:1072`; valid-state evidence: `test_xml_document_load_from_string_invalid_inputs`; no invalid-state assertion. |
| XMLG-003 | MISSING | `load_from_file(path)` in state U aborts | Guard at `xml_document.cpp:1188`; valid-state evidence: `test_xml_document_loads_long_file_spans_and_rejects_invalid_input`; no invalid-state assertion. |
| XMLG-004 | MISSING | `load_from_file(path)` in state D aborts | Guard at `xml_document.cpp:1188`; valid-state evidence: `test_xml_document_loads_long_file_spans_and_rejects_invalid_input`; no invalid-state assertion. |
| XMLG-005 | MISSING | `load_from_backend(source)` in state U aborts | Guard at `xml_document.cpp:1208`; valid-state evidence: 
o direct XML backend-load FT_TEST`; no invalid-state assertion. |
| XMLG-006 | MISSING | `load_from_backend(source)` in state D aborts | Guard at `xml_document.cpp:1208`; valid-state evidence: 
o direct XML backend-load FT_TEST`; no invalid-state assertion. |
| XMLG-007 | MISSING | `write_to_string()` in state U aborts | Guard at `xml_document.cpp:1293`; valid-state evidence: `test_xml_document_write_to_string_empty_document_fails`; no invalid-state assertion. |
| XMLG-008 | MISSING | `write_to_string()` in state D aborts | Guard at `xml_document.cpp:1293`; valid-state evidence: `test_xml_document_write_to_string_empty_document_fails`; no invalid-state assertion. |
| XMLG-009 | MISSING | `write_to_string(output)` in state U aborts | Guard at `xml_document.cpp:1315`; valid-state evidence: `test_xml_document_writers_preserve_bytes_and_fail_atomically_on_buffer_growth`; no invalid-state assertion. |
| XMLG-010 | MISSING | `write_to_string(output)` in state D aborts | Guard at `xml_document.cpp:1315`; valid-state evidence: `test_xml_document_writers_preserve_bytes_and_fail_atomically_on_buffer_growth`; no invalid-state assertion. |
| XMLG-011 | MISSING | `write_to_file(path)` in state U aborts | Guard at `xml_document.cpp:1331`; valid-state evidence: `test_xml_document_write_to_file_failures`; no invalid-state assertion. |
| XMLG-012 | MISSING | `write_to_file(path)` in state D aborts | Guard at `xml_document.cpp:1331`; valid-state evidence: `test_xml_document_write_to_file_failures`; no invalid-state assertion. |
| XMLG-013 | MISSING | `write_to_backend(sink)` in state U aborts | Guard at `xml_document.cpp:1379`; valid-state evidence: 
o direct XML backend-write FT_TEST`; no invalid-state assertion. |
| XMLG-014 | MISSING | `write_to_backend(sink)` in state D aborts | Guard at `xml_document.cpp:1379`; valid-state evidence: 
o direct XML backend-write FT_TEST`; no invalid-state assertion. |
| XMLG-015 | MISSING | `get_root()` in state U aborts | Guard at `xml_document.cpp:1393`; valid-state evidence: `test_xml_document_load_from_string_success_and_roundtrip`; no invalid-state assertion. |
| XMLG-016 | MISSING | `get_root()` in state D aborts | Guard at `xml_document.cpp:1393`; valid-state evidence: `test_xml_document_load_from_string_success_and_roundtrip`; no invalid-state assertion. |
| XMLG-017 | MISSING | `set_manual_error(code)` in state U aborts | Guard at `xml_document.cpp:1409`; valid-state evidence: 
o direct set_manual_error FT_TEST`; no invalid-state assertion. |
| XMLG-018 | MISSING | `set_manual_error(code)` in state D aborts | Guard at `xml_document.cpp:1409`; valid-state evidence: 
o direct set_manual_error FT_TEST`; no invalid-state assertion. |
| XMLG-019 | MISSING | `enable_thread_safety()` in state U aborts | Guard at `xml_document.cpp:1436`; valid-state evidence: `test_xml_document_initialize_and_thread_guard`; no invalid-state assertion. |
| XMLG-020 | MISSING | `enable_thread_safety()` in state D aborts | Guard at `xml_document.cpp:1436`; valid-state evidence: `test_xml_document_initialize_and_thread_guard`; no invalid-state assertion. |
| XMLG-021 | MISSING | `disable_thread_safety()` in state U aborts | Guard at `xml_document.cpp:1464`; valid-state evidence: `test_xml_document_initialize_and_thread_guard`; no invalid-state assertion. |
| XMLG-022 | MISSING | `disable_thread_safety()` in state D aborts | Guard at `xml_document.cpp:1464`; valid-state evidence: `test_xml_document_initialize_and_thread_guard`; no invalid-state assertion. |
| ID | Status | Diagnostic API/state | Evidence |
|---|---|---|---|
| XMLG-023 | MISSING | `get_error()` in U aborts | Direct uninitialized-only guard at `xml_document.cpp:1414–1418`; no state-0 death case. |
| XMLG-024 | COVERED | `get_error()` in D returns diagnostic | Move test destroys document then checks `get_error()==FT_ERR_SUCCESS` (`test_xml_copy_move_deleted.cpp:86–90`). |
| XMLG-025 | MISSING | `get_error_str()` in U aborts | Direct uninitialized-only guard at `xml_document.cpp:1420–1425`; no state-0 death case. |
| XMLG-026 | COVERED | `get_error_str()` in D returns string | Same destroy/get_error_str body asserts `ft_strerror(FT_ERR_SUCCESS)` (`test_xml_copy_move_deleted.cpp:88–90`). |

## Other evidence and unresolved cases

| ID | Status | Boundary case | Production site / existing evidence |
|---|---|---|---|
| XMLO-01 | PROVISIONAL | byte-cut malformed XML grammar matrix | `xml_document::load_from_string` in `xml_document.cpp:1066–1180`; tests cover selected malformed examples, not every tag/attribute/quote/entity cut point. |
| XMLO-02 | PROVISIONAL | allocation-failure sweep by node/attribute/namespace site | `xml_document.cpp` parser/node constructors; `test_xml_document_load_from_string_allocation_failure` covers selected failpoint only, not each independently reachable allocation. |
| XMLO-03 | PROVISIONAL | nesting and node-count limits | Pin exact implementation limit before adding max and one-beyond assertions; existing long-span test (`test_xml_document_loads_long_file_spans_and_rejects_invalid_input`) does not establish depth ceiling. |
| XMLO-04 | PROVISIONAL | embedded NUL and forbidden XML control bytes | Pin parser contract for counted versus NUL-terminated input at `load_from_string` and assert exact error plus root preservation; no matching dedicated FT_TEST found. |

- `test_xml_document_load_from_string_invalid_inputs` asserts selected malformed/null load errors; `test_xml_document_loads_long_file_spans_and_rejects_invalid_input` checks long file and invalid-input behavior. These do not replace lifecycle-failure state checks.
- `test_xml_document_load_from_string_allocation_failure` exercises parse allocation failure; `test_xml_document_copy_failure_destroys_destination_and_allows_retry` covers copy rollback. `test_xml_document_write_to_string_allocation_failure` and `test_xml_document_writers_preserve_bytes_and_fail_atomically_on_buffer_growth` cover serializer allocation failure and output preservation.
- Exact parse-cut matrix, exhaustive node/attribute/namespace allocation sweep, depth/node-count ceiling, and embedded-NUL/invalid-control boundaries remain candidates from XML parsing coverage; separate each only after implementation production boundary and exact expected result are pinned.
- `xml_document::move()` and rvalue `initialize()` both return `int32_t`; no return-type source mismatch found. `_last_error` is thread-local and error getters follow the AGENTS U-abort/D-valid contract.
- Source error propagation and source/destination thread-safety handling have selected coverage: copy test asserts copied safety enabled when source enabled; move test asserts moved destination safety false when source was not enabled and destination previously was. A move of a safety-enabled source is still untested.

## Counts

| Category | COVERED | MISSING | STRENGTHEN | PROVISIONAL | Total |
|---|---:|---:|---:|---:|---:|
| Lifecycle (31 base cases + 3 split state cases) | 9 | 23 | 2 | 0 | 34 |
| Public guards/diagnostics (`XMLG-001..026`) | 2 | 24 | 0 | 0 | 26 |
| Held boundary schemes (`XMLO-01..04`) | 0 | 0 | 0 | 4 | 4 |
| **All rows** | **11** | **47** | **2** | **4** | **64** |

XMLL-28 is MISSING because no named `.move()` from D source exists; `initialize(source)` is a distinct callable and is covered separately.
