# API core owners tests awaiting verification

45 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

API-34 strengthens the existing handler move registration and is excluded from new registrations.

| Checklist | Registration |
| --- | --- |
| [API-14a](api_lifecycle.md) | [test_api_streaming_handler_double_init_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-15a](api_lifecycle.md) | [test_api_retry_policy_double_init_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-16](api_lifecycle.md) | [test_api_streaming_handler_restart_empty](../../Test/Test/test_api_core_owners.cpp) |
| [API-17](api_lifecycle.md) | [test_api_streaming_handler_enable_thread_safety_uninitialised_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-18](api_lifecycle.md) | [test_api_streaming_handler_enable_thread_safety_destroyed_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-19](api_lifecycle.md) | [test_api_streaming_handler_disable_thread_safety_uninitialised_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-20](api_lifecycle.md) | [test_api_streaming_handler_disable_thread_safety_destroyed_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-21](api_lifecycle.md) | [test_api_streaming_handler_copy_self_preserves](../../Test/Test/test_api_core_owners.cpp) |
| [API-22](api_lifecycle.md) | [test_api_streaming_handler_copy_from_fresh](../../Test/Test/test_api_core_owners.cpp) |
| [API-23](api_lifecycle.md) | [test_api_streaming_handler_copy_from_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-24](api_lifecycle.md) | [test_api_streaming_handler_copy_replacement](../../Test/Test/test_api_core_owners.cpp) |
| [API-25](api_lifecycle.md) | [test_api_streaming_handler_rvalue_self_preserves](../../Test/Test/test_api_core_owners.cpp) |
| [API-26](api_lifecycle.md) | [test_api_streaming_handler_rvalue_from_fresh](../../Test/Test/test_api_core_owners.cpp) |
| [API-27](api_lifecycle.md) | [test_api_streaming_handler_rvalue_from_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-28](api_lifecycle.md) | [test_api_streaming_handler_rvalue_replacement](../../Test/Test/test_api_core_owners.cpp) |
| [API-29](api_lifecycle.md) | [test_api_streaming_handler_named_self_preserves](../../Test/Test/test_api_core_owners.cpp) |
| [API-30](api_lifecycle.md) | [test_api_streaming_handler_named_from_fresh](../../Test/Test/test_api_core_owners.cpp) |
| [API-31](api_lifecycle.md) | [test_api_streaming_handler_named_from_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-32](api_lifecycle.md) | [test_api_streaming_handler_destroy_noop_uninitialised](../../Test/Test/test_api_core_owners.cpp) |
| [API-33](api_lifecycle.md) | [test_api_streaming_handler_destroy_noop_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-35](api_lifecycle.md) | [test_api_retry_policy_restart_empty](../../Test/Test/test_api_core_owners.cpp) |
| [API-36](api_lifecycle.md) | [test_api_retry_policy_enable_thread_safety_uninitialised_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-37](api_lifecycle.md) | [test_api_retry_policy_enable_thread_safety_destroyed_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-38](api_lifecycle.md) | [test_api_retry_policy_disable_thread_safety_uninitialised_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-39](api_lifecycle.md) | [test_api_retry_policy_disable_thread_safety_destroyed_guard](../../Test/Test/test_api_core_owners.cpp) |
| [API-40](api_lifecycle.md) | [test_api_retry_policy_copy_self_preserves](../../Test/Test/test_api_core_owners.cpp) |
| [API-41](api_lifecycle.md) | [test_api_retry_policy_copy_from_fresh](../../Test/Test/test_api_core_owners.cpp) |
| [API-42](api_lifecycle.md) | [test_api_retry_policy_copy_from_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-43](api_lifecycle.md) | [test_api_retry_policy_copy_replacement](../../Test/Test/test_api_core_owners.cpp) |
| [API-44](api_lifecycle.md) | [test_api_retry_policy_rvalue_self_preserves](../../Test/Test/test_api_core_owners.cpp) |
| [API-45](api_lifecycle.md) | [test_api_retry_policy_rvalue_from_fresh](../../Test/Test/test_api_core_owners.cpp) |
| [API-46](api_lifecycle.md) | [test_api_retry_policy_rvalue_from_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-47](api_lifecycle.md) | [test_api_retry_policy_rvalue_replacement](../../Test/Test/test_api_core_owners.cpp) |
| [API-48](api_lifecycle.md) | [test_api_retry_policy_named_self_preserves](../../Test/Test/test_api_core_owners.cpp) |
| [API-49](api_lifecycle.md) | [test_api_retry_policy_named_from_fresh](../../Test/Test/test_api_core_owners.cpp) |
| [API-50](api_lifecycle.md) | [test_api_retry_policy_named_from_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-51](api_lifecycle.md) | [test_api_retry_policy_destroy_noop_uninitialised](../../Test/Test/test_api_core_owners.cpp) |
| [API-52](api_lifecycle.md) | [test_api_retry_policy_destroy_noop_destroyed](../../Test/Test/test_api_core_owners.cpp) |
| [API-53](api_lifecycle.md) | [test_api_retry_policy_destroy_resets_all](../../Test/Test/test_api_core_owners.cpp) |
| [API-54](api_lifecycle.md) | [test_api_streaming_handler_wrapper_denied](../../Test/Test/test_api_core_owners.cpp) |
| [API-55](api_lifecycle.md) | [test_api_streaming_handler_native_denied](../../Test/Test/test_api_core_owners.cpp) |
| [API-56](api_lifecycle.md) | [test_api_streaming_handler_copy_source_lock_error](../../Test/Test/test_api_core_owners.cpp) |
| [API-57](api_lifecycle.md) | [test_api_retry_policy_wrapper_denied](../../Test/Test/test_api_core_owners.cpp) |
| [API-58](api_lifecycle.md) | [test_api_retry_policy_native_denied](../../Test/Test/test_api_core_owners.cpp) |
| [API-59](api_lifecycle.md) | [test_api_retry_policy_copy_source_lock_error](../../Test/Test/test_api_core_owners.cpp) |
