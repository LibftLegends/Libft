# Storage in-memory snapshot cases

[Storage snapshot boundaries draft registrations](storage_snapshots_drafts.md) are awaiting compilation and execution. The original audit follows.

These are separate from file publication, encryption, or adapter I/O. Use initialized stores and ordinary structured records. Verify that each selected fault was consumed and cleanup has occurred before the fixture leaves scope.

| ID | Status | Test case |
|---|---|---|
| STO-S01 | MISSING | Fail the store lock in `export_snapshot`. Assert invalid operation and preservation of the initialized caller output. |
| STO-S02 | MISSING | Fail the public export's output reserve with an existing caller snapshot and more live entries than its capacity. Assert the error and preservation of the caller snapshot and store. This tests the public output boundary independently of flush staging. |
| STO-S03 | MISSING | Fail copying an entry's key after an earlier entry exported successfully. Assert the public export fails and preserves the caller's prior output rather than publishing a prefix. Observe release of partial results. The current implementation clears the caller output before copying. |
| STO-S04 | MISSING | Fail copying an entry's value after copying its key. Verify cleanup and preservation of the prior caller snapshot and store data. |
| STO-S05 | MISSING | Fail the store lock in `export_key_suffixes`. Assert the lock error and preservation of a previously populated output. |
| STO-S06 | MISSING | Fail the destination-vector acquisition when `export_key_suffixes` commits staged results. Use an unsynchronized store and a thread-safe output vector so the injected lock targets the commit. Assert that the old output remains and retry. |
| STO-S07 | MISSING | Fail `import_snapshot` while reading `entries.size()` on a thread-safe input and an unsynchronized store with a retained value. Assert invalid operation and observe that it never treats the failed query as an empty replacement. |
| STO-S08 | MISSING | Fail `import_snapshot` while copying a later key after one entry has been staged in the replacement map. Assert the old data, expiration schedule, and counters are preserved and the staged entry is released. |
| STO-S09 | MISSING | Fail `import_snapshot` while copying a later value after its key is prepared. Assert rollback and release of the incomplete record as well as earlier staged entries. |
| STO-S10 | MISSING | Decline the temporary lookup-index allocation during a 64-entry snapshot import. Verify the linear lookup fallback produces correct duplicate resolution, insertion order and expiration metadata. The failure must follow successful replacement-map allocation. |
| STO-S11 | STRENGTHEN | In `test_storage_kv_store_failed_snapshot_import_leaves_store_intact`, observe the replacement-map allocation rejected by the existing limit and check unchanged data immediately after that call. The current body checks store contents only after another failing import. |

Use the vector and map failure selectors for their respective allocation and lock boundaries. Existing export suffix tests already target capacity growth with borrowed prefix storage and verify order and thread-safety preservation. The successful large import tests establish duplicate ordering. [Snapshot implementation](../../Modules/Storage/storage_kv_store_operations.cpp), [existing snapshot tests](../../Test/Test/test_storage_kv_store_snapshots.cpp)

**Count.** 10 additional ordinary cases and one existing-body correction. Native execution is pending.
