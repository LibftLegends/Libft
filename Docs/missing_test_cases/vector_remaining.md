# `ft_vector` remaining audit: raw-storage and contract residuals

[Template vector draft registrations](template_vector_drafts.md) are awaiting compilation and execution. The original audit follows.

**Review date:** 2026-12-05. Documentation-only follow-up to `template_vector.md`. It preserves the bounded 90-row census; this QA pass reclassifies four rows from PROVISIONAL to MISSING, so the vector-local count is now 19 COVERED / 68 MISSING / 3 PROVISIONAL. Row count is unchanged; the global tracker is untouched. No source, tests, or builds were changed or run.

## Existing census inventory

The accepted body-backed IDs in `template_vector.md` remain: VEC-001, 005, 012, 013, 019, 021, 023, 024, 037, 047, 048, 051, 057, 074, 075, 081, 088, 089, and 090. Coverage is specific to the behavior named by each row and must not be widened to adjacent overloads, states, or allocator sites.

Remaining PROVISIONAL rows are VEC-083 (inserted-value failure rollback contract), VEC-085, and VEC-087 (second acquisition failures in the two replace_from overloads). The persistent global recursive-lock override can only force the first attempted acquisition to fail, so it cannot isolate the second-acquisition sites. VEC-039/040 and VEC-084/086 have deterministic fault seams but lack ft_vector-specific FT_TEST bodies; they are MISSING, not PROVISIONAL.

Known source/contract discrepancies remain documented in the base census:

- VEC-002: the capacity constructor performs a fallible reserve before initialization, contrary to AGENTS' constructor rule.
- VEC-009: `initialize(copy)` calls `copy_from`, but `copy_from` and `lock_copy_pair` have no lifecycle-state guard on the source. An uninitialized source can therefore be observed as an empty vector instead of triggering AGENTS' required lifecycle abort.
- VEC-010: the same path does not propagate a destroyed source as a destroyed destination; it copies the source's reset empty fields into an initialized destination, contrary to AGENTS' destroyed-source rule.
- VEC-011: `test_ft_vector_preserves_element_copy_errors_after_unlock` calls `copied.size()` after failed copy initialization. Since `size()` aborts in U/D, this proves the implementation left `copied` initialized, contrary to AGENTS' failed-initialization postcondition. Fixing the source contract is needed before adding the DESTROYED assertion to that same failure test.
- `template_vector.md`'s guard-admission set is preserved unchanged: `operator[]` (both overloads), `clear`, `reserve`, `resize`, `insert`, `erase`, and mutable/const `begin`/`end` lack the standard U/D guard. Their invalid-state outcomes remain unresolved; no expected behavior is inferred here.

## Mutex and lock seam reconciliation

| ID | Reachability/seam | Actual registered body status | Exact assertion / cleanup evidence |
|---|---|---|---|
| VEC-039 | Outer `new (std::nothrow)` for `pt_recursive_mutex` routes to global `operator new` -> `cma_malloc` (`cma_global_overloads.cpp:16–28`); CMA is linked in `mk/modules/CMA.mk:19`; allocation limit 1 rejects the wrapper request. | No ft_vector FT_TEST body. **MISSING** | Reset `g_cma_malloc_failure_for_test`, inject the limit, capture the failure record, restore limit before assertions, then assert NO_MEMORY, expected request size/`allocation limit` phase, `is_thread_safe()==false`, and successful retry. An exact before/after slot snapshot is optional here; if observed, require no wrapper slot was retained by failed `new`. |
| VEC-040 | Inner `pt_recursive_mutex::initialize()` reaches deterministic `pt_recursive_mutex_fail_native_allocation_for_test` at `pthread_recursive_mutex.cpp:65`. | `test_pthread_recursive_mutex_native_allocation_failure_allows_retry` proves only standalone mutex behavior: allocation attempt consumed, NO_MEMORY, DESTROYED, invalid/no native mutex, cleanup and retry. No ft_vector wrapper body. **MISSING** | For the vector wrapper test, start the CMA failure controller and snapshot live slots; initialize vector, set native-allocation flag, call enable, immediately snapshot the flag-consumed state before any test-side reset, then capture `get_error()` / `is_thread_safe()` / `is_initialised()`. After cleanup/reset, assert the captured hook-consumed value along with NO_MEMORY, false, and `FT_CLASS_STATE_INITIALISED`; require live slots return to baseline before controller-end sweep. Then retry enable, explicitly check vector remains INITIALISED and thread-safe, destroy it, snapshot baseline slots again, and only then call controller_end. The wrapper delete in source suggests cleanup but is not runtime proof. |
| VEC-084 | `pt_recursive_mutex_lock_override_error_code` deterministically fails the first address-ordered recursive-lock attempt in `replace_from(const&)`. | No ft_vector FT_TEST body. **MISSING** | Enable both vector mutexes so whichever object is first is lockable; set/reset override around the call. Assert lock error, target/source sizes and values unchanged, and after reset assert no lock active before the next sweep. The first-failure branch acquired no lock slot. |
| VEC-086 | Same deterministic first-lock override, reached by `replace_from(rvalue, relocate)`. | No ft_vector FT_TEST body. **MISSING** | Separately assert relocation callback was not invoked, target/source values and lifecycle flags unchanged, and after resetting override no lock is active before the next sweep. |
| VEC-085 | Persistent global override also fails attempt one, so it cannot isolate second-lock failure in `replace_from(const&)`. | No isolating ft_vector test seam/body. **PROVISIONAL** | Failing the second-address mutex while the first has no mutex does not prove first-lock release. Need a per-call seam that allows first lock success and second lock failure, then assert contents unchanged and no lock remains before sweep. |
| VEC-087 | Persistent global override also fails attempt one, so it cannot isolate second-lock failure in rvalue `replace_from`. | No isolating ft_vector test seam/body. **PROVISIONAL** | Same limitation for the rvalue overload. Require first acquisition success plus second failure, relocation callback status, unchanged content/lifecycle, and no active first lock before sweep. |

