# Application session and login failure cases

[Application login and signal transactions draft registrations](application_transactions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Application session and audit queries draft registrations](application_queries_drafts.md) are awaiting compilation and execution. The original audit follows.

Use a private native Windows fixture, a known valid local account and an instrumented store or scoped I/O hook. Each row is one test. Seed output strings and existing storage separately, arm faults after setup, and observe the named failure before checking which data was published. Use fixture-only signals and tokens. Test logs should contain statuses and counts without credentials or token contents.

## Session creation

| ID | Status | Test case |
|---|---|---|
| APP-TX01 | MISSING | Fail the entropy provider during session-token generation after valid password and approval checks. Assert propagated provider failure, false authentication, unchanged output and no session or new success audit. |
| APP-TX02 | MISSING | Fail allocation of the session-token text after the entropy provider succeeds. Observe the encoding allocation separately from prior key and credential work. Assert no memory and preservation of token output, session and audit. |
| APP-TX03 | MISSING | Fail the session timestamp read before building any session record. Observe that entropy and token staging succeeded. Assert I/O and no store mutation. The existing session test targets the later TTL conversion. |
| APP-TX04 | MISSING | Fail the session key construction after generating a token and reading the clock. Observe the selected allocation and verify no session value or audit was published. |
| APP-TX05 | MISSING | Fail session record allocation after successful token generation, timestamp and key construction. Assert no memory, staged-token cleanup and unchanged prior state. |
| APP-TX06 | MISSING | Fail a later success-audit key allocation after preparing a complete session record. Assert no session or audit writes and release of the staged buffers. |
| APP-TX07 | MISSING | Fail copying a success-audit value into its operation record after its key is staged. Assert cleanup of all previously staged operations and unchanged caller output and store. |
| APP-TX08 | MISSING | Fail transaction staging inside Storage after Application has submitted a complete session-and-audit batch. Use a scoped Storage selector and verify that the existing session and all previous audit values survive with no notification. |
| APP-TX09 | MISSING | Return a notification error from a passive fixture listener after the store has accepted the session batch. Verify the public failure leaves no new active session and the caller token unchanged, and assert a successful retry. Snapshot the success audit as part of this fixture and define restoration of prior audit values alongside the post-commit error policy. |
| APP-TX10 | MISSING | Fail the session-creation clock while finishing login with a fixture-issued signal. Require false authentication, unchanged token output and no session or new success audit. Verify that the prior single-use signal has been consumed under the current API. Keep the fixture local. |
| APP-TX11 | STRENGTHEN | Split the failure and success scenarios in `test_application_auth_service_creates_session_and_audit_in_one_transaction`. For the TTL failure, observe the exact TTL clock call and assert all prior audit values as well as the session. For success, assert every operation's value and the single shared timestamp. |

## Signal issuance and consumption

| ID | Status | Test case |
|---|---|---|
| APP-TX12 | MISSING | Fail entropy during issuance for a valid local account. Verify the provider error, no descriptor write and no replacement of the prior issued record. |
| APP-TX13 | MISSING | Fail token text allocation after issuance entropy succeeds. Observe the selected allocation, assert no memory and verify no storage or output change. |
| APP-TX14 | MISSING | Fail store staging for the new issuance record after successful generation and hashing. Assert the prior issuance record survives and no descriptor write occurs. |
| APP-TX15 | MISSING | Fail the fixture output write after the issuance record was committed. Verify the matching issued record is removed and a later successful issuance remains usable. In this case the fixture makes no concurrent record change. |
| APP-TX16 | MISSING | Fail allocation of the large signal output buffer after the record was stored. Observe the heap message allocation, no write, and removal of the matching staged record. The existing large-buffer helper body covers success only. |
| APP-TX17 | MISSING | Cancel the issuance write after the fixture has accepted a positive prefix. Assert the write helper returns I/O, frees staged message storage and the service removes the matching issued record. |
| APP-TX18 | MISSING | Fail issuance's post-commit notification with a passive listener. Assert the public request reports failure, the output descriptor receives nothing, and the undelivered issuance record is cleaned up. |
| APP-TX19 | MISSING | Fail allocation of the operation notification record during normal signal consumption with a passive listener. Use a benign matching fixture signal and observe the allocation after comparison and before commit. Assert false authentication and preserved issued record, then retry successfully. |

