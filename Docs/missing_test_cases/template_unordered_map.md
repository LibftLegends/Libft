# `ft_unordered_map` verified missing-test census

[Template unordered map owner draft registrations](template_unordered_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 24 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_unordered_map-24) lists their IDs and registrations and supersedes their original missing labels below. UMAP-LC-015 is deferred pending reconciliation with the destroyed-source propagation contract.

See the [lifecycle and capacity follow-up](template_unordered_map_followup.md) and [container reconciliation](template_container_reconciliation.md) for updated case dispositions, including the verified lock-failure seam and the corrected destroyed-source copy contract. The [nested iterator and proxy audit](template_unordered_map_nested_types.md) covers the nested APIs outside the scope of this ledger. The [atomic census](../missing_test_atomic_census.md) records accepted cases across these documents.

## Scope and counting unit

This count covers the public `ft_unordered_map<Key, MappedType>` lifecycle and container API in `Libft/Modules/Template/unordered_map.hpp`: public callable × the specific lifecycle state or failure site under review. Distinct overloads are separate. Nested `iterator`, `const_iterator`, and `mapped_proxy` standalone lifecycle APIs are out of scope; map-level `operator[]` proxy success/failure remains in scope. It does not enumerate every key/value permutation or generic algorithmic input. One row means one independently runnable expected outcome. Tests asserting several consequences of one operation count once; a different callable/state or allocator/lock site counts separately.

Status meanings: **COVERED** = an existing FT_TEST body directly reaches/asserts the row's outcome; **MISSING** = no such body; **PROVISIONAL** = an AGENTS-required contract is not established by implementation or the existing body, so it is a regression/contract decision rather than a valid-use expectation; **REQUIREMENT-SOURCE** = explicit AGENTS rule and implementation disagree. No test/build was run for this census; evidence is direct source/body inspection.

## State and callable census

| Stable ID | Public callable × state/outcome | Status | Evidence / reason |
|---|---|---|---|
| UMAP-LC-001 | `initialize()` on default object succeeds and initializes usable storage | COVERED | Multiple direct FT_TEST bodies assert successful initialization; initialization itself is explicitly reached and checked. |
| UMAP-LC-002 | `initialize()` while already initialized aborts | MISSING |
| UMAP-LC-003 | `initialize()` after destroyed succeeds | COVERED | `test_unordered_map_initialize_allocation_failure_sets_no_memory` retries after failure; other tests explicitly initialize after destroy. Body confirms reinit. |
| UMAP-LC-004 | `initialize()` storage allocation fails and leaves DESTROYED | COVERED | `test_unordered_map_initialize_allocation_failure_sets_no_memory`; size-overflow test also checks failed init. |
| UMAP-LC-005 | `initialize()` mutex allocation/initialize failure cleans storage and leaves DESTROYED | MISSING | Source has a distinct post-storage mutex failure path; no FT_TEST injection for mutex allocation or initialize. |
| UMAP-LC-006 | `destroy()` on uninitialized object is success/no-op | COVERED | `test_unordered_map_uninitialised_destroy_succeeds`. |
| UMAP-LC-007 | `destroy()` on destroyed object is success/no-op | MISSING | No second-destroy map test identified. |
| UMAP-LC-008 | `destroy()` on initialized object releases contents/storage and reaches DESTROYED | COVERED | Many direct bodies, including erase/proxy/allocation tests, call and assert successful destroy. |
| UMAP-LC-009 | `destroy()` lock acquisition failure still completes cleanup | MISSING | Source returns on lock failure before cleanup; no injectable mutex-lock failure test. |
| UMAP-LC-010 | Destructor on uninitialized object is silent | COVERED | `test_unordered_map_uninitialised_destructor_succeeds`. |
| UMAP-LC-011 | Destructor on destroyed object is silent | COVERED | Multiple bodies explicitly call `destroy()` before scope exit; destruction of an already-destroyed object is exercised by the destructor. |
| UMAP-LC-012 | Destructor on initialized object delegates cleanup and leaves no allocation | MISSING | The memory-accounting body explicitly calls `destroy()` before scope exit, so it only proves destructor-after-destroy. No body relies on destructor alone to release initialized storage. |
| UMAP-LC-013 | Copy assignment self-assignment is no-op | MISSING | No test body performs `map = map`. |
| UMAP-LC-014 | Copy assignment from uninitialized source aborts | MISSING |
| UMAP-LC-015 | Copy assignment from destroyed source aborts | MISSING | Source checks any non-initialized source; no direct test. |
| UMAP-LC-016 | Copy assignment into initialized destination copies contents and keeps independent mutex | COVERED | `test_ft_unordered_map_copy_assignment_rebuilds_mutex` asserts data and locks on both objects. |
| UMAP-LC-017 | Copy assignment into uninitialized/destroyed destination follows caller-initialize requirement | PROVISIONAL | AGENTS says assignments must not implicitly initialize; source does initialize destination. This is a normative/source discrepancy; don't assert valid behavior until contract resolution. |
| UMAP-LC-018 | Copy assignment source mutex lock failure leaves destination/source consistent | MISSING | Source has an explicit `other.lock_internal` failure return; no lock failure seam/body. |
| UMAP-LC-019 | Move assignment self-assignment is no-op | MISSING | No self move-assignment test. |
| UMAP-LC-020 | Move assignment from uninitialized source aborts | MISSING |
| UMAP-LC-021 | Move assignment from destroyed source propagates DESTROYED to destination | MISSING | Source has a dedicated destroyed-source branch; no direct body. |
| UMAP-LC-022 | Move assignment from initialized source transfers storage and destroys source | COVERED | `test_ft_unordered_map_move_assignment_reinitializes_mutex` verifies destination values/mutex and source reinitialization. |
| UMAP-LC-023 | Move assignment into initialized destination releases/replaces old resources | COVERED | Same test begins with initialized destination and validates transferred contents; old-resource release is exercised. |
| UMAP-LC-024 | Move assignment into uninitialized/destroyed destination per AGENTS copy/move commit/failure rules | PROVISIONAL | AGENTS requires source preservation until potentially-failing work completes and DESTROYED destination on failure; source's transfer is direct pointer assignment and no failure phase. Contract mismatch/exception needs explicit resolution. |

