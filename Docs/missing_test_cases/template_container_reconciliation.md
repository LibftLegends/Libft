# Vector and unordered map case reconciliation

[Template vector draft registrations](template_vector_drafts.md) are awaiting compilation and execution. The original audit follows.

[Template unordered map owner draft registrations](template_unordered_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

This pass admits 41 independent cases. Unordered map contributes 12 lifecycle and 21 ordinary cases. Vector contributes three lifecycle and five ordinary cases. No historical MISSING parent is retired.

## Unordered map lifecycle

| ID | Independent test case |
|---|---|
| UMAP-LC-009 | Inject recursive lock failure in `destroy()` on a populated map. Expect the first error, destroyed state and released table resources per AGENTS. The current early return skips cleanup. |
| UMAP-LC-018 | Copy-assign with an enabled source mutex and a disabled destination mutex. Inject a lock error at source acquisition after setup. Expect the failure, destroyed destination and unchanged source entries per AGENTS. The current code clears the destination and leaves it initialized. |
| UMAP-LC-028 | After explicit destruction, call `enable_thread_safety()` in the child fixture. Require the lifecycle abort at the call. The current guard only checks uninitialized state. |
| UMAP-LC-030 | On an initialized map with thread safety disabled, reject the CMA-backed nothrow allocation of the mutex wrapper. Capture the allocation size and failure record, expect NO_MEMORY and verify no mutex was installed. This differs from UMAP-LC-031, which lets the wrapper allocation succeed. |
| UMAP-LC-038U | Query `is_initialised()` on a freshly constructed map and verify UNINITIALISED. |
| UMAP-LC-038I | Query `is_initialised()` after successful initialization and verify INITIALISED. |
| UMAP-LC-038D | Query `is_initialised()` after explicit destruction and verify DESTROYED. |
| UMAP-LC-041 | On an initialized map with thread safety disabled, call `lock()` with the acquired flag preset. Verify success and that the flag is cleared. |
| UMAP-LC-093 | Call mutable `begin()` on a destroyed map in the child fixture. Require the lifecycle abort. Its current guard only checks uninitialized state. |
| UMAP-LC-103 | Call const `at()` on a destroyed map in the child fixture. Require the lifecycle abort. Its current guard only checks uninitialized state. |
| UMAP-LC-108 | Call `operator[]` on a destroyed map in the child fixture. Require the lifecycle abort already implemented in this entry point. |
| UMAP-LR-01 | Copy-assign a distinct destroyed source into a populated initialized map. Expect destroyed destination and source under the AGENTS propagation rule. The current implementation aborts instead. This supersedes the proposed destroyed-source copy abort in UMAP-LC-015. |

## Unordered map normal results and lock failures

For lock-failure rows, initialize and populate the map first, then arm the existing `pt_recursive_mutex_lock_override_error_code` just for the tested operation. Both `lock_internal` and the nullable mutex helper call the real recursive lock when the mutex is enabled. The override in `lock_uninstrumented` is read before acquisition. Capture the map diagnostic before another method writes to the shared slot, and restore the override before assertions, subsequent lookups or cleanup. Mutating operations must leave all entries unchanged when acquisition fails.

| ID | Independent test case |
|---|---|
| UMAP-LC-043 | On public `lock()` failure, verify the specific lock status and a cleared acquisition flag. |
| UMAP-OR-01 | On `insert()` lock failure, verify the error and absence of the requested new association. |
| UMAP-FIND-058M | On mutable `find()` lock failure for an existing key, verify the diagnostic and end iterator. |
| UMAP-FIND-058C | On const `find()` lock failure for an existing key, verify the diagnostic and const end iterator. |
| UMAP-LC-063 | On `erase()` lock failure for an existing key, verify that the association is intact. |
| UMAP-LC-065 | Call `erase_and_copy()` on a present key with independent output. Verify the copied value and that removal preserves the other association in the same probe cluster. |
| UMAP-LC-066 | Call `erase_and_copy()` on an absent key. Expect NOT_FOUND, unchanged output and unchanged map. |
| UMAP-LC-067 | On `erase_and_copy()` lock failure for an existing key, verify the return and diagnostic, unchanged output and preserved association. |
| UMAP-LC-070 | Call `empty()` on a populated map and verify false. |
| UMAP-LC-071 | On `empty()` lock failure for a populated map, verify the true fallback and error. |
| UMAP-LC-074 | Clear a populated map using tracked values. Verify dropped entries, released element lifetimes, retained buckets and usable storage. |
| UMAP-LC-075 | On `clear()` lock failure, verify its error and the entries retained. |
| UMAP-LC-079 | On `size()` lock failure for a populated map, verify the zero fallback and error. |
| UMAP-LC-083 | On `bucket_count()` lock failure, verify the zero fallback and error. |
| UMAP-LC-086 | Call `has_valid_storage()` on a successfully initialized empty map and verify true. |
| UMAP-LC-087 | On `has_valid_storage()` lock failure, verify its false fallback and error. |
| UMAP-OR-02 | Call const `at()` for an existing key and verify the mapped value and success. |
| UMAP-OR-03 | Call const `at()` for an absent key and verify NOT_FOUND. |
| UMAP-OR-04 | On mutable `at()` lock failure for a key with a non-default mapped value, verify that the diagnostic and fallback refer to the failure path. Do not write to the static fallback. |
| UMAP-OR-05 | On const `at()` lock failure for a key with a non-default mapped value, verify that overload's diagnostic and fallback. |
| UMAP-LC-112 | On `operator[]` lock failure, capture the map error before querying the proxy. Verify the error, proxy invalidity, and absence of a new association. |

The threshold tests already own successful initial/grown capacity and the earlier follow-up owns both const-find lookup outcomes. For these use UMAP-OF-01–04 and UMAP-OF-07–08 instead of counting UMAP-LC-082 or UMAP-FIND-057C again. The randomized erase body already exercises absent-key erase with a reference map. The original owner slice and the first follow-up retain all other accepted cases.

Capacity overflow during insertion and invalid table paths remain out of the public setup until a supported state or a targeted seam is established. Destroyed `has_valid_storage()` needs a query-contract decision. The two nested iterator classes and the remaining mapped-proxy branches have their own method coverage to reconcile.

## Vector queries and bounds

| ID | Independent test case |
|---|---|
| VC-L01 | Query `is_initialised()` after default construction and verify UNINITIALISED. |
| VC-L02 | Query `is_initialised()` after initialization and verify INITIALISED. |
| VC-L03 | Query `is_initialised()` after explicit destruction and verify DESTROYED. |
| VC-O01 | Pass `size()` to mutable subscript on a nonempty vector. Verify OUT_OF_RANGE before any subsequent vector call. |
| VC-O02 | Pass `size()` to const subscript on a nonempty vector. Verify the const overload reports OUT_OF_RANGE. |
| VC-O03 | Read the final valid index through a const vector reference. Verify value and success. |
| VC-O04 | Verify const begin and end delimit an empty initialized vector. |
| VC-O05 | Iterate a nonempty const vector from begin to end. Verify order and count. |

The existing scalar erase test covers the index error through `erase_at`, and the error-query fixture invokes only the diagnostic methods. Neither covers these subscript or const-iterator cases. The earlier vector follow-up still owns the staged allocation, element lifetime and lifecycle cases.
