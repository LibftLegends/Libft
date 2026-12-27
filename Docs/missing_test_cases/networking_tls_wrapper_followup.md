# Networking TLS Wrapper Follow-up

[Networking TLS wrappers draft registrations](networking_tls_wrappers_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: borrowed `SSL *` read/write wrappers and the Networking TLS AEAD key/context setup helpers. Reviewed `Libft/AGENTS.md`, `Modules/Networking/ssl_wrapper.hpp`, `networking_ssl_wrapper.cpp`, `networking_tls_aead.hpp/.cpp`, the registered Networking SSL wrapper test, the OpenSSL-enabled TLS integration body in `Test/Test/test_encryption_aead.cpp`, `Docs/missing_test_cases/api_tls_lifecycle_followup.md`, `api_tls_owner_failures.md`, and the Encryption AEAD lifecycle, operation, and provider ledgers. OpenSSL remains the existing dependency. No code, tests, build files, or rollups were changed; no tests/builds were run.

## Existing coverage and ownership boundary

`test_networking_ssl_wrapper_preserves_retry_and_length_errors` uses a local BIO pair and covers oversized-length guards for both status wrappers, `SSL_ERROR_WANT_WRITE` behavior, and the `nw_ssl_write` facade. The OpenSSL-gated `test_encryption_aead_tls_integration` already performs a cooperative in-memory TLS handshake and covers exporter key/IV direction agreement, both TLS AEAD helper success paths, valid AEAD exchange, `SSL_ERROR_WANT_READ`, successful status read/write, and `SSL_ERROR_ZERO_RETURN`. Those existing wrapper outcomes and AEAD success cases are tracked, not duplicated here.

These are free helper functions, not lifecycle owners. They borrow the caller's `SSL *`; key and IV vectors and AEAD contexts remain caller-owned outputs. The API TLS client owns a different SSL/context/socket lifecycle, already cataloged separately; its initialization, destroy, move, and failure cases are excluded here. Encryption AEAD owns its individual contexts and its provider-stage lifecycle / operation cases remain in the ENC ledgers. This slice covers only wrapper/helper behavior at the Networking boundary.

## Confirmed missing rows

Each row specifies one future `FT_TEST` body. Use the existing in-memory BIO pair / TLS fixture, with no socket, resolver, external service, or new dependency. Put OpenSSL-specific bodies behind `NETWORKING_HAS_OPENSSL` as the existing tests do.

| ID | Status | Exact future `FT_TEST` spec | Evidence / fixture |
|---|---|---|---|
| NTLS-01 | MISSING | `FT_TEST(test_networking_ssl_wrapper_null_session_read_status)`: call `networking_ssl_read_with_status(nullptr, &byte, 1, ssl_error)` and assert `-1` plus `SSL_ERROR_SSL`; verify the byte is unchanged. | The null-session guard is shared in source but read and write are independent public entry points. |
| NTLS-02 | MISSING | `FT_TEST(test_networking_ssl_wrapper_null_session_write_status)`: call `networking_ssl_write_with_status(nullptr, &byte, 1, ssl_error)` and assert `-1` plus `SSL_ERROR_SSL`; verify no SSL provider operation is attempted using a scoped wrapper-call observer or test stub. | Existing body tests an oversized request with a non-null SSL, not the null-session guard. |
| NTLS-03 | MISSING | `FT_TEST(test_networking_ssl_wrapper_read_c_facade_reports_retry)`: use a valid local SSL/BIO session with no pending bytes, call `nw_ssl_read`, and assert zero for the retry outcome without transferring data. | The current body checks `nw_ssl_write`; the TLS integration uses the status-returning read wrapper, not the C facade. |
| NTLS-04 | MISSING | `FT_TEST(test_networking_tls_export_keys_rejects_null_session_transactionally)`: seed all four key/IV vectors with distinct short sentinel contents, call `networking_tls_export_aead_keys(nullptr, FT_TRUE, ...)`, assert false, and assert all four vectors are unchanged. | Source rejects null SSL before resizing outputs; the integration only covers a completed handshake. |
| NTLS-05 | MISSING | `FT_TEST(test_networking_tls_initialize_contexts_rejects_null_session_without_setup)`: pass null SSL with two default AEAD contexts and initialized IV vectors, assert false, both contexts remain uninitialized, and both IV sentinels remain unchanged. | This helper has a separate null-session path and output set from key export. |
| NTLS-06 | MISSING | `FT_TEST(test_networking_tls_export_keys_rejects_unnegotiated_session_without_output_change)`: create a valid but unhandshaken local SSL session, seed all four output vectors, call key export, and assert false and unchanged vectors. | A non-null SSL reaches the no-current-cipher branch in `networking_tls_export_material`; no registered body covers it. |
| NTLS-07 | MISSING | `FT_TEST(test_networking_tls_initialize_contexts_rejects_unnegotiated_session_without_output_change)`: create a valid but unhandshaken local SSL session, pass default contexts and seeded IV vectors, and assert false with both contexts uninitialized and IV outputs unchanged. | Covers the same exporter guard through the distinct context-initialization helper. |
| NTLS-08 | MISSING | `FT_TEST(test_networking_tls_export_keys_propagates_exporter_failure)`: complete the ordinary local TLS handshake, select one failure at the `SSL_export_keying_material` call boundary, call key export, and assert false plus unchanged contents and sizes for all four seeded vectors. | The provider failure happens before vector preparation; a scoped test-build selector/stub at that call boundary keeps the fixture deterministic and does not replace OpenSSL in production. |
| NTLS-09 | MISSING | `FT_TEST(test_networking_tls_initialize_contexts_propagates_exporter_failure)`: complete the ordinary local TLS handshake, select one failure at the exporter call, call context initialization, and assert false, both contexts remain uninitialized, and both seeded IV vectors are unchanged. | Separate public helper and output types; exporter failure precedes context and IV setup. |
| NTLS-10 | MISSING | Fail preparation of the send-key output after successful cooperative TLS export. Assert false and preserve all caller vectors. | Observe the send-key reserve failure after export completes. |
| NTLS-11 | MISSING | Fail preparation of the send-IV output after the send-key allocation succeeds. Verify staged allocation release and preserved earlier caller output. | Select the send-IV allocation by stage rather than a broad ceiling. |
| NTLS-12 | MISSING | Fail preparation of the receive-key output after both send vectors are staged. Assert false, staging cleanup and preserved outputs. | Distinct third allocation stage. |
| NTLS-13 | MISSING | Fail preparation of the receive-IV output after all preceding preparations succeed. Verify caller outputs remain unchanged and a normal retry publishes all four outputs together. | Distinct late allocation stage. |
| NTLS-14 | MISSING | Fail the send-IV allocation during TLS context initialization after a successful exporter result. Verify false, unchanged IV sentinels, and no context setup. | This helper has separate output vector preparation. |
| NTLS-15 | MISSING | Fail the receive-IV allocation during TLS context initialization after successful send-IV staging. Verify staged cleanup and no context publication. | Later output preparation in the context helper. |
| NTLS-16 | MISSING | Fail ordinary send-provider setup while creating a context pair from a cooperative session. Verify both staged contexts are released and no partially prepared output pair is published. | Observe the setup failure without supplying unusual TLS data. |
| NTLS-17 | MISSING | Fail ordinary receive-provider setup after send setup succeeds. Require both staged contexts to be cleaned and the caller to be able to retry. | Separate late failure from a successfully prepared first context. |

## Contract holds

| ID | Status | Question held | Reason |
|---|---|---|---|
| NTLS-H03 | HOLD | Should the raw wrapper reject a null data buffer for positive length, and what status should it expose? | The wrapper currently validates SSL and `INT_MAX` length only, then delegates pointer handling to OpenSSL. No module contract specifies a Networking-level mapping for this argument; a test should follow a decided public contract rather than invent one. |

The API TLS ownership ledger already covers `api_tls_client` resources and move/destroy behavior, while ENC-AL / ENC-AP / ENC-AO cover the AEAD context owner's lifecycle and provider calls. No additional owner-lifecycle cases are counted in this Networking helper slice.

Keep the output pairs coherent on a false result. The currently sequential writes can leave a partly initialized pair; stage allocations and initialization before publication, and observe cleanup without recording TLS material.

**Count.** 17 missing cases, including eight late setup or ownership failure cases. One raw-wrapper null-buffer status policy remains held. Native Windows/OpenSSL execution is pending.