## Audit and session status queries

| ID | Status | Test case |
|---|---|---|
| APP-TX20 | MISSING | Fail the failed-login timestamp read for a normal denied fixture login. Assert the public storage/audit error mapping, false authentication and unchanged counters, address and timestamp. |
| APP-TX21 | MISSING | Fail staging of the last failed-login address value after both counter operations have been staged. Assert no stores publish any staged failure-audit values. |
| APP-TX22 | MISSING | Fail the temporary session record copy when querying the public session address. Assert unchanged output address and release of temporary storage. |
| APP-TX23 | MISSING | Fail the temporary session record copy when querying the public timestamp. Assert the numeric sentinel is unchanged before successful retry. |
| APP-TX24 | MISSING | Fail copying the prior failed-login address into the caller's initialized string. Observe the copy allocation and verify the prior caller value survives. The current helper destroys the destination before attempting the copy. |
| APP-TX25 | MISSING | Fail copying the prior successful-login address into the caller's initialized string. Verify no partial output publication and a successful retry through that separate getter. |
| APP-TX26 | MISSING | End an absent session on an initialized service. Assert success, no deletion notification and unrelated records unchanged. |
| APP-TX27 | MISSING | Fail a store lock during session deletion. Assert the exact public failure behavior, retained active session and successful retry. |
| APP-TX28 | MISSING | Fail a store lookup while checking session status. Assert an operational error can be distinguished from absence and a seeded output remains unchanged. The current pointer-only lookup can conflate those results. |
| APP-TX29 | MISSING | Query total failures for a user with no audit records. Assert a successful zero result replacing a seeded nonzero value. |
| APP-TX30 | MISSING | Query consecutive failures for a user with no audit records. Assert a successful zero result through the separate getter. |
| APP-TX31 | MISSING | Query the failed-login address for an account with no failure audit. Assert `FT_ERR_NOT_FOUND` and no write to caller-owned storage. |
| APP-TX32 | MISSING | Query the successful-login address for an account with no success audit. Assert `FT_ERR_NOT_FOUND` and no write to caller-owned storage. |
| APP-TX33 | MISSING | Query the failed-login timestamp for an account with no failure audit. Assert `FT_ERR_NOT_FOUND` and preserve the seeded timestamp. |
| APP-TX34 | MISSING | Query the successful-login timestamp for an account with no success audit. Assert `FT_ERR_NOT_FOUND` and preserve the seeded timestamp. |
| APP-TX35 | MISSING | Read a stored audit timestamp that is outside the signed range. Assert a configuration or range error rather than accepting a saturated value. Verify the prior caller value remains unchanged. |
| APP-TX36 | MISSING | Fail the session-list lookup during result collection before staging completes. Assert the caller's prior usernames and order survive the error. The existing allocation failure body reaches storage growth rather than the lookup failure. |
| APP-TX37 | STRENGTHEN | In `test_application_auth_service_failed_login_counters_commit_together`, observe successful setup of both counters, assert all four audit fields immediately after each rejected call, and split independent rejection and concurrent success scenarios. |
| APP-TX38 | STRENGTHEN | In `test_application_auth_service_session_timeout_expires_and_list_updates`, seed and check each requested output after expiration and observe the exact fake-clock boundary. Keep the two users' expiration assertions independent. |

Existing bodies exercise same-transaction success, TTL failure, survival of a later fixture replacement during cleanup, concurrent single consumption, and normal expiry. Keep ordinary record-copy failures distinct from backend errors and post-commit listener errors. Storage backend and native entropy internals remain with their owning modules. [Application implementation](../../Modules/Application/application_auth_service.cpp), [session transaction test](../../Test/Test/test_application_auth_service_session_transaction.cpp), [ownership tests](../../Test/Test/test_application_auth_service_ownership.cpp), [failure audit tests](../../Test/Test/test_application_auth_service_failed_login_counters.cpp)

For Application-level entropy failures, use a test-build selector at the fixture call boundary that reports an error without changing the production provider. Observe a raw scratch wipe before buffer lifetime ends for APP-TX01/TX02 and APP-TX12/TX13. The session and signal generators currently do not explicitly wipe these arrays on return. Keep the fixture observer limited to wipe events and buffer sizes.

**Count.** 35 additional ordinary cases and three existing-body corrections. Native execution is pending.
