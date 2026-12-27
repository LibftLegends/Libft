# BMP broader source and test review

[Reconciled 147 earlier checklist registrations](bmp_reconciliation.md). The 43 earlier lifecycle cases remain separate.

The broader review is complete. BMP has 190 independently specified missing cases, including 86 lifecycle and 104 ordinary cases. Five existing test bodies need strengthening. Implementation and native Windows verification are pending.

| Slice | New cases | Lifecycle | Ordinary |
|---|---:|---:|---:|
| [Locks, lifecycle and diagnostics](bmp_lock_lifecycle_followup.md) | 51 | 28 | 23 |
| [File I/O and allocator fault paths](bmp_io_fault_followup.md) | 17 | 0 | 17 |
| [Image operation boundaries](bmp_operation_boundaries.md) | 20 | 0 | 20 |
| **Broader review additions** | **88** | **28** | **60** |

The [initial BMP ledger](bmp.md) supplies the earlier 102 missing test cases, including 58 lifecycle and 44 ordinary cases. The three historical missing parents retired earlier yield a cumulative BMP delta of +187. The three previous provisional transfer proposals resolve to individual file cases.

## Source corrections

- Call the lifecycle guard before attempting to lock the mutex on operations that require an initialized image. BMP's documented move behavior allows the moved-from image to retain its mutex in destroyed state. An injected lock error currently bypasses the intended abort. [Receiver-state precedence cases](bmp_lock_lifecycle_followup.md)
- Preserve the required diagnostic across move and destruction. Set the diagnostic on each public query outcome, with getters retaining their read-only behavior. [Diagnostic cases](bmp_lock_lifecycle_followup.md)
- Complete the destroyed-state transition after file initialization fails following partial work. Handle a reported close failure before publishing decoded pixels. The scoped tests observe the exact failing boundary and close real fixture streams. [File I/O and allocator cases](bmp_io_fault_followup.md)

The existing write hook can supply BMP save progress and failure through System_utils. The read, seek and close fixtures still need small test-build seams. The logged cases distinguish early open and stream setup failure, staging allocation, and decoded-pixel allocation.
