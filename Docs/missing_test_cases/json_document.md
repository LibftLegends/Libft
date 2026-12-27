# `json_document` lifecycle and guard test cases

[JSON document lifecycle draft registrations](json_document_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#json_document-66) lists 66 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

## Scope and counting rule

This durable ledger expands the temporary atomic-format inventory into one row per distinct `json_document` callable/state behavior, including each overload separately. It audits both `FT_TEST` bodies and implementation; **MISSING** means no matching assertion body, even if the implementation currently fails the expected contract. The source gap is separately identified. **PROVISIONAL** means authoritative `Libft/AGENTS.md` expectations conflict with current implementation or the expected failure setup is not established. **COVERED** means a specific test body asserts the behavior. No tests/builds/code were changed.

Reviewed `Libft/Modules/JSon/document.hpp`, `json_document.cpp`, and every JSON-related `FT_TEST` file across `Libft/Test/Test`; also searched all of `Libft/Test` by symbol. `test_json_document.cpp` contains pointer/update behavior and one copy-init allocation failure/retry. Other-prefix uses in `test_parser_dom.cpp`, `test_json_stream_reader.cpp`, `test_json_schema_evolution.cpp`, `test_json_serializer.cpp`, `test_json_validate.cpp`, `test_json_big_number.cpp`, `test_template.cpp`, and voxel tests do not assert json_document lifecycle state or invalid-state access. The only `test_expect_sigabrt_signal` uses found are generic helper tests in `test_errno_lifecycle_abort.cpp`; no json_document abort wrapper exists.

`json_document` declares `_initialised_state` and owns `_groups`/optional `_mutex`. Per AGENTS, state 0 is uninitialised, 1 destroyed, 2 initialized; accessors must abort only for uninitialized, and `get_error()`/`get_error_str()` must remain valid in destroyed state. Lifecycle guard tests can use `test_expect_sigabrt_signal` from `test_internal.hpp` (generic tests exercise it in `test_errno_lifecycle_abort.cpp`). POSIX uses a child process; Windows captures the abort signal and `siglongjmp`s, so wrappers should keep caller-owned fixture storage outside the operation callback and avoid non-trivial automatic objects whose cleanup could be bypassed. Keep arguments/backends/files valid so invalid-argument or I/O errors cannot mask the lifecycle result.

The [state and mutex follow-up](json_document_contract_followup.md) supersedes the older counting distinction for the 52 missing implementation guards and for JDL-26/27. The 52 guards are accepted source-required regressions. JDL-26/27 are accepted diagnostic regressions. JDL-12 remains an existing-body contract issue.

## JSON (`json_document`)

Reviewed JSON document-related `FT_TEST` bodies across the checkout. Normal `initialize()` is setup in parser/serialization/schema/streaming tests. `test_json_document.cpp` additionally exercises copy initialization; no body calls `json_document::destroy()` or its explicit `move()`, uses rvalue initialization, or expects a lifecycle abort.

| Atomic ID | Behavior for one test | Status | Evidence / parent row |
|---|---|---|---|
| JDL-01 | `initialize()` from default state succeeds and yields an empty usable document | MISSING | `test_json_document.cpp` uses initialize as setup; no empty-state lifecycle assertion. PAR-01 |
| JDL-02 | `initialize()` from destroyed state succeeds and yields an empty usable document | MISSING | No destroy/reinitialize body found. PAR-04 |
| JDL-03 | `destroy()` from default state is success and remains safely destroyable | MISSING | No destroy call found. PAR-02 |
| JDL-04 | repeated `destroy()` from destroyed state succeeds | MISSING | No destroy call found. PAR-02 |
| JDL-05 | `destroy()` from initialized state releases document content and subsequent guarded use rejects it | MISSING | No destroy call found. PAR-03 |
| JDL-06 | `destroy()` while thread safety is enabled disables safety and completes cleanup | MISSING | Thread safety is enabled in the copy test, but source is not destroyed there. PAR-05 |
| JDL-07 | `initialize(const json_document&)` from uninitialized destination copies content | MISSING | Existing copy test initializes destination before copy. PAR-06 |
| JDL-08 | `initialize(const json_document&)` from destroyed destination copies content | MISSING | No destroy/reinitialize/copy sequence. PAR-06 |
| JDL-09 | copy initialization replaces an initialized destination and preserves source | COVERED | `test_json_document_copies_text_directly_and_preserves_destination_on_failure` copies into initialized destination and asserts content; retain PAR-06 as covered for this behavior only. |
| JDL-10 | copy initialization from an uninitialized source aborts through lifecycle helper | MISSING | `json_document.cpp:244–250` explicitly aborts; no test body calls copy initialization with uninitialized source. PAR-06 |
| JDL-11 | copy initialization from a destroyed source succeeds with destroyed destination | MISSING | `json_document.cpp:257–258, 282–284` defines propagation; no body asserts it. PAR-06 |
| JDL-12 | copy initialization allocation failure leaves destination in the authoritative required state and permits retry | PROVISIONAL | Existing body asserts preservation of initialized destination on failure. `Libft/AGENTS.md` requires failed copy/move destination to end destroyed. The body does not assert that contract, and implementation/test expectations conflict; resolve intended contract before counting as a simple coverage gap. PAR-07 |
| JDL-13 | `initialize(json_document&&)` transfers content into an uninitialized destination and leaves source initialized and empty | MISSING | No rvalue initialization call found. `json_document.cpp:347–353` clears `other._groups` and its error but leaves source state 2 (and its safety mutex, if enabled) intact. PAR-08 |
| JDL-14 | rvalue initialization replaces initialized destination and preserves source safety-state contract | MISSING | No rvalue initialization call found. PAR-08 |
| JDL-15 | rvalue initialization from destroyed source gives destination destroyed state | MISSING | `json_document.cpp:325–327` defines propagation; no body asserts it. PAR-08 |
| JDL-16 | explicit `move(json_document&)` transfers content into an uninitialized destination and leaves source initialized and empty | MISSING | No explicit move call found. `move()` delegates to rvalue initialization; source state remains 2 with groups cleared. PAR-08 |
| JDL-17 | explicit move replaces initialized destination and preserves source safety-state contract | MISSING | No explicit move call found. PAR-08 |
| JDL-18 | self copy-initialize is a successful no-op | MISSING | No self-initialize call found; same public method but independent branch assertion. PAR-06 |
| JDL-19 | self rvalue-initialize is a successful no-op | MISSING | No self-rvalue-initialize call found. PAR-08 |
| JDL-20 | self explicit move is a successful no-op | MISSING | No self-move call found. PAR-08 |
| JDL-21 | destructor from uninitialized state completes silently | MISSING | No lifecycle destructor body/assertion. PAR-09 |
| JDL-22 | destructor from destroyed state completes silently without double release | MISSING | No lifecycle destructor body/assertion. PAR-09 |
| JDL-23 | destructor from initialized state releases owned tree and completes silently | MISSING | No lifecycle destructor body/assertion. PAR-09 |
| JDL-24 | `get_error()` on uninitialized receiver follows the required abort behavior | MISSING | Existing calls occur only after initialize. PAR-01 |
| JDL-25 | `get_error_str()` on uninitialized receiver follows the required abort behavior | MISSING | Existing calls occur only after initialize. PAR-01 |
| JDL-26 | `get_error()` on destroyed receiver returns its post-destroy diagnostic without abort | PROVISIONAL | AGENTS requires destroyed-state query success, but `json_document.cpp:1173` calls the abort-on-destroyed helper. `clear_unlocked()` resets the instance error code to success at `json_document.cpp:128–132`; assert the post-destroy value, not retention of a pre-destroy error. |
| JDL-27 | `get_error_str()` on destroyed receiver returns the post-destroy error string without abort | PROVISIONAL | AGENTS requires destroyed-state query success, but `json_document.cpp:1194` calls the abort-on-destroyed helper. `clear_unlocked()` resets the instance error code to success at `json_document.cpp:128–132`; assert the post-destroy value, not retention of a pre-destroy error. |
| JDL-28 | `enable_thread_safety()` aborts on uninitialized receiver | MISSING | Guard in `json_document.cpp:382–383`; no invalid-state test. PAR-01 |
| JDL-29 | `disable_thread_safety()` aborts on uninitialized receiver | MISSING | Guard in `json_document.cpp:404–405`; no invalid-state test. PAR-01 |
| JDL-30 | `enable_thread_safety()` aborts on destroyed receiver | MISSING | Same method guard; no destroyed-receiver test. PAR-03 |
| JDL-31 | `disable_thread_safety()` aborts on destroyed receiver | MISSING | Same method guard; no destroyed-receiver test. PAR-03 |
| JDL-36 | `create_group()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-37 | `create_item(const char *, const char *)` aborts on uninitialized receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-01 |
| JDL-38 | `create_item(const char *, const ft_big_number &)` aborts on uninitialized receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-01 |
| JDL-39 | `create_item(const char *, int32_t)` aborts on uninitialized receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-01 |
| JDL-40 | `create_item(const char *, ft_bool)` aborts on uninitialized receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-01 |
| JDL-41 | `add_item()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-42 | `append_group()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-43 | `write_to_file()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-44 | `write_to_backend()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-45 | `write_to_string()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-46 | `read_from_file()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-47 | `read_from_file_streaming()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-48 | `read_from_backend()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-49 | `read_from_string()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-50 | `find_group()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-51 | `find_item()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-52 | `find_item_by_pointer()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-53 | `get_value_by_pointer()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-54 | `remove_group()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-55 | `remove_item()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-56a | `update_item(const char *)` aborts on uninitialized receiver | MISSING | String overload has no state check; test absent and source guard gap. PAR-01 |
| JDL-56b | `update_item(int32_t)` aborts on uninitialized receiver | MISSING | Integer overload has no state check; test absent and source guard gap. PAR-01 |
| JDL-56c | `update_item(ft_bool)` aborts on uninitialized receiver | MISSING | Boolean overload has no state check; test absent and source guard gap. PAR-01 |
| JDL-56d | `update_item(const ft_big_number &)` aborts on uninitialized receiver | MISSING | Big-number overload has no state check; test absent and source guard gap. PAR-01 |
| JDL-57 | `clear()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-58 | `get_groups()` aborts on uninitialized receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-01 |
| JDL-59 | `set_manual_error()` aborts on uninitialized receiver | MISSING | Direct guard at `json_document.cpp:1162`; no invalid-state assertion body. PAR-01 |
| JDL-60 | `create_group()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-61 | `create_item(const char *, const char *)` aborts on destroyed receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-03 |
| JDL-62 | `create_item(const char *, const ft_big_number &)` aborts on destroyed receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-03 |
| JDL-63 | `create_item(const char *, int32_t)` aborts on destroyed receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-03 |
| JDL-64 | `create_item(const char *, ft_bool)` aborts on destroyed receiver | MISSING | No state check in overload; test absent and source guard gap. PAR-03 |
| JDL-65 | `add_item()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-66 | `append_group()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-67 | `write_to_file()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-68 | `write_to_backend()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-69 | `write_to_string()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-70 | `read_from_file()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-71 | `read_from_file_streaming()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-72 | `read_from_backend()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-73 | `read_from_string()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-74 | `find_group()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-75 | `find_item()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-76 | `find_item_by_pointer()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-77 | `get_value_by_pointer()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-78 | `remove_group()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-79 | `remove_item()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-80a | `update_item(const char *)` aborts on destroyed receiver | MISSING | String overload has no state check; test absent and source guard gap. PAR-03 |
| JDL-80b | `update_item(int32_t)` aborts on destroyed receiver | MISSING | Integer overload has no state check; test absent and source guard gap. PAR-03 |
| JDL-80c | `update_item(ft_bool)` aborts on destroyed receiver | MISSING | Boolean overload has no state check; test absent and source guard gap. PAR-03 |
| JDL-80d | `update_item(const ft_big_number &)` aborts on destroyed receiver | MISSING | Big-number overload has no state check; test absent and source guard gap. PAR-03 |
| JDL-81 | `clear()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-82 | `get_groups()` aborts on destroyed receiver | MISSING | No state check in method body; test absent and source guard gap. PAR-03 |
| JDL-83 | `set_manual_error()` aborts on destroyed receiver | MISSING | Direct guard exists at `json_document.cpp:1162`; no invalid-state assertion body. PAR-03 |
| JDL-84 | `initialize()` called on state 2 aborts | MISSING | Direct `errno_abort_lifecycle` guard at `json_document.cpp:195–200`; no body tests the already-initialized branch. |
| JDL-85 | `is_thread_safe()` on state 0 safely reports false | MISSING | Implementation reads `_mutex` at `json_document.cpp:418`; no body checks default-state query. |
| JDL-86 | `is_thread_safe()` on state 1 safely reports false after destroy | MISSING | `destroy()` nulls mutex; no body checks query after destroy. |
| JDL-87 | rvalue initialization into state 1 with initialized source transfers content | MISSING | No destroyed-destination rvalue initialization body; `json_document.cpp:305–353` supports destination reinitialization. |
| JDL-88 | explicit `move()` into state 1 with initialized source transfers content | MISSING | No destroyed-destination explicit-move body; `move()` delegates to rvalue initialization at `json_document.cpp:376–379`. |
| JDL-89 | explicit `move()` with uninitialized source follows source-state abort contract | MISSING | Delegates to rvalue init, which aborts for source state 0 at `json_document.cpp:310–315`; no wrapper test. |
| JDL-90 | explicit `move()` from destroyed source propagates destroyed destination | MISSING | Delegates to rvalue init, which propagates state 1 at `json_document.cpp:325–328`; no wrapper test. |

| JDL-91 | `initialize(json_document&&)` with uninitialized source aborts through lifecycle helper | MISSING | Distinct public overload from named `move()`; source check at `json_document.cpp:310–315` is not exercised by a test wrapper. |

### Implementation and failure-site audit

The state guard implementation is not uniform. `initialize()`, copy/rvalue initialization source checks, `enable_thread_safety()`, `disable_thread_safety()`, `set_manual_error()`, `get_error()`, and `get_error_str()` call lifecycle abort helpers. For public document operations in `json_document.cpp:423–1158`, methods generally only call `pt_recursive_mutex_lock_if_not_null(_mutex)`; a null mutex is accepted and there is no `_initialised_state` check. The exception-like helper `json_document_replace_groups()` guards its own entry, but the four public read methods shown at `:718–875` do not call it. Thus the expected U/D abort tests for JDL-36..58 and JDL-60..82 are **test MISSING and source guard MISSING**; successful-argument wrappers currently will not observe the required abort. JDL-59 and JDL-83 (`set_manual_error`) have direct source guards. JDL-32..35 from the older census are exact duplicates of JDL-24..27 (same getter × same U/D receiver state) and are intentionally not recounted.

Overload audit: the four `create_item` overloads (`const char *`, `const ft_big_number &`, `int32_t`, `ft_bool`) at `document.hpp:52–55` all lack state checks. The four `update_item` overloads at `:69–72` delegate to `update_item_checked()` (`json_document.cpp:1079`), which also lacks a state check. Each overload/state pair remains a separate ledger row. `move(json_document&)` is declared as `uint32_t` in `document.hpp:44`, unlike lifecycle error-return methods; check whether API error-code signedness should be aligned with the AGENTS lifecycle example before asserting nonzero move failures. `get_error()` / `get_error_str()` have a direct guard at `:1173` / `:1194`, but the guard aborts in state 1, contrary to AGENTS; JDL-26/27 therefore remain PROVISIONAL, not missing-as-if-the-source-met-contract.

Destroy ordering conflict: AGENTS requires an initialized thread-safe object to disable safety as the first cleanup step. `json_document::destroy()` at `:357–374` locks and clears groups before calling `disable_thread_safety()` at `:371`. The observable postcondition (tree gone, mutex disabled, state 1) is testable; exact internal order has no exposed hook and deterministic lock-failure injection for this class was not found. Keep JDL-06 MISSING for the observable behavior, while recording this source-contract discrepancy separately. `clear_unlocked()` also resets `_error_code` to `FT_ERR_SUCCESS`, so a destroyed-state getter expectation must reflect post-destroy state unless error preservation is explicitly resolved as a separate source/contract mismatch.

Copy-failure conflict: `test_json_document_copies_text_directly_and_preserves_destination_on_failure` uses `test_cma_failure_controller_fail_after(..., TEST_CMA_FAILURE_ALLOCATE, 2U)` to deterministically fail in `json_document_clone_groups()` before destination teardown. It asserts `FT_ERR_NO_MEMORY` and the old destination value remains. AGENTS requires failed copy/move destination state 1, while `json_document::initialize(const json_document&)` returns early on clone failure and preserves the initialized destination. JDL-12 stays PROVISIONAL because the existing expected behavior and authoritative rule conflict. This failpoint is reachable; do not describe it as an untested/unreachable allocation site.

The `enable_thread_safety()` allocation uses `new (std::nothrow)` (`json_document.cpp:382–400`), not CMA. The existing CMA failure controller cannot deterministically target that allocation, and no document-specific `new`/mutex initialization hook was found. Do not claim a deterministic allocation-failure test is ready for that site. Lock failures in `destroy()` also have no discovered injection seam.

For operation guard tests involving file/backend calls, precreate a valid JSON file and initialize memory source/sink fixtures with valid bytes outside the abort callback. These are deterministic inputs; do not inject callback errors or allocation failures because they can mask the state guard. For create_item big-number overload, initialize a caller-owned `ft_big_number` fixture before the callback. The existing callbacks in `test_json_serializer.cpp` / `test_parser_document_backend.cpp` show in-memory sink/source patterns, but none target json_document lifecycle.

### JSON residual

The temporary atomic-format table contains 85 rows (83 MISSING, 1 PROVISIONAL, 1 COVERED), not 81. JDL-26/27 move from MISSING to PROVISIONAL because current code aborts in state 1 contrary to AGENTS. JDL-84..91 add eight uncovered callable/state behaviors. Current durable JSON lifecycle/guard count: **89 MISSING, 3 PROVISIONAL, 1 COVERED = 93 rows**. MISSING includes explicit implementation guard gaps noted above; PROVISIONAL rows are JDL-12, 26, and 27. JDL-21..23 remain MISSING: tests can assert cleanup observably with `cma_get_stats()` (`Modules/CMA/CMA.hpp:59`) around scopes—unchanged free count for an uninitialized/destroyed object and matching allocation/free deltas for an initialized document with an owned group/item tree.

The historical document-only calculation below kept PAR-10 (streaming structs) and PAR-11..19 outside its JDL scope. The [broader module rollup](json_module_review.md) now records replacement of PAR-10 and preserves the remaining historical items where applicable. This avoids double counting and adds a net 84 JSON cases to the former 19-row JSON module total (93 new JDL rows replace nine PAR rows). Across the six-module parsing rollup, that changes 100 total to **184**: JSON lifecycle increases Missing by 81 and Provisional by 3; Covered is unchanged. Before JSON expansion, after the PAR-10 resolution, global lifecycle counts were Covered 13 / Missing 33 / Provisional 5, and other counts were Covered 29 / Missing 16 / Provisional 4. After replacing PAR-01..09, lifecycle counts are Covered 13 / Missing 114 / Provisional 8; other counts are unchanged. The JSON module has 93 JDL rows plus retained PAR-10 and PAR-11..19, for 103 total.