## Coherent residual slice: raw storage allocation and element construction

Counting unit: one independent allocator/element-construction site with its own asserted operation outcome. Existing FT_TEST bodies were inspected. The VEC ID is the single count owner; the evidence references below do not create duplicate cases.

| Count owner | Exact remaining behavior | Existing FT_TEST evidence and disposition | Raw-storage / constructed-object assessment |
|---|---|---|---|
| VEC-025 | `replace_from(const&)`: replacement block allocation itself fails; prior target and source remain unchanged | `test_template_vector_replace_cleans_up_partially_copied_elements` permits allocation of `count * sizeof(ft_string)` with the limit set to `2 * sizeof(ft_string)`, then fails the nested long-string initialization. It covers VEC-024, not this block-allocation site. **MISSING** | `replace_from_unlocked` uses `cma_malloc` for raw replacement storage. No registered body fails that allocation itself. |
| VEC-076 | `append` with valid external source and required capacity growth: CMA block allocation fails, prior elements/size remain valid | `test_ft_vector_append_keeps_aliased_ranges_valid_across_growth` covers successful external/aliased growth and an oversized-count rejection before CMA allocation; it does not cover this failure. **MISSING** | Append grows through `reserve_internal_unlocked`; no faulting append body reaches its raw allocation site. |
| VEC-077 | `reserve` requests valid capacity above current capacity: CMA block allocation fails and existing live data/capacity remain unchanged | `test_ft_vector_reserve_preserves_trivial_elements_across_heap_growth` rejects an unrepresentable capacity before allocation. No count-bound valid-growth allocation failure is asserted. **MISSING** | `reserve_internal_unlocked` allocates raw storage. Scalar overflow evidence is not allocator evidence. |
| VEC-078 | During `reserve_internal_unlocked` relocation, element construction fails after at least one live element has been constructed in the new block; verify cleanup and source/target postconditions | No matching registered FT_TEST body. **MISSING** | `test_ft_vector_push_back_rebases_string_copy_and_move_on_growth` proves successful relocation of real `ft_string` objects, but not partial-construction failure. `test_ft_vector_preserves_element_copy_errors_after_unlock` fails a nested string operation in inline-source move/copy paths, not heap reserve relocation. The generic raw-storage relocation rollback lacks a constructed-object failure proof. |
| VEC-079 | `resize` grows a nonempty vector beyond capacity and its buffer allocation fails; old size, values, and capacity remain | `test_template_vector_resize_initialise_failure_sets_instance_error` fails `resize(1024)` on an empty vector. It does not establish preservation of a nonempty prefix/capacity. **MISSING** | Empty-vector allocation failure doesn't construct or relocate any element object; it is not raw-storage live-element preservation proof. |
| VEC-080 | `resize` allocates/grows successfully, then element initialization fails partway through the new suffix; old prefix remains and constructed suffix is cleaned | No registered body deterministically fails after a partial suffix. **MISSING** | `vector_error_query_probe` has an `initialize` method, but the existing resize failure is at allocation before any object construction. It is not proof of partial lifetime cleanup. |
| VEC-082 | `insert` shifts at least one existing element, then shifted-element construction fails; invariants and element lifetime recover | No registered body forces this construction failure. **MISSING** | Scalar insert failure tests only the growth allocation site; string insert tests successful shifts. No partially constructed generic raw slot has a failure proof. |

### Constructed-object evidence boundary

The registered tests do include genuine lifecycle-managed objects: `ft_string` is initialized and heap-backed in vector growth and replace tests; `vector_error_query_probe` has its own `initialize` method. Those prove the selected success/failure sites they actually reach. They do **not** prove all generic raw-storage branches:

- The existing replace test proves placement construction and cleanup for a partially built replacement array when a nested `ft_string::initialize` fails. It does not prove `cma_malloc` failure at replacement-buffer allocation (VEC-025).
- Successful heap growth with `ft_string` proves the `reserve_internal_unlocked` relocation success path. It does not prove cleanup after a mid-relocation failure (VEC-078).
- The resize probe fails before element construction, so it does not prove default-initialized object lifetime or cleanup of a partially initialized suffix (VEC-080).
- Scalar insert/erase tests exercise bytewise/scalar movement and do not prove rollback for a lifecycle element's failed shifted construction (VEC-082).

Do not treat a type merely being non-trivial, a constructor expression, an arithmetic overflow branch, or a nested object's own allocation failure as proof that the vector's own generic raw-storage allocation/lifetime branch was reached.

## No count merge

VEC-024 owns the existing replace element-copy rollback test. VEC-025 owns only the still-uncovered replacement-block allocation failure. Existing VEC-077 overflow, VEC-079 empty-vector resize allocation failure, and VEC-076 oversized append rejection remain supporting context, not additional coverage of their separately defined valid-growth failures. Keep `TPL-O01` retired only through its current VEC row mapping in `template_vector.md`; do not add this note's cross-references to any aggregate total.





