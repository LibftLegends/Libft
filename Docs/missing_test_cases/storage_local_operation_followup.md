# Storage local operation failure cases

[Storage local operations draft registrations](storage_local_drafts.md) are awaiting compilation and execution. The original audit follows.

Each row exercises a separate path with an initialized store. Check the concrete failure site before comparing data, metrics, and callback observations. Use a private store and a scoped lock override on a thread-safe store without a background worker. Reset fault hooks before checking recovery.

| ID | Status | Test case |
|---|---|---|
| STO-N01 | MISSING | Pass a null key to `kv_set` with a valid value. Assert invalid operation and that neither operation allocation nor mutation occurs. |
| STO-N02 | MISSING | Pass a null value to `kv_set` for an existing key. Assert invalid operation and preservation of the live record. |
| STO-N03 | MISSING | Fail the SET operation's key allocation inside `kv_set`. Observe that no value allocation or mutation is attempted and retry. |
| STO-N04 | MISSING | Fail the SET operation's value allocation inside `kv_set` after the key allocation succeeds. Observe key release before return and preserve the original stored value. |
| STO-N05 | MISSING | Pass the same initialized string as both rvalue arguments to `kv_insert_if_absent`. Assert invalid argument and preservation of the caller's string and store. |
| STO-N06 | MISSING | Pass an initialized empty key and an initialized nonempty value to `kv_insert_if_absent`. Assert invalid argument and no transfer from either caller string. |
| STO-N07 | MISSING | Fail acquisition of the store lock in `kv_insert_if_absent`. Assert the exact lock error and preservation of both input buffers before retry. |
| STO-N08 | MISSING | Fail acquisition of the store lock in `kv_get`. Assert a null result before lookup and unchanged hit/miss counts, then verify the key remains readable. |
| STO-N09 | MISSING | Return a clock error during `kv_get`'s expiration check. Use a permanent target and a separate expiring entry so query preflight succeeds. Assert null and unchanged hit/miss counts, then restore the clock and retry. |
| STO-N10 | MISSING | Pass a null key to `kv_delete`. Assert invalid operation and unchanged store state. |
| STO-N11 | MISSING | Delete a missing key from a nonempty store while an operations listener is active. Assert the idempotent success result and no delete metric or callback. |
| STO-N12 | MISSING | Fail the store lock in `kv_delete`. Assert invalid operation with no deletion or notification. |
| STO-N13 | MISSING | Fail the store lock in `kv_delete_if_value_matches` with a matching expected value. Assert invalid operation and no deletion before retry. |
| STO-N14 | MISSING | Fail the store lock in `get_metrics`. Verify every supplied sentinel field is preserved, then retry and assert the live values. |
| STO-N15 | MISSING | Fail the store lock in public `prune_expired` with a due record. Verify no erase attempt, then retry with the same clock and confirm one removal. |
| STO-N16 | MISSING | Fail the clock read in public `prune_expired`. Verify invalid operation, unchanged expiration schedule and no prune metrics update. Restore the same time and retry. |

The public branches and nested SET initializer are in [Storage operations](../../Modules/Storage/storage_kv_store_operations.cpp). The checked test bodies cover normal `kv_set` and `kv_delete`, one insert-if-absent map failure and success, listener preparation failure for deletes, conditional comparisons, and deterministic expiration. [Ordinary tests](../../Test/Test/test_storage_kv_store.cpp), [insert ownership](../../Test/Test/test_storage_kv_store_insert_if_absent.cpp), [delete notification](../../Test/Test/test_storage_kv_store_replication.cpp), [expiry fixtures](../../Test/Test/test_storage_kv_store_expiration_schedule.cpp)

**Count.** 16 additional cases, including two ownership-validation checks and 14 ordinary operation checks. Native execution is pending.
