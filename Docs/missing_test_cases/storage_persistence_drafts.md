# Storage persistence boundaries tests awaiting verification

8 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

I1, I2 and P1 cover IO01 through IO03 respectively. IO04 through IO08 cover mapped publication, document errors and allocation rollback.

| Checklist | Registration |
| --- | --- |
| [STO-I1](storage.md) | [test_storage_initialize_missing](../../Test/Test/test_storage_persistence_boundaries.cpp) |
| [STO-I2](storage.md) | [test_storage_initialize_malformed](../../Test/Test/test_storage_persistence_boundaries.cpp) |
| [STO-IO04](storage_io_followup.md) | [test_storage_mapped_sync_after_publication](../../Test/Test/test_storage_persistence_boundaries.cpp) |
| [STO-IO05](storage_io_followup.md) | [test_storage_snapshot_sink_io](../../Test/Test/test_storage_persistence_boundaries.cpp) |
| [STO-IO06](storage_io_followup.md) | [test_storage_snapshot_source_io](../../Test/Test/test_storage_persistence_boundaries.cpp) |
| [STO-IO07](storage_io_followup.md) | [test_storage_flush_reject_17](../../Test/Test/test_storage_persistence_boundaries.cpp) |
| [STO-IO08](storage_io_followup.md) | [test_storage_flush_reject_25](../../Test/Test/test_storage_persistence_boundaries.cpp) |
| [STO-P1](storage.md) | [test_storage_flush_reserve_retry](../../Test/Test/test_storage_persistence_boundaries.cpp) |