| UMAP-LC-027 | `enable_thread_safety()` when uninitialized | COVERED | `test_unordered_map_uninitialised_enable_thread_safety_aborts`. |
| UMAP-LC-028 | `enable_thread_safety()` when destroyed | REQUIREMENT-SOURCE | Implementation only rejects UNINITIALISED; AGENTS lifecycle requirements imply lifecycle operation should require INITIALISED. No destroyed-state evidence. |
| UMAP-LC-029 | `enable_thread_safety()` initialized allocation success / idempotent enable | COVERED | Recursive-mutex and copy/move bodies enable and check mutex; idempotent same-object repeated enable not isolated. |
| UMAP-LC-030 | `enable_thread_safety()` mutex allocation failure | MISSING | Explicit `new (nothrow)` failure site; no injection/body. |
| UMAP-LC-031 | `enable_thread_safety()` recursive-mutex initialize failure and cleanup | MISSING | Distinct explicit failure branch after allocation; no injection/body. |
| UMAP-LC-032 | `disable_thread_safety()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_disable_thread_safety_aborts`. |
| UMAP-LC-033 | `disable_thread_safety()` destroyed abort | MISSING |
| UMAP-LC-034 | `disable_thread_safety()` initialized with mutex destroys it | MISSING | No direct call/body asserts disable success; destroy cleans mutex independently. |
| UMAP-TS-034 | `disable_thread_safety()` initialized with no mutex succeeds | MISSING | Null-mutex branch has no dedicated body. |
| UMAP-LC-035 | `is_thread_safe()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_is_thread_safe_aborts`. |
| UMAP-LC-036 | `is_thread_safe()` destroyed abort | MISSING |
| UMAP-LC-037 | `is_thread_safe()` reflects initialized mutex on/off | COVERED | Recursive-mutex and copy/move bodies assert enabled state; explicit post-disable assertion absent. |
| UMAP-LC-038 | `is_initialised()` reports lifecycle states (query exception) | MISSING | No direct query test identified. |
| UMAP-LC-039 | `lock()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_lock_aborts`. |
| UMAP-LC-040 | `lock()` destroyed abort | MISSING |
| UMAP-LC-041 | `lock()` without a mutex returns success and `lock_acquired=false` | MISSING | Helper explicitly succeeds without mutex; no direct body. |
| UMAP-LC-042 | `lock()` with mutex acquires and marks true | COVERED | Recursive-mutex and copy/move bodies assert acquired. |
| UMAP-LC-043 | `lock()` lock-error site propagates error | MISSING | No reachable failure injection seam/body. |
| UMAP-LC-044 | `unlock()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_unlock_aborts`. |
| UMAP-LC-045 | `unlock()` destroyed abort | MISSING |
| UMAP-LC-046 | `unlock()` releases acquired mutex and no-op on false/no mutex | COVERED | Recursive-mutex depth and methods-leave-unlocked bodies exercise acquired release; false/no mutex not isolated. |
| UMAP-LC-047 | `insert()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_insert_aborts`. |
| UMAP-LC-048 | `insert()` destroyed abort | MISSING |
| UMAP-LC-049 | `insert()` new key, duplicate update, and ordinary growth preserve entries | COVERED | Allocation, erase/growth, and recursive mutex bodies exercise insert; duplicate replacement is not isolated. |
| UMAP-LC-050 | `insert()` initial storage invalid-state / probe-internal-error outcomes | MISSING | Source internal branches have no direct body. |
| UMAP-LC-051 | `insert()` allocator failure at first growth allocation preserves existing entries/size | COVERED | `test_unordered_map_late_resize_failure_preserves_entries_and_state`. |
| UMAP-LC-052 | `insert()` allocator failure at second growth allocation frees first new buffer and preserves old contents | MISSING | `resize_unlocked` allocates the pair table first and occupancy table second, freeing the new pair table if the second allocation fails. Existing limit-64 coverage fails the first request (160 bytes for the 20-entry pair table). Missing recipe: use `int,int`, default capacity 10, insert five entries, start CMA tracking before initialize, then fail-after-1 `ALLOCATE` before inserting key six. Assert NO_MEMORY, unchanged size and all five pairs, unchanged old storage, first temporary allocation freed; optionally assert two allocation attempts and unchanged active allocation count. |
| UMAP-LC-053 | `insert()` capacity doubling overflow returns NO_MEMORY | MISSING | Source has explicit overflow branch; no reachable direct body. |
| UMAP-LC-054 | Mutable `find()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_find_aborts`. |
| UMAP-LC-055 | Const `find()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_find_const_aborts`. |
| UMAP-FIND-056M | Mutable `find()` destroyed abort | MISSING | Source lifecycle guard aborts; no destroyed-state body. |
| UMAP-FIND-056C | Const `find()` destroyed abort | MISSING | Source lifecycle guard aborts; no destroyed-state body. |
| UMAP-FIND-057M | Mutable `find()` found/missing iterator result | COVERED | `test_unordered_map_growth_preserves_a_value_referenced_from_another_entry` uses mutable find and checks result; failure/empty coverage remains absent. |
| UMAP-FIND-057C | Const `find()` found/missing iterator result | MISSING | No map const-find body identified outside uninitialized abort. |
| UMAP-FIND-058M | Mutable `find()` lock failure returns end and sets error | MISSING | Mutable overload has its own lock-failure return; no lock failure seam/body. |
| UMAP-FIND-058C | Const `find()` lock failure returns end and sets error | MISSING | Const overload has its own lock-failure return; no lock failure seam/body. |
| UMAP-LC-059 | `erase()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_erase_aborts`. |
| UMAP-LC-060 | `erase()` destroyed abort | MISSING |
| UMAP-LC-061 | `erase()` missing key leaves contents unchanged | MISSING | No direct absent-key erase assertion identified. |
| UMAP-LC-062 | `erase()` removes key and repairs wrapped/mixed probe clusters | COVERED | `test_unordered_map_erase_preserves_lookup_in_wrapped_and_mixed_clusters`. |
| UMAP-LC-063 | `erase()` lock failure returns without mutation | MISSING | Source has lock-error branch; no failure seam/body. |
| UMAP-LC-064U | `erase_and_copy()` uninitialized abort | MISSING | Source lifecycle guard aborts; no corresponding registered FT_TEST body. |
| UMAP-LC-064D | `erase_and_copy()` destroyed abort | MISSING | Source lifecycle guard aborts; no corresponding registered FT_TEST body. |
| UMAP-LC-065 | `erase_and_copy()` copies removed value and removes entry | MISSING | No direct body found. |
| UMAP-LC-066 | `erase_and_copy()` missing-key preserves output | MISSING | Documented header contract; no test. |
| UMAP-LC-067 | `erase_and_copy()` lock failure preserves output/map | MISSING | Distinct source branch; no failure injection. |
| UMAP-LC-068 | `empty()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_empty_aborts`. |
| UMAP-LC-069 | `empty()` destroyed abort | MISSING |
| UMAP-LC-070 | `empty()` reflects empty/nonempty | MISSING | No direct map body identified. |
| UMAP-LC-071 | `empty()` lock failure fallback/error | MISSING | Source returns true on lock error; no seam/body. |
| UMAP-LC-072 | `clear()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_clear_aborts`. |
| UMAP-LC-073 | `clear()` destroyed abort | MISSING |
| UMAP-LC-074 | `clear()` empties contents but retains storage/capacity | MISSING | No direct assertion identified. |
| UMAP-LC-075 | `clear()` lock failure leaves contents unchanged | MISSING | No failure seam/body. |
| UMAP-LC-076 | `size()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_size_aborts`. |
| UMAP-LC-077 | `size()` destroyed abort | MISSING |
| UMAP-LC-078 | `size()` success after insert/erase/clear | COVERED | Allocation/proxy/erase tests assert size in normal state. |
| UMAP-LC-079 | `size()` lock failure fallback/error | MISSING | No failure seam/body. |
| UMAP-LC-080 | `bucket_count()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_bucket_count_aborts`. |
| UMAP-LC-081 | `bucket_count()` destroyed abort | MISSING |
| UMAP-LC-082 | `bucket_count()` reports initial and grown capacity | MISSING | No direct capacity assertion found. |
| UMAP-LC-083 | `bucket_count()` lock failure fallback/error | MISSING | No failure seam/body. |
| UMAP-LC-084 | `has_valid_storage()` uninitialized guard | COVERED | Test expects abort, but source invokes only `errno_abort_if_uninitialised`; direct outcome matches. |
| UMAP-LC-085 | `has_valid_storage()` destroyed-state behavior | REQUIREMENT-SOURCE | Source only rejects UNINITIALISED; destroyed objects therefore return false. AGENTS says lifecycle methods require INITIALISED absent explicit query exception. |
| UMAP-LC-086 | `has_valid_storage()` initialized storage true | MISSING | No direct true assertion identified. |
| UMAP-LC-087 | `has_valid_storage()` lock failure returns false/error | MISSING | No failure seam/body. |
| UMAP-LC-088a | `get_error()` uninitialized abort | MISSING |
| UMAP-LC-089 | `get_error()` destroyed state is valid and reports thread-local error | MISSING |
| UMAP-LC-090 | `get_error_str()` uninitialized abort | MISSING |
| UMAP-LC-091 | `get_error_str()` destroyed-state query | MISSING |
| UMAP-LC-092 | Mutable `begin()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_begin_aborts`. |
| UMAP-LC-093 | Mutable `begin()` destroyed state behavior | REQUIREMENT-SOURCE | Source only rejects UNINITIALISED, unlike `end()` and AGENTS method-state contract. |
| UMAP-LC-094 | Mutable `end()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_end_aborts`. |
| UMAP-LC-095 | Mutable `end()` destroyed abort | MISSING |
| UMAP-LC-096 | Const `begin()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_begin_const_aborts`. |
| UMAP-LC-097 | Const `begin()` destroyed abort | MISSING |
| UMAP-LC-098 | Const `end()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_end_const_aborts`. |
| UMAP-LC-099 | Const `end()` destroyed abort | MISSING |
| UMAP-LC-100 | Mutable `at()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_at_aborts`. |
| UMAP-LC-101 | Mutable `at()` destroyed abort | MISSING |
| UMAP-LC-102 | Const `at()` uninitialized abort | COVERED | `test_unordered_map_uninitialised_at_const_aborts`. |
| UMAP-LC-103 | Const `at()` destroyed-state behavior | REQUIREMENT-SOURCE | Source only rejects UNINITIALISED; AGENTS requires state-valid access methods to reject destroyed state. |
| UMAP-LC-104 | Mutable `at()` existing/missing key returns value/error | COVERED | `test_unordered_map_failure_paths_leave_mutex_unlocked` asserts missing-key error; `test_unordered_map_late_resize_failure_preserves_entries_and_state` reads an existing key successfully. |
| UMAP-LC-105 | Const `at()` existing/missing key returns value/error | MISSING | No const-at body. |
| UMAP-LC-106 | Mutable/const `at()` lock failure fallback/error | MISSING | Separate overload lock branches have no failure seam/body. |
| UMAP-LC-107 | `operator[]` uninitialized abort | COVERED | `test_unordered_map_uninitialised_operator_index_aborts`. |
| UMAP-LC-108 | `operator[]` destroyed abort | MISSING |
| UMAP-LC-109 | `operator[]` existing key returns valid proxy and updates mapped value | COVERED | `test_unordered_map_mapped_proxy_assignment_updates_value` and arrow update. |
| UMAP-LC-110 | `operator[]` missing key inserts default mapped value | COVERED | `test_unordered_map_mapped_proxy_missing_key_creates_valid_entry`. |
| UMAP-LC-111 | `operator[]` proxy insertion failure returns invalid proxy and preserves map | COVERED | `test_unordered_map_operator_index_late_failure_returns_invalid_proxy`. |
| UMAP-LC-112 | `operator[]` lock acquisition failure returns invalid proxy | MISSING | Distinct source failure site; no lock failure seam/body. |
| UMAP-LC-113 | `operator[]` invalid storage returns invalid proxy | MISSING | Distinct internal branch; no direct reachable test. |

