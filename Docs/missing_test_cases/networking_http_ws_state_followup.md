# HTTP/1 and WebSocket lifecycle state follow-up

[Networking HTTP and WebSocket lifecycle guards draft registrations](networking_web_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking HTTP and WebSocket transfers draft registrations](networking_web_transfers_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source inventory for public lifecycle receiver and source-state behavior. Each row is an independently asserted test. Fixtures must use actual object lifetimes (`initialize()` / `destroy()`), initialized ordinary arguments, and fixture-owned loopback sockets/listeners. No forged state bytes or malformed protocol input.

## Receiver state matrix

U rows use a fresh owner and D rows use a successfully initialized, explicitly destroyed owner. Require lifecycle abort before any argument/output mutation. This is the authoritative `Libft/AGENTS.md` lifecycle contract; current guarded methods abort, so these rows establish regression coverage. Keep the arguments valid and live: initialized strings and output values, a valid local listener/connected descriptor as needed, and loopback address/port values.

| ID | Owner | Public method | States | Test fixture/evidence |
|---|---|---|---|---|
| NW-STATE-WSC-01-U | `ft_websocket_client` | `connect` | U | Live loopback listener; valid host, port, path; child process confirms abort. |
| NW-STATE-WSC-01-D | `ft_websocket_client` | `connect` | D | Live loopback listener; valid host, port, path; child process confirms abort. |
| NW-STATE-WSC-02-U | `ft_websocket_client` | `send_text` | U | Initialized short message and a fixture-owned connected descriptor; abort precedes I/O. |
| NW-STATE-WSC-02-D | `ft_websocket_client` | `send_text` | D | Initialized short message and a fixture-owned connected descriptor; abort precedes I/O. |
| NW-STATE-WSC-03-U | `ft_websocket_client` | `receive_text` | U | Initialized output with sentinel; abort precedes output clearing or I/O. |
| NW-STATE-WSC-03-D | `ft_websocket_client` | `receive_text` | D | Initialized output with sentinel; abort precedes output clearing or I/O. |
| NW-STATE-WSC-04-U | `ft_websocket_client` | `close` | U | No arguments; child process confirms abort. |
| NW-STATE-WSC-04-D | `ft_websocket_client` | `close` | D | No arguments; child process confirms abort. |
| NW-STATE-WSS-01-U | `ft_websocket_server` | `start` | U | Loopback address, ephemeral port, valid family and blocking mode. |
| NW-STATE-WSS-01-D | `ft_websocket_server` | `start` | D | Loopback address, ephemeral port, valid family and blocking mode. |
| NW-STATE-WSS-02-U | `ft_websocket_server` | `run_once` | U | Initialized message and live descriptor output; abort precedes output publication. |
| NW-STATE-WSS-02-D | `ft_websocket_server` | `run_once` | D | Initialized message and live descriptor output; abort precedes output publication. |
| NW-STATE-WSS-03-U | `ft_websocket_server` | `send_text` | U | Initialized message and a separate fixture-owned connected descriptor. |
| NW-STATE-WSS-03-D | `ft_websocket_server` | `send_text` | D | Initialized message and a separate fixture-owned connected descriptor. |
| NW-STATE-WSS-04-U | `ft_websocket_server` | `send_text_many` | U | Initialized message and one live fixture-owned descriptor in the array. |
| NW-STATE-WSS-04-D | `ft_websocket_server` | `send_text_many` | D | Initialized message and one live fixture-owned descriptor in the array. |
| NW-STATE-WSS-05-U | `ft_websocket_server` | `get_port` | U | Live initialized scalar output; abort precedes its write. |
| NW-STATE-WSS-05-D | `ft_websocket_server` | `get_port` | D | Live initialized scalar output; abort precedes its write. |
| NW-STATE-HTTP-01-U | `ft_http_server` | `start` | U | Loopback address, ephemeral port, valid family and blocking mode. |
| NW-STATE-HTTP-01-D | `ft_http_server` | `start` | D | Loopback address, ephemeral port, valid family and blocking mode. |
| NW-STATE-HTTP-02-U | `ft_http_server` | `run_once` | U | No arguments; use a child process and require lifecycle abort. |
| NW-STATE-HTTP-02-D | `ft_http_server` | `run_once` | D | No arguments; use a child process and require lifecycle abort. |

Count: **22 missing tests** (11 public methods × U/D). The three optional thread-safety helpers per owner are not included: they are explicit optional synchronization controls, and the AGENTS lifecycle section does not require lifecycle guards on them. Do not treat their current lack of guards as a confirmed contract mismatch.

## Lifecycle source and destination matrix

Rows below are separate from the receiver-operation matrix. For each of the three owners (`ft_websocket_client`, `ft_websocket_server`, `ft_http_server`), test the following cases with public APIs. Source U cases must abort. Source D cases must propagate D to the destination. Source I copy initialization must leave the source usable; source I move must transfer the owned socket/listener and leave the source D. Exercise each destination state where specified, using only live local resources.

| ID | Owner | Case | Required evidence |
|---|---|---|---|
| NW-STATE-WSC-T01 | `ft_websocket_client` | Copy initialize from U source into U destination | Lifecycle abort. |
| NW-STATE-WSC-T02 | `ft_websocket_client` | Rvalue initialize from U source into U destination | Lifecycle abort. |
| NW-STATE-WSC-T03 | `ft_websocket_client` | `move()` from U source into U destination | Lifecycle abort. |
| NW-STATE-WSC-T04 | `ft_websocket_client` | Copy initialize from D source into U destination | Success; destination D, source unchanged D. |
| NW-STATE-WSC-T05 | `ft_websocket_client` | Copy initialize from D source into D destination | Success; destination remains D. |
| NW-STATE-WSC-T06 | `ft_websocket_client` | Copy initialize from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-WSC-T07 | `ft_websocket_client` | Rvalue initialize from D source into U destination | Success; destination D; source remains D. |
| NW-STATE-WSC-T08 | `ft_websocket_client` | Rvalue initialize from D source into D destination | Success; both remain D. |
| NW-STATE-WSC-T09 | `ft_websocket_client` | Rvalue initialize from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-WSC-T10 | `ft_websocket_client` | `move()` from D source into U destination | Success; destination D; source remains D. |
| NW-STATE-WSC-T11 | `ft_websocket_client` | `move()` from D source into D destination | Success; both remain D. |
| NW-STATE-WSC-T12 | `ft_websocket_client` | `move()` from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-WSC-T13 | `ft_websocket_client` | Self copy initialization on I object | Success no-op; resource/state remains usable. |
| NW-STATE-WSC-T14 | `ft_websocket_client` | Self rvalue initialization on I object | Success no-op; resource/state remains usable. |
| NW-STATE-WSC-T15 | `ft_websocket_client` | Self `move()` on I object | Success no-op; resource/state remains usable. |
| NW-STATE-WSC-T16 | `ft_websocket_client` | Copy initialize from live resource owner into U destination | Destination initialized; active client socket/listener remains owned and usable by source, with documented copy semantics. |
| NW-STATE-WSC-T17 | `ft_websocket_client` | Copy initialize from live resource owner into D destination | D destination is reinitialized; source remains usable and owns its original socket/listener. |
| NW-STATE-WSC-T18 | `ft_websocket_client` | Copy initialize from live resource owner into I destination | Existing destination is destroyed first; source remains usable. |
| NW-STATE-WSC-T19 | `ft_websocket_client` | Rvalue initialize from live resource owner into U destination | Destination owns the same active local socket/listener; source D and cleared. |
| NW-STATE-WSC-T20 | `ft_websocket_client` | Rvalue initialize from live resource owner into D destination | D destination receives the active resource; source D and cleared. |
| NW-STATE-WSC-T21 | `ft_websocket_client` | Rvalue initialize from live resource owner into I destination | Existing destination is cleaned before resource transfer; source D and cleared. |
| NW-STATE-WSC-T22 | `ft_websocket_client` | `move()` live resource owner into U destination | Same transfer/source-D evidence as LC-19. |
| NW-STATE-WSC-T23 | `ft_websocket_client` | `move()` live resource owner into D destination | Same transfer/source-D evidence as LC-20. |
| NW-STATE-WSC-T24 | `ft_websocket_client` | `move()` live resource owner into I destination | Same transfer/source-D evidence as LC-21. |
| NW-STATE-WSS-T01 | `ft_websocket_server` | Copy initialize from U source into U destination | Lifecycle abort. |
| NW-STATE-WSS-T02 | `ft_websocket_server` | Rvalue initialize from U source into U destination | Lifecycle abort. |
| NW-STATE-WSS-T03 | `ft_websocket_server` | `move()` from U source into U destination | Lifecycle abort. |
| NW-STATE-WSS-T04 | `ft_websocket_server` | Copy initialize from D source into U destination | Success; destination D, source unchanged D. |
| NW-STATE-WSS-T05 | `ft_websocket_server` | Copy initialize from D source into D destination | Success; destination remains D. |
| NW-STATE-WSS-T06 | `ft_websocket_server` | Copy initialize from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-WSS-T07 | `ft_websocket_server` | Rvalue initialize from D source into U destination | Success; destination D; source remains D. |
| NW-STATE-WSS-T08 | `ft_websocket_server` | Rvalue initialize from D source into D destination | Success; both remain D. |
| NW-STATE-WSS-T09 | `ft_websocket_server` | Rvalue initialize from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-WSS-T10 | `ft_websocket_server` | `move()` from D source into U destination | Success; destination D; source remains D. |
| NW-STATE-WSS-T11 | `ft_websocket_server` | `move()` from D source into D destination | Success; both remain D. |
| NW-STATE-WSS-T12 | `ft_websocket_server` | `move()` from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-WSS-T13 | `ft_websocket_server` | Self copy initialization on I object | Success no-op; resource/state remains usable. |
| NW-STATE-WSS-T14 | `ft_websocket_server` | Self rvalue initialization on I object | Success no-op; resource/state remains usable. |
| NW-STATE-WSS-T15 | `ft_websocket_server` | Self `move()` on I object | Success no-op; resource/state remains usable. |
| NW-STATE-WSS-T16 | `ft_websocket_server` | Copy initialize from live resource owner into U destination | Destination initialized; active client socket/listener remains owned and usable by source, with documented copy semantics. |
| NW-STATE-WSS-T17 | `ft_websocket_server` | Copy initialize from live resource owner into D destination | D destination is reinitialized; source remains usable and owns its original socket/listener. |
| NW-STATE-WSS-T18 | `ft_websocket_server` | Copy initialize from live resource owner into I destination | Existing destination is destroyed first; source remains usable. |
| NW-STATE-WSS-T19 | `ft_websocket_server` | Rvalue initialize from live resource owner into U destination | Destination owns the same active local socket/listener; source D and cleared. |
| NW-STATE-WSS-T20 | `ft_websocket_server` | Rvalue initialize from live resource owner into D destination | D destination receives the active resource; source D and cleared. |
| NW-STATE-WSS-T21 | `ft_websocket_server` | Rvalue initialize from live resource owner into I destination | Existing destination is cleaned before resource transfer; source D and cleared. |
| NW-STATE-WSS-T22 | `ft_websocket_server` | `move()` live resource owner into U destination | Same transfer/source-D evidence as LC-19. |
| NW-STATE-WSS-T23 | `ft_websocket_server` | `move()` live resource owner into D destination | Same transfer/source-D evidence as LC-20. |
| NW-STATE-WSS-T24 | `ft_websocket_server` | `move()` live resource owner into I destination | Same transfer/source-D evidence as LC-21. |
| NW-STATE-HTTP-T01 | `ft_http_server` | Copy initialize from U source into U destination | Lifecycle abort. |
| NW-STATE-HTTP-T02 | `ft_http_server` | Rvalue initialize from U source into U destination | Lifecycle abort. |
| NW-STATE-HTTP-T03 | `ft_http_server` | `move()` from U source into U destination | Lifecycle abort. |
| NW-STATE-HTTP-T04 | `ft_http_server` | Copy initialize from D source into U destination | Success; destination D, source unchanged D. |
| NW-STATE-HTTP-T05 | `ft_http_server` | Copy initialize from D source into D destination | Success; destination remains D. |
| NW-STATE-HTTP-T06 | `ft_http_server` | Copy initialize from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-HTTP-T07 | `ft_http_server` | Rvalue initialize from D source into U destination | Success; destination D; source remains D. |
| NW-STATE-HTTP-T08 | `ft_http_server` | Rvalue initialize from D source into D destination | Success; both remain D. |
| NW-STATE-HTTP-T09 | `ft_http_server` | Rvalue initialize from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-HTTP-T10 | `ft_http_server` | `move()` from D source into U destination | Success; destination D; source remains D. |
| NW-STATE-HTTP-T11 | `ft_http_server` | `move()` from D source into D destination | Success; both remain D. |
| NW-STATE-HTTP-T12 | `ft_http_server` | `move()` from D source into I destination | Destination cleanup is honored; result D; source remains D. |
| NW-STATE-HTTP-T13 | `ft_http_server` | Self copy initialization on I object | Success no-op; resource/state remains usable. |
| NW-STATE-HTTP-T14 | `ft_http_server` | Self rvalue initialization on I object | Success no-op; resource/state remains usable. |
| NW-STATE-HTTP-T15 | `ft_http_server` | Self `move()` on I object | Success no-op; resource/state remains usable. |
| NW-STATE-HTTP-T16 | `ft_http_server` | Copy initialize from live resource owner into U destination | Destination initialized; active client socket/listener remains owned and usable by source, with documented copy semantics. |
| NW-STATE-HTTP-T17 | `ft_http_server` | Copy initialize from live resource owner into D destination | D destination is reinitialized; source remains usable and owns its original socket/listener. |
| NW-STATE-HTTP-T18 | `ft_http_server` | Copy initialize from live resource owner into I destination | Existing destination is destroyed first; source remains usable. |
| NW-STATE-HTTP-T19 | `ft_http_server` | Rvalue initialize from live resource owner into U destination | Destination owns the same active local socket/listener; source D and cleared. |
| NW-STATE-HTTP-T20 | `ft_http_server` | Rvalue initialize from live resource owner into D destination | D destination receives the active resource; source D and cleared. |
| NW-STATE-HTTP-T21 | `ft_http_server` | Rvalue initialize from live resource owner into I destination | Existing destination is cleaned before resource transfer; source D and cleared. |
| NW-STATE-HTTP-T22 | `ft_http_server` | `move()` live resource owner into U destination | Same transfer/source-D evidence as LC-19. |
| NW-STATE-HTTP-T23 | `ft_http_server` | `move()` live resource owner into D destination | Same transfer/source-D evidence as LC-20. |
| NW-STATE-HTTP-T24 | `ft_http_server` | `move()` live resource owner into I destination | Same transfer/source-D evidence as LC-21. |

The table expands the 24 source and destination behaviors into 72 owner-specific rows. Use an actual connected local WebSocket client for the client resource rows, and an active loopback listener for each server owner. For HTTP server, source copy behavior should preserve the live source listener and destination configuration; source transfer behavior must preserve the bound listener at the destination.

## Lifecycle arguments

Keep every other argument live, including an initialized output for calls that take multiple strings. For server receiver cases all handles belong to the cooperative fixture.

| ID | Public operation | Argument | State | Test case |
|---|---|---|---|---|
| NW-STATE-ARG-01-U | `ft_websocket_client::send_text` | message | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-01-D | `ft_websocket_client::send_text` | message | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-02-U | `ft_websocket_client::receive_text` | message output | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-02-D | `ft_websocket_client::receive_text` | message output | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-03-U | `ft_websocket_server::run_once` | message output | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-03-D | `ft_websocket_server::run_once` | message output | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-04-U | `ft_websocket_server::send_text` | message | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-04-D | `ft_websocket_server::send_text` | message | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-05-U | `ft_websocket_server::send_text_many` | message | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-05-D | `ft_websocket_server::send_text_many` | message | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-06-U | `http_get` | response | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-06-D | `http_get` | response | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-07-U | `http_get_body` | response | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-07-D | `http_get_body` | response | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-08-U | `http_post` | body | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-08-D | `http_post` | body | D | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-09-U | `http_post` | response | U | Require the named argument-state abort before I/O or output mutation. |
| NW-STATE-ARG-09-D | `http_post` | response | D | Require the named argument-state abort before I/O or output mutation. |

## Confirmed source/contract mismatches

These are missing behavior tests with expected contract outcomes, not provisional rows. Current source will fail the marked expectations and needs correction before those tests can pass:

| Owner/path | Confirmed behavior mismatch |
|---|---|
| WebSocket client rvalue initialize / `move()` | Rvalue initialization performs copy-style empty initialization, then destroys the source, closing its socket; live transfer tests LC-19–24 must require the listener connection to remain usable through the destination. |
| WebSocket server rvalue initialize / `move()` | Rvalue initialization performs copy-style empty initialization, then destroys the source and closes its listening socket; LC-19–24 must require the active listener to move. |
| HTTP server rvalue initialize / `move()` | Rvalue initialization performs copy-style initialization and destroys the source listener instead of transferring it; LC-19–24 must require listener transfer. Self-rvalue initialization also destroys the receiver; LC-14/15 must require no-op preservation. |

## Existing coverage reconciliation and counts

The prior [`networking_http_ws_followup.md`](networking_http_ws_followup.md) remains unchanged. Its ordinary initialized-state lifecycle, disconnect, request/response, and send-hook rows are not duplicated here. HTTP server duplicate `initialize()` remains covered by `NET-17` / `NET-17a` in the API lifecycle ledgers. Existing WebSocket thread-safety-named bodies do not call the thread-safety helpers and do not cover the state matrix above.

- New missing tests: **112** (22 receiver, 72 lifecycle transfer and 18 argument cases).
- Existing-body corrections: **0**.
- Retired cases: **0**.
- Test support/hooks: **0**; use existing test-build visibility, abort-child convention, and bounded local socket/listener fixtures.
