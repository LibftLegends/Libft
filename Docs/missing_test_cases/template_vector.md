# `ft_vector` behavior census: atomized bounded slice

[Template vector draft registrations](template_vector_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 36 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_vector-36) lists their IDs and registrations and supersedes their original missing labels below. VEC-009 and VEC-010 now pass with the corrected copy initializer.

See the [element construction follow-up](template_vector_followup.md) and [container reconciliation](template_container_reconciliation.md) for additional accepted cases and status changes. The counts in this document describe its original bounded slice.

**Review date:** 2026-12-05. Source/body-only review; no source, test, or build files changed and no tests/builds run. Target inclusion and execution were not verified.

This ledger counts one independently assertable behavior per row. Distinct overloads, state guards, source/destination roles, and confirmed failure sites use separate IDs. Rows are either **COVERED**, **MISSING**, or **PROVISIONAL**. There are no DRAFTED bodies in this slice. Repeated query-only examples of the same state guard are inventoried below but excluded from the count. The baseline parent IDs `TPL-L01`–`TPL-L03` and `TPL-O01`–`TPL-O02` are retired into the mappings below; do not sum parent and child rows together.

## Evidence scope

- Contract: `Libft/AGENTS.md`, especially lifecycle enforcement, pre-use initialization, source-initialized copy/move, destination state allowance, failed initialization ending DESTROYED, and no-op destroy on UNINITIALISED/DESTROYED.
- API and implementation: `Libft/Modules/Template/vector.hpp` lines 55–153, 217–1416.
- Actual bodies reviewed: `Libft/Test/Test/test_template_vector.cpp`, `test_template_vector_error_queries.cpp`, `test_template_vector_replace.cpp`, `test_template_vector_thread_safety.cpp`, `test_template_allocator_failures.cpp`, and `test_template.cpp`.
- Only `FT_TEST` bodies count as runnable evidence. Older plain `int test_*` helpers in `test_template.cpp` are not counted as coverage.

## Counted behavior rows

