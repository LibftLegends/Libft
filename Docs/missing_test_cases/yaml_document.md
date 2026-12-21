# `yaml_value` lifecycle and guard test cases

The [third implementation batch](lifecycle_implementation_batch_2000.md#yaml_document-31) lists 31 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

## Scope and counting rules

This ledger covers the public `yaml_value` class in `Libft/Modules/YAML/yaml.hpp`, implementation in `Libft/Modules/YAML/yaml_value.cpp`, generic lifecycle rules in `Libft/AGENTS.md`, and FT_TEST bodies across `Libft/Test/Test`. Statuses are disjoint: **COVERED** means the current FT_TEST body asserts the stated outcome; **STRENGTHEN** means it exercises the same API/outcome but omits important postconditions; **MISSING** means no matching assertion body was found; **PROVISIONAL** means contract or expected observable result needs resolution. No test/source/build changes were made.

Lifecycle state is 0 uninitialized, 1 destroyed, 2 initialized. The test build exposes private fields via `LIBFT_TEST_BUILD`, so tests can assert `_initialised_state` and `_mutex` while production keeps them private. `yaml_value` has no `_last_error` or `get_error` API. Copy/move constructors and assignment operators are deleted; explicit initialize and `move()` are the callable ownership APIs. Do not count deleted special members as test cases.

The abort helper in `Libft/Test/test_internal.hpp` uses signal capture with `sigsetjmp/siglongjmp` on Windows and subprocess isolation on non-Windows. Fixtures should keep setup objects outside the abort callback on Windows and avoid relying on unwinding locals across the abort.

The [broader module review](yaml_module_review.md) links later cases, including value lock paths, reader allocation and I/O checkpoints, and bridge contracts. Run native lifecycle abort cases using the [shared child fixture](errno_diagnostic_cases.md).

## Lifecycle and transfer cases

| ID | Status | Method/state | Proposed assertion and current FT_TEST evidence |
|---|---|---|---|
| YAMLL-01 | COVERED | `initialize()` U→I | `test_yaml_scalar_initializes_without_cma_storage` (`Libft/Test/Test/test_yaml.cpp:81–100`) asserts success, no CMA allocation under cap 1, and empty scalar/map/list. Add explicit state 2 if strict state assertion is required; ordinary default contract is otherwise demonstrated. |
| YAMLL-02 | MISSING | `initialize()` D→I | After destroy, initialize and assert state 2, YAML_SCALAR, and empty members. No same-object destroy/reinitialize sequence exists. |
| YAMLL-03 | MISSING | `initialize()` I→abort | `yaml_value.cpp:57–60` calls lifecycle abort when already initialized. No double-initialize assertion. |
| YAMLL-04 | MISSING | `destroy()` U→U | `yaml_value.cpp:207–210` returns success without cleanup unless state 2. No direct uninitialized destroy assertion. |
| YAMLL-05 | MISSING | `destroy()` D→D, repeated | Same early return supports idempotence; no repeated destroy assertion. |
| YAMLL-06 | STRENGTHEN | `destroy()` I→D | `test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order` (`test_yaml.cpp:119–168`) calls `moved.destroy()` and asserts success, then verifies a separate copy remains serializable. Add parent state 1, empty member checks, and post-destroy guard assertion. |
| YAMLL-07 | MISSING | `destroy()` I with safety enabled | `destroy()` calls `disable_thread_safety()` first (`yaml_value.cpp:207–210`); no body destroys an enabled value or asserts `_mutex == nullptr` afterward. |
| YAMLL-08 | MISSING | destructor from U | Destructor skips `destroy()` unless state 2 (`yaml_value.cpp:24–28`). No observable no-op/delta assertion. |
| YAMLL-09 | MISSING | destructor from D | No explicit destructor-state/no-double-free assertion. |
| YAMLL-10 | MISSING | destructor from I with nested ownership | Destructor routes through `destroy()` (`yaml_value.cpp:24–28`). No CMA/free or child-lifetime assertion establishes cleanup. Use a populated nested tree that exceeds inline storage and an observable CMA delta/ownership witness. |
| YAMLL-11 | COVERED | copy initialize into U from I source | `test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order` (`test_yaml.cpp:119–168`) deep-copies nested ownership and verifies source serialization. Destination starts default/U. |
| YAMLL-12 | COVERED | copy initialize into D from I source | `test_yaml_value_copy_failure_cleans_destination_and_keeps_source` (`test_yaml.cpp:170–200`) forces copy failure from initialized destination, asserts destination state D, then retries `destination.initialize(*source)` and checks copied content. This directly covers successful copy from D. |
| YAMLL-13 | MISSING | copy initialize into I from I source | Existing successful copy destination is U; no initialized-destination replacement assertion. |
| YAMLL-14 | MISSING | copy initialize from U source | `prepare_transfer()` aborts at `yaml_value.cpp:86–89`; no invalid-source death test. |
| YAMLL-15 | MISSING | copy initialize from D source | Source D is allowed and destination is set D by `prepare_transfer()` (`yaml_value.cpp:90–99`); no propagation assertion. Check destination member cleanup/read guard as well as parent state. |
| YAMLL-16 | COVERED | copy failure into initialized destination, source I | `test_yaml_value_copy_failure_cleans_destination_and_keeps_source` (`test_yaml.cpp:170–200`) forces `FT_ERR_NO_MEMORY`, asserts destination D, source child/content retained, then retries successfully. |
| YAMLL-17 | MISSING | self copy in I | `prepare_transfer()` returns success for `this == &other` (`yaml_value.cpp:90–93`); no self-copy call/assertion. |
| YAMLL-18 | MISSING | self copy in D | Source-state check precedes self check, but D is allowed; assert no-op remains D. No test. |
| YAMLL-19 | COVERED | rvalue initialize into I from I source | `test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order` (`test_yaml.cpp:144–159`) replaces initialized scalar destination, proves moved child pointer identity, source emptiness/reuse, and source safety retention. Source remains initialized-empty, not destroyed. |
| YAMLL-20 | MISSING | rvalue initialize into D destination from I source | Reuse destroyed destination and verify transfer/source remains initialized-empty. No test. |
| YAMLL-21 | MISSING | rvalue initialize from U source | Delegates through `prepare_transfer()` U-source abort (`yaml_value.cpp:171–177`, `86–89`); no death test. |
| YAMLL-22 | MISSING | rvalue initialize from D source | Allowed source state should propagate D to destination (`prepare_transfer`, `yaml_value.cpp:90–99`); no assertion. |
| YAMLL-23 | MISSING | self rvalue initialize in I | `prepare_transfer()` self branch is success/no-op; no self-rvalue call. |
| YAMLL-24 | MISSING | explicit `move()` into initialized destination | `move()` delegates to rvalue initialize (`yaml_value.cpp:234–237`). Existing move test calls `initialize(ft_move(source))`, never the named `move()` API; add direct alias coverage including returned status conversion and postconditions. |
| YAMLL-25 | MISSING | explicit `move()` from D source | Alias should propagate D destination according to delegated source path; no named-move assertion. |
| YAMLL-26 | COVERED | enable/disable safety in I | `test_yaml_value_thread_safety_guard` (`test_yaml.cpp:347–359`) enables and disables and checks `is_thread_safe()`. |
| YAMLL-27 | MISSING | repeated enable in I | Implementation returns success when `_mutex` is already non-null (`yaml_value.cpp:436–459`); no idempotence assertion. |
| YAMLL-28 | MISSING | repeated disable in I | `disable_thread_safety()` returns success when mutex is null (`yaml_value.cpp:461–474`); no idempotence assertion. |
| YAMLL-29 | PROVISIONAL | source safety preserved by copy | Existing copy test enables source and copies it, but does not assert source/destination mutex state. `copy_storage` does not transfer mutex ownership; make expectation explicit from class contract before asserting destination state. |
| YAMLL-30 | COVERED | source safety preserved by rvalue initialize | Same copy/move body asserts source remains safety-enabled and destination is not safety-enabled (`test_yaml.cpp:126–159`). |

## Public method state guards

For every method below, state 0 and state 1 must abort before argument or data handling because implementation calls `errno_abort_if_uninitialised_or_destroyed` directly or through an immediate wrapper. Use valid arguments and setup data so lifecycle misuse is the first failing behavior. No current YAML FT_TEST body tests any such invalid-state guard. Each public method/state pair is a separate row.

| ID | Status | Public callable and state | Source guard / existing-body evidence |
|---|---|---|---|
| YAMLG-001 | MISSING | `set_type(type)` U abort | `yaml_value.cpp:239–247`; no invalid-state body. |
| YAMLG-002 | MISSING | `set_type(type)` D abort | same guard; no invalid-state body. |
| YAMLG-003 | MISSING | `get_type()` U abort | `yaml_value.cpp:254–261`; no invalid-state body. |
| YAMLG-004 | MISSING | `get_type()` D abort | same guard; no invalid-state body. |
| YAMLG-005 | MISSING | `set_scalar(value)` U abort | `yaml_value.cpp:270–278`; no invalid-state body. |
| YAMLG-006 | MISSING | `set_scalar(value)` D abort | same guard; no invalid-state body. |
| YAMLG-007 | MISSING | `assign_scalar(ptr,len)` U abort | `yaml_value.cpp:285–288`; no invalid-state body. |
| YAMLG-008 | MISSING | `assign_scalar(ptr,len)` D abort | same guard; no invalid-state body. |
| YAMLG-009 | MISSING | `get_scalar()` U abort | `yaml_value.cpp:305–309`; no invalid-state body. |
| YAMLG-010 | MISSING | `get_scalar()` D abort | same guard; no invalid-state body. |
| YAMLG-011 | MISSING | `add_list_item(item)` U abort | Void wrapper delegates to `try_add_list_item`; guard at `yaml_value.cpp:319–324`; no invalid-state body. |
| YAMLG-012 | MISSING | `add_list_item(item)` D abort | Same delegated guard; no invalid-state body. |
| YAMLG-013 | MISSING | `try_add_list_item(item)` U abort | `yaml_value.cpp:325–328`; no invalid-state body. |
| YAMLG-014 | MISSING | `try_add_list_item(item)` D abort | same guard; no invalid-state body. |
| YAMLG-015 | MISSING | `get_list()` U abort | `yaml_value.cpp:341–346`; no invalid-state body. |
| YAMLG-016 | MISSING | `get_list()` D abort | same guard; no invalid-state body. |
| YAMLG-017 | MISSING | `add_map_item(key,value)` U abort | Void wrapper delegates to `try_add_map_item`; guard at `yaml_value.cpp:356–361`; no invalid-state body. |
| YAMLG-018 | MISSING | `add_map_item(key,value)` D abort | Same delegated guard; no invalid-state body. |
| YAMLG-019 | MISSING | `try_add_map_item(key,value)` U abort | `yaml_value.cpp:362–365`; no invalid-state body. |
| YAMLG-020 | MISSING | `try_add_map_item(key,value)` D abort | same guard; no invalid-state body. |
| YAMLG-021 | MISSING | `get_map()` U abort | `yaml_value.cpp:406–410`; no invalid-state body. |
| YAMLG-022 | MISSING | `get_map()` D abort | same guard; no invalid-state body. |
| YAMLG-023 | MISSING | `get_map_keys()` U abort | `yaml_value.cpp:422–426`; no invalid-state body. |
| YAMLG-024 | MISSING | `get_map_keys()` D abort | same guard; no invalid-state body. |
| YAMLG-025 | MISSING | `enable_thread_safety()` U abort | `yaml_value.cpp:436–443`; no invalid-state body. |
| YAMLG-026 | MISSING | `enable_thread_safety()` D abort | same guard; no invalid-state body. |
| YAMLG-027 | MISSING | `disable_thread_safety()` U abort | `yaml_value.cpp:461–466`; no invalid-state body. |
| YAMLG-028 | MISSING | `disable_thread_safety()` D abort | same guard; no invalid-state body. |

`is_thread_safe()` is a public method but has no lifecycle abort helper; `_mutex` initializes to null in the constructor (`yaml_value.cpp:15–22`) and the query returns `_mutex != nullptr` (`yaml_value.cpp:476–479`). Add separate U and D assertions that it returns false if the class contract confirms it is intentionally valid in those states; do not misclassify it as an abort guard.

## Other parser/value coverage and gaps

These IDs count independently from lifecycle and state-guard rows. Evidence is named from actual FT_TEST bodies, including files beyond the main YAML test prefix.

| ID | Status | Area | Existing evidence / proposed assertion |
|---|---|---|---|
| YAMLO-01 | COVERED | reader malformed input and EOF | `Libft/Test/Test/test_yaml_reader.cpp` malformed structure, premature EOF, and reader failures assert errors. |
| YAMLO-02 | COVERED | reader allocation rollback | `test_yaml_reader.cpp` map/list growth and `test_yaml.cpp::test_yaml_value_copy_failure_cleans_destination_and_keeps_source` verify failure cleanup/source preservation. |
| YAMLO-03 | COVERED | counted slices/embedded NUL | `test_yaml_reader.cpp` and `test_yaml.cpp::test_yaml_reader_slices_keep_embedded_nuls_and_clamp_ranges` assert counted storage and ranges. |
| YAMLO-04 | COVERED | file and chunk handling | `test_yaml_reader.cpp` exercises file reads and nonempty multi-chunk content. |
| YAMLO-05 | COVERED | DOM conversion and empty aggregates | `test_yaml.cpp::test_yaml_dom_preserves_empty_types_and_repeated_key_order` covers empty list/map and repeated-key ordering; `test_parser_dom.cpp` exercises nested ownership round trip. |
| YAMLO-06 | COVERED | writers and output preservation | `test_yaml.cpp::test_yaml_writers_preserve_order_and_previous_output_on_failure` and `test_yaml_dom_reports_failure_without_discarding_the_output` assert writer/output rollback behavior. |
| YAMLO-07 | MISSING | parser allocation sweep | Fail each nested map/list/key/scalar allocation in sequence; assert no partial tree/leak and retry at every unique site. Current tests select sites but do not sweep all depths. |
| YAMLO-08 | PROVISIONAL | grammar cut points and depth limits | Confirm parser depth/token limits and intended EOF/error contract, then exercise every indentation/token truncation and one-beyond limit. |
| YAMLO-09 | MISSING | scalar and collection size boundaries | Add maximum supported lengths/counts and just-over-boundary tests; existing selected long payload tests do not establish limits. |
| YAMLO-10 | MISSING | `is_thread_safe()` in U | Query has no lifecycle guard and returns `_mutex != nullptr` (`yaml_value.cpp:476–479`); assert false on a default object. Existing body checks only I. |
| YAMLO-11 | MISSING | `is_thread_safe()` in D | After destroy, query remains a direct null-pointer comparison; assert false and explicitly establish the unguarded contract. No D-state assertion. |
| YAMLO-12 | MISSING | safety mutex allocation failure | Set nonzero CMA allocation limit before `enable_thread_safety()` on I; expect `FT_ERR_NO_MEMORY`, no mutex installed, retry after one reset. No current injection test. |
| YAMLO-13 | MISSING | recursive mutex native allocation failure | With initialized yaml_value, set `pt_recursive_mutex_fail_native_allocation_for_test = true` (declared `Libft/Modules/PThread/pthread_internal.hpp:16`); call `enable_thread_safety()`, assert `FT_ERR_NO_MEMORY`, flag consumed/false and `_mutex == nullptr`; retry enable successfully and disable. `yaml_value.cpp:446–459` allocates placement storage before nested mutex initialization and frees it on error. No YAML body currently injects this exact seam. |
| YAMLO-14 | COVERED | scalar setter allocation rollback | `test_yaml_scalar_setter_preserves_the_previous_value_on_allocation_failure` (`test_yaml.cpp:103–116`) proves previous scalar survives failed update and retry. |

## Failure reachability and contract notes

- Default `initialize()`'s empty member initialization succeeds with no allocation in `test_yaml_scalar_initializes_without_cma_storage`; no deterministic failure seam has been established for the empty setup sequence. Do not propose a default-init allocation failure case without a reachable failing site.
- Copy allocation failure is deterministic and already tested: `test_yaml_value_copy_failure_cleans_destination_and_keeps_source` sets `cma_set_alloc_limit(128)`, expects `FT_ERR_NO_MEMORY`, verifies destination state D/source intact, resets the limit once, then retries successfully.
- `initialize(yaml_value&&)` keeps the source in state I and empties its aggregate (`yaml_value.cpp:171–204`); this differs from move implementations that destroy the source. `move()` has `uint32_t` return type (`yaml.hpp:52`, implementation line 234) even though generic lifecycle guidance describes error-returning operations as `int32_t`. Track as a source/contract mismatch; preserve actual tested result semantics rather than infer an untested alternative.
- `destroy()` disables safety first and continues cleanup of child pointers and member containers (`yaml_value.cpp:207–230`). No FT_TEST currently asserts enabled-object destruction, mutex nulling, or native free evidence.
- `enable_thread_safety()` allocates wrapper storage with `cma_malloc`, then calls the recursive mutex initializer (`yaml_value.cpp:436–459`). YAMLO-12 can inject the wrapper allocation with CMA cap; YAMLO-13 uses the exact native storage failure flag in `Libft/Modules/PThread/pthread_internal.hpp:16`, consumed once by `Libft/Modules/PThread/pthread_recursive_mutex.cpp:65–66`.
- Copying an enabled source does not transfer `_mutex` in `copy_storage()`. The current copy test has enabled source but does not assert destination safety state; clarify intended copy contract before setting an expected state.
- `add_list_item` and `add_map_item` are void aliases for the status-returning `try_` variants (`yaml_value.cpp:319–324,356–361`); retain separate guard rows because they are distinct public callables even though the state abort is delegated.

## Counts

Stable active intake: **53 new missing cases** = 21 YAMLL missing lifecycle rows + 28 YAMLG state guards + 4 YAMLO targeted safety cases (YAMLO-10..13). YAMLO-07 and YAMLO-09 remain held bundles until split at exact production boundaries; they stay visible in the full inventory totals below but are excluded from active intake.


| Category | COVERED | MISSING | STRENGTHEN | PROVISIONAL | Total |
|---|---:|---:|---:|---:|---:|
| Lifecycle (`YAMLL-01..30`) | 7 | 21 | 1 | 1 | 30 |
| Public guard cases (`YAMLG-001..028`) | 0 | 28 | 0 | 0 | 28 |
| Other (`YAMLO-01..14`) | 7 | 6 | 0 | 1 | 14 |
| **All rows** | **14** | **55** | **1** | **2** | **72** |

The lifecycle provisional case is copy safety propagation expectation (YAMLL-29); the current copy test enables the source but omits assertions about mutex state and the intended copy contract needs confirmation. YAMLO-13 is a deterministic missing test using the one-shot native recursive-mutex allocation flag. `move()` returning `uint32_t` is recorded as a source/contract mismatch, not a lifecycle state test. No rows were drafted as FT_TEST bodies in the stopped batch.
