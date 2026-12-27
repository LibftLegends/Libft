# Application account and approval follow-up

[Application accounts and approvals draft registrations](application_accounts_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source and registered `FT_TEST` body inventory, 2026-12-08. Documentation only; no tests/builds run. Reviewed `Libft/AGENTS.md`, `Modules/Application/application_auth_service.hpp/.cpp`, `Modules/Application/application_settings.hpp/.cpp`, `Modules/Application/README.md`, `missing_test_cases/application_lifecycle.md`, and exact bodies in the `test_application_auth_service*.cpp` files.

Scope is the ordinary public account boundary and approval configuration: registration/removal, account-state outputs, and storage-to-settings consistency. Use a temporary database owned by the test and ordinary fixture usernames/passwords. Do not reproduce access to external accounts, malformed attack inputs, or path-validation behavior.

## Proposed missing tests

One independently asserted case per row. Existing approval/login tests cover the ordinary successful state transitions; these rows target uncovered public behavior or distinct failure/cleanup evidence.

| ID | Test and required evidence |
|---|---|
| APP-A-R01 | Initialize an empty service and set the CMA maximum to `97` bytes while registering a short fixture account. The user-key allocation is smaller, but `build_credential_record` requests its known 98-byte owned record; require `FT_ERR_NO_MEMORY`. Reset the allocator limit, require `user_exists` to report false, retry registration successfully, and authenticate with the fixture password. This checks public registration rollback/recovery beyond the helper-only record test. |
| APP-A-D01 | Register one fixture account and seed its five remaining audit keys directly in the service-owned store: `application/auth/audit/consecutive_failed_count/<user>`, `last_failed_ip/<user>`, `last_failed_timestamp/<user>`, `last_successful_ip/<user>`, and `last_successful_timestamp/<user>`. Seed one unrelated key with the same suffix. Call public `remove_user`; require all five audit keys and the user record absent, the unrelated key retained, and `user_exists` false. Existing bodies already assert removal of session, approval, requirement, login-signal, and cumulative-failure entries; keep this row to the unasserted audit keys and same-suffix isolation. |
| APP-A-U01 | On an initialized service, call `authenticate_user("", "fixture-password", authenticated)` with `authenticated` seeded true. Require `FT_ERR_INVALID_ARGUMENT` and `authenticated == FT_FALSE`, as the README specifies false output on failure. |
| APP-A-U02 | On an initialized service, seed `exists` true, cap CMA allocations below the user-key buffer size, and call `user_exists` for an ordinary fixture username. Require `FT_ERR_NO_MEMORY` and unchanged output. Restore allocation and confirm the account query succeeds normally. |
| APP-A-U03 | Register a fixture account, seed `enabled` true, then cap CMA below the per-user approval-key buffer size and call `is_login_approval_required_for_user`. Require `FT_ERR_NO_MEMORY` and unchanged output. Restore allocation and require the getter to return the unchanged false state. |
| APP-A-U04 | Register a fixture account, seed `approved` true, then cap CMA below the approval-key buffer size and call `is_login_approved`. Require `FT_ERR_NO_MEMORY` and unchanged output. Restore allocation and require the getter to return false. |
| APP-A-P01 | Enable global manual approval through the public setter, verify the getter reports true, call the store's `kv_flush()` and require success, then destroy the service and reinitialize it against the same test-owned database. Require the getter still reports true and a fixture account remains subject to the persisted override. This confirms the public persisted setting and settings mirror stay aligned across service restart. |
| APP-A-P02 | Set global manual approval false. Fail construction of the nested Storage operation after Application has built the setting key. Require FT_ERR_INVALID_OPERATION and preservation of both the cached false flag and the persisted value. |
| APP-A-P03 | Register a fixture account with no approval requirement. Fail construction of the nested Storage operation after the user lookup and Application approval-key setup succeed. Require FT_ERR_INVALID_OPERATION and unchanged approval requirement. |
| APP-A-P04 | Call `set_login_approval_required_for_user` for a benign, unregistered fixture name. Require `FT_ERR_NOT_FOUND`; verify the store contains no approval-requirement key for that name. |
| APP-A-R02 | Call register_user with a null username and an ordinary valid password. Assert invalid argument and no inserted account. |
| APP-A-R03 | Call register_user with an empty username and an ordinary valid password. Assert invalid argument and no inserted account. |
| APP-A-R04 | Call register_user for an absent fixture name with a null password. Assert invalid argument and no inserted account. Existing null-password coverage targets an already-registered name. |
| APP-A-R05 | Call register_user for an absent fixture name with an empty password. Assert invalid argument and no inserted account. |
| APP-A-R06 | Fail insertion after successful construction of a fixture credential. Observe that the store's insertion stage was reached, confirm no account was published and retry. |
| APP-A-U05 | Fail the account-state lookup through a scoped store fault. Assert operational failure is distinct from an absent user and that a valid caller output is unchanged. |
| APP-A-P05 | Approve a benign account name absent from the fixture. Assert not found and no approval record. |
| APP-A-P06 | Fail approval-key allocation after the fixture user lookup succeeds. Assert no memory and unchanged approval before retry. |
| APP-A-P07 | Fail storage lock acquisition while revoking an existing approval. Assert operation failure and approval remains after the fault is cleared, then retry. |
| APP-A-P08 | Fail deletion while disabling an existing per-user requirement. Observe that both the user lookup and Application key setup succeeded. Assert the requirement survives before successful retry. |
| APP-A-P09 | Report a post-commit notification failure after updating the global approval flag in the private store. Assert the public cached value and persisted value are coherent at return. Current code returns before refreshing the cache. |

For APP-A-P02/P03, select the exact nested key-copy allocation after the Application key is built. The one-element operation vector itself can use inline storage, so a ceiling based on the element size would not prove allocation failure in that vector.

## Existing-body reconciliation and corrections

No existing test-body assertion contradicts the README or needs removal/replacement. Current bodies already establish:

- `test_application_auth_service_register_and_authenticate`: two successful registrations, duplicate registration, true/false `user_exists`, authentication success/failure, both global and per-user approval toggles, and the denial/approval transitions.
- `test_application_auth_service_registration_keeps_the_first_credential`: competing benign registrations retain one winner; the winner authenticates, the loser does not. Its duplicate attempt with a null password is deliberately made after the account exists and therefore checks `FT_ERR_ALREADY_EXISTS` precedence.
- `test_application_auth_service_approval_flags_reset_on_remove`: removal clears approval and per-user requirement; re-registering the same fixture returns both states false.
- `test_application_auth_service_uses_validated_path_and_preserves_self_move`: repeated removal, borrowed-key removal, same-suffix unrelated-key preservation, long-name removal allocation failure preserving account existence, and successful retry.
- `test_application_auth_service_remove_user_retains_replication_order`: public removal emits the expected ordered user/session/approval delete notifications.
- `test_application_auth_service_password_login_checks_approval_once` and `test_application_auth_service_global_override_enforces_approval`: failure outputs, authenticated/denied outputs, and ordinary approval enforcement.

`application_lifecycle.md` already records the settings/auth lifecycle gaps, empty-root/path cases, and overlap with Storage. This file adds no lifecycle, path, backend-open, or generic Storage rows. It does not duplicate existing removal failures: APP-A-R01 is the public registration transaction after its record allocation fails; APP-A-D01 only asserts the five audit keys not observed absent in the existing removal bodies.

## Counts

- New missing cases: **21 ordinary cases**.
- Existing-body corrections: **0**.
- Existing cases retired: **0**.
- Use private fixture storage and scoped selectors for the late allocation, lookup, lock and listener cases.