## Exact totals and baseline reconciliation

The table is a row-level census, not an estimate. It contains **116 rows: 44 COVERED, 66 MISSING, 2 PROVISIONAL, and 4 REQUIREMENT-SOURCE**. Combined `find` aliases were retired; lock failures and `erase_and_copy` state guards are split by exact overload/state.

Baseline lineage:

- `TPL-L08` is not retired wholesale. Its initialize/destroy/reinitialize claims split into UMAP-LC-003/004/006/008 and the missing/provisional branches above. The generic “uninitialized guard” claim maps only to individually evidenced abort rows UMAP-LC-027, 032, 035, 039, 044, 047, 054–055, 059, 068, 072, 076, 080, 084, 092, 094, 096, 098, 100, 102, and 107; it does not imply the remaining public methods have guard tests. Baseline claimed “failed init/copy/move leaves DESTROYED”: storage-init failure is evidenced; copy/move constructor tests do not test copy/move construction or failure rollback. Both constructors and `move` are deleted in the header, so those baseline branches are not callable APIs. Move assignment has separate source-state branches, only initialized-source success is directly tested.
- `TPL-L09` is split, not broadly retired. Its “move self” half is still missing for the implemented move assignment (`UMAP-LC-019`). Its destroyed-source half is specifically missing for move assignment (`UMAP-LC-021`). Any expectation for `move(other)` is retired as invalid because the method is explicitly deleted; copy/move constructor cases are likewise not applicable. Existing file `test_template_unordered_map_copy_move.cpp` has four bodies, but the names `move_constructor` / `copy_constructor` are misleading: they only initialize local objects and exercise assignment-style semantics; no constructor expression is present.
- `TPL-O06` is split. Late resize first-buffer failure and map preservation are covered (`UMAP-LC-051`); operator[] late failure is covered (`UMAP-LC-111`); destroyed-object destructor safety is covered (`UMAP-LC-011`), while initialized-object destructor-only cleanup remains missing (`UMAP-LC-012`); unrepresentable capacity is covered by `test_unordered_map_rejects_unrepresentable_storage_size` (UMAP-LC-004). Resize's second allocation site, mutex/setup sites, and capacity doubling overflow are not proven by those aggregate rows. The old grouped row does not establish them.

