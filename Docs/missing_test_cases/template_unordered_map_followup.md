# Unordered map lifecycle and capacity audit

[Template unordered map owner draft registrations](template_unordered_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

This follow-up accepts 19 missing tests (10 lifecycle, nine ordinary). Each row describes one registration. The 26 previously accepted cases in the [unordered-map ledger](template_unordered_map.md) stay counted there. This follow-up replaces historical TPL-L09, for a net increase of 18 overall and nine lifecycle.

## Lifecycle cases

| ID | Setup and expected outcome |
|---|---|
| UMAP-LC-005 | Fail the native recursive mutex allocation during `initialize()` after the two table allocations have succeeded. Confirm the mutex hook was consumed. Expect NO_MEMORY, DESTROYED state, and neither table allocation retained. |
| UMAP-LC-007 | Call `destroy()` twice on an initialized map. The second call succeeds and leaves the map destroyed. |
| UMAP-LC-012 | Exit scope with the map still initialized and nonempty. CMA accounting started before setup must return to baseline after the destructor. |
| UMAP-LC-013 | Copy-assign a populated initialized map to itself through an alias. Its entries and ownership remain intact. |
| UMAP-LC-019 | Move-assign a populated initialized map to itself through an alias. Its entries and ownership remain intact. The existing self-move registration instead uses raw storage for the uninitialized case. |
| UMAP-LC-021 | Move-assign a distinct destroyed source into a populated initialized destination. The destination becomes destroyed, with its old allocations released. The source stays destroyed. |
| UMAP-LC-031 | Initialize the map and disable thread safety. Fail the native recursive mutex allocation in explicit `enable_thread_safety()`. Confirm hook consumption, NO_MEMORY and that no mutex was published. |
| UMAP-LC-034 | Disable thread safety on an initialized map with its mutex enabled. Verify success and that `is_thread_safe()` returns false. |
| UMAP-TS-034 | Disable thread safety on an initialized map after disabling it once. Verify the call succeeds with the absent mutex. |
| UMAP-LF-01 | Fail the second CMA allocation during `initialize()`. Verify the occupancy allocation was reached after pair storage succeeded. Expect NO_MEMORY, DESTROYED state and pair storage released. |

## Ordinary cases

| ID | Setup and expected outcome |
|---|---|
| UMAP-OF-01 | Initialize with 10 buckets and four distinct keys. Insert a fifth and verify the bucket count stays 10. |
| UMAP-OF-02 | Initialize with 10 buckets and five distinct keys. Insert a sixth and verify the count doubles and all associations are correct. |
| UMAP-OF-03 | Initialize with five buckets and two distinct keys. Insert a third and verify the count stays five. |
| UMAP-OF-04 | Initialize with five buckets and three distinct keys. Insert a fourth and verify the count doubles and all associations are correct. |
| UMAP-OF-05 | At the insertion threshold, insert an existing key with a different value. Verify success, updated value and unchanged size and bucket count. Under a CMA allocation failure hook, verify that no growth allocation was attempted. |
| UMAP-OF-06 | At the insertion threshold, obtain a proxy for an existing key with `operator[]`. Verify it resolves the existing value without growth, including when a growth allocation would fail. |
| UMAP-OF-07 | Perform const `find()` for a present key on a populated map and verify its association. |
| UMAP-OF-08 | Perform const `find()` for an absent key on a populated map and verify it equals const `end()`. |
| UMAP-OF-09 | Copy-assign two source entries into an initialized destination with two buckets. Arm a targeted CMA failure at the first replacement-table allocation after fixture setup. Check that the actual allocation failure is reported by the destination before any map call resets the shared error slot, that the destination is destroyed as required, and that both source associations remain intact. |

## Source findings and fixture evidence

- Copy assignment at `unordered_map.hpp:518` calls `insert()` repeatedly and ends by writing SUCCESS unconditionally. When insertion needs table growth, a failed allocation can leave a partly populated destination and still report success. UMAP-OF-09 is the regression for the error and rollback contract in `AGENTS.md`.
- The existing tests named `test_unordered_map_initialize_move_allocation_failure_sets_no_memory` and `test_unordered_map_initialize_copy_allocation_failure_releases_memory` call the zero-argument `initialize()` at lines 153 and 177 of the allocation-failure test file. They provide no assignment failure evidence. The first is a duplicate of the earlier initialize test. Update the misleading names or remove the duplicate when editing the test batch.
- The raw-storage self-move fixture in `test_move_self_uninitialized_abort.cpp:36` should exercise a constructed object. Resolve its expected uninitialized behavior against the source-state guard contract before treating it as production evidence.
- The native allocation failure flag is defined in `pthread_internal.hpp` and consumed by `pthread_recursive_mutex.cpp`. Clear the flag before asserting so an unmet precondition cannot fail a later test. Apply the same reset-before-assert rule to the CMA injection. Capture `get_error()` before calling queries such as `bucket_count()`, `size()` or `at()`, which write into the shared error slot.
- Copy assignment currently aborts on a destroyed source, while the lifecycle propagation rule requires the destination to become destroyed. Move assignment also overwrites the error slot on propagation and ignores the old destination's destroy return. Keep these contract discrepancies open for source review. No coverage is inferred from the source branch alone.
- The existing randomized erase test checks mutable hit and miss cases. The first growth allocation failure is already exercised, and the second growth allocation is accepted as UMAP-LC-052. UMAP-LF-01 targets initialization, which uses a separate storage setup path.
- The unordered-map part of provisional TPL-O25 is represented by UMAP-OF-01–06 and the existing or accepted growth-failure cases. No provisional row contributes a retirement to the count.