| Stable ID | One behavior to assert | Evidence / classification |
|---|---|---|
| VEC-001 | Requested-capacity constructor succeeds and retains capacity through initialize/use | `test_ft_vector_reuses_requested_capacity_and_releases_unused_storage`; **COVERED** |
| VEC-002 | Requested-capacity constructor allocation failure leaves object safely destructible | Constructor performs fallible reserve before initialization, contrary to AGENTS rule that fallible setup belongs in initialize; no injection body; **MISSING — requirement/source discrepancy** |
| VEC-003 | `initialize()` on an already INITIALISED vector aborts | Implementation abort guard; no body; **MISSING** |
| VEC-004 | `initialize()` after `destroy()` succeeds and resets to empty | No same-object destroy/reinitialize body; **MISSING** |
| VEC-005 | `destroy()` on an initialized vector releases live contents and resets storage | Direct explicit destroy assertions in vector bodies; **COVERED** |
| VEC-006 | `destroy()` on fresh UNINITIALISED vector is success/no-op | Required by AGENTS; implementation returns success; no direct body; **MISSING** |
| VEC-007 | Second `destroy()` on DESTROYED vector is success/no-op | Required by AGENTS; implementation returns success; no direct repeated assertion; **MISSING** |
| VEC-008 | `initialize(const ft_vector&)` successfully copies an initialized source to fresh destination | No direct successful initialize-copy body; `copy_from` is a different API; **MISSING** |
| VEC-009 | `initialize(const&)` with UNINITIALISED source aborts | AGENTS requires initialized source. `initialize(copy)` delegates to `copy_from`; neither `copy_from` nor `lock_copy_pair` checks lifecycle state, so there is no nested source guard and the uninitialized empty source may be copied as empty. No FT_TEST body; **MISSING — requirement/source discrepancy** |
| VEC-010 | `initialize(const&)` with DESTROYED source propagates DESTROYED to destination | AGENTS explicitly permits DESTROYED-source propagation. Implementation initializes destination then `copy_from()` has no state guard; destroyed source fields are empty/reset, so this path copies as an empty initialized vector rather than propagating DESTROYED. No FT_TEST body; **MISSING — requirement/source discrepancy** |
| VEC-011 | Failed `initialize(const&)` leaves destination in DESTROYED state | AGENTS requires failed copy initialization to end DESTROYED. `test_ft_vector_preserves_element_copy_errors_after_unlock` checks `copied.size()` after the failed call; since `size()` guards U/D, that assertion demonstrates the destination remained INITIALISED, contradicting AGENTS. Strengthen this existing failure test after contract/source correction to assert DESTROYED; this is a postcondition of the same failure case, not another failure site. **STRENGTHEN after source correction** |
| VEC-012 | Failed `initialize(const&)` preserves initialized source contents | `test_ft_vector_preserves_element_copy_errors_after_unlock`; **COVERED** |
| VEC-013 | `move()` from initialized source into fresh destination transfers contents and thread-safety ownership; source is DESTROYED | `test_ft_vector_move_method_transfers_elements_and_thread_safety`; **COVERED** |
| VEC-014 | Initialized self-move is success/no-op with contents preserved | No body; **MISSING** |
| VEC-015 | `move()` from UNINITIALISED distinct source aborts | Implementation and AGENTS; no body; **MISSING** |
| VEC-016 | `move()` from DESTROYED source into fresh destination propagates DESTROYED | AGENTS destination allowance; no body; **MISSING** |
| VEC-017 | `move()` from DESTROYED source into initialized destination destroys/replaces destination and propagates DESTROYED | AGENTS destination allowance; no body; **MISSING** |
| VEC-018 | `move()` from initialized source replaces initialized destination and transfers contents | Existing move test uses fresh destination; no initialized-destination body; **MISSING** |
| VEC-019 | Failed inline-source `move()` element setup leaves source contents unchanged | `test_ft_vector_preserves_element_copy_errors_after_unlock`; **COVERED** |
| VEC-020 | Failed `move()` element setup leaves destination state DESTROYED | The allocation-failure FT_TEST checks error and source preservation, but does not query `moved.is_initialised()`. Implementation sets destination DESTROYED on this element-copy failure path. Strengthen that same FT_TEST with the lifecycle postcondition; no distinct failure site is needed. **MISSING** |
| VEC-021 | Live `copy_from()` succeeds and copies contents | Successful retry in `test_ft_vector_preserves_element_copy_errors_after_unlock`; **COVERED** |
| VEC-022 | Live `copy_from()` self-source is no-op success | Explicit implementation branch; no body; **MISSING** |
| VEC-023 | `replace_from(const&)` copies ordinary values | `test_template_vector_replace_trivial_reuses_existing_storage`; **COVERED** |
| VEC-024 | `replace_from(const&)` element-copy failure preserves previous target contents | `test_template_vector_replace_cleans_up_partially_copied_elements`; **COVERED** |
| VEC-025 | `replace_from(const&)` replacement-buffer allocation failure preserves target/source | `test_template_vector_replace_cleans_up_partially_copied_elements` uses a populated nontrivial `ft_string` target, so the fresh replacement block is required; its `2 * sizeof(ft_string)` limit allows that block, then the nested long-string copy fails. This directly covers VEC-024 element-copy rollback, not VEC-025 replacement-buffer failure. Keep the two failure sites deduplicated and VEC-025 **MISSING**. |
| VEC-026 | `replace_from(const&)` self-source is success/no-op | Explicit branch; no body; **MISSING** |
| VEC-027 | `replace_from(const&)` UNINITIALISED destination aborts | Explicit guard and AGENTS pre-use rule; no body; **MISSING — requirement/source aligned** |
| VEC-028 | `replace_from(const&)` DESTROYED destination aborts | Explicit guard and AGENTS; no body; **MISSING — requirement/source aligned** |
| VEC-029 | `replace_from(const&)` UNINITIALISED source aborts | Explicit guard and AGENTS initialized-source rule; no body; **MISSING — requirement/source aligned** |
| VEC-030 | `replace_from(const&)` DESTROYED source aborts | Explicit guard and AGENTS; no body; **MISSING — requirement/source aligned** |
| VEC-031 | `replace_from(rvalue, relocate)` successful transfer empties source and preserves staged target contents | No direct body; **MISSING** |
| VEC-032 | `replace_from(rvalue, relocate)` self-source succeeds without changing contents | Explicit branch; no body; **MISSING** |
| VEC-033 | Rvalue `replace_from` UNINITIALISED destination aborts | Explicit guard and AGENTS; no body; **MISSING — requirement/source aligned** |
| VEC-034 | Rvalue `replace_from` DESTROYED destination aborts | Explicit guard and AGENTS; no body; **MISSING — requirement/source aligned** |
| VEC-035 | Rvalue `replace_from` UNINITIALISED source aborts | Explicit guard and AGENTS; no body; **MISSING — requirement/source aligned** |
| VEC-036 | Rvalue `replace_from` DESTROYED source aborts | Explicit guard and AGENTS; no body; **MISSING — requirement/source aligned** |
| VEC-037 | First `enable_thread_safety()` installs mutex on initialized vector | `test_ft_vector_default_thread_safety_installs_mutex`; **COVERED** |
| VEC-038 | Repeated `enable_thread_safety()` is idempotent success | Implementation branch; test enables once; **MISSING** |
| VEC-039 | `enable_thread_safety()` outer mutex-object allocation failure leaves retryable state | Global nothrow `operator new` routes through `cma_malloc` (`cma_global_overloads.cpp:16–28`, linked by `mk/modules/CMA.mk:19`); `cma_set_alloc_limit(1)` can deterministically fail this request. No ft_vector FT_TEST body asserts the error, null mutex, and successful retry; **MISSING** |
| VEC-040 | `enable_thread_safety()` inner recursive-mutex native initialization failure deletes the allocated wrapper and leaves retryable state | `pt_recursive_mutex_fail_native_allocation_for_test` deterministically fails native storage at `pthread_recursive_mutex.cpp:65`; `test_pthread_recursive_mutex_native_allocation_failure_allows_retry` tests standalone mutex cleanup/retry, not vector ownership/error propagation. No ft_vector FT_TEST body; **MISSING** |
| VEC-041 | `enable_thread_safety()` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-042 | `enable_thread_safety()` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-043 | `disable_thread_safety()` on initialized vector destroys and removes mutex | No direct disable assertion in reviewed registered bodies; **MISSING** |
| VEC-044 | Repeated `disable_thread_safety()` on initialized vector succeeds | Explicit no-mutex branch; no body; **MISSING** |
| VEC-045 | `disable_thread_safety()` on UNINITIALISED vector returns INVALID_STATE | Explicit state branch; no body; **MISSING** |
| VEC-046 | `disable_thread_safety()` on DESTROYED vector without mutex succeeds | Explicit state branch; no body; **MISSING** |
| VEC-047 | `is_thread_safe()` on initialized disabled vector returns false | `test_ft_vector_default_thread_safety_installs_mutex`; **COVERED** |
| VEC-048 | `is_thread_safe()` on initialized enabled vector returns true | Same body; **COVERED** |
| VEC-051 | `lock()` acquires enabled vector mutex | `test_ft_vector_default_thread_safety_installs_mutex`; **COVERED** |
| VEC-052 | `lock()` on initialized vector without mutex succeeds and reports `lock_acquired=false` | Null-mutex path; no direct body; **MISSING** |
| VEC-053 | `lock()` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-054 | `lock()` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-055 | `unlock()` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-056 | `unlock()` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-057 | `lock()` blocks behind another thread's held lock until release | `test_ft_vector_lock_blocks_until_release`; **COVERED** |
| VEC-058 | `erase_at()` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-059 | `erase_at()` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-060 | `push_back(const&)` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-061 | `push_back(const&)` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-062 | `push_back(&&)` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-063 | `push_back(&&)` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-064 | `append()` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-065 | `append()` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-066 | `pop_back()` on UNINITIALISED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-067 | `pop_back()` on DESTROYED vector aborts | Explicit guard; no body; **MISSING** |
| VEC-074 | `get_error()` on UNINITIALISED vector aborts | `test_ft_vector_error_queries_follow_lifecycle_contract`; **COVERED** |
| VEC-075 | `get_error()` on DESTROYED vector reports current diagnostic | `test_ft_vector_error_queries_follow_lifecycle_contract`; **COVERED** |
| VEC-076 | `append()` growth allocation failure leaves prior contents intact | `test_ft_vector_append_keeps_aliased_ranges_valid_across_growth` exercises successful external and aliased growth, then an oversized-count rejection before CMA allocation; it does not inject a CMA failure. **MISSING** |
| VEC-077 | `reserve()` buffer allocation failure preserves existing capacity and contents | `test_ft_vector_reserve_preserves_trivial_elements_across_heap_growth` checks unrepresentable-size rejection after 65 live elements, not a count-bound CMA allocation failure during valid growth. **MISSING** |
| VEC-078 | `reserve()` relocation element-initialize failure preserves original vector | No body; **MISSING** |
| VEC-079 | `resize()` growth buffer allocation failure preserves old nonempty vector | `test_template_vector_resize_initialise_failure_sets_instance_error` sets CMA allocation limit to 1 and resizes an empty vector to 1024, covering allocation failure for that fixture. It does not start with live elements or assert old-prefix/capacity preservation; this row remains **MISSING** for the independently specified nonempty case. |
| VEC-080 | `resize()` element initialization failure after partial growth preserves old prefix and cleans newly built suffix | No failure-index sweep/body; **MISSING** |
| VEC-081 | `insert()` growth allocation failure preserves contents and retry succeeds | `test_ft_vector_insert_rebases_scalar_source_after_shifts_and_growth`; **COVERED** |
| VEC-082 | `insert()` shifted element construction failure preserves vector invariants | No body; **MISSING** |
| VEC-083 | `insert()` inserted-value construction failure after shifting has specified rollback | No body; resulting rollback contract needs confirmation; **PROVISIONAL** |
| VEC-084 | `replace_from(const&)` first lock acquisition failure preserves vectors and leaves no lock held | Global `pt_recursive_mutex_lock_override_error_code` deterministically fails the first recursive lock (`pthread_recursive_lock_mutex.cpp` test-build override); no ft_vector FT_TEST body reaches/asserts this; **MISSING**. A focused test should enable both mutexes, verify the operation body did not run and contents/flags remain unchanged, reset the override, then confirm no lock remains active before another sweep. |
| VEC-085 | `replace_from(const&)` second lock acquisition failure releases first lock and preserves vectors | The global lock override applies to every attempt, so it fails the first acquisition and cannot isolate a second-lock failure. Failing the second address-ordered mutex while the first has no mutex does not prove first-lock release; no ft_vector FT_TEST body or per-call seam; **PROVISIONAL** |
| VEC-086 | `replace_from(rvalue, relocate)` first lock acquisition failure preserves vectors and leaves no lock held | Global `pt_recursive_mutex_lock_override_error_code` deterministically fails the first recursive lock; no ft_vector FT_TEST body reaches/asserts this; **MISSING**. Enable both mutexes, then after resetting the override verify no lock is active and both vectors are unchanged. |
| VEC-087 | `replace_from(rvalue, relocate)` second lock acquisition failure releases first lock and preserves vectors | The global lock override applies to every attempt, so it fails the first acquisition and cannot isolate a second-lock failure. Failing the second address-ordered mutex while the first has no mutex does not prove first-lock release; no ft_vector FT_TEST body or per-call seam; **PROVISIONAL** |

