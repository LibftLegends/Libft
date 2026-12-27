# API TLS owner failures tests awaiting verification

11 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

The older diagnostics fixture now checks configured initialization. API-02a uses two null arguments, distinct from L08 with a valid method and path.

| Checklist | Registration |
| --- | --- |
| [API-01a](api_tls_lifecycle_followup.md) | [test_api_tls_invalid_port](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-01b](api_tls_lifecycle_followup.md) | [test_api_tls_invalid_timeout](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-02a](api_tls_lifecycle_followup.md) | [test_api_tls_guard_precedes_null_arguments](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-03a](api_tls_lifecycle_followup.md) | [test_api_tls_destroy_twice_uninitialised](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-03b](api_tls_owner_failures.md) | [test_api_tls_destroy_twice_destroyed](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-04a](api_tls_lifecycle_followup.md) | [test_api_tls_replace_live_owner](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-F01](api_tls_owner_failures.md) | [test_api_tls_denied_source_lock](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-F02](api_tls_owner_failures.md) | [test_api_tls_denied_target_lock](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-F03](api_tls_owner_failures.md) | [test_api_tls_denied_diagnostics_lock](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-F04](api_tls_owner_failures.md) | [test_api_tls_denied_wrapper_mutex](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
| [API-TLS-F05](api_tls_owner_failures.md) | [test_api_tls_denied_native_mutex](../../Test/Test/test_api_tls_owner_boundaries.cpp) |
