# `ft_map` method and lifecycle-state behavior census

Windows verification on 2026-12-19 covered 43 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_map-43) lists their IDs and registrations and supersedes their original missing labels below.

**Implementation update (2026-12-10):** The initial review's missing flags are historical for MAP-LC-004, MAP-G01-U/D, MAP-G02-U/D, MAP-G04-U/D, MAP-G05-U/D, and MAP-G18-U/D through MAP-G25-U/D. These cases are registered in [`test_template_map_lifecycle_guards_followup.cpp`](../../Test/Test/test_template_map_lifecycle_guards_followup.cpp) and passed the native Windows full suite (**7,918/7,918**). Other rows remain open; see the [implementation batch log](lifecycle_implementation_batch_2026-12.md).

**Review date:** 2026-12-05. Native Windows source/body inspection only. No source, test, or build files changed; no builds/tests run. `Libft/AGENTS.md` is used as the normative lifecycle contract. Candidate direct bodies are from `test_template_map_thread_safety.cpp`, `test_template_map_lookup_growth.cpp`, `test_template_allocator_failures.cpp`, and `test_template.cpp`; the last contains both registered `FT_TEST`s and legacy plain helpers, and only `FT_TEST` bodies count as coverage. Other suites use ft_map-backed application fields but do not count as direct map API tests unless they call and assert the map method itself.

Each counted row is a single behavior and lifecycle state. Guarded methods get separate UNINITIALISED and DESTROYED cases. Ordinary behavior evidence is stated by method below. De facto implementation behavior is not promoted to a contract where AGENTS requires initialization first. Allocator or lock paths are only counted when the failure site is reachable and the test injects that specific failure.

## Public API and existing direct behavior evidence

| Public API surface | Direct body evidence reviewed | Normal/failure behavior established |
|---|---|---|
| `initialize`, `destroy`, `move`, `copy_from`, `move_from` | `test_map_move_transfers_thread_safety`, `test_map_copy_retains_thread_safety`, `test_map_error_queries_follow_lifecycle_contract` | initialize success, destroy once, copy into fresh, move_from into fresh and initialized target; no direct mutex-transfer assertion; no explicit `move()` call, self move/copy, destroy/reinit, initialized-source setup failure-state matrix |
| `operator=(const&)`, `operator=(&&)` | No direct map assignment body found | No direct evidence |
| `insert(const&,const&)`, `insert(const&,&&)` | `test_ft_map_integral_lookup_and_removal_preserve_insertion_order`, `test_ft_map_growth_failure_keeps_existing_entries`, `test_ft_map_insert_unique_relocates_only_after_successful_growth_allocation` (insert_unique distinct API), allocator-failure test | ordinary insert, duplicate key updates value, growth; copy/move growth failures from element `initialize` callback; no exact standard insert allocation injection |
| `insert_unique(Pair&,Relocate)` | `test_ft_map_insert_unique_relocates_only_after_successful_growth_allocation` | duplicate leaves prepared entry, allocation failure leaves entry/map and relocation count unchanged, retry succeeds |
| `find` mutable/const, `find_as` mutable/const | borrowed-key and integral lookup bodies | present/missing lookup; borrowed string key, mutable and const `find_as`; const ordinary `find` not directly shown |
| `visit_value` mutable/const, `visit_values`, `visit_entries`, `for_each` | `test_template_map_visit_value_reports_absent_and_callback_errors` | mutable/const visit_value present/missing and callback error; no direct body for other visitor APIs |
| `remove`, `erase_value`, `erase_at`, `remove_transactional`, `erase_if` | integral removal, suffix erase, transactional remove bodies | remove existing and insertion order; erase_at valid/missing index and shift count; transactional copy failure preserves map, retry/missing-key/tail removal; no direct erase_value/erase_if body |
| `empty`, `clear`, `size`, `capacity`, `end`, `at` mutable/const | lookup/integral/transactional bodies | empty/size/capacity/end/at ordinary use; const at not directly evidenced; no direct clear behavior assertion |
| thread safety, lock/unlock, queries | `test_map_thread_safety_toggles_mutex`, `test_map_move_transfers_thread_safety`, error-query test | disabled/enabled state, null-mutex no-op lock/unlock, successful lock/unlock, disable and re-enable; no concurrent lock wait or direct move mutex transfer assertion |
| `compare` | No direct map comparison body found | No direct evidence |
| `get_error`, `get_error_str` | `test_map_error_queries_follow_lifecycle_contract` | both abort when fresh; live/destroyed reads return success diagnostic |

