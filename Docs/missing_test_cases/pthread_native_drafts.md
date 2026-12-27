# PThread native rwlock boundaries tests awaiting verification

17 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Uses an isolated compilation of the rwlock implementation with native-call interception. Native cleanup is performed before reporting a simulated destroy failure.

| Checklist | Registration |
| --- | --- |
| [PRN-01](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_destroy_read_cond](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-02](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_destroy_write_cond](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-03](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_destroy_mutex](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-04](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_destroy_lock](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-05](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_reader_wait_failure](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-06](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_ticket_reserve](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-07](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_spill_failure](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-08](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_reader_limit](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-09](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_writer_limit](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-10](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_generic_try_writer](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-11](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_rd_foreign_release](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-12](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_wr_foreign_release](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-13](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_legacy_init_error](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-14](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_legacy_rdlock_error](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-15](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_legacy_wrlock_error](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-16](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_legacy_unlock_error](../../Test/Test/test_pthread_rwlock_native.cpp) |
| [PRN-17](pthread_rwlock_native_followup.md) | [test_pthread_rwlock_legacy_destroy_error](../../Test/Test/test_pthread_rwlock_native.cpp) |