| VEC-088 | `unlock()` releases enabled vector mutex | `test_ft_vector_default_thread_safety_installs_mutex`; **COVERED** |
| VEC-089 | `get_error_str()` on UNINITIALISED vector aborts | `test_ft_vector_error_queries_follow_lifecycle_contract`; **COVERED** |
| VEC-090 | `get_error_str()` on DESTROYED vector reports current diagnostic | Same body; **COVERED** |

| VEC-091 | `size()` on UNINITIALISED vector aborts | Source guard verified; `test_ft_vector_error_queries_follow_lifecycle_contract` only invokes the generic abort helper for `get_error`/`get_error_str`, not `size`; **MISSING** |
| VEC-092 | `size()` on DESTROYED vector aborts | Source guard verified; no FT_TEST helper call for `size`; **MISSING** |
| VEC-093 | `capacity()` on UNINITIALISED vector aborts | Source guard verified; no FT_TEST helper call for `capacity`; **MISSING** |
| VEC-094 | `capacity()` on DESTROYED vector aborts | Source guard verified; no FT_TEST helper call for `capacity`; **MISSING** |
| VEC-095 | `empty()` on UNINITIALISED vector aborts | Source guard verified; no FT_TEST helper call for `empty`; **MISSING** |
| VEC-096 | `empty()` on DESTROYED vector aborts | Source guard verified; no FT_TEST helper call for `empty`; **MISSING** |
| VEC-097 | `is_thread_safe()` on UNINITIALISED vector aborts | Source guard verified; thread-safety FT_TEST checks only initialized false/true cases; **MISSING** |
| VEC-098 | `is_thread_safe()` on DESTROYED vector aborts | Source guard verified; no destroyed-state FT_TEST call; **MISSING** |