## Lifecycle method behaviors

| Stable ID | One behavior | Evidence and status |
|---|---|---|
| MAP-LC-001 | Constructing a map with requested initial capacity then initializing permits subsequent use at that capacity | `test_ft_map_insert_unique_relocates_only_after_successful_growth_allocation` uses initial capacity 1, initializes, inserts and asserts capacity 1; **COVERED** |
| MAP-LC-059 | Fresh constructor state is explicitly observable as UNINITIALISED | No direct `is_initialised()` assertion; **MISSING** |
| MAP-LC-002 | `initialize()` on fresh object succeeds | Many map bodies; **COVERED** |
| MAP-LC-003 | `initialize()` on DESTROYED object succeeds and resets capacity to configured initial capacity | No direct same-object destroy/reinitialize test; **MISSING** |
| MAP-LC-004 | `initialize()` while already INITIALISED aborts | Source guard; no map body; **MISSING** |
| MAP-LC-005 | initialize rejects initial capacity above `MAXIMUM_CAPACITY` with NO_MEMORY | `test_ft_map_integral_lookup_and_removal_preserve_insertion_order`; **COVERED** |
| MAP-LC-040 | Oversized-capacity initialize leaves `_initialised_state == DESTROYED` and capacity zero | Same body checks only return code; **MISSING** |
| MAP-LC-006 | initialize backing allocation failure returns NO_MEMORY | Positive initial capacity reaches backing `cma_malloc`; no direct injection body; **MISSING** |
| MAP-LC-049 | initialize backing allocation failure leaves state DESTROYED and capacity zero | No direct body asserts failure state/fields; **MISSING** |
| MAP-LC-007 | `destroy()` on initialized map returns success | `test_map_error_queries_follow_lifecycle_contract`; **COVERED** |
| MAP-LC-041a | `destroy()` invokes key destructor for each live entry | No body with tracked key destructor; **MISSING** |
| MAP-LC-041b | `destroy()` invokes mapped-value destructor for each live entry | No body with tracked mapped-value destructor; **MISSING** |
| MAP-LC-050 | `destroy()` removes an enabled recursive mutex | Teardown implementation calls disable; no direct post-destroy mutex assertion; **MISSING** |
| MAP-LC-051 | `destroy()` releases backing allocation and resets data/capacity/size | No direct field assertion after destroy; **MISSING** |
| MAP-LC-054 | Self-`compare()` on UNINITIALISED object bypasses initialization guard | Source returns equality before lifecycle check; AGENTS requires initialized object before first use; no direct body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-055 | `clear()` on UNINITIALISED object is currently a silent no-op | AGENTS pre-use rule conflicts with source no-op; no direct body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-056 | `clear()` on DESTROYED object is currently a silent no-op | AGENTS pre-use rule conflicts with source no-op; no direct body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-061 | Self-`compare()` on DESTROYED object bypasses initialization guard | Same early self-equality branch as uninitialized case; no direct body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-046 | `destroy()` leaves `_initialised_state == DESTROYED` | Error-query body reads diagnostics after destroy but does not assert state byte; **MISSING** |
| MAP-LC-008 | `destroy()` on fresh UNINITIALISED map is a no-op success and retains UNINITIALISED state | AGENTS requires no-op; source mutates state to DESTROYED; no body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-009 | repeated `destroy()` on DESTROYED map succeeds | No direct body; **MISSING** |
| MAP-LC-010 | `move_from()` self-source is success/no-op and keeps entries | Explicit branch; no direct body; **MISSING** |
| MAP-LC-011 | `move_from()` initialized source into fresh destination transfers source entries | `test_map_move_transfers_thread_safety`; **COVERED** |
| MAP-LC-057 | Successful `move_from()` empties source while leaving it in documented reusable state | Existing body does not query the original source after move; implementation leaves state INITIALISED with zero size/capacity; post-move source contract is not established; **PROVISIONAL** |
| MAP-LC-012 | `move_from()` into initialized destination makes source entry/value accessible in destination | Same body checks transferred entry; **COVERED** |
| MAP-LC-058 | `move_from()` into initialized destination removes prior destination-only entries | Same body does not lookup old key 5 after move; **MISSING** |
| MAP-LC-013 | `move_from()` initialized source into DESTROYED destination reinitializes destination and transfers entries | No direct body; **MISSING** |
| MAP-LC-016 | `move()` public wrapper transfers initialized source to fresh destination and returns success | No direct call; test only calls `move_from`; **MISSING** |
| MAP-LC-017 | `move()` self-source follows `move_from` no-op | No direct call; **MISSING** |
| MAP-LC-042 | `move()` wrapper into initialized destination replaces destination with source entries | No direct `move()` call; separate from `move_from`; **MISSING** |
| MAP-LC-043 | `move()` wrapper into DESTROYED destination reinitializes and transfers source entries | No direct body; **MISSING** |

