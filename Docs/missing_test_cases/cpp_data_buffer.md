# Atomic `DataBuffer` lifecycle and failure checklist

[CPP_class data records and proxies draft registrations](cpp_class_data_records_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class data buffer lifecycle and locks draft registrations](cpp_class_data_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [nested failure follow-up](cpp_file_copy_data_buffer_followup.md#databuffer-nested-storage-failures) adds five copy and move cases and supersedes the older DB-L19/20/30/31 injection dispositions. The [ownership and recovery follow-up](cpp_data_buffer_ownership_recovery.md) replaces the historical CPP-L24 entry and lists the receiver variants, proxy behavior and prior raw-storage evidence repairs. The tables here retain their original scope.

Scope: public lifecycle methods, per-method state guards, serialization/record allocation failures, and integer/string read behavior. Each row is one independently runnable outcome (method + receiver/source state or distinct failure site). Existing FT_TEST bodies count as coverage when their assertions establish that row; a historical grouped FT_TEST does not need to be rewritten as separate tests. IDs retain CPP-L23 lineage where they expand that grouped baseline row; the broader operational/failure cases are marked as additional CPP-class cases.

Production reviewed: `Libft/Modules/CPP_class/class_data_buffer.hpp`, `cpp_class_data_buffer.cpp`, and `Libft/Modules/Template/vector.hpp` for record storage calls. Test bodies reviewed: `test_cpp_class_data_buffer_lifecycle.cpp`, `test_cpp_class_data_buffer_record_failures.cpp`, `test_cpp_class_lifecycle_methods.cpp`, and `test_cpp_class_uninitialized_abort_methods.cpp`.

## Countable checklist totals

| Scope | COVERED | UNCOVERED | PROVISIONAL | PENDING INJECTION | CONTRACT MISMATCH | Total |
|---|---:|---:|---:|---:|---:|---:|
| Lifecycle, copy/move, destroy | 14 | 11 | 1 | 5 | 0 | 31 |
| Public guards and status accessors | 30 | 4 | 0 | 0 | 0 | 34 |
| Record write/read failures and malformed data | 12 | 9 | 0 | 3 | 1 | 25 |
| Thread-safety methods/failures | 1 | 7 | 0 | 3 | 0 | 11 |
| **Combined** | **57** | **31** | **1** | **11** | **1** | **101** |

`PENDING INJECTION` means a concrete implementation branch exists, but no available deterministic test hook can select that branch independently. `CONTRACT MISMATCH` records a source behavior that drops an error a caller would expect to receive.

## Lifecycle, copy, move, destroy

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| DB-L01 | Default construction leaves state UNINITIALISED, empty cursor, valid flag, and null mutex. | **UNCOVERED** — no constructor-state FT_TEST found. |
| DB-L02 | `initialize()` from UNINITIALISED establishes empty initialized state and success diagnostics. | **COVERED** — `test_data_buffer_initialize_sets_empty_success_state` in `test_cpp_class_lifecycle_methods.cpp`. |
| DB-L03 | `initialize()` from DESTROYED resets storage/cursor/operation diagnostics. | **COVERED** — `test_data_buffer_reinitialize_after_destroy_resets_cursor_and_size` and `test_data_buffer_operation_diagnostics_restore_after_destroy_and_reinitialize`. |
| DB-L04 | `initialize()` from INITIALISED aborts. | **COVERED** — `test_data_buffer_initialize_twice_aborts`. |
| DB-L05 | `destroy()` from UNINITIALISED is success/no-op and leaves receiver UNINITIALISED. | **UNCOVERED** — current `test_data_buffer_destroy_tolerates_destroyed_instance` starts initialized. |
| DB-L06 | `destroy()` from DESTROYED is success/no-op. | **COVERED** — `test_data_buffer_destroy_tolerates_destroyed_instance`. |
| DB-L07 | `destroy()` from INITIALISED resets data/cursor/ok and marks DESTROYED. | **COVERED** — lifecycle reinitialize/diagnostics tests; `test_data_buffer_destroy_releases_heap_storage_before_returning` checks resource release. |
| DB-L08 | Destructor on UNINITIALISED object exits without abort. | **PROVISIONAL** — no test body was found that creates a local DataBuffer, leaves it UNINITIALISED, and reaches normal scope exit; static destruction alone is not treated as an FT_TEST assertion. |
| DB-L09 | Destructor on DESTROYED object exits without abort. | **COVERED** — `test_data_buffer_error_query_checks_instance_lifecycle` explicitly destroys its local buffer, then returns normally through scope exit. |
| DB-L10 | Destructor on INITIALISED object completes cleanup. | **UNCOVERED** — explicit destroy is covered; no test asserts destructor cleanup. |
| DB-L11 | Copy initialize from UNINITIALISED source aborts. | **COVERED** — `test_data_buffer_initialize_copy_uninitialised_source_aborts` in `test_cpp_class_lifecycle_methods.cpp`; lifecycle counterpart also checks copy/move misuse after setup. |
| DB-L12 | Copy initialize from initialized source into UNINITIALISED destination copies encoded records/cursor. | **COVERED** — `test_data_buffer_initialize_copy_into_uninitialised_destination`; `test_data_buffer_bulk_records_preserve_encoding_and_copy_cursor` asserts copied cursor/content. |
| DB-L13 | Copy initialize from initialized source into DESTROYED destination reinitializes destination. | **COVERED** — `test_data_buffer_initialize_copy_into_destroyed_destination`. |
| DB-L14 | Copy initialize from initialized source into INITIALISED destination replaces prior contents/cursor. | **UNCOVERED** — no exact initialized-destination copy case located. |
| DB-L15 | Copy initialize from self is success/no-op with content/cursor unchanged. | **UNCOVERED** — source has explicit self branch; no direct body found. |
| DB-L16 | Copy initialize from DESTROYED source into fresh destination propagates DESTROYED state. | **COVERED** — `test_data_buffer_copy_from_destroyed_source_propagates_destroyed_state`. |
| DB-L17 | Copy initialize from DESTROYED source into initialized destination replaces it with DESTROYED state. | **UNCOVERED** — source branch permits this transition, but existing destroyed-source test uses fresh destination. |
| DB-L18 | Copy initialize first actual mutex-lock failure leaves destination DESTROYED and source unchanged. | **UNCOVERED** — `pt_recursive_mutex_lock_override_error_code` can force this first actual lock to fail; no DataBuffer test targets it. |
| DB-L19 | Copy initialize second actual mutex-lock failure releases first lock, leaves destination DESTROYED and source unchanged. | **PENDING INJECTION** — with both mutexes enabled the current override fails the first actual lock; an independently selectable second-lock fault seam is absent. A null first mutex does not count as acquiring the first lock. |
| DB-L20 | Copy buffer append allocation failure leaves destination DESTROYED, source/cursor unchanged, retry succeeds. | **PENDING INJECTION** — `this->_buffer.append(other._buffer.begin(), ...)`; CMA fault controller is used in related DataBuffer tests but not at this copy site. |
| DB-L21 | Copy cleanup error while replacing initialized destination is returned and no partial copy remains. | **PENDING INJECTION** — `destroy()` error branch before locking; no deterministic mutex/vector destroy-error hook found. |
| DB-L22 | Move from UNINITIALISED source aborts. | **COVERED** — `test_data_buffer_move_uninitialised_source_aborts` in `test_cpp_class_lifecycle_methods.cpp`. |
| DB-L23 | Move from initialized source into UNINITIALISED destination transfers payload/cursor and leaves source DESTROYED. | **COVERED** — `test_data_buffer_move_into_uninitialised_destination`; `test_data_buffer_move_constructor_preserves_state_and_thread_safety` asserts payload, thread-safety, and source state. |
| DB-L24 | Move from initialized source into DESTROYED destination transfers payload and leaves source DESTROYED. | **COVERED** — `test_data_buffer_move_into_destroyed_destination` and `test_data_buffer_move_into_destroyed_destination_preserves_thread_safety_and_payload`. |
| DB-L25 | Move from initialized source into INITIALISED destination releases old destination contents/resources and transfers new payload. | **UNCOVERED** — tests target uninitialized/destroyed receiver; no populated initialized receiver replacement assertion. |
| DB-L26 | Move self on an initialized buffer succeeds and preserves a populated record and nonzero cursor. | **UNCOVERED** — `test_data_buffer_move_self_is_noop_success` checks success on an empty buffer only; strengthen that existing FT_TEST with payload/cursor assertions instead of adding a second self-move case. |
| DB-L27 | Move from DESTROYED source to fresh destination propagates DESTROYED. | **COVERED** — `test_data_buffer_move_destroyed_source_marks_destination_destroyed`. |
| DB-L28 | Move from DESTROYED source to initialized destination replaces it with DESTROYED. | **UNCOVERED** — no exact destination-state body found. |
| DB-L29 | Move first actual mutex-lock failure leaves source unchanged and destination DESTROYED. | **UNCOVERED** — recursive-lock override can force the first actual lock failure; no DataBuffer move test targets it. |
| DB-L30 | Move second actual mutex-lock failure releases first lock, preserves source and leaves destination DESTROYED. | **PENDING INJECTION** — both actual locks must be reached; current override always fails the first, and a null first mutex is not a successful first lock. |
| DB-L31 | Underlying `_buffer.move` failure leaves source unchanged and destination DESTROYED. | **PENDING INJECTION** — distinct nested move failure branch, no deterministic vector move failure seam/body. |

## Public method lifecycle guards and diagnostics

For `clear`, `size`, `data`, `tell`, `seek`, bool conversion, `good`, `bad`, `operator<<`, `operator>>`, and the three thread-safety methods, production guards reject both UNINITIALISED and DESTROYED receivers. A grouped historical FT_TEST explicitly invokes and asserts every listed destroyed-state guard, so those rows are COVERED without requiring duplicate registrations.

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| DB-G01 | `clear` on UNINITIALISED receiver aborts. | **COVERED** — `test_data_buffer_clear_uninitialised_aborts` in cross-prefix `test_cpp_class_uninitialized_abort_methods.cpp`. |
| DB-G02 | `clear` on DESTROYED receiver aborts. | **COVERED** — assertion in `test_data_buffer_destroyed_state_accessors_abort`. |
| DB-G03 | `size` UNINITIALISED abort. | **COVERED** — `test_data_buffer_size_uninitialised_aborts`. |
| DB-G04 | `size` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G05 | `data` UNINITIALISED abort. | **COVERED** — `test_data_buffer_data_uninitialised_aborts`. |
| DB-G06 | `data` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G07 | `tell` UNINITIALISED abort. | **COVERED** — `test_data_buffer_tell_uninitialised_aborts`. |
| DB-G08 | `tell` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G09 | `seek` UNINITIALISED abort. | **COVERED** — `test_data_buffer_seek_uninitialised_aborts`. |
| DB-G10 | `seek` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G11 | bool conversion UNINITIALISED abort. | **COVERED** — `test_data_buffer_bool_uninitialised_aborts`. |
| DB-G12 | bool conversion DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G13 | `good` UNINITIALISED abort. | **COVERED** — `test_data_buffer_good_uninitialised_aborts`. |
| DB-G14 | `good` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G15 | `bad` UNINITIALISED abort. | **COVERED** — `test_data_buffer_bad_uninitialised_aborts`. |
| DB-G16 | `bad` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G17 | `operator<<` UNINITIALISED receiver aborts. | **UNCOVERED** — no matching uninitialized-stream assertion located. |
| DB-G18 | `operator<<` DESTROYED receiver aborts. | **COVERED** — grouped destroyed-state accessor test invokes write operator. |
| DB-G19 | `operator>>` UNINITIALISED receiver aborts. | **UNCOVERED** — no matching uninitialized-stream assertion located. |
| DB-G20 | `operator>>` DESTROYED receiver aborts. | **COVERED** — grouped destroyed-state accessor test invokes read operator. |
| DB-G21 | `enable_thread_safety` UNINITIALISED abort. | **COVERED** — `test_data_buffer_enable_thread_safety_uninitialised_aborts`. |
| DB-G22 | `enable_thread_safety` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G23 | `disable_thread_safety` UNINITIALISED abort. | **COVERED** — `test_data_buffer_disable_thread_safety_uninitialised_aborts`. |
| DB-G24 | `disable_thread_safety` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G25 | `is_thread_safe` UNINITIALISED abort. | **COVERED** — `test_data_buffer_is_thread_safe_uninitialised_aborts`. |
| DB-G26 | `is_thread_safe` DESTROYED abort. | **COVERED** — grouped destroyed-state accessor test. |
| DB-G27 | `get_error` UNINITIALISED abort. | **COVERED** — `test_data_buffer_error_query_checks_instance_lifecycle`. |
| DB-G28 | `get_error` on DESTROYED is valid and reports the post-destroy error. | **COVERED** — same lifecycle error-query body. |
| DB-G29 | Direct `get_error_str()` call on UNINITIALISED receiver aborts. | **UNCOVERED** — delegation to `get_error()` does not count as a direct assertion of this distinct public method/state case. |
| DB-G30 | Direct `get_error_str()` call on DESTROYED receiver returns the matching error string. | **UNCOVERED** — delegation to `get_error()` does not count as a direct assertion of this distinct public method/state case. |
| DB-G31 | `get_operation_error` UNINITIALISED aborts. | **COVERED** — `test_data_buffer_uninitialised_operation_error_queries_abort`. |
| DB-G32 | `get_operation_error_str` UNINITIALISED aborts. | **COVERED** — same test has a separate helper and signal assertion. |
| DB-G33 | `get_operation_error` on DESTROYED is valid and reports reset/success error. | **COVERED** — `test_data_buffer_operation_diagnostics_restore_after_destroy_and_reinitialize`. |
| DB-G34 | `get_operation_error_str` on DESTROYED returns matching reset/success text. | **COVERED** — same diagnostics test compares text to `ft_strerror(FT_ERR_SUCCESS)`. |

## Serialization, record storage, reads, and errors

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| DB-R01 | Write a serializable integer, string, and empty string as length-prefixed records with exact wire lengths. | **COVERED** — `test_data_buffer_bulk_records_preserve_encoding_and_copy_cursor`. |
| DB-R02 | Write a custom value through the `std::ostream` insertion path and verify its serialized record. | **UNCOVERED** — current write tests use built-in/string types; no custom output overload body found. |
| DB-R03 | Serializer `std::bad_alloc` returns `FT_ERR_NO_MEMORY`, preserves previous records, and permits retry. | **COVERED** — `test_data_buffer_serialization_allocation_exception_keeps_records`. |
| DB-R04 | Serializer `std::ios_base::failure` maps to `FT_ERR_IO` without changing previous records. | **UNCOVERED** — separate catch branch in templated `write_value`; no throwing stream fixture. |
| DB-R05 | Other serializer exception maps to `FT_ERR_INTERNAL` without changing previous records. | **UNCOVERED** — separate catch-all branch; no fixture. |
| DB-R06 | Header append allocation failure leaves buffer size/records unchanged. | **PENDING INJECTION** — `write_record_locked` first `_buffer.append` failure site; no exact injected header-growth test. |
| DB-R07 | Payload append allocation failure after successful header append rolls back header and preserves previous records. | **COVERED** — `test_data_buffer_failed_payload_growth_leaves_previous_record_intact` directly calls `write_record_locked` and asserts prior size plus successful retry. |
| DB-R08 | Multi-record stream chaining stops at first failure and propagates that failure through proxy. | **UNCOVERED** — no chain with a failing middle record found. |
| DB-R09 | Read valid integer record preserves encoded value and advances cursor. | **COVERED** — `test_data_buffer_bulk_records_preserve_encoding_and_copy_cursor`. |
| DB-R10 | Read valid string record preserves bytes and advances cursor. | **COVERED** — `test_data_buffer_string_round_trip_preserves_instance_error_success`. |
| DB-R11 | Read output allocation failure preserves cursor and caller output; retry succeeds. | **COVERED** — `test_data_buffer_read_allocation_failure_keeps_cursor_and_output`. |
| DB-R12 | Declared record length extending beyond available payload rejects without consuming cursor or changing output. | **COVERED** — `test_data_buffer_rejects_out_of_bounds_record_lengths` checks short data and maximum length. |
| DB-R13 | Missing length header rejects without consuming cursor or changing output. | **COVERED** — same body clears buffer and attempts read with no header. |
| DB-R14 | Integer parse syntax failure returns invalid-argument and restores cursor/output. | **UNCOVERED** — `read_value<int32_t>` has `ft_parse_int64` and trailing-character branches; no direct invalid syntax case identified. |
| DB-R15 | Integer numeric overflow returns out-of-range, restores cursor/output, and leaves record readable as string. | **COVERED** — `test_data_buffer_rejects_out_of_range_integer_without_consuming_record`. |
| DB-R16 | `ft_istringstream` setup failure while extracting a custom value returns the setup error and restores the cursor. | **MISSING** — the [record follow-up](cpp_data_buffer_record_followup.md) isolates the second allocation and owns the count. |
| DB-R17 | A custom `ft_istringstream` extractor reports an error without modifying its output. DataBuffer propagates the error and restores its cursor. | **MISSING** — the [record follow-up](cpp_data_buffer_record_followup.md) specifies the test-visible diagnostic setter and owns the count. Current code drops the error. |
| DB-R18 | Output assignment failure for `ft_string` read preserves caller value and cursor. | **PENDING INJECTION** — `read_value<ft_string>` move assignment outcome; no direct failure seam found. |
| DB-R19 | `operator>>` lock failure returns proxy error and leaves cursor/output unchanged. | **UNCOVERED** — the recursive-lock override can simulate failure at this single lock site; no DataBuffer read-operator test targets it. This is a simulated return-code failure, not a native mutex failure. |
| DB-R20 | `operator<<` lock failure returns proxy error and leaves buffer unchanged. | **UNCOVERED** — the recursive-lock override can simulate failure at this single lock site; no DataBuffer write-operator test targets it. This is a simulated return-code failure, not a native mutex failure. |
| DB-R21 | Invalid `seek(position > size)` returns false/invalid argument and leaves cursor unchanged. | **COVERED** — `test_data_buffer_error_query_checks_instance_lifecycle`; diagnostics test also asserts operation error. |
| DB-R22 | `seek(size)` succeeds and places cursor at end. | **UNCOVERED** — no explicit exact-end seek assertion. |
| DB-R23 | `clear` removes records and resets cursor to zero. | **UNCOVERED** — destroyed/uninitialized guard tests do not establish initialized clear result. |
| DB-R24 | `data()` returns read-only vector view reflecting current encoded bytes. | **COVERED** — bulk encoding test inspects exact bytes through returned vector. |
| DB-R25 | Custom `ft_istringstream` extraction overload receives the serialized value and updates its field. | **COVERED** — `test_data_buffer_custom_extraction_uses_the_stream`. |

## Thread-safety lifecycle and failure sites

| ID | Independent case and expected outcome | Evidence / status |
|---|---|---|
| DB-T01 | Enable thread safety on initialized buffer installs mutex and destruction clears it. | **COVERED** — `test_data_buffer_enable_thread_safety_installs_mutex_and_destroy_clears_it`. |
| DB-T02 | Repeated enable is success and retains the same mutex. | **UNCOVERED** — implementation has an idempotent early branch; no pointer identity/repeat assertion. |
| DB-T03 | Disable with no mutex succeeds and remains disabled. | **UNCOVERED** — no direct null-mutex disable test on initialized buffer. |
| DB-T04 | Direct disable with mutex destroys it and clears pointer. | **UNCOVERED** — existing test reaches cleanup via `destroy()`, not by calling `disable_thread_safety()`. |
| DB-T05 | Mutex allocation failure returns NO_MEMORY and leaves mutex null; retry succeeds. | **PENDING INJECTION** — `new (nothrow)` site; CMA hook will not cover C++ `new`; no matching operator-new fail hook found. |
| DB-T06 | Nested `pt_recursive_mutex::initialize` failure deletes candidate and leaves mutex null; retry succeeds. | **PENDING INJECTION** — mutex init failure seam not identified. |
| DB-T07 | Mutex destroy failure clears the pointer, propagates the error and continues buffer cleanup. | **ALIAS** — DBN-X07 in the [teardown follow-up](cpp_data_buffer_diagnostics_followup.md) specifies deterministic error reporting after real release. |
| DB-T08 | `size` with mutex lock failure returns zero and records operation error. | **UNCOVERED** — the recursive-lock override can simulate failure at this single lock site; no DataBuffer accessor test targets it. Not a native mutex failure. |
| DB-T09 | `tell` with mutex lock failure returns zero and records operation error. | **UNCOVERED** — same deterministic single-lock override; distinct accessor outcome. |
| DB-T10 | `seek` with mutex lock failure returns false and records operation error. | **UNCOVERED** — same deterministic single-lock override; distinct seek outcome. |
| DB-T11 | `clear` with mutex lock failure leaves content/cursor unchanged and records operation error. | **UNCOVERED** — same deterministic single-lock override; distinct mutation outcome. |

## Lineage and count boundaries

- **CPP-L23** previously grouped `DataBuffer::initialize/copy/move`: uninitialized-source abort, destroyed-source propagation, and self-source. Its atomic children are DB-L11 (copy source uninitialized), DB-L15 (copy self), DB-L16 (copy destroyed source), DB-L22 (move source uninitialized), DB-L26 (move self), and DB-L27 (move destroyed source). The broad row did not establish all destination states, per-method public guards, or failure sites.
- Existing covered bodies that assert multiple independent methods, especially `test_data_buffer_destroyed_state_accessors_abort`, count as coverage for each explicit assertion. No extra test is required solely to split those historical assertions.
- The template `ft_vector::initialize()` used by `DataBuffer::initialize()` resets its inline state without allocation, so it is not counted as an injectable initialization-allocation failure.
- Recursive-mutex override cases in DB-L18, DB-L29, DB-R19/20, and DB-T08–11 simulate a selected single lock call returning an error. They are not claims about reproducing native operating-system mutex failures. For DB-L19/30, a null first mutex is only a no-op; reaching a second-lock failure requires proving the first actual lock succeeded.
- No source, test, or build files were changed; no tests/builds were run.
