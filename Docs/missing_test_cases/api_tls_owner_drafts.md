# API TLS owner boundaries tests awaiting verification

38 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

OpenSSL-only cases use local owner fixtures. A test-only worker allocation denial checks recovery on the same client. L29 requires a separate two-session peer.

| Checklist | Registration |
| --- | --- |
| [API-TLS-A01](api_tls_broader_followup.md) | [test_api_tls_client_configured_initialize_rejects_null_host](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A02](api_tls_broader_followup.md) | [test_api_tls_client_configured_initialize_rejects_empty_host](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A03](api_tls_broader_followup.md) | [test_api_tls_client_initialize_requires_configured_endpoint](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A04](api_tls_broader_followup.md) | [test_api_tls_client_configured_initialize_host_allocation_failure](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A05](api_tls_broader_followup.md) | [test_api_tls_client_request_null_method_preserves_status](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A06](api_tls_broader_followup.md) | [test_api_tls_client_request_null_path_preserves_status](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A07](api_tls_broader_followup.md) | [test_api_tls_client_request_async_null_callback_creates_no_worker](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A08](api_tls_broader_followup.md) | [test_api_tls_client_is_valid_without_session_is_false](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A09](api_tls_broader_followup.md) | [test_api_tls_client_refresh_diagnostics_without_session_is_false](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-A10](api_tls_broader_followup.md) | [test_api_tls_client_worker_denial_recovery](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L01](api_tls_broader_followup.md) | [test_api_tls_client_duplicate_initialize_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L02](api_tls_broader_followup.md) | [test_api_tls_client_enable_thread_safety_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L03](api_tls_broader_followup.md) | [test_api_tls_client_enable_thread_safety_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L04](api_tls_broader_followup.md) | [test_api_tls_client_disable_thread_safety_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L05](api_tls_broader_followup.md) | [test_api_tls_client_disable_thread_safety_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L06](api_tls_broader_followup.md) | [test_api_tls_client_is_valid_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L07](api_tls_broader_followup.md) | [test_api_tls_client_is_valid_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L08](api_tls_broader_followup.md) | [test_api_tls_client_request_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L09](api_tls_broader_followup.md) | [test_api_tls_client_request_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L10](api_tls_broader_followup.md) | [test_api_tls_client_request_json_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L11](api_tls_broader_followup.md) | [test_api_tls_client_request_json_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L12](api_tls_broader_followup.md) | [test_api_tls_client_request_async_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L13](api_tls_broader_followup.md) | [test_api_tls_client_request_async_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L14](api_tls_broader_followup.md) | [test_api_tls_client_refresh_diagnostics_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L15](api_tls_broader_followup.md) | [test_api_tls_client_refresh_diagnostics_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L16](api_tls_broader_followup.md) | [test_api_tls_client_get_diagnostics_uninitialized_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L17](api_tls_broader_followup.md) | [test_api_tls_client_get_diagnostics_destroyed_aborts](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L18](api_tls_broader_followup.md) | [test_api_tls_client_duplicate_configured_initialize](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L19](api_tls_broader_followup.md) | [test_api_tls_client_copy_fresh_source](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L20](api_tls_broader_followup.md) | [test_api_tls_client_rvalue_fresh_source](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L21](api_tls_broader_followup.md) | [test_api_tls_client_move_fresh_source](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L22](api_tls_broader_followup.md) | [test_api_tls_client_copy_destroyed_source](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L23](api_tls_broader_followup.md) | [test_api_tls_client_rvalue_destroyed_source](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L24](api_tls_broader_followup.md) | [test_api_tls_client_move_destroyed_source](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L25](api_tls_broader_followup.md) | [test_api_tls_client_copy_self](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L26](api_tls_broader_followup.md) | [test_api_tls_client_rvalue_self](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L27](api_tls_broader_followup.md) | [test_api_tls_client_move_self](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-L28](api_tls_broader_followup.md) | [test_api_tls_client_move_into_destroyed](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