| MAP-LC-019 | `copy_from()` self-source succeeds without mutation | Explicit branch; no body; **MISSING** |
| MAP-LC-020 | `copy_from()` initialized source into fresh destination copies entries | `test_map_copy_retains_thread_safety` establishes copy into fresh destination; **COVERED** |
| MAP-LC-021 | `copy_from()` into initialized destination makes source entries accessible | `test_ft_map_copy_reports_entry_failure_and_keeps_destination`; **COVERED** |
| MAP-LC-060 | Successful `copy_from()` into initialized destination removes old destination-only entries | Same body does not check old key 3 is absent; **MISSING** |
| MAP-LC-022 | `copy_from()` initialized source into DESTROYED destination initializes and copies | No direct body; **MISSING** |
| MAP-LC-027 | copy assignment self-source is a no-op | No direct map operator= body; **MISSING** |
| MAP-LC-047 | move assignment self-source is a no-op | No direct map operator= body; **MISSING** |
| MAP-LC-028 | copy assignment to UNINITIALISED destination currently implicitly initializes it and copies source | Implementation auto-initializes, contrary to AGENTS assignment rule; no body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-029 | move assignment to UNINITIALISED destination currently implicitly initializes it and transfers source | Same discrepancy; no body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-030 | copy assignment to DESTROYED destination currently implicitly initializes it and copies source | Same discrepancy; no body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-031 | move assignment to DESTROYED destination currently implicitly initializes it and transfers source | Same discrepancy; no body; **PROVISIONAL** — requirement/source discrepancy |
| MAP-LC-044 | Copy assignment into initialized destination replaces entries | No direct map assignment body; **MISSING** |
| MAP-LC-045 | Move assignment into initialized destination transfers entries | No direct map assignment body; **MISSING** |

| MAP-LC-036 | `get_error()` on UNINITIALISED object aborts | `test_map_error_queries_follow_lifecycle_contract`; **COVERED** |
| MAP-LC-037 | `get_error_str()` on UNINITIALISED object aborts | Same body; **COVERED** |
| MAP-LC-038 | `get_error()` on DESTROYED object is valid | Same body; **COVERED** |
| MAP-LC-039 | `get_error_str()` on DESTROYED object is valid | Same body; **COVERED** |
| MAP-LC-052 | Destructor on UNINITIALISED map completes without abort | No registered body exits scope with fresh uninitialized map; **MISSING** |
| MAP-LC-053 | Destructor on DESTROYED map completes without abort | Map destroyed before scope exit in direct map error-query test; **COVERED** |

## Per-public-method lifecycle guards

For each listed guarded API, UNINITIALISED and DESTROYED state are separate runnable assertions. No reviewed body directly invokes any of these `ft_map` methods on those states. Therefore each row below is MISSING. Delegation does not merge public methods: each public overload has its own lifecycle entry point and deserves its own assertion.

