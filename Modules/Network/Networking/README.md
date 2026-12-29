# Networking

The `Networking` module provides portable socket wrappers, DNS resolution, event loops, UDP helpers, socket classes, HTTP/HTTPS clients and servers, WebSocket clients/servers, HTTP/2 support, QUIC experiments, and TLS/AEAD utilities.

## Low-Level Socket Wrappers

- `nw_socket`, `nw_bind`, `nw_connect`, `nw_accept`, `nw_listen`, `nw_close`, and `nw_shutdown` - Portable wrappers for core socket operations.
- `nw_send`, `nw_recv`, `nw_sendto`, and `nw_recvfrom` - Portable send/receive wrappers.
- `nw_inet_pton` - Parses textual IP addresses into network byte order.
- `nw_set_nonblocking` - Enables non-blocking mode.
- `nw_poll` - One-shot wait on read/write descriptor sets; readiness is
  reported by filtering the supplied arrays in place. Do not pass persistent
  event-loop registration storage to it. Its return value counts unique ready
  descriptors, even when a descriptor is registered for both read and write.
- `t_nw_socket_hook` and `nw_set_socket_hook` - Test-build hook for socket creation.
- `networking_check_socket_after_send(...)` and `networking_check_ssl_after_send(...)` - Convert send/SSL state into project error codes.

## DNS and Event Loops

- `networking_resolved_address` - Resolved socket address plus length.
- `networking_dns_resolve(...)` - Resolves all matching addresses into a vector.
- `networking_dns_resolve_first(...)` - Resolves the first matching address.
- `networking_resolved_address_to_string(...)` - Converts a resolved address into a printable IP string.
- `networking_dns_enable_thread_safety()`, `networking_dns_disable_thread_safety()`, and `networking_dns_is_thread_safe()` - Select the shared DNS cache (the default) or a separate DNS cache per thread.
- `networking_dns_clear_cache()` and `networking_dns_set_error(...)` - Clear cache or set resolver error state.
- `event_loop` - Persistent, thread-safe readiness loop with separate
  registration and readiness state.
- `event_loop_initialize`, `event_loop_destroy`, `event_loop_init`,
  `event_loop_clear`, `event_loop_add_interest`,
  `event_loop_remove_interest`, `event_loop_wait`, and `event_loop_interrupt`
  - Manage persistent registrations and explicit readiness events. A single
  descriptor may register read and write interest together.
- `event_loop_add_socket`, `event_loop_remove_socket`, and `event_loop_run`
  remain compatibility wrappers. `event_loop_run` no longer mutates its
  registrations.
- UDP event-loop helpers wait for read/write readiness or perform timed receive/send through an `udp_socket`.

## Socket Configuration and Classes

- `SocketType` - Server, client, or raw socket role.
- `SocketConfig` - Lifecycle configuration with IP, port, backlog, protocol, family, reuse-address flag, non-blocking flag, timeouts, and multicast fields.
- `socket_config_prepare_thread_safety`, `teardown`, `lock`, and `unlock` - Synchronize public socket configuration structs.
- `ft_socket_handle` - Lifecycle RAII-style socket descriptor holder with open/close/reset/release behavior. `initialize_duplicate(...)` owns a duplicate of a borrowed socket descriptor and leaves the original descriptor with its owner.
- `ft_socket` - Lifecycle socket object for configure, bind/connect/listen/accept/send/receive/close workflows.
- `udp_socket` - Lifecycle UDP socket wrapper supporting bind, sendto/recvfrom, multicast, close, and optional thread safety.

UDP and TCP server address setup recognize `localhost` and `localhost.`
case-insensitively and use the selected family's loopback address without
a DNS lookup. An empty bind address still selects the wildcard address.

## HTTP, HTTP/2, and TLS

- `http_client.hpp` - HTTP client helpers for request/response exchange.
- `http_server.hpp` and `ft_http_server` - HTTP server lifecycle class with route/listen/stop behavior.
- `http2_header_field` - HTTP/2 header key/value pair.
- `http2_frame` - HTTP/2 frame metadata and payload container.
- `http2_settings_state` - HTTP/2 settings values and acknowledgement state.
- `http2_stream_state` - Per-stream state data.
- `http2_stream_manager` - Tracks stream ids and stream lifecycle.
- `networking_tls_aead.hpp` - TLS-related AEAD helpers when OpenSSL support is enabled.
- `ssl_wrapper.hpp` - OpenSSL wrapper functions and lifecycle helpers.
- `openssl_support.hpp` - Compile-time OpenSSL availability and includes.

## WebSocket and QUIC

- `ft_websocket_client` - Lifecycle WebSocket client with connect, send, receive, close, and optional thread safety.
- `ft_websocket_server` - Lifecycle WebSocket server with listen/accept/broadcast/client management and optional thread safety.
- `ft_websocket_server::send_text_many(...)` - Sends one message to a list of client descriptors in order, reusing the compressed payload for clients that negotiated compression. Returns the first send error. Earlier sends can already have completed.
- `s_connection_state` - WebSocket server client connection state.
- `quic_feature_configuration` - Feature flags/settings for experimental QUIC.
- `quic_datagram_plaintext` - Plaintext datagram payload holder.
- `quic_experimental_session` - Experimental lifecycle QUIC session abstraction.

## Message Transport

