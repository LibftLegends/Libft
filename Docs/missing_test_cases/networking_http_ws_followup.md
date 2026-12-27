# Networking HTTP/1 and WebSocket follow-up

[Networking web recovery draft registrations](networking_web_recovery_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking web owner lifecycle draft registrations](networking_web_owner_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source-to-test inventory, 2026-12-08. Documentation only; no tests/builds run. Reviewed `Libft/AGENTS.md`, the WebSocket client/server and HTTP/1 client/server declarations/implementations, registered Networking/API `FT_TEST` bodies, and [`networking_http2.md`](networking_http2.md), [`networking_socket_transport.md`](networking_socket_transport.md), [`api_lifecycle.md`](api_lifecycle.md), [`api_tls_lifecycle_followup.md`](api_tls_lifecycle_followup.md), [`api_tls_owner_failures.md`](api_tls_owner_failures.md), and [`compat_socket_adapters.md`](compat_socket_adapters.md).

This slice concerns service owners and public HTTP client wrappers. It does not duplicate native socket adapter send/timeout tests from Compatibility, HTTP/2 cases, API TLS client lifecycle/failures, malformed protocol-input cases, or hostile wire fixtures. Use ordinary fixture-owned loopback endpoints; for failure rows, use orderly peer close or the existing `NETWORKING_TEST_HTTP_SERVER_SEND` test hook.

## Proposed missing tests

Every row is one independently asserted behavior. WebSocket receiver lifecycle cases use public method calls and the actual resulting state/resource fields through test-build visibility; no state is manually forged.

| ID | Owner | Test and required evidence |
|---|---|---|
| NW-WS-C01 | `ft_websocket_client` | Call default `initialize()` twice on one receiver; require the second call to lifecycle-abort. The source has the standard initialized-state abort and no matching body was found. |
| NW-WS-C02 | `ft_websocket_client` | Call `destroy()` on a fresh receiver; require `FT_ERR_SUCCESS` and state remains uninitialized. |
| NW-WS-C03 | `ft_websocket_client` | Initialize then destroy; require success, destroyed parent state, and cleared/closed child socket. |
| NW-WS-C04 | `ft_websocket_client` | After C03, call `destroy()` again; require success and stable cleared socket state. |
| NW-WS-C05 | `ft_websocket_client` | Initialize, destroy, and initialize the same receiver again; require success and an initialized but disconnected client that reports `FT_ERR_INVALID_OPERATION` from a normal `send_text` call. |
| NW-WS-C06 | `ft_websocket_client` | On a freshly initialized but disconnected client, call `send_text` with an initialized short message; require `FT_ERR_INVALID_OPERATION` without creating a socket. |
| NW-WS-C07 | `ft_websocket_client` | On a freshly initialized but disconnected client, call `receive_text` with an initialized output containing a sentinel. Require `FT_ERR_INVALID_OPERATION` and the documented-by-source clear-before-read result (empty output). |
| NW-WS-C08 | `ft_websocket_client` | Connect to a fixture-owned loopback peer that accepts then orderly closes without sending a handshake response. Require `FT_ERR_INVALID_OPERATION`, closed child socket, and successful subsequent `destroy()`; this covers owner cleanup after an ordinary peer disconnect. |
| NW-WS-S01 | `ft_websocket_server` | Call default `initialize()` twice; require lifecycle abort. |
| NW-WS-S02 | `ft_websocket_server` | Call `destroy()` on a fresh server; require success and uninitialized state. |
| NW-WS-S03 | `ft_websocket_server` | Initialize and destroy without starting; require success, destroyed state, null server-socket owner, and cleared connection-state map. |
| NW-WS-S04 | `ft_websocket_server` | After S03, call `destroy()` again; require success and stable cleared state. |
| NW-WS-S05 | `ft_websocket_server` | Initialize, destroy, initialize again, start on loopback with port zero, and get the assigned port; require clean reuse and successful final destroy. |
| NW-WS-S06 | `ft_websocket_server` | After initialize but before `start`, call `run_once` with initialized output storage; require `FT_ERR_INVALID_OPERATION` and no client descriptor publication. |
| NW-WS-S07 | `ft_websocket_server` | Start a loopback listener in nonblocking mode with no pending client, call `run_once`, and require the implementation's ordinary no-pending-client result `FT_ERR_INVALID_OPERATION` (the current WebSocket server has no special would-block success path). |
| NW-WS-S08 | `ft_websocket_server` | Start a fixture-owned listener, connect a local peer and close it before sending handshake bytes, then call `run_once`. Require `FT_ERR_INVALID_OPERATION`, no leaked accepted-client state, and successful later normal handshake/message exchange on the same listener. |
| NW-HTTP-S01 | `ft_http_server` | Call `destroy()` on a fresh server; require success and uninitialized state. |
| NW-HTTP-S02 | `ft_http_server` | Initialize/start a local listener, destroy, and require success, destroyed parent state, and closed embedded socket. |
| NW-HTTP-S03 | `ft_http_server` | After S02, call `destroy()` again; require success and stable destroyed state. |
| NW-HTTP-S04 | `ft_http_server` | Initialize/start/destroy/reinitialize the same server and bind a new ephemeral loopback port; require successful reuse and cleanup. |
| NW-HTTP-S05 | `ft_http_server` | Initialize without `start`, call `run_once`, and require `FT_ERR_INVALID_OPERATION` from the empty embedded listener. |
| NW-HTTP-S06 | `ft_http_server` | Start a nonblocking loopback listener with no client queued; require `run_once()` returns `FT_ERR_SUCCESS` for the native would-block condition. |
| NW-HTTP-S07 | `ft_http_server` | Extend the existing injected send-failure scenario into a recovery test: the first `run_once()` returns `FT_ERR_INVALID_OPERATION` with one send-hook attempt; after resetting the hook, a second fixture-owned request is served successfully by the same listener. Also assert `_run_once_active` is cleared after the failed call. |
| NW-HTTP-C01 | TRACKED | The registered `test_http_client_streaming_chunks` already verifies the local HTTP/1 streaming success path in the OpenSSL-enabled configuration. Strengthen that case by counting the exact finished notification. |
| NW-HTTP-C02 | HTTP/1 client (`http_get_body`) | Use a local `ft_http_server` and require `FT_ERR_SUCCESS` with output equal to the body only, excluding response headers. This checks the documented 2xx document behavior through the actual client transport. |
| NW-HTTP-C03 | HTTP/1 client (`http_post`) | Send a short fixture-owned request body to a local server; require success and assert the resulting response string contains the expected HTTP/1 response headers and echoed body. Existing tests cover raw-socket POST, not this public client wrapper. |
| NW-HTTP-C04 | HTTP/1 client (`http_post_body`) | Send a short binary body with explicit length to a cooperative local peer; require success and assert the peer received the exact POST path, content length, and bytes. The public wrapper intentionally discards response content. |
| NW-HTTP-C05 | HTTP/1 client (`http_get_body`) | Have a local fixture accept the complete request and orderly close without a response. Require `FT_ERR_INVALID_OPERATION`, empty output, and no idle pooled connection afterward. This is a deterministic local I/O failure, distinct from Parser's already tracked partial-response behavior. |

`ft_http_server::initialize()` duplicate initialization is already recorded as `NET-17` in [`api_lifecycle.md`](api_lifecycle.md) and `NET-17a` in [`api_tls_lifecycle_followup.md`](api_tls_lifecycle_followup.md); it is deliberately not counted again. `test_networking_http_server_send_failure_sets_error` already asserts the one-shot send hook is reached once and the call returns `FT_ERR_INVALID_OPERATION`; NW-HTTP-S07 adds only post-error owner recovery.

## Existing-body assertion corrections

| Existing body | Correction |
|---|---|
| `test_networking_http_client_reuses_keep_alive_connection` | The body asserts first/second `http_get` success and pool reuse, but never checks either response. Add one assertion that each returned value contains the expected 200 headers and `GET` body. Keep it as a strengthening of this existing local success body, not another missing test row. |
| `test_http_client_streaming_chunks` | Replace the boolean completion flag with a count and require exactly one completion after the cooperative response. |

The two bodies `test_networking_websocket_client_thread_safe_error_queries` and `test_websocket_server_thread_safe_error_queries` exercise local WebSocket request/echo behavior, but neither calls `enable_thread_safety()`, checks `is_thread_safe()`, or performs an error query. They count as ordinary local WebSocket I/O evidence only.

## Transfer contract evidence

The authoritative move contract in `Libft/AGENTS.md` requires initialized move sources to transfer resource ownership and self-move to be a no-op. Source currently conflicts with that contract for live listener/socket owners:

| Owner/path | Source behavior | Required disposition |
|---|---|---|
| `ft_websocket_client::initialize(ft_websocket_client&&)` / `move()` | Rvalue initialize calls copy initialize, which initializes an empty destination for a live source, then destroys the source and closes its socket. | The [state checklist](networking_http_ws_state_followup.md) owns the live transfer cases. |
| `ft_websocket_server::initialize(ft_websocket_server&&)` / `move()` | Rvalue initialize likewise initializes an empty server and destroys the source, closing its listener and connection-state map. | The state checklist requires transferring the listener and its state. |
| `ft_http_server::initialize(ft_http_server&&)` / `move()` | Rvalue initialize copies only `_non_blocking`, then destroys the source and its embedded listener. Self rvalue initialization destroys the receiver. | The state checklist owns the listener-transfer and self-move cases. |

## Counts

- New missing tests: **27** (eight WebSocket client, eight WebSocket server, seven HTTP server, four HTTP client).
- Existing-body corrections: **2** (HTTP keep-alive response and HTTP streaming completion).
- Existing cases retired: **0**.
- Source/contract mismatches: **3 owner paths** (the HTTP server path also includes its self-rvalue initialization error).
- Test support: **no new native hooks**; reuse local loopback fixtures, the existing HTTP server send failure hook, and short response/body fixtures.