| Stable ID | Method / overload and receiver state | Source guard |
|---|---|---|
| MAP-G01-U | `insert(const Key&,const MappedType&)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G01-D | `insert(const Key&,const MappedType&)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G02-U | `insert(const Key&,MappedType&&)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G02-D | `insert(const Key&,MappedType&&)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G03-U | `insert_unique(Pair&,Relocate)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G03-D | `insert_unique(Pair&,Relocate)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G04-U | `find(Key&) mutable` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G04-D | `find(Key&) mutable` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G05-U | `find(Key&) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G05-D | `find(Key&) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G06-U | `find_as(LookupKey&) mutable` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G06-D | `find_as(LookupKey&) mutable` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G07-U | `find_as(LookupKey&) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G07-D | `find_as(LookupKey&) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G08-U | `visit_value(Visit) mutable` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G08-D | `visit_value(Visit) mutable` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G09-U | `visit_value(Visit) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G09-D | `visit_value(Visit) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G10-U | `visit_values(Visit) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G10-D | `visit_values(Visit) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G11-U | `visit_entries(Visit) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G11-D | `visit_entries(Visit) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G12-U | `remove(const Key&)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G12-D | `remove(const Key&)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G13-U | `erase_value(Key,Validate,Relocate)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G13-D | `erase_value(Key,Validate,Relocate)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G14-U | `erase_at(index,Relocate)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G14-D | `erase_at(index,Relocate)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G15-U | `remove_transactional(Key,Transfer,CanShift)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G15-D | `remove_transactional(Key,Transfer,CanShift)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G16-U | `for_each(Visit)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G16-D | `for_each(Visit)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G17-U | `erase_if(Predicate,Relocate)` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G17-D | `erase_if(Predicate,Relocate)` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G18-U | `empty() const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G18-D | `empty() const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G19-U | `size() const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G19-D | `size() const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G20-U | `capacity() const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G20-D | `capacity() const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G21-U | `end() mutable` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G21-D | `end() mutable` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G22-U | `end() const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G22-D | `end() const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G23-U | `at(Key&) mutable` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G23-D | `at(Key&) mutable` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G24-U | `at(Key&) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G24-D | `at(Key&) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G25-U | `enable_thread_safety()` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G25-D | `enable_thread_safety()` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G26-U | `disable_thread_safety()` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G26-D | `disable_thread_safety()` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G27-U | `is_thread_safe() const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G27-D | `is_thread_safe() const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G28-U | `lock(bool*) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G28-D | `lock(bool*) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G29-U | `unlock(bool) const` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G29-D | `unlock(bool) const` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G30-U | `compare(other) receiver` receiver in UNINITIALISED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G30-D | `compare(other) receiver` receiver in DESTROYED aborts | `errno_abort_if_uninitialised_or_destroyed` or source lifecycle guard; no direct body; **MISSING** |
| MAP-G31-U | `copy_from(source)` source in UNINITIALISED aborts | `errno_abort_lifecycle` in `ft_map::copy_from`; no direct body; **MISSING** |
| MAP-G31-D | `copy_from(source)` source in DESTROYED aborts | Implementation aborts, but AGENTS permits destroyed-source propagation for copy/move paths; **PROVISIONAL — requirement/source discrepancy** |
| MAP-G32-U | `move_from(source)` source in UNINITIALISED aborts | `errno_abort_lifecycle` in `ft_map::move_from`; no direct body; **MISSING** |
| MAP-G32-D | `move_from(source)` source in DESTROYED aborts | Implementation aborts, but AGENTS permits destroyed-source propagation for copy/move paths; **PROVISIONAL — requirement/source discrepancy** |
| MAP-G33-U | `move(source)` source in UNINITIALISED aborts through `move_from` | `ft_map::move` delegates to `move_from`, whose source guard calls `errno_abort_lifecycle`; no direct body; **MISSING** |
| MAP-G33-D | `move(source)` source in DESTROYED aborts through `move_from` | Implementation aborts, but AGENTS permits destroyed-source propagation for copy/move paths; **PROVISIONAL — requirement/source discrepancy** |
| MAP-G34-U | `operator=(const&)` source in UNINITIALISED aborts | `errno_abort_lifecycle` in copy assignment; no direct body; **MISSING** |
| MAP-G34-D | `operator=(const&)` source in DESTROYED aborts | Implementation aborts, but AGENTS permits destroyed-source propagation for copy/move paths; **PROVISIONAL — requirement/source discrepancy** |
| MAP-G35-U | `operator=(rvalue)` source in UNINITIALISED aborts | `errno_abort_lifecycle` in move assignment; no direct body; **MISSING** |
| MAP-G35-D | `operator=(rvalue)` source in DESTROYED aborts | Implementation aborts, but AGENTS permits destroyed-source propagation for copy/move paths; **PROVISIONAL — requirement/source discrepancy** |
| MAP-G36-U | `compare(other)` argument UNINITIALISED aborts | Source lifecycle guard; no direct body; **MISSING** |
| MAP-G36-D | `compare(other)` argument DESTROYED aborts | Source lifecycle guard; no direct body; **MISSING** |

