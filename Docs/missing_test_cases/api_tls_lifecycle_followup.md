# API TLS Lifecycle Follow-up

[Networking web owner lifecycle draft registrations](networking_web_owner_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

[API TLS owner failures draft registrations](api_owner_failures_drafts.md) are awaiting compilation and execution. The original audit follows.

The newer [TLS owner audit](api_tls_owner_failures.md) gives the accepted split for API-03, the exact move failure stages, and the OpenSSL fixture repair. Use that audit and the central census for current dispositions and totals.

Docs-only source/body audit of historical API lifecycle rows `API-01`–`API-04`, plus the cross-module Networking row `NET-17`. No source/test code, count tables, or global rollups were changed; no build, test, socket, or network activity was performed.

## Evidence and contracts reviewed

- API declarations: `Modules/API/tls_client.hpp`; implementation: `Modules/API/api_tls_client.cpp`.
- Server declaration/implementation: `Modules/Networking/http_server.hpp`, `networking_http_server.cpp`; embedded socket constructor: `networking_socket_class.cpp`.
- Existing bodies: `Test/Test/test_encryption_aead.cpp::test_api_tls_client_reads_counted_responses_over_tls`, `Test/Test/test_api_tls_diagnostics.cpp::test_api_tls_client_populates_handshake_diagnostics`, and `Test/Test/test_networking_http_server_requests.cpp`.
- Whole `Libft/Test/Test` symbol/body search found no API TLS validation, uninitialized-request, duplicate-destroy, or initialized-destination move assertion. HTTP server request bodies initialize before starting the listener; none asserts duplicate initialization.
- `Libft/AGENTS.md` lifecycle rules: `initialize()` on state INITIALISED aborts; `destroy()` in UNINITIALISED/DESTROYED returns success; failed initialization leaves DESTROYED; lifecycle guarded methods abort before normal work. The exact source-state rules are authoritative when they conflict with an older ledger expectation.

## Per-case disposition

| Follow-up ID | Historical parent | Independent outcome / exact disposition | Evidence and fixture |
|---|---|---|---|
| API-01a | API-01 | Invalid port (`port == 0`) returns `FT_ERR_INVALID_ARGUMENT` before host initialization or transport setup. | `api_tls_client::initialize(host, port, timeout)` checks port before `_host.initialize()` and before `initialize()`/`connect_session()`. Proposed ordinary FT_TEST uses a fresh client and a nonempty host with port zero; it requires no DNS, socket, TLS, or network operation. |
| API-01b | API-01 | Negative timeout returns `FT_ERR_INVALID_ARGUMENT` before host initialization or transport setup. | Same source guard; use nonempty host and nonzero port with timeout below zero. This is a separate argument failure site from API-01a. |
| API-02a | API-02 | Calling `request()` before initialization aborts via the lifecycle helper; it does not return a `FT_ERR_NOT_INITIALISED` response. | `api_tls_client::request()` calls `abort_if_not_initialised()` before checking method/path or touching the mutex/socket. Proposed abort fixture calls `request(nullptr, nullptr)` on a default client, so the lifecycle guard is the first operation and no network work is possible. Keep the fixture as one isolated FT_TEST using the existing `test_expect_sigabrt_signal` pattern. |
| API-03a | API-03 | One dedicated FT_TEST verifies initialized-to-destroyed cleanup and repeated destroy success. | Build a resource-owning initialized test client from the same in-memory SSL/BIO fixture pattern used by `test_api_tls_client_reads_counted_responses_over_tls`; no network is needed. The existing response body asserts its one cleanup destroy, not a separate repeated-destroy behavior. |
| API-04a | API-04 | Move an initialized source over an initialized destination: success, destination receives source SSL/context/socket/host ownership, and source becomes DESTROYED/empty. | Existing TLS test has a harmless in-memory BIO-pair fixture and initialized-source moves, but its destinations begin uninitialized. Add one separate FT_TEST using test-build field exposure to set up two fully initialized client owners with unhandshaken `SSL_CTX`/`SSL` handles and initialized member objects; call `move()` and assert replacement/transfer/source state. `SSL_is_init_finished` is false, so destroy does not call `SSL_shutdown`; no connect/listen/send/receive is needed. This is a new independent destination-state outcome, not a strengthener of the existing uninitialized-destination case. |
| NET-17a | NET-17 | A second default `ft_http_server::initialize()` on the already initialized receiver aborts. | `networking_http_server.cpp::initialize()` checks INITIALISED and aborts before changing fields or accessing the socket. `ft_http_server` and its embedded `ft_socket` constructors only establish empty scalar/vector state; the first server initialize sets state and flags only. Proposed one-operation abort FT_TEST uses a persistent stack receiver created/initialized in the parent test body, invokes the second call through `test_expect_sigabrt_signal`, then destroys it after helper return. No `start()`, bind, listen, accepted socket, or HTTP request is involved. Keep this in a lifecycle-focused test file rather than mixing it into HTTP request scenarios. |

### API source/contract qualifications

The API-01 source has no separate initialization error-string or diagnostic-output API. `get_handshake_diagnostics()` is for TLS negotiation data and is unavailable when initialization rejects input; the direct `FT_ERR_INVALID_ARGUMENT` return is the only exposed error signal here. Treat the historical “diagnostics identify invalid argument” wording as the return-code assertion, not an additional output/log check. The argument checks return before network work, but they leave the fresh object UNINITIALISED. `AGENTS.md` says partial initialization failure ends DESTROYED. Assert the exact return and no transport setup, not the contradictory post-failure state; retain that state mismatch as a source/contract hold.

A test-build fixture can create two real owner objects and satisfy the object-level state/resource preconditions without a socket: both clients can own distinct valid `SSL_CTX`/`SSL` objects attached to independent in-memory BIO pairs, initialized host/diagnostic members, and an initialized `ft_socket_handle` with fd `-1`. The source implementation transfers `_ctx`, `_ssl`, `_socket`, `_host`, diagnostics, and mutex fields only after destination cleanup; this fixture can assert source DESTROYED/empty and destination receives source handles while replacing its prior SSL/context. It proves API-owner/SSL ownership replacement, but it does not exercise a live native socket descriptor. Keep the historical API-04 parent unresolved until the contract scope is confirmed to include the in-memory initialized transport case; if the intended contract specifically requires a connected native socket, this fixture is insufficient. The distinct failure-injection/rollback child (`API-04b`) remains unresolved because no stable seam and no matching body were confirmed; do not claim success coverage proves rollback.

### NET-17 Windows fixture safety

The abort helper uses process isolation on POSIX and same-process signal-handler/`sigsetjmp` recovery on Windows. The recommended Windows setup keeps the receiving `ft_http_server` in the caller's frame for the whole helper call, so its lifetime survives recovery. `initialize()` itself allocates no mutex or socket and makes no Winsock call; after the helper returns, the caller can explicitly destroy the now-initialized empty receiver. Keep this abort operation alone in its FT_TEST and do not run it concurrently.

## Parent replacements and lifecycle arithmetic

| Historical MISSING parent | Replacement/disposition | Grouped MISSING effect after assertions exist |
|---|---|---:|
| API-01 | API-01a + API-01b | +1 (one parent split into two registrations) |
| API-02 | API-02a | 0 |
| API-03 | API-03a (new dedicated registration) | 0 |
| API-04 | No accepted replacement in this sidecar; API-04a is a scoped candidate only | Parent remains open; API-04b failure rollback remains unaccepted |
| NET-17 | NET-17a | 0; this is already a historical secondary lifecycle row, not a new uncounted parent |

The source-supported, standalone API/NET registrations are API-01a/b, API-02a, API-03a, and NET-17a (five cases), replacing four historical parents (API-01/02/03 and NET-17) for a local lifecycle MISSING net of **+1** from splitting API-01. API-04 remains an unretired historical parent pending scope confirmation; API-04a is documented as a concrete no-network fixture candidate, not included in the accepted arithmetic. API-04b failure rollback remains a separate hold. Public `initialize(...)` success cannot use the in-memory BIO fixture: it always calls `connect_session()` and acquires a network socket. The BIO fixture only constructs a valid owner state for move/destroy method tests; it is not evidence that public initialization succeeds without a network path. No global count or rollup is changed.
