# PThread lock tracking tests awaiting verification

22 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Each registration starts an isolated tracker instance in a fresh process. A separate compilation of the implementation confines allocation and TLS injection to the tracker under observation.

| Checklist | Registration |
| --- | --- |
| [PLT-01](pthread_lock_tracking_followup.md) | [test_pthread_tracking_exit_key](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-02](pthread_lock_tracking_followup.md) | [test_pthread_tracking_local_storage](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-03](pthread_lock_tracking_followup.md) | [test_pthread_tracking_install_state](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-04](pthread_lock_tracking_followup.md) | [test_pthread_tracking_registry_mutex](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-05](pthread_lock_tracking_followup.md) | [test_pthread_tracking_thread_infos](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-06](pthread_lock_tracking_followup.md) | [test_pthread_tracking_owner_index](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-07](pthread_lock_tracking_followup.md) | [test_pthread_tracking_buffer_cache](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-08](pthread_lock_tracking_followup.md) | [test_pthread_tracking_cache_return](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-09](pthread_lock_tracking_followup.md) | [test_pthread_tracking_replace_generation](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-10](pthread_lock_tracking_followup.md) | [test_pthread_tracking_local_growth](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-11](pthread_lock_tracking_followup.md) | [test_pthread_tracking_duplicate_local](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-12](pthread_lock_tracking_followup.md) | [test_pthread_tracking_publish_wait](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-13](pthread_lock_tracking_followup.md) | [test_pthread_tracking_visit_mutex](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-14](pthread_lock_tracking_followup.md) | [test_pthread_tracking_visit_thread](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-15](pthread_lock_tracking_followup.md) | [test_pthread_tracking_registry_append](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-16](pthread_lock_tracking_followup.md) | [test_pthread_tracking_index_append](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-17](pthread_lock_tracking_followup.md) | [test_pthread_tracking_local_append](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-18](pthread_lock_tracking_followup.md) | [test_pthread_tracking_local_list](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-19](pthread_lock_tracking_followup.md) | [test_pthread_tracking_remote_list](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-20](pthread_lock_tracking_followup.md) | [test_pthread_tracking_local_state](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-21](pthread_lock_tracking_followup.md) | [test_pthread_tracking_remote_state](../../Test/Test/test_pthread_tracking_isolation.cpp) |
| [PLT-22](pthread_lock_tracking_followup.md) | [test_pthread_tracking_snapshot](../../Test/Test/test_pthread_tracking_isolation.cpp) |