## APIs whose lifecycle behavior is not a guard gap

- `clear()` explicitly returns without mutation for UNINITIALISED and DESTROYED objects rather than aborting. AGENTS requires initialization before use; these states are recorded as a requirement/implementation discrepancy, not as valid-use coverage or inferred missing behaviors. No direct clear test body found.
- `has_active_lock()` and `is_initialised()` expose state without requiring an initialized object by design; no direct state-transition body found. These query-only cases are excluded from totals.
- Assignment operators currently initialize a non-initialized destination implicitly before `copy_from`/`move_from`; this conflicts with AGENTS' assignment rule and is recorded above as PROVISIONAL. Do not treat the behavior as a valid contract until reconciled. `compare()` returns 0 for self-comparison before checking lifecycle state; this also bypasses AGENTS pre-use expectations and has no direct test body.
- `visit_values()` delegates to `visit_entries()`, and `find()` delegates to `find_as()`, but each remains separately listed in the lifecycle grid per explicit public-method scope. No duplication is made for a single method's identical result within the same state.

## Distinct failure sites, reachability, and evidence

| Stable ID | Method/site | Reachability and body evidence | Status |
|---|---|---|---|
| MAP-F-003 | Copy `insert` growth allocation failure leaves existing size unchanged | `test_ft_map_resize_allocation_failure_sets_errno` injects allocation failure and checks size remains one; **COVERED** |
| MAP-F-052 | Copy `insert` growth allocation failure preserves prior key/value contents | Existing allocation-failure body checks only size, not lookup/value; **MISSING** |
| MAP-F-022 | Copy `insert` growth allocation failure reports NO_MEMORY through `get_error()` | Same body does not query diagnostic or retry; **MISSING** |
| MAP-F-004 | `insert(const&,&&)` growth allocation failure | Growth failure can be reached on rvalue insert, but tested failure callback returns an element-init error, not CMA allocation failure | **MISSING** |
| MAP-F-005 | `insert_unique` growth allocation failure before relocation | `test_ft_map_insert_unique_relocates_only_after_successful_growth_allocation` asserts entry/map intact and retry success | **COVERED** |
| MAP-F-006 | `insert(const&,const&)` key initialization failure | Reachable when Key has `initialize(const Key&)`; no exact failing-key body | **MISSING** |
| MAP-F-007 | `insert(const&,const&)` mapped initialization failure | Reachable when MappedType has initialize; existing growth fixture makes mapped init fail during relocation, not new-entry mapped setup | **MISSING** |
| MAP-F-008 | Copy `insert` growth mapped-value copy-initialization failure preserves existing entries and retries | `test_ft_map_growth_failure_keeps_existing_entries`; callback returns `FT_ERR_SYS_MUTEX_LOCK_FAILED`, old entries preserved, retry succeeds; **COVERED** |
| MAP-F-023 | Move `insert` growth mapped-value copy-initialization failure preserves existing entries and retries | Same test exercises the rvalue overload and checks old entries/retry; **COVERED** |
| MAP-F-024 | Move `insert` growth failure preserves caller rvalue source | Same test does not assert source's moved-from/value state; **MISSING** |
| MAP-F-025 | New entry Key initialization failure after successful growth leaves map unchanged | No injection body at this site; **MISSING** |
| MAP-F-026 | Copy `insert` new mapped-value initialization failure after growth leaves map unchanged | No injection body at this site; **MISSING** |
| MAP-F-031 | Move `insert` new key copy-initialization failure after growth leaves map unchanged | No injection body at this site; **MISSING** |
| MAP-F-032 | Move `insert` new mapped-value move-initialization failure after growth leaves map unchanged | No injection body at this site; **MISSING** |
| MAP-F-048 | Copy `insert` growth key copy-initialization failure preserves entries | `grow_for_insert` copies each stored key; no injected key failure body; **MISSING** |
| MAP-F-049 | Move `insert` growth key copy-initialization failure preserves entries | Same `grow_for_insert` path; no injected key failure body; **MISSING** |
| MAP-F-050 | Initialized-destination `copy_from` key initialization failure preserves old destination entries | `copy_entries` key path not forced to fail; **MISSING** |
| MAP-F-009 | `copy_from` replacement buffer allocation failure with initialized destination | Reachable when replacement allocation is required (nonempty target or insufficient capacity); no direct allocation injection body | **MISSING** |
| MAP-F-010 | Initialized-destination `copy_from` mapped-value initialization failure preserves prior entries | `test_ft_map_copy_reports_entry_failure_and_keeps_destination` asserts contents preserved; **COVERED** |
| MAP-F-011a | Fresh-destination `copy_from` key initialization failure cleans to DESTROYED | No key-initialize failure body; **MISSING** |
| MAP-F-011b | Fresh-destination `copy_from` mapped-value initialization failure cleans to DESTROYED | Existing body exercises mapped-value failure and retry but not lifecycle byte; **MISSING** |
| MAP-F-012a | `copy_from` first mutex acquisition failure | `lock_pair` first acquisition; no deterministic map mutex failure seam/body; **PROVISIONAL** |
| MAP-F-012b | `copy_from` second mutex acquisition failure releases first lock | `lock_pair` second acquisition; no deterministic map mutex failure seam/body; **PROVISIONAL** |
| MAP-F-013a | `move_from` first mutex acquisition failure preserves source and destination | Reachable paired-lock path; no deterministic map mutex failure body; **PROVISIONAL** |
| MAP-F-013b | `move_from` second mutex acquisition failure releases first lock and preserves source/destination | Reachable paired-lock path; no deterministic map mutex failure body; **PROVISIONAL** |
| MAP-F-014 | `remove_transactional` replacement-buffer allocation failure preserves map | Reachable only for non-tail removal needing transactional replacement; no allocator injection body | **MISSING** |
| MAP-F-015 | `remove_transactional` retained suffix copy failure preserves map and retries | `test_ft_map_transactional_remove_preserves_order_on_copy_failure`; **COVERED** |
| MAP-F-027 | `remove_transactional` retained prefix copy failure preserves map | Existing body injects failure in suffix retained entry, not prefix; **MISSING** |
| MAP-F-016a | `erase_value` missing key returns NOT_FOUND without mutation | No direct body; **MISSING** |
| MAP-F-016b | `erase_value` validator returns error and preserves entry | No direct body; **MISSING** |
| MAP-F-016c | `erase_value` validator success erases entry and relocates retained suffix | No direct body; **MISSING** |
| MAP-F-017a | `erase_at(index == size)` returns OUT_OF_RANGE and preserves entries | `test_ft_map_erase_at_shifts_only_the_suffix`; **COVERED** |
| MAP-F-017b | `erase_at(tail)` removes without relocation callback | Same body; **COVERED** |
| MAP-F-017c | `erase_at(interior)` relocates each retained suffix entry exactly once | Same body checks callback count and order; **COVERED** |
| MAP-F-017d | `erase_at(front)` relocates entire remaining suffix in insertion order | Same body checks callback count and final entry; **COVERED** |
| MAP-F-018a | `erase_if` on empty map calls no predicate and succeeds | No direct body; **MISSING** |
| MAP-F-018b | `erase_if` predicate selects no entries and preserves all | No direct body; **MISSING** |
| MAP-F-018c | `erase_if` predicate selects all entries and empties map | No direct body; **MISSING** |
| MAP-F-018d | `erase_if` mixed selection preserves retained order and relocates each retained entry | No direct body; **MISSING** |
| MAP-F-019a | `visit_entries` callback error stops traversal and propagates code | No direct body; **MISSING** |
| MAP-F-019b | `visit_values` callback error stops traversal and propagates code | No direct body; **MISSING** |
| MAP-F-019c | `visit_entries` successful traversal visits each entry in insertion order | No direct body; **MISSING** |
| MAP-F-019d | `visit_values` successful traversal visits each mapped value in insertion order | No direct body; **MISSING** |
| MAP-F-020 | `insert_unique` mutex acquisition failure | Reachable only after thread safety enabled; no deterministic mutex failure seam/body; **PROVISIONAL** |
| MAP-F-028 | `enable_thread_safety` allocation (`new`) failure leaves mutex null and supports retry | Reachable if nothrow allocation fails; no deterministic seam/body; **PROVISIONAL** |
| MAP-F-029 | `enable_thread_safety` mutex initialize failure cleans object and supports retry | Reachable after mutex allocation succeeds; no deterministic seam/body; **PROVISIONAL** |
| MAP-F-033 | `clear()` on initialized map empties entries and retains initialized storage | No direct clear body; **MISSING** |
| MAP-F-034a | Const `find(const Key&)` returns a matching entry | No direct const `find` body; **MISSING** |
| MAP-F-034b | Const `find(const Key&)` returns end for an absent key | No direct const `find` body; **MISSING** |
| MAP-F-035 | Const `at(const Key&)` returns mapped value for present key | Only mutable `at` is directly used; **MISSING** |
| MAP-F-036 | `for_each` visits each entry in insertion order and permits mapped-value mutation | No direct body; **MISSING** |
| MAP-F-037 | `compare` returns 0 for equal initialized maps | No direct body; **MISSING** |
| MAP-F-038 | `compare` reports unequal size | No direct body; **MISSING** |
| MAP-F-039 | `compare` reports a missing key in the other map | No direct body; **MISSING** |
| MAP-F-040 | `compare` reports unequal mapped values for matching keys | No direct body; **MISSING** |
| MAP-F-041 | `remove(missing_key)` leaves contents unchanged with success diagnostic | No direct missing-key remove body; **MISSING** |
| MAP-F-042a | Mutable `at(missing_key)` reports NOT_FOUND | No direct missing-key `at` body; **MISSING** |
| MAP-F-042b | Const `at(missing_key)` reports NOT_FOUND | No direct missing-key `at` body; **MISSING** |
| MAP-F-044 | `visit_values` on empty map succeeds without callback | No direct body; **MISSING** |
| MAP-F-045 | `visit_entries` on empty map succeeds without callback | No direct body; **MISSING** |
| MAP-F-046 | `for_each` on empty map succeeds without callback | No direct body; **MISSING** |
| MAP-F-047 | Rvalue `insert` on duplicate key updates mapped value | No direct rvalue duplicate-update body; **MISSING** |
| MAP-F-021a | Copy `insert` mutex acquisition failure | Reachable only after thread safety enabled; no deterministic mutex failure seam/body; **PROVISIONAL** |
| MAP-F-021b | Move `insert` mutex acquisition failure | Reachable only after thread safety enabled; no deterministic mutex failure seam/body; **PROVISIONAL** |
| MAP-LOCK-001 | Mutable `find_as` lock acquisition failure returns end and sets error | Reachable after enabling mutex; no deterministic failure seam; **PROVISIONAL** |
| MAP-LOCK-002 | Const `find_as` lock acquisition failure returns const end and sets error | Reachable after enabling mutex; no deterministic failure seam; **PROVISIONAL** |
| MAP-LOCK-003 | Mutable `visit_value` delegated lock acquisition failure propagates error | Wrapper delegates to const implementation; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-004 | Const `visit_value` lock acquisition failure propagates error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-005 | `visit_entries` lock acquisition failure propagates error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-006 | `visit_values` delegated lock acquisition failure propagates error | Delegates to `visit_entries`; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-007 | `remove` lock acquisition failure leaves entries unchanged and sets error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-008 | `erase_value` lock acquisition failure leaves entries unchanged and returns error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-009 | `erase_at` lock acquisition failure leaves entries unchanged and returns error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-010 | `remove_transactional` lock acquisition failure leaves entries unchanged and returns error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-011 | `for_each` lock acquisition failure propagates error before callback | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-012 | `erase_if` lock acquisition failure propagates error before predicate | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-013 | `empty` lock acquisition failure returns fallback and sets error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-014 | `clear` lock acquisition failure preserves entries and sets error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-015 | `size` lock acquisition failure returns fallback and sets error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-016 | `capacity` lock acquisition failure returns fallback and sets error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-017 | Mutable `end` lock acquisition failure returns fallback pointer and sets error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-018 | Const `end` lock acquisition failure returns fallback pointer and sets error | Reachable after enabling mutex; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-019 | Mutable `at` lock acquisition failure returns fallback and sets error | Reachable after enabling mutex; no deterministic seam/body; no empty-map guard for fallback; **PROVISIONAL** |
| MAP-LOCK-020 | Const `at` lock acquisition failure returns fallback and sets error | Reachable after enabling mutex; no deterministic seam/body; no empty-map guard for fallback; **PROVISIONAL** |
| MAP-LOCK-021 | Public `lock()` failure returns lock error and clears acquired flag | Reachable after enabling mutex; no deterministic failure seam/body; **PROVISIONAL** |
| MAP-LOCK-022 | `compare` first mutex acquisition failure returns -1/error | Reachable when both maps are thread-safe; no deterministic seam/body; **PROVISIONAL** |
| MAP-LOCK-023 | `compare` second mutex acquisition failure releases first lock and returns -1/error | Reachable when both maps are thread-safe; no deterministic seam/body; **PROVISIONAL** |