## Guard requirement/source discrepancies

`Libft/AGENTS.md` says lifecycle instances must be initialized before first use and lifecycle enforcement is mandatory. The following public methods do not call `errno_abort_if_uninitialised_or_destroyed` in `vector.hpp`: both `operator[]` overloads, `clear`, `reserve`, `resize`, `insert`, `erase`, and mutable/const `begin` and `end`. Their behavior on UNINITIALISED/DESTROYED instances is not counted as valid-use coverage or as a test gap with an invented expected result. Record this as an implementation/contract discrepancy for resolution; do not assume they should return, abort, or remain usable. `copy_from` also lacks an explicit source/destination lifecycle guard and needs contract/source alignment review.

## Query-only state inventory

`size`, `capacity`, `empty`, and `is_thread_safe` U/D guards are counted explicitly as VEC-091–VEC-098. The generic abort helper bodies in `test_template_vector.cpp` are exercised only for `get_error`/`get_error_str`; ordinary uses of the four queries in other tests do not test their invalid-state guard. `is_initialised()`/`has_active_lock()` lack direct assertions; const subscript and const iterator overloads lack direct body evidence. Those query/bounds outcomes are not included in this bounded tally.

## Exact bounded totals

The counted ledger above has **90 rows**: **19 COVERED**, **68 MISSING**, **3 PROVISIONAL**, **0 DRAFTED**. Relative to the prior vector-local classification, four rows (VEC-039, VEC-040, VEC-084, VEC-086) moved from PROVISIONAL to MISSING after confirming deterministic reachability; the row total is unchanged. These totals count every explicit row once, including separate lifecycle guard state pairs and failure sites; query-only state guards VEC-091–VEC-098 are included, while unguarded-method state assumptions remain excluded as described above. There are no combined “partly covered” rows.

