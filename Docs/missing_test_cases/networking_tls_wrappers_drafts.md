# Networking TLS wrappers tests awaiting verification

17 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Reuses the cooperative in-memory TLS fixture. Test-only controls simulate preparation failure immediately before resize and provider failure before setup. No secrets are recorded.

| Checklist | Registration |
| --- | --- |
| [NTLS-01](networking_tls_wrapper_followup.md) | [test_networking_ssl_wrapper_null_session_read_status](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-02](networking_tls_wrapper_followup.md) | [test_networking_ssl_wrapper_null_session_write_status](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-03](networking_tls_wrapper_followup.md) | [test_networking_ssl_wrapper_read_c_facade_reports_retry](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-04](networking_tls_wrapper_followup.md) | [test_networking_tls_export_keys_rejects_null_session_transactionally](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-05](networking_tls_wrapper_followup.md) | [test_networking_tls_initialize_contexts_rejects_null_session_without_setup](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-06](networking_tls_wrapper_followup.md) | [test_networking_tls_export_keys_rejects_unnegotiated_session_without_output_change](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-07](networking_tls_wrapper_followup.md) | [test_networking_tls_initialize_contexts_rejects_unnegotiated_session_without_output_change](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-08](networking_tls_wrapper_followup.md) | [test_networking_tls_export_keys_propagates_exporter_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-09](networking_tls_wrapper_followup.md) | [test_networking_tls_initialize_contexts_propagates_exporter_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-10](networking_tls_wrapper_followup.md) | [test_networking_tls_export_send_key_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-11](networking_tls_wrapper_followup.md) | [test_networking_tls_export_send_iv_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-12](networking_tls_wrapper_followup.md) | [test_networking_tls_export_receive_key_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-13](networking_tls_wrapper_followup.md) | [test_networking_tls_export_receive_iv_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-14](networking_tls_wrapper_followup.md) | [test_networking_tls_contexts_send_iv_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-15](networking_tls_wrapper_followup.md) | [test_networking_tls_contexts_receive_iv_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-16](networking_tls_wrapper_followup.md) | [test_networking_tls_contexts_send_provider_failure](../../Test/Test/test_networking_quic.cpp) |
| [NTLS-17](networking_tls_wrapper_followup.md) | [test_networking_tls_contexts_receive_provider_failure](../../Test/Test/test_networking_quic.cpp) |