- `message_transport.hpp` - Message-oriented UDP transport with
  reliable ordered, unreliable, and unreliable-sequenced delivery modes.
  It also exposes listen/connect and explicit accept/reject for authenticated
  incoming requests, per-connection lane weights, queue limits, explicit
  flush, bulk receive, bounded polled events, close/abort reasons, wire-bound
  key epochs, and externally driven or socket-readiness-backed worker-driven
  operation.
  Manual polling can opt in to thread safety through the transport configuration.
  Starting a worker enables thread safety before launching it and retains that
  protection after the worker stops. Start the first worker from the owning
  thread if the transport has been used without thread safety.
  Connection count, per-connection reassembly bytes/messages, and aggregate
  reassembly bytes are capped by `maximum_connections`,
  `maximum_reassembly_bytes`, `maximum_reassembly_messages`, and
  `maximum_total_reassembly_bytes` respectively. Reassembly byte accounting
  includes payload storage, the compact receive bitmap, and record metadata;
  the `reassembly_bytes` statistic continues to report payload bytes.
  Authenticated path challenge/response validates a new source before emitting
  `PATH_CHANGED` and migrating the active endpoint.
  `connect_peer` requires a caller-supplied ticket verifier; reliable sends are
  bounded by peer-advertised receive credit. `export_observability()` emits one
  aggregate bounded statistics sample through Libft's Networking Observability
  exporter without invoking user code while the transport lock is held. While
  the worker is running, mutating calls use a bounded command queue backed by
  the submitting calls' own storage. Each call returns after the worker finishes
  using its command. Send buffers must remain valid
  until the call returns. With the native UDP adapter, the worker waits for
  either socket readability or a queued command. Adapters that cannot wait for
  readability detect datagrams on the next timed poll. Queued commands can
  interrupt that wait as well.
  Statistics include
  per-lane message/byte totals, queue pressure, weights/reservations, and the
  current lane send rate. Monotonic counters and exported aggregate sums
  saturate at `UINT64_MAX` instead of wrapping. Queue gauges check capacity
  before reserving space and use underflow-safe release accounting.
- `networking_udp_datagram_io` - Non-blocking production UDP adapter for the
  transport layer.
- `networking_crypto_backend.hpp` - source-compatible forwarding alias for the
  Crypto module's `crypto_network_backend`. Networking consumes the narrow
  byte-oriented crypto boundary but does not own cryptographic implementation
  code. OpenSSL-specific TLS adapters remain isolated to the HTTP/TLS paths.
- `networking_secure_channel.hpp` - Encrypted channel wrapper with packet
  number-derived nonces, authenticated headers, and a replay window.
  Applications must provide key material; the message transport enables
  encryption by default and does not silently downgrade to plaintext. Key
  epoch rotation prepares replacement directional backends before committing,
  so preparation failures leave the prior channel usable. Endpoint migration is
  accepted only on an encrypted connection and only after the authenticated
  path challenge completes. A key update that receives no acknowledgment after
  six transmissions wipes its session keys, moves the connection to `FAILED`,
  and emits a timeout event.
- `networking_handshake.hpp` - Canonical client/server hello exchange,
  version 2 length-prefixed transcript-bound directional key derivation,
  Finished MAC verification, address-bound retry cookies, stateless retry
  challenges, and bounded retransmission. Version 2 peers reject version 1
  handshakes before key derivation. Before cookie verification validates the
  source address, retry-cookie replies are capped at three times the triggering
  hello datagram size. The connection API exposes the
  authenticated handshake's ephemeral peer key for diagnostics; long-term
  identity verification remains release-gated work.
- `networking_simulator.hpp` - Seeded latency, jitter, loss, duplication,
  corruption, reordering, MTU, and manual-clock simulation adapter.
- `networking_nat_traversal.hpp` - Candidate-provider gathering, authenticated
  ticket validation hooks, concurrent candidate-pair probing, direct-path
  nomination and caller-scheduled direct-path keepalives, relay-path
  classification and loss reprobes, and the relay-fallback state machine.
  `get_selected_pair(...)` reports no usable pair while a lost path is being
  reprobed; it becomes available after direct or relay nomination succeeds.
  Rendezvous/STUN/relay services provide the network-side infrastructure and
  application ticket verifier.
- `networking_replication_protocol.hpp` - Generic authoritative-replication
  envelope with version and payload-length validation, transactional framing
  decode, a transport-owned payload copier, and stateless sender helpers for
  reliable control/delta/snapshot lanes and unreliable-sequenced updates.
  Message types and payload schemas
  remain owned by the consuming application; this API only frames and sends
  bytes through `networking_message_connection`.
- `networking_replication_hash_payload` - Computes a SHA-256 content hash for
  caller-owned canonical payload bytes. Revision numbers are deliberately not
  included, so content equality and synchronization position remain separate.
- `networking_replication_revision_tracker` - Caller-owned revision gate for
  one replicated stream. It accepts a complete snapshot, requires contiguous
  block and light revisions, and rejects light results calculated from an
  obsolete block revision before the application commits decoded data. It owns
  no world, block, light, mesh, or transport state and is not thread-safe; the
  consuming replica must serialize calls to one tracker.
- `networking_replication_apply_budget` - Per-pump message, payload-byte, and
  operation budget. A rejected consumption returns `FT_ERR_FULL` without
  changing counters, allowing a client to defer the remaining work to a later
  frame or tick.
- `networking_replication_client` - Caller-owned client replica gate that
  applies snapshots, block deltas, and light deltas through application
  callbacks while enforcing contiguous revisions and per-frame budgets.
- `networking_replication_retention_window` - Contiguous server-side revision
  window with acknowledgement tracking and snapshot-fallback decisions. It
  tracks revision availability only; applications retain and own the actual
  delta payloads.
- `networking_replication_peer_cursor` - Fixed, transactional reconnect
  cursor containing authenticated server/session/subscription identity and
  block/light acknowledgement state. It contains no pointers or handles;
  applications own durable storage and must re-authenticate before restoring
  it.

The detailed implementation contract, wire-format rules, resource limits,
security requirements, client budgets, and test gates are documented in
`Docs/rendering_main_thread_optimization_design.md`, especially section 11.
