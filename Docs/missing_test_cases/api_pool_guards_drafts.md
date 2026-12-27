# API pool guards tests awaiting verification

23 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Checks handle diagnostics, lock output ordering, pool counters and inactive source behavior.

| Checklist | Registration |
| --- | --- |
| [API-POOL-H01](api_connection_pool_followup.md) | [test_api_pool_enable_thread_safety_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-H02](api_connection_pool_followup.md) | [test_api_pool_enable_thread_safety_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-H03](api_connection_pool_followup.md) | [test_api_pool_disable_thread_safety_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-H04](api_connection_pool_followup.md) | [test_api_pool_disable_thread_safety_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-H05](api_connection_pool_followup.md) | [test_api_pool_lock_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-H06](api_connection_pool_followup.md) | [test_api_pool_lock_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-H07](api_connection_pool_followup.md) | [test_api_pool_lock_null_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-H08](api_connection_pool_followup.md) | [test_api_pool_lock_null_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-L01](api_connection_pool_followup.md) | [test_api_pool_duplicate_initialize](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-L02](api_connection_pool_followup.md) | [test_api_pool_destroy_fresh](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-L03](api_connection_pool_followup.md) | [test_api_pool_destroy_twice](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-L04](api_connection_pool_followup.md) | [test_api_pool_reinitialize_defaults](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-L05](api_connection_pool_followup.md) | [test_api_pool_copy_fresh_source](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-L06](api_connection_pool_followup.md) | [test_api_pool_rvalue_fresh_source](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-L07](api_connection_pool_followup.md) | [test_api_pool_move_fresh_source](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P01-D](api_connection_pool_followup.md) | [test_api_pool_acquire_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P01-U](api_connection_pool_followup.md) | [test_api_pool_acquire_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P02-D](api_connection_pool_followup.md) | [test_api_pool_mark_idle_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P02-U](api_connection_pool_followup.md) | [test_api_pool_mark_idle_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P03-D](api_connection_pool_followup.md) | [test_api_pool_evict_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P03-U](api_connection_pool_followup.md) | [test_api_pool_evict_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P04-D](api_connection_pool_followup.md) | [test_api_pool_disable_store_destroyed](../../Test/Test/test_api_pool_guards.cpp) |
| [API-POOL-P04-U](api_connection_pool_followup.md) | [test_api_pool_disable_store_uninitialised](../../Test/Test/test_api_pool_guards.cpp) |