The counts are deliberately bounded to the listed API/state/failure behaviors. They do not enumerate every numeric index/capacity edge, every possible element-constructor failure index, or second-lock acquisition failure at VEC-085/VEC-087, which the current persistent global override cannot isolate. Capacity boundary note for retired `TPL-O02`: exact inline capacity is exercised without allocation, nine string elements cross the inline limit, and `FT_SYSTEM_SIZE_MAX / sizeof(T) + 1` is rejected while preserving capacity/elements; inline-capacity-minus-one and exact inline+1 capacity result remain additional uncounted boundary cases.

## Baseline ID retirement

- `TPL-L01` is retired into `VEC-003`–`VEC-007`. Its old single COVERED label is **superseded**: init-after-destroy and fresh/repeated destroy are not directly asserted. Thread-safety methods are separate API rows, outside the original parent ID.
- `TPL-L02` is retired into `VEC-013`–`VEC-020`. The ordinary live-source-to-fresh-destination move and source-preservation failure evidence are covered; missing source/destination transitions and the AGENTS-required failed-destination postcondition are distinct rows.
- `TPL-L03` is retired into `VEC-008`–`VEC-012`. Error/source preservation evidence exists, but successful `initialize(copy)` and the AGENTS-required failed-destination state are not proven.
- `TPL-O01` is retired into `VEC-002`, `VEC-025`, and `VEC-076`–`VEC-083` for constructor/storage allocation, aliasing and operational allocation sites. Existing push/insert growth failure bodies are COVERED. The replace element-copy failure (`VEC-024`) is separate from fresh replacement-buffer allocation (`VEC-025`). Append valid growth plus oversized-count rejection does not cover a CMA failure (`VEC-076`); reserve arithmetic overflow is separate from allocation failure (`VEC-077`); resize failure on an empty vector does not cover preservation of a nonempty vector (`VEC-079`). Copy initialization is reconciled under TPL-L03 to avoid duplicate counting; move element failure remains under TPL-L02.
- `TPL-O02` is retired with its max-overflow scenario marked COVERED and no new missing row in this bounded tally. The inline-minus-one and exact inline+1 result are recorded above as additional uncounted capacity-boundary scope; max arithmetic overflow is covered by `test_ft_vector_reserve_preserves_trivial_elements_across_heap_growth`.











