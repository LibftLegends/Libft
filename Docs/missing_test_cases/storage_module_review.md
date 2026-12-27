# Storage broader review

**Writing progress**  All 275 cases have registrations. The [earlier lifecycle batch](lifecycle_implementation_batch_2000.md) covers 87. The remaining 188 and seven existing-body corrections (L17, I3, EF27, W22, X13, X14, S11) await compilation and execution. The isolated A24 case replaces the previous destroyed-value assertion in S11.

[Storage disk failures draft registrations](storage_disk_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage worker transitions draft registrations](storage_workers_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage mutex setup draft registrations](storage_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage transaction staging draft registrations](storage_staging_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage transfer faults draft registrations](storage_transfer_faults_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage replication and counter transactions draft registrations](storage_listeners_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage persistence boundaries draft registrations](storage_persistence_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage snapshot boundaries draft registrations](storage_snapshots_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage local operations draft registrations](storage_local_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage transaction inputs draft registrations](storage_transaction_inputs_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage store transitions draft registrations](storage_store_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage entry transitions draft registrations](storage_entry_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage records and entry arguments draft registrations](storage_records_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage argument states draft registrations](storage_arguments_drafts.md) are awaiting compilation and execution. The original audit follows.

The checklists cover the store, its entries, transfer and transaction boundaries, background compaction, and snapshot and backend persistence. Each missing case is a separate registration. Exact failure selectors listed in the checklists are fixture requirements for implementation.

| Checklist | Additional missing cases | Existing-body corrections |
|---|---:|---:|
| [Store receiver lifecycle](storage_store_receiver_followup.md) | 58 | 0 |
| [Store transfers and lifecycle queries](storage_store_transfer_followup.md) | 11 | 0 |
| [Entry lifecycle and value behavior](storage_entry_followup.md) | 12 | 1 |
| [Worker and mutex setup and teardown](storage_worker_followup.md) | 21 | 1 |
| [Transactions and replication](storage_transaction_followup.md) | 18 | 2 |
| [Local store operations](storage_local_operation_followup.md) | 16 | 0 |
| [In-memory snapshots](storage_snapshot_followup.md) | 10 | 1 |
| [Persistence I/O](storage_io_followup.md) | 10 | 0 |
| [Entry guards and value records](storage_entry_guard_followup.md) | 37 | 0 |
| [Store lifecycle arguments](storage_argument_followup.md) | 38 | 0 |
| **Broader review additions and replacements** | **231** | **5** |

**Storage completed broader source and test-body review with 275 missing cases and seven existing-body corrections.** The [baseline ledger](storage.md) contributed 46 cases before the retirement of two grouped counter argument rows. Twenty baseline cases referenced by the receiver, entry and I/O checklists count once.

## Fixes and test evidence

- Guard lifecycle arguments individually. The entry value setter currently permits a destroyed string through its copy initializer and can replace a live backing value with a destroyed one. In the store, required argument states must be validated before transaction work, including rewriting counters. Preserve APIs that intentionally initialize an output. [Entry guards](storage_entry_guard_followup.md), [store arguments](storage_argument_followup.md)

- Check the operation-vector result in `kv_apply` before treating the operation count as empty. A mutex error during the size query currently reaches the empty-batch success path. Incrementing transactions also need to distinguish a stored integer outside the signed range from a legitimate minimum value. [Transactions and replication](storage_transaction_followup.md)
- Complete background worker shutdown before releasing resources. `destroy()` can exit early after failed shutdown, and the destructor then relies on a thread member that can detach. Review the termination mechanism before implementing the one-shot failure cases and destructor fixture. [Worker and mutex teardown](storage_worker_followup.md)
- A failed initial snapshot callback can leave the registration and borrowed context stored. The regression should expect a failed registration to release the registration and allow the same tuple to retry. [Transactions and replication](storage_transaction_followup.md)
- Stage export results until the public call can publish the entire snapshot. The current path clears the prior output before copying entries, so a later copy failure can expose an incomplete result. [In-memory snapshots](storage_snapshot_followup.md)
- Existing tests that combine semantic failures with allocation ceilings need to observe the specific allocation. Check state immediately after each injected call. Persistence fixtures also need to distinguish a short write that can be retried, a terminal write or close failure before replacement, and a directory-sync failure after publication. [Transactions](storage_transaction_followup.md), [in-memory snapshots](storage_snapshot_followup.md), [persistence stages](storage_io_followup.md)

The remaining policy questions are held separately. They include borrowed string lifetime across concurrent mutation, safety settings during transfers, and nested replication callbacks. The six value-record cases cover their documented copy, move and destroy behavior. Production fixes and native Windows verification follow the complete inventory.
