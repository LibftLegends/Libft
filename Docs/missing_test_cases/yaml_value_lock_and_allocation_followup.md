# YAML value lock, lifecycle, and allocation cases

The [implementation](../../Modules/YAML/yaml_value.cpp), [declarations](../../Modules/YAML/yaml.hpp), [registered value tests](../../Test/Test/test_yaml.cpp), and [initial lifecycle ledger](yaml_document.md) ground these cases. There is no new empty-initialize allocation case. The existing body already establishes successful empty member setup with CMA constrained.

## Operation lock failures

Initialize a value, enable its real parent mutex, and arm the recursive-mutex lock override only for the selected operation. Restore the hook before observing normal access or cleanup. Use valid independent fixtures so an earlier argument error cannot mask the lock result. For getters that return borrowed references, compare identity and values only in the single-threaded fixture after restoring the override.

| ID | Single call and assertion |
|---|---|
| YLK-01 | `set_type` silently leaves the previous type in place when acquisition fails. |
| YLK-02 | `get_type` returns the existing type along the failure fallback. |
| YLK-03 | `set_scalar` leaves the old scalar and type unchanged. |
| YLK-04 | `assign_scalar` returns the exact lock error and preserves the existing type and bytes. |
| YLK-05 | `get_scalar` returns the borrowed scalar member and leaves its value unchanged. |
| YLK-06 | `add_list_item` returns with no ownership transfer. Prove the detached child remains caller-owned and can be inserted normally after reset. |
| YLK-07 | `try_add_list_item` reports the injected error, keeps the old list and leaves the child caller-owned. |
| YLK-08 | `get_list` returns the same borrowed member when acquisition fails. |
| YLK-09 | `add_map_item` returns without inserting a prepared distinct key or taking child ownership. |
| YLK-10 | `try_add_map_item` reports the lock error and preserves both the map and its key-order vector. |
| YLK-11 | `get_map` returns the existing borrowed member after acquisition fails. |
| YLK-12 | `get_map_keys` returns the existing borrowed order member after acquisition fails. |

These are ordinary error-path cases. The getter fallbacks do not establish safe concurrent access after a failed acquisition. The reference-returning methods need a documented lifetime and synchronization boundary across mutation. No concurrent failure reproduction is needed to review that contract.

## Lifecycle cases

| ID | Independent test |
|---|---|
| YLC-01 | Copy an initialized, synchronized source into a fresh destination and fail the source lock. Require exact status, D destination and source unchanged. |
| YLC-02 | Fail that source lock through rvalue initialization. Require the child to stay attached to the original source and destination D. |
| YLC-03 | Fail the source lock through named `move`. Require the documented return value and the same ownership roles. |
| YLC-04 | Rvalue-initialize a default destination from a live source. Verify ownership transfer, successful source reuse, and source mutex remains attached to its original owner. |
| YLC-05 | Call named `move` into a default destination. Require a live destination and a reusable moved-from source. |
| YLC-06 | Call named `move` into a destroyed destination. Require reinitialization and child identity preservation. |
| YLC-07 | Call named `move` with an uninitialized source and a separate valid receiver. Verify source-state abort in the [native child fixture](errno_diagnostic_cases.md). |
| YLC-08 | Self-rvalue-initialize in D and require success, D state, and no new allocation. |
| YLC-09 | Named self-move in I succeeds and keeps the original live child and mutex. |
| YLC-10 | Named self-move in D succeeds and stays destroyed. |
| YLC-11 | Attempt self-copy in U and require the uninitialized-source guard to precede the self no-op. |
| YLC-12 | Attempt self-rvalue initialize in U and require the same guard through that public overload. |
| YLC-13 | Attempt named self-move in U and require the uninitialized-source guard. |

The [README](../../Modules/YAML/README.md) specifies that a successful move leaves the source an empty scalar usable for subsequent work. The original cases already cover the named or rvalue operations from some other destination states. The mutex-allocation cases in YAMLO-12/13 remain the canonical outer/native pair. Track safety propagation on copy separately from the already-tested move behavior.

## Allocation checkpoints

Use the [CMA backend controller](../../Test/Test/test_cma_failure_injection.hpp) around the exact call. Construct fixtures outside the fault scope. Where several requests can match, use a stage-specific test hook or verify the exact ordinal and request against successful-control evidence. An allocator cap can fail child object allocation before reaching the scalar buffer.

| ID | Independent test |
|---|---|
| YAC-01 | Deny list storage growth on the ninth child insertion into an initialized list. Require caller ownership of the detached child, unchanged old list, and retry. |
| YAC-02 | Deny copying a nonempty key into the temporary map entry before adding its key-order record. Require unchanged map/order and caller ownership. |
| YAC-03 | Deny key-order storage growth after the temporary entry key has been successfully copied. Fill eight small entries, then assert exact reserve failure, unchanged map/order and clean retry. |
| YAC-04 | Deny copying a key into the key-order entry after any required vector capacity is already available. Assert rollback and cleanup of the temporary map key. |
| YAC-05 | During deep copy, deny destination list reserve before any child clone is attempted. Use nine live children to exceed inline storage. |
| YAC-06 | During deep copy of a short list, deny a later child object allocation after one child has been copied. Require cleanup of the partial copy and original children unchanged. |
| YAC-07 | During deep copy, deny allocation for the copied ordered keys after any copying of the list portion. Observe the first key-storage failure and prove the destination ends D. |
| YAC-08 | During map copy after the ordered keys have been copied, deny duplication of a key into the insertion entry. Require source intact and all staged keys released. |
| YAC-09 | During map copy after key and child cloning succeed, deny destination map entry allocation. Track the staged child and require its release. |
| YAC-10 | During scalar assignment, pass a null pointer with positive length and a known previous value. Require the exact invalid-argument error, unchanged content/type, and later valid assignment. |
| YAC-11 | Assign a zero-length scalar to an initialized value with past scalar bytes. Require success and an empty scalar. |

The existing long-child copy test checks destination cleanup and retry under a size cap. Strengthen it to confirm the exact failed request if it is intended to select the child text buffer. YAC-05–09 each select a different stage. The registered map-growth rollback test already covers failure during direct map insertion after preparing the key-order record.

**Count.** 36 cases, including 13 lifecycle cases. One existing-body correction records exact copy-failure stage evidence.