## Counted totals and baseline reconciliation

This count is the explicit row ledger above, including `clear()` state discrepancies as PROVISIONAL; excluding `has_active_lock()` and `is_initialised()` query-only state access because those have no AGENTS-valid state guard to assert. Duplicate lifecycle aliases have been removed before totaling. Each guarded method/state pair is counted separately; each pair-lock first/second acquisition remains an individually identified site even where seam uncertainty keeps status PROVISIONAL. The IDs are stable and parent template census rows are retired into this slice.

| Status | Rows |
|---|---:|
| COVERED | 23 |
| MISSING | 139 |
| DRAFTED | 0 |
| PROVISIONAL | 47 |
| PARTLY COVERED | 0 |
| **Total counted rows** | **209** |
Verified missing abort expectations: receiver-state pairs **MAP-G01-U/D through MAP-G30-U/D**, source-state **U** rows **MAP-G31-U through MAP-G35-U**, and argument-state pairs **MAP-G36-U/D**. For a valid fixture, use an lvalue mapped value for MAP-G01, an rvalue mapped value for MAP-G02, `noexcept` callbacks for visitor/erase callback APIs, and a distinct initialized second map for compare. `compare(this)` returns equality before any state guard, so it is excluded from the MAP-G30 abort fixture. The five destroyed-source copy/move/assignment rows **MAP-G31-D through MAP-G35-D** remain PROVISIONAL because implementation aborts while AGENTS permits destroyed-source propagation.

