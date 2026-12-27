# TLS client initialization, cleanup, and move cases

[API TLS owner failures draft registrations](api_owner_failures_drafts.md) are awaiting compilation and execution. The original audit follows.

These specifications cover the OpenSSL-enabled `api_tls_client` in [tls_client.hpp](../../Modules/API/tls_client.hpp) and [api_tls_client.cpp](../../Modules/API/api_tls_client.cpp). The existing [in-memory TLS test](../../Test/Test/test_encryption_aead.cpp:365) initializes the client members directly, moves twice into default receivers, and destroys the resulting client. It has no assertions for an initialized destination, repeated destroy in either nonactive state, or these injected failure sites.

## Fixture

Use the existing test-only member access and the in-memory ownership pattern. For a live TLS owner, allocate its own unhandshaken `SSL_CTX` and `SSL`, initialize the host string, empty socket handle, and handshake diagnostics members, then publish the initialized lifecycle state. The empty socket handle starts at descriptor `-1`. The SSL object owns its BIO if one is attached. Cleanup on a setup failure must release partially initialized owners. Use the declared OpenSSL condition for tests that require these types.

Allocate fixture objects with failure injection off. Restore test overrides before assertions or cleanup and keep the original SSL pointers alive for any identity comparisons. The fixtures need no resolver lookup, socket connection, or handshake. They do not prove transfer of a live connection descriptor, which remains open under API-04.

## Individual registrations

| ID | Operation and result |
|---|---|
| API-01a | On a fresh client, pass a nonempty host, port zero, and valid timeout to configured initialize. Verify `FT_ERR_INVALID_ARGUMENT` with `_host` still uninitialized and SSL/context/socket ownership absent. This guard precedes transport setup. |
| API-01b | On a fresh client, pass a nonempty host, valid nonzero port, and negative timeout. Verify the same exact error and absence of transport setup for the timeout branch. |
| API-03a | On a default client, call `destroy()` twice. Both calls succeed, state remains U and `_ssl`, `_ctx`, `_mutex`, and `_async_workers` remain null. Assert via test-visible state. |
| API-03b | Destroy an initialized unhandshaken owner successfully. Test the second `destroy()` call separately from the U case: it succeeds, state remains D, ownership fields stay null and the member socket remains empty. `is_valid()` itself requires state I. |
| API-04a | Move one initialized in-memory TLS owner into another initialized owner with distinct host and TLS objects. Confirm the destination has the source SSL/context and host, the source is D with ownership cleared, and both can be safely cleaned up. This covers the initialized-destination replacement of TLS and client-owned state. |
| API-TLS-F01 | With the source client mutex enabled and the destination mutex absent, inject a lock failure. `move` stops at the source's `stop_async_workers` lock, before destination destruction. After restoring the override, assert the exact error, both owners' states and original handles, and source shutdown flag unchanged. |
| API-TLS-F02 | With the source client mutex absent and the destination client mutex enabled, inject a lock failure. Empty source worker teardown finishes and sets its shutdown flag. The destination's destroy fails at its own worker lock. Assert exact error, both owners still initialized with original handles, and source shutdown flag restored to its entry value. |
| API-TLS-F03 | Enable thread safety only on the source's certificate diagnostics vector. Keep both client mutexes absent and the destination diagnostics unguarded. Inject a recursive lock failure. Source worker shutdown and destination destroy succeed. The vector lock then fails inside `replace_from`, before it can relocate elements. Assert the exact error, destination D with its SSL/context cleared, source I with its original SSL/context and diagnostic markers intact, and source shutdown flag restored. |
| API-TLS-F04 | From an initialized owner with no client mutex, cap CMA immediately below `sizeof(pt_recursive_mutex)` for `enable_thread_safety`. Assert `FT_ERR_NO_MEMORY`, the exact outer allocation record, and null `_mutex`. Restore the cap, enable successfully, and verify safe cleanup. |
| API-TLS-F05 | From the same initial state in a separate case, allow the wrapper allocation and set `pt_recursive_mutex_fail_native_allocation_for_test`. Assert the one-shot flag was consumed, the result is `FT_ERR_NO_MEMORY`, and `_mutex` remains null. Use the CMA test controller to prove the wrapper was freed before controller cleanup. With the hook off, retry, verify success, and clean up before ending the controller. |

API-TLS-F01–03 use `pt_recursive_mutex_lock_override_error_code`. The [null-lock helper](../../Modules/PThread/pthread_internal.hpp) returns success when the mutex pointer is null. The [vector replacement implementation](../../Modules/Template/vector.hpp) locks before transferring elements. These two source facts isolate the selected lock site in each case even though the same override is shared. Each case also checks ownership and flags so an earlier failure cannot satisfy the late-failure assertion by returning the same error.

API-01a/b and API-03a/b replace two historical lifecycle entries. API-04 remains open for its live transport scope. The move failure cases record actual reached stages, including the late failure that preserves the source after emptying the destination. The historical transactionality wording must be reconciled with this behavior before any stronger all-or-nothing guarantee is asserted. For API-01a/b, the argument guard returns before initialization starts, so these checks do not assert a failed resource-initialization post-state.

## Existing OpenSSL test repair

The OpenSSL-enabled branch of [test_api_tls_diagnostics.cpp](../../Test/Test/test_api_tls_diagnostics.cpp:518) constructs `api_tls_client` with three arguments. The current public header declares only the default constructor and the separate configured `initialize` overload. The guarded branch therefore contains a compile-time mismatch. Repair the existing registration by using a default receiver and checking configured initialization before calling `is_valid`; preserve the server and borrowed fixture cleanup on the failure path. This is one existing test repair. No build was run to reproduce the mismatch.
