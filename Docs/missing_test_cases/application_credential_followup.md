# Application Credential and Entropy Follow-up

[Application scratch cleanup draft registrations](application_scratch_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: private credential record construction, entropy-backed token scratch cleanup, and borrowed credential lifetime. This source-only inventory reviewed `Libft/AGENTS.md`, `Modules/Application/application_auth_service.hpp/.cpp`, `Modules/Application/README.md`, registered Application auth tests, `Docs/missing_test_cases/application_session_followup.md`, and `Docs/missing_test_cases/application_lifecycle.md`. It excludes public account registration/removal behavior, transaction rows APP-TX01–TX38, and lifecycle rows. No implementation or test files were changed.

## Existing-body evidence

`test_application_auth_service_credential_record_uses_one_exact_allocation` already covers a 98-byte record allocation success and a later record-allocation failure while preserving a prior output. It does not observe entropy failure or sensitive scratch wiping. `test_application_auth_service_signal_hash_uses_caller_storage` checks the known SHA-256 result, no-allocation behavior, and undersized-output preservation, but not the digest wipe. These bodies are counted as covered behavior below and are not proposed again as new cases.

`build_credential_record` obtains a 16-byte salt, allocates the record, derives a 32-byte digest, and transfers the record into the output. The salt and digest stack arrays are not explicitly wiped on success or error. `generate_login_session_token` and `generate_login_signal_one_time_password` likewise return immediately after hex encoding or entropy failure without wiping their 16-byte raw random buffers. These token-generation paths overlap APP-TX01/02/12/13; the rows below are limited to the currently missing cleanup postconditions on ordinary success and encode-allocation failure.

`verify_user_password` reads the credential through `kv_get` into a local borrowed pointer, consumes it synchronously for delimiter parsing and digest computation, and neither returns the pointer nor mutates the store during that use. The public `authenticate_user` returns only status plus an authentication flag. No public borrowed credential value escapes in the inspected declarations, so no standalone borrowed-lifetime test is missing in this scope.

## Missing and tracked rows

Tests should use a scoped Application test-build entropy selector that reports the chosen provider result at the Application fixture boundary, without changing the production provider, and a wipe observer that records only buffer sizes / wipe events (never bytes or credential values).

| ID | Status | Exact future `FT_TEST` spec | Evidence / fixture |
|---|---|---|---|
| APP-CRED01 | MISSING | `FT_TEST(test_application_credential_record_entropy_failure_preserves_output)`: seed a prior record output, select an ordinary entropy-provider I/O error, call `build_credential_record` with a finite nonempty password, and assert the exact error and byte-for-byte unchanged prior output. | Entropy failure occurs before record allocation. The selector is scoped to the Application call boundary and must be cleared after the call. |
| APP-CRED02 | TRACKED (APP-CRED-C02) | `FT_TEST(test_application_credential_record_wipes_salt_and_digest_on_success)`: build one record with the normal provider and assert success, the existing 97-character record shape, and wipe-observer events for the 16-byte salt and 32-byte digest before helper return. | Current exact-allocation body covers record shape but has no scratch observer; observer must not retain or print bytes. |
| APP-CRED03 | TRACKED (APP-CRED-C02) | `FT_TEST(test_application_credential_record_wipes_salt_when_record_allocation_fails)`: seed a prior record, allow entropy generation, deny the exact 98-byte record allocation, and assert no-memory, unchanged output, and a 16-byte salt wipe event before return. | This isolates cleanup after successful entropy and before any credential record is published; the existing failure body checks output preservation only. |
| APP-CRED04 | MISSING | `FT_TEST(test_application_session_token_scratch_is_wiped_after_encoding)`: call the private session-token generator with the normal provider, assert success and a 32-character encoded output, and observe a 16-byte wipe before return. | Complements APP-TX02's token-text allocation failure outcome with successful-path raw-scratch cleanup. Do not retain or log the generated token. |
| APP-CRED05 | TRACKED (APP-TX02) | `FT_TEST(test_application_session_token_scratch_is_wiped_when_encoding_allocation_fails)`: seed token output, allow entropy generation, deny the 33-byte encoded-text allocation, and assert no-memory, unchanged output, and a 16-byte wipe before return. | The private helper reaches the ordinary encoding allocation after entropy; this is the cleanup postcondition for the APP-TX02 failure path. |
| APP-CRED06 | MISSING | `FT_TEST(test_application_signal_token_scratch_is_wiped_after_encoding)`: call the private one-time-password generator with the normal provider, assert success and a 32-character encoded output, and observe a 16-byte wipe before return. | Complements APP-TX13's issuance failure outcome with successful-path raw-scratch cleanup. Do not retain or log the generated value. |
| APP-CRED07 | TRACKED (APP-TX13) | `FT_TEST(test_application_signal_token_scratch_is_wiped_when_encoding_allocation_fails)`: seed token output, allow entropy generation, deny the 33-byte encoded-text allocation, and assert no-memory, unchanged output, and a 16-byte wipe before return. | The private helper reaches the ordinary encoding allocation after entropy; this is the cleanup postcondition for the APP-TX13 failure path. |

## Existing-body correction

| ID | Status | Exact correction | Evidence |
|---|---|---|---|
| APP-CRED-C01 | STRENGTHEN | Extend `test_application_auth_service_signal_hash_uses_caller_storage` to observe a 32-byte digest wipe after successful encoding and after the undersized-output error; assert the output sentinel remains unchanged on the error. | The helper already calls `encryption_secure_wipe` after either encoding result, but the current body does not make that cleanup observable. |

| APP-CRED-C02 | STRENGTHEN | Extend `test_application_auth_service_credential_record_uses_one_exact_allocation` with the two scratch observations in APP-CRED02/03. | Keep one correction for the existing registration and observe the named stages before buffers leave scope. |

**Count.** Three additional cases and two distinct existing-body corrections. Four cleanup references are included with the existing scenario or public allocation cases. No public borrowed credential value escapes. The internal borrowed-pointer lifetime across simultaneous store mutation remains a synchronization contract question.