- `TPL-L06` is retired into `MAP-LC-002`–`MAP-LC-009` and lifecycle guard IDs. Its previous PROVISIONAL label is superseded by direct source/body review; ordinary initialize/destroy exists, but duplicate initialize, destroyed reinitialize, failed init allocation state, no-op destroy, and per-method guard cases remain.
- `TPL-L07` is retired into `MAP-LC-010`–`MAP-LC-013`, `MAP-LC-016`–`MAP-LC-017`, and wrapper-specific destination rows `MAP-LC-042`–`MAP-LC-043`. Its duplicate source-state rows are represented once in MAP-G31–G33; the existing move_from body covers fresh and initialized destinations, but does not establish public `move()`, self-move, destroyed destination/source, or invalid source state.
- Duplicate lifecycle aliases retired: `MAP-LC-014/015` -> `MAP-G32-U/D`; `MAP-LC-023/024` -> `MAP-G31-U/D`; `MAP-LC-032/033` -> `MAP-G34-U/D`; `MAP-LC-034/035` -> `MAP-G35-U/D`; `MAP-LC-018` -> `MAP-G33-U/D`; `MAP-F-030` -> `MAP-LC-040`. This removes ten duplicate rows before adding MAP-F-052.
- Old broad report's `map` family count of 4 is replaced by this method/state census. Do not add four grouped families to the IDs here.

## Scope limits

The API/state census is exhaustive over declarations in `map.hpp`, but the behavior ledger is bounded to lifecycle transitions/guards and failure/rollback paths documented above. It does not enumerate every key comparator edge, every visitor stop index, all key/value construction indices, or comparison ordering permutations. The “mutex failure” statuses remain PROVISIONAL because no reached deterministic test seam was found; `FT_ERR_SYS_MUTEX_LOCK_FAILED` returned by `map_growth_test_value::initialize` is a synthetic element error, not a mutex lock failure.



