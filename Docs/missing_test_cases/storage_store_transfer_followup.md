# Storage store transfer and lifecycle queries

[Storage transfer faults draft registrations](storage_transfer_faults_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage store transitions draft registrations](storage_store_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

These are store-level cases. Entry and record ownership are tracked separately. Use the [native lifecycle child fixture](errno_diagnostic_cases.md) for aborts. For transfer errors use live source data, capture the failing call and all prior successful work, then prove the source can still serve its original data and the destination is destroyed. Observe old-destination cleanup before scope exit.

| ID | Status | Test case |
|---|---|---|
| STO-C01 | MISSING | Call explicit `kv_store::move` with a distinct fresh source and assert the source-state diagnostic and abort. The prior STO-L11 case covers the rvalue initializer. |
| STO-C02 | MISSING | Call explicit `kv_store::move` with a destroyed source and live destination. Require destruction of the old destination, propagation of destroyed state and successful subsequent destination initialization. The prior STO-L15 case covers the rvalue initializer. |
| STO-C03 | MISSING | Call the rvalue initializer with the same live store as source and destination. Require preservation of that store's values and configuration. The prior STO-L13 covers explicit self-move. |
| STO-C04 | MISSING | Call `is_thread_safe()` on a fresh store and verify it returns false and leaves the store uninitialized. |
| STO-C05 | MISSING | Call `is_thread_safe()` after enabling thread safety and destroying the store. Verify false and stable destroyed state. |
| STO-C06 | MISSING | Fail the source store lock in copy initialization after destination member setup. Assert the lock error, preserved source, destroyed destination and successful retry. |
| STO-C07 | MISSING | Fail copying the encryption key during copy initialization after the path was copied. Assert release of destination members and preservation of the source configuration and values. |
| STO-C08 | MISSING | Fail copying the algorithm name during copy initialization after both path and key were copied. Assert cleanup of all staged configuration and successful retry. |
| STO-C09 | MISSING | Fail allocating the copy's replacement map after configuration succeeds. Assert destination cleanup and source data preservation before retry. |
| STO-C10 | MISSING | Fail copying a later value into the replacement map after an earlier entry was copied. Verify release of the completed staged entry, rollback of the partial entry, and source preservation before retry. |
| STO-C11 | MISSING | Fail acquisition of the source store lock in explicit move after destination setup and before configuration copy. Assert the lock error, preserved source data and destroyed destination before retry. The present allocation-limit move test cannot reach this lock failure. |

Use the existing lock override where only the source mutex is active during transfer. For later allocation sites, use a test-build observation and exact failure selector. The existing `test_storage_kv_store_failed_move_keeps_source_usable` covers an early move setup failure, while `test_storage_kv_store_copy_preserves_unflushed_data_and_backend` proves successful copy independence. [Transfer implementation](../../Modules/Storage/storage_kv_store_constructor.cpp), [existing test bodies](../../Test/Test/test_storage_kv_store_lifecycle.cpp)

**Count.** 11 missing cases, including five state and transfer-entry checks and six exact transfer failures. The 11 are lifecycle cases because each asserts a lifecycle query, transition, source check or failed initialization cleanup.