## Contract/source discrepancies and evidence limits

`Libft/AGENTS.md` authorizes assignment operators for unordered-map compatibility but also says assignment must not implicitly initialize an uninitialized lifecycle object and source must remain unchanged until failure-prone work completes. The implementation's copy assignment initializes an uninitialized/destroyed destination; move assignment transfers ownership directly and has no failure phase. These are **PROVISIONAL**, not valid-use expectations, pending contract resolution. AGENTS additionally requires destroyed-source propagation for move paths, whereas move assignment implements that branch but has no test.

The map's `enable_thread_safety`, `has_valid_storage`, mutable `begin`, and const `at` have state guards that differ from the general lifecycle method guard rules. These remain REQUIREMENT-SOURCE, excluded from the verified destroyed-state abort intake. `get_error`/`get_error_str` are explicitly valid in DESTROYED state under AGENTS, so LC-089–091 are ordinary missing query outcomes, not abort expectations.

The one-behavior-per-runnable-test rule means compound existing functions support only independently reachable and asserted outcomes. Aggregate `UMAP-LC-056/057` aliases were removed in favor of exact `UMAP-FIND` rows; `UMAP-LC-064` was split into U/D state guards. The former `UMAP-LC-088` alias was retired; `UMAP-LC-088a` is the canonical uninitialized `get_error()` row. Deleted copy/move constructors, deleted copy/move initialize overloads, and deleted `move(other)` are excluded from count. Lock and allocator failures remain missing unless the body demonstrates that exact failing acquisition/allocation.


