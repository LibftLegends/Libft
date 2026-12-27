# Application auth service resource and output cases

[Application service resource boundaries draft registrations](application_service_resources_drafts.md) are awaiting compilation and execution. The original audit follows.

These are public service tests of its own lifecycle and cleanup. The individual Storage backend and settings field failures remain tracked in their owning checklists. Start each failure fixture with private Windows paths and a fixture-owned service or settings object. Observe the targeted operation and the previous successful stages, and verify cleanup before the object leaves scope.

| ID | Status | Test case |
|---|---|---|
| APP-AR01 | MISSING | Fail the input settings root-path copy at the start of service initialization. Assert no memory, destroyed service and no child owner or path published. Retry with the same settings. |
| APP-AR02 | MISSING | Fail the input settings relative-path copy after the root copy succeeds. Assert released staging and destroyed service before retry. |
| APP-AR03 | MISSING | Fail the input settings key copy after both paths are copied. Verify the input settings remain intact and the service is destroyed and reusable. |
| APP-AR04 | MISSING | Fail the input settings algorithm-name copy after prior copies succeed. Assert cleanup of all staged fields, destroyed service and successful retry. |
| APP-AR05 | MISSING | Fail store initialization on a private absent database file after service path staging succeeds. Assert propagated I/O, release of the service's path and nested owners, and retry after creating the fixture file. This tests Application's ownership around the already inventoried Storage error. |
| APP-AR06 | MISSING | Fail store initialization on a private syntactically invalid settings file with no meaningful records. Observe file parsing failure and verify the service's distinct nested cleanup and reuse. |
| APP-AR07 | MISSING | Fail the service's owned settings copy after the store has initialized. Observe store teardown and reset of both settings and path; ensure the service can retry from the unchanged settings argument. |
| APP-AR08 | MISSING | Fail loading persisted approval configuration after both nested owners have initialized. Use a fixture with an unsupported configured value. Verify `FT_ERR_CONFIGURATION`, cleanup and retry with valid configuration. |
| APP-AR09 | MISSING | Fail staged settings copy during service copy initialization. Assert continued source usability, a destroyed destination and successful retry. |
| APP-AR10 | MISSING | Fail staging the database path during service copy after the settings copy. Assert release of copied settings and a destroyed destination, then retry with the intact source. |
| APP-AR11 | MISSING | Fail a nested store copy after the new service has copied settings and path. Verify all failed destination owners are cleaned up and the live source retains its unsaved data. |
| APP-AR12 | MISSING | Fail the nested copy in a thread-safe source move after the copy-first branch is selected. Assert no transfer, a destroyed destination and usable unchanged source. |
| APP-AR13 | MISSING | Successfully move a service whose nested store has thread safety enabled. Observe the copy-first branch, old destination release, source destruction, and preservation of live data and settings. |
| APP-AR14 | MISSING | Fail nested store cleanup once while destroying a live service. Verify safe nested cleanup, first error propagation and release of the outer path and settings, then reinitialize the same service. Use the existing recoverable Storage cleanup fixture once its shutdown fix is implemented. |
| APP-AR15 | MISSING | Pass an uninitialized vector to `get_logged_in_usernames` on a live service. Require the documented lifecycle abort before collecting entries. |
| APP-AR16 | MISSING | Pass an explicitly destroyed vector to `get_logged_in_usernames` on a live service. Require the documented lifecycle abort before collecting entries. |
| APP-AR17 | MISSING | Successfully perform fixture password login into a destroyed token-output string. Verify the output is initialized with the issued token and authentication succeeds. |
| APP-AR18 | MISSING | Successfully complete fixture signal login into a destroyed token-output string. Verify output initialization and a live session. |
| APP-AR19 | MISSING | Read the last failed-login address into a destroyed output string. Verify the getter's intentional output initialization and exact fixture value. |
| APP-AR20 | MISSING | Read the last successful-login address into a destroyed output string. Verify the getter's intentional output initialization and exact fixture value. |
| APP-AR21 | MISSING | Read the active session address into a destroyed output string. Verify the getter's intentional output initialization and exact fixture value. |
| APP-AR22 | STRENGTHEN | In `test_application_auth_service_uses_validated_path_and_preserves_self_move`, identify the exact rejected nested allocation in its failed move and assert destroyed destination state before the successful retry. The current boolean state check accepts either uninitialized or destroyed. |

Use the [native lifecycle child fixture](errno_diagnostic_cases.md) for termination checks. The login token and address getters intentionally initialize outputs, which existing service tests use with fresh strings. The username-list getter has a distinct already-initialized output requirement. [Public API](../../Modules/Application/README.md), [implementation](../../Modules/Application/application_auth_service.cpp), [existing ownership tests](../../Test/Test/test_application_auth_service_ownership.cpp)

**Count.** 21 additional lifecycle or ownership cases and one existing-body correction. Native execution is pending.
