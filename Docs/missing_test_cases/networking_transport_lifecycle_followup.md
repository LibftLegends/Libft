# Networking message transport lifecycle follow-up

[Networking transport cleanup and transfer draft registrations](networking_transport_ownership_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking transport public boundaries draft registrations](networking_transport_public_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking session lifecycle guards draft registrations](networking_session_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking transport and adapter receivers draft registrations](networking_transport_receivers_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source-to-test inventory for the message transport owners, datagram adapters, handshake, and secure channel. Fixtures should be deterministic and local: the in-memory datagram pair, valid loopback-shaped endpoints, generated handshake hello pairs, and fixed key/IV bytes. No external peers or hostile protocol inputs are part of these specs.

The lifecycle authority is [Libft/AGENTS.md](../../AGENTS.md). Ordinary operations on inactive lifecycle receivers must take the lifecycle abort path, and destroyed move sources propagate a destroyed destination; current Networking return-code branches that conflict with this contract are mismatches to exercise, not accepted expectations. Safe state-query methods remain exceptions. Reconcile this with [networking_socket_transport.md](networking_socket_transport.md): NET-T01 through NET-T06 already own duplicate-initialize cases for the transport, connection handle, handshake, secure channel, UDP adapter, and simulated adapter. They are excluded below because the baseline now records the required duplicate-initialize abort and current source mismatch. Existing tests also already cover transport reinitialize after destroy, transport move invalidating stale handles, live connection handle moves, handshake live-buffer move, secure-channel move success/failure, simulator queued-datagram move/reuse, transport allocation transactionality, handshake failure-state clearing, and secure-channel rotation/output failures.

`networking_message_transport_config`, `networking_simulator_config`, and `networking_simulator_script_entry` are ordinary value records with constructor defaults, not lifecycle objects; they have no initialize/destroy/move state matrix. Keep config-value semantics out of the lifecycle count. Each row below is one independently runnable body. U/D mean a default-constructed or explicitly destroyed receiver, respectively. Assert the exact return/boolean specified and preserve any output sentinel unless the source method intentionally initializes it.

## Transport owner receiver states

| ID | Status | One-test behavior |
|---|---|---|
| NET-LT01-U | MISSING | Default-constructed transport receiver: call `listen(valid local endpoint)`; expect lifecycle abort before endpoint processing. |
| NET-LT01-D | MISSING | Initialized then destroyed transport receiver: call `listen(valid local endpoint)`; expect lifecycle abort before endpoint processing. |
| NET-LT02-U | MISSING | Default-constructed transport receiver: call `connect(valid remote endpoint, fresh connection handle)`; expect lifecycle abort. |
| NET-LT02-D | MISSING | Initialized then destroyed transport receiver: call `connect(valid remote endpoint, fresh connection handle)`; expect lifecycle abort. |
| NET-LT03-U | MISSING | Default-constructed transport receiver: call `open_connection(valid remote endpoint, fresh connection handle)`; expect lifecycle abort. |
| NET-LT03-D | MISSING | Initialized then destroyed transport receiver: call `open_connection(valid remote endpoint, fresh connection handle)`; expect lifecycle abort. |
| NET-LT04-U | MISSING | Default-constructed transport receiver: call `poll()`; expect lifecycle abort. |
| NET-LT04-D | MISSING | Initialized then destroyed transport receiver: call `poll()`; expect lifecycle abort. |
| NET-LT05-U | MISSING | Default-constructed transport receiver: call `poll(1)`; expect lifecycle abort. |
| NET-LT05-D | MISSING | Initialized then destroyed transport receiver: call `poll(1)`; expect lifecycle abort. |
| NET-LT06-U | MISSING | Default-constructed transport receiver: call `set_event_callback(nullptr, nullptr)`; expect lifecycle abort. |
| NET-LT06-D | MISSING | Initialized then destroyed transport receiver: call `set_event_callback(nullptr, nullptr)`; expect lifecycle abort. |
| NET-LT07-U | MISSING | Default-constructed transport receiver: call `receive_message(initialized message output)`; expect lifecycle abort before output mutation. |
| NET-LT07-D | MISSING | Initialized then destroyed transport receiver: call `receive_message(initialized message output)`; expect lifecycle abort before output mutation. |
| NET-LT08-U | MISSING | Default-constructed transport receiver: call `receive_messages(valid one-element message array)`; expect lifecycle abort before changing `received_count` or message output. |
| NET-LT08-D | MISSING | Initialized then destroyed transport receiver: call `receive_messages(valid one-element message array)`; expect lifecycle abort before changing `received_count` or message output. |
| NET-LT09-U | MISSING | Default-constructed transport receiver: call `receive_event(event output)`; expect lifecycle abort before output mutation. |
| NET-LT09-D | MISSING | Initialized then destroyed transport receiver: call `receive_event(event output)`; expect lifecycle abort before output mutation. |
| NET-LT10-U | MISSING | Default-constructed transport receiver: call `start_worker()`; expect lifecycle abort. |
| NET-LT10-D | MISSING | Initialized then destroyed transport receiver: call `start_worker()`; expect lifecycle abort. |
| NET-LT11-U | MISSING | Default-constructed transport receiver: call `get_connection(1, fresh handle)`; expect lifecycle abort before output initialization. Current source searches an uninitialized connection vector and returns `FT_ERR_INVALID_HANDLE`. |
| NET-LT11-D | MISSING | Initialized then destroyed transport receiver: call `get_connection(1, fresh handle)`; expect lifecycle abort before output initialization. Current source searches a destroyed connection vector and returns `FT_ERR_INVALID_HANDLE`. |
| NET-LT12-U | MISSING | Default-constructed transport receiver: call `get_statistics(1, stats output)`; expect lifecycle abort before output mutation. Current helper reaches connection lookup without a transport-state guard. |
| NET-LT12-D | MISSING | Initialized then destroyed transport receiver: call `get_statistics(1, stats output)`; expect lifecycle abort before output mutation. Current helper reaches connection lookup without a transport-state guard. |

## Connection handle receiver states

A default or destroyed handle has no transport binding. Several current implementations return FT_ERR_NOT_INITIALISED and need the receiver abort guard. Supply valid ordinary values so the test observes handle state rather than unrelated argument rejection.

| ID | Status | One-test behavior |
|---|---|---|
| NET-LC01-U | MISSING | Default-constructed connection handle: `send_message` with a one-byte local payload and default options must take the lifecycle abort path. |
| NET-LC01-D | MISSING | Initialized then destroyed connection handle: `send_message` with a one-byte local payload and default options must take the lifecycle abort path. |
| NET-LC02-U | MISSING | Default-constructed connection handle: `close()` must take the lifecycle abort path. |
| NET-LC02-D | MISSING | Initialized then destroyed connection handle: `close()` must take the lifecycle abort path. |
| NET-LC03-U | MISSING | Default-constructed connection handle: `close(APPLICATION, nullptr)` must take the lifecycle abort path. |
| NET-LC03-D | MISSING | Initialized then destroyed connection handle: `close(APPLICATION, nullptr)` must take the lifecycle abort path. |
| NET-LC04-U | MISSING | Default-constructed connection handle: `abort(APPLICATION)` must take the lifecycle abort path. |
| NET-LC04-D | MISSING | Initialized then destroyed connection handle: `abort(APPLICATION)` must take the lifecycle abort path. |
| NET-LC05-U | MISSING | Default-constructed connection handle: `update_key_epoch(1)` must take the lifecycle abort path. |
| NET-LC05-D | MISSING | Initialized then destroyed connection handle: `update_key_epoch(1)` must take the lifecycle abort path. |
| NET-LC06-U | MISSING | Default-constructed connection handle: `request_key_update(1)` must take the lifecycle abort path. |
| NET-LC06-D | MISSING | Initialized then destroyed connection handle: `request_key_update(1)` must take the lifecycle abort path. |
| NET-LC07-U | MISSING | Default-constructed connection handle: `configure_lane(1, 1, 0)` must take the lifecycle abort path. |
| NET-LC07-D | MISSING | Initialized then destroyed connection handle: `configure_lane(1, 1, 0)` must take the lifecycle abort path. |
| NET-LC08-U | MISSING | Default-constructed connection handle: `set_queue_limits(1024)` must take the lifecycle abort path. |
| NET-LC08-D | MISSING | Initialized then destroyed connection handle: `set_queue_limits(1024)` must take the lifecycle abort path. |
| NET-LC09-U | MISSING | Default-constructed connection handle: `flush()` must take the lifecycle abort path. |
| NET-LC09-D | MISSING | Initialized then destroyed connection handle: `flush()` must take the lifecycle abort path. |
| NET-LC10-U | MISSING | Default-constructed connection handle: `get_statistics` with an initialized statistics record must take the lifecycle abort path. |
| NET-LC10-D | MISSING | Initialized then destroyed connection handle: `get_statistics` with an initialized statistics record must take the lifecycle abort path. |
| NET-LC11-U | MISSING | Default-constructed connection handle: `get_remote_identity` with an identity record must take the lifecycle abort path. |
| NET-LC11-D | MISSING | Initialized then destroyed connection handle: `get_remote_identity` with an identity record must take the lifecycle abort path. |

## Handshake receiver states

Current inactive-handshake paths return FT_ERR_NOT_INITIALISED where the rows require an abort. Use valid locally generated hello/cookie/tag bytes; keep output buffers initialized and sentinel-filled.

| ID | Status | One-test behavior |
|---|---|---|
| NET-LH01-U | MISSING | Default-constructed handshake receiver: `clear_traffic_secrets()` must take the lifecycle abort path. |
| NET-LH01-D | MISSING | Initialized then destroyed handshake receiver: `clear_traffic_secrets()` must take the lifecycle abort path. |
| NET-LH02-U | MISSING | Default-constructed handshake receiver: `become_server_for_simultaneous_open()` must take the lifecycle abort path. |
| NET-LH02-D | MISSING | Initialized then destroyed handshake receiver: `become_server_for_simultaneous_open()` must take the lifecycle abort path. |
| NET-LH03-U | MISSING | Default-constructed handshake receiver: `get_local_hello(initialized vector output)` must take the lifecycle abort path before output mutation. |
| NET-LH03-D | MISSING | Initialized then destroyed handshake receiver: `get_local_hello(initialized vector output)` must take the lifecycle abort path before output mutation. |
| NET-LH04-U | MISSING | Default-constructed handshake receiver: `accept_peer_hello(valid local hello)` must take the lifecycle abort path. |
| NET-LH04-D | MISSING | Initialized then destroyed handshake receiver: `accept_peer_hello(valid local hello)` must take the lifecycle abort path. |
| NET-LH05-U | MISSING | Default-constructed handshake receiver: `derive_keys()` must take the lifecycle abort path. |
| NET-LH05-D | MISSING | Initialized then destroyed handshake receiver: `derive_keys()` must take the lifecycle abort path. |
| NET-LH06-U | MISSING | Default-constructed handshake receiver: `create_finished(sentinel 32-byte output)` must take the lifecycle abort path before changing output. |
| NET-LH06-D | MISSING | Initialized then destroyed handshake receiver: `create_finished(sentinel 32-byte output)` must take the lifecycle abort path before changing output. |
| NET-LH07-U | MISSING | Default-constructed handshake receiver: `verify_finished(sentinel 32-byte input)` must take the lifecycle abort path. |
| NET-LH07-D | MISSING | Initialized then destroyed handshake receiver: `verify_finished(sentinel 32-byte input)` must take the lifecycle abort path. |
| NET-LH08-U | MISSING | Default-constructed handshake receiver: `get_traffic_keys(sentinel-filled key/IV outputs)` must take the lifecycle abort path before changing outputs. |
| NET-LH08-D | MISSING | Initialized then destroyed handshake receiver: `get_traffic_keys(sentinel-filled key/IV outputs)` must take the lifecycle abort path before changing outputs. |
| NET-LH09-U | MISSING | Default-constructed handshake receiver: `set_retry_cookie(valid 40-byte cookie)` must take the lifecycle abort path. |
| NET-LH09-D | MISSING | Initialized then destroyed handshake receiver: `set_retry_cookie(valid 40-byte cookie)` must take the lifecycle abort path. |
| NET-LH10-U | MISSING | Default-constructed handshake receiver: `get_peer_public_key(sentinel-filled output)` must take the lifecycle abort path before changing output. |
| NET-LH10-D | MISSING | Initialized then destroyed handshake receiver: `get_peer_public_key(sentinel-filled output)` must take the lifecycle abort path before changing output. |

## Secure channel receiver states

All ordinary methods in this table must lifecycle-abort for an inactive receiver. For seal/open, use initialized output vectors and ordinary fixed byte arrays; verify the abort occurs before the output vector/tag is changed, as lifecycle validation must precede operation work.

| ID | Status | One-test behavior |
|---|---|---|
| NET-LS01-U | MISSING | Default-constructed secure channel: `update_key_epoch(1)` must take the lifecycle abort path. |
| NET-LS01-D | MISSING | Initialized then destroyed secure channel: `update_key_epoch(1)` must take the lifecycle abort path. |
| NET-LS02-U | MISSING | Default-constructed secure channel: `update_send_key_epoch(1)` must take the lifecycle abort path. |
| NET-LS02-D | MISSING | Initialized then destroyed secure channel: `update_send_key_epoch(1)` must take the lifecycle abort path. |
| NET-LS03-U | MISSING | Default-constructed secure channel: `update_receive_key_epoch(1)` must take the lifecycle abort path. |
| NET-LS03-D | MISSING | Initialized then destroyed secure channel: `update_receive_key_epoch(1)` must take the lifecycle abort path. |
| NET-LS04-U | MISSING | Default-constructed secure channel: `clear_previous_receive_key()` must take the lifecycle abort path. |
| NET-LS04-D | MISSING | Initialized then destroyed secure channel: `clear_previous_receive_key()` must take the lifecycle abort path. |
| NET-LS05-U | MISSING | Default-constructed secure channel: `seal` with a one-byte local plaintext and initialized outputs must take the lifecycle abort path before output mutation. |
| NET-LS05-D | MISSING | Initialized then destroyed secure channel: `seal` with a one-byte local plaintext and initialized outputs must take the lifecycle abort path before output mutation. |
| NET-LS06-U | MISSING | Default-constructed secure channel: `open` with an empty ciphertext and valid tag must take the lifecycle abort path before output mutation. |
| NET-LS06-D | MISSING | Initialized then destroyed secure channel: `open` with an empty ciphertext and valid tag must take the lifecycle abort path before output mutation. |
| NET-LS07-U | MISSING | Default-constructed secure channel: `open_at_epoch` with an empty ciphertext and valid tag must take the lifecycle abort path before output mutation. |
| NET-LS07-D | MISSING | Initialized then destroyed secure channel: `open_at_epoch` with an empty ciphertext and valid tag must take the lifecycle abort path before output mutation. |
| NET-LS08-U | MISSING | Default-constructed secure channel: `commit_received_packet(1, 0)` must take the lifecycle abort path. |
| NET-LS08-D | MISSING | Initialized then destroyed secure channel: `commit_received_packet(1, 0)` must take the lifecycle abort path. |
| NET-LS09-U | MISSING | Default-constructed secure channel: `has_receive_epoch(0)` must take the lifecycle abort path. |
| NET-LS09-D | MISSING | Initialized then destroyed secure channel: `has_receive_epoch(0)` must take the lifecycle abort path. |
| NET-LS10-U | MISSING | Default-constructed secure channel: `is_replay(1)` must take the lifecycle abort path. |
| NET-LS10-D | MISSING | Initialized then destroyed secure channel: `is_replay(1)` must take the lifecycle abort path. |
| NET-LS11-U | MISSING | Default-constructed secure channel: `is_replay_at_epoch(1, 0)` must take the lifecycle abort path. |
| NET-LS11-D | MISSING | Initialized then destroyed secure channel: `is_replay_at_epoch(1, 0)` must take the lifecycle abort path. |

`get_key_epoch()`, `get_send_key_epoch()`, and `get_receive_key_epoch()` are passive value queries and remain safe-query exceptions. `is_replay()` and `is_replay_at_epoch()` are operational security predicates, not lifecycle-state queries; add U/D cases expecting lifecycle abort rather than accepting their current default-field predicate result.

## Datagram adapter receiver states

| ID | Status | One-test behavior |
|---|---|---|
| NET-LU01-U | MISSING | Default-constructed UDP datagram adapter: `send_datagram(valid endpoint, one-byte payload)` must take the lifecycle abort path. |
| NET-LU01-D | MISSING | Initialized then destroyed UDP datagram adapter: `send_datagram(valid endpoint, one-byte payload)` must take the lifecycle abort path. |
| NET-LU02-U | MISSING | Default-constructed UDP datagram adapter: `receive_datagram(valid output pointers)` must take the lifecycle abort path before output mutation. |
| NET-LU02-D | MISSING | Initialized then destroyed UDP datagram adapter: `receive_datagram(valid output pointers)` must take the lifecycle abort path before output mutation. |
| NET-LU03-U | MISSING | Default-constructed UDP datagram adapter: `wait_readable(0)` must take the lifecycle abort path. |
| NET-LU03-D | MISSING | Initialized then destroyed UDP datagram adapter: `wait_readable(0)` must take the lifecycle abort path. |
| NET-LU04-U | MISSING | Default-constructed UDP datagram adapter: worker_read_descriptor() returns -1. |
| NET-LU04-D | MISSING | Initialized then destroyed UDP datagram adapter: worker_read_descriptor() returns -1. |
| NET-LM01-U | MISSING | Default-constructed simulated datagram adapter: `clear_script()` must take the lifecycle abort path. |
| NET-LM01-D | MISSING | Initialized then destroyed simulated datagram adapter: `clear_script()` must take the lifecycle abort path. |
| NET-LM02-U | MISSING | Default-constructed simulated datagram adapter: `add_script_action(1, SCRIPT_DROP, 0)` must take the lifecycle abort path. |
| NET-LM02-D | MISSING | Initialized then destroyed simulated datagram adapter: `add_script_action(1, SCRIPT_DROP, 0)` must take the lifecycle abort path. |
| NET-LM03-U | MISSING | Default-constructed simulated datagram adapter: `send_datagram(valid endpoint, one-byte payload)` must take the lifecycle abort path. |
| NET-LM03-D | MISSING | Initialized then destroyed simulated datagram adapter: `send_datagram(valid endpoint, one-byte payload)` must take the lifecycle abort path. |
| NET-LM04-U | MISSING | Default-constructed simulated datagram adapter: `receive_datagram(valid output pointers)` must take the lifecycle abort path before output mutation. |
| NET-LM04-D | MISSING | Initialized then destroyed simulated datagram adapter: `receive_datagram(valid output pointers)` must take the lifecycle abort path before output mutation. |

## Lifecycle state and transfer cases

These cases cover entry/cleanup and destination-state differences not owned by NET-T01–T06. Valid settings/configuration and a local in-memory I/O object isolate lifecycle behavior. For move failures, assert that the destination's prior live state and source remain usable where the source contract promises preservation.

| ID | Status | One-test behavior |
|---|---|---|
| NET-LX01 | MISSING | Call destroy() on an uninitialized message transport; assert success and repeatable safe cleanup. |
| NET-LX02 | MISSING | Call destroy() a second time on a destroyed message transport; assert success. |
| NET-LX03 | MISSING | Call destroy() on an uninitialized message connection handle; assert success. |
| NET-LX04 | MISSING | Call destroy() a second time on a destroyed message connection handle; assert success. |
| NET-LX05 | MISSING | Call destroy() on an uninitialized handshake; assert success. |
| NET-LX06 | MISSING | Call destroy() a second time on a destroyed handshake; assert success. |
| NET-LX07 | MISSING | Call destroy() on an uninitialized secure channel; assert success. |
| NET-LX08 | MISSING | Call destroy() a second time on a destroyed secure channel; assert success and wiped-secret test hook. |
| NET-LX09 | MISSING | Call destroy() on an uninitialized UDP datagram adapter; assert success. |
| NET-LX10 | MISSING | Call destroy() a second time on a destroyed UDP datagram adapter; assert success. |
| NET-LX11 | MISSING | Destroy a fresh simulated adapter, assert success, then initialize the same object successfully. (Canonical replacement for NED-S20.) |
| NET-LX12 | MISSING | Initialize a simulated adapter, destroy it twice, assert both calls succeed, then initialize it successfully. (Canonical replacement for NED-S21.) |
| NET-LX13 | MISSING | After successful initialization and destroy, reinitialize a handshake and complete a local hello exchange. |
| NET-LX14 | MISSING | After successful initialization and destroy, reinitialize a secure channel and complete a fixed local seal/open round trip. |
| NET-LX15 | MISSING | Move an initialized message transport into an uninitialized destination; assert the source becomes destroyed and the destination retains the connection registry/generation. |
| NET-LX16 | MISSING | Move an initialized message transport into a destroyed destination; assert the source becomes destroyed and the destination retains the connection registry/generation. |
| NET-LX17 | MISSING | Move an initialized handshake into an uninitialized destination; assert moved transcript/derived state works and the source is reset. |
| NET-LX18 | MISSING | Move an initialized handshake into a destroyed destination; assert moved transcript/derived state works and the source is reset. |
| NET-LX19 | MISSING | Move an initialized secure channel into an uninitialized destination; assert key epochs/replay state transfer and the source secrets are wiped. |
| NET-LX20 | MISSING | Move an initialized secure channel into a destroyed destination; assert key epochs/replay state transfer and the source secrets are wiped. |
| NET-LX21 | MISSING | Move an initialized message connection into a destroyed destination; assert binding/id/generation transfer and source handle reset. |
| NET-LX22 | MISSING | Move an initialized UDP adapter into an uninitialized destination using local loopback; assert socket ownership transfers and source is destroyed. |
| NET-LX23 | MISSING | Move an initialized UDP adapter into a destroyed destination using local loopback; assert socket ownership transfers and source is destroyed. |
| NET-LX24 | TRACKED | Covered by NED-S15 in [the simulator audit](networking_event_dns_followup.md). |
| NET-LX25 | TRACKED | Covered by NED-S16 in [the simulator audit](networking_event_dns_followup.md). |
| NET-LX26 | MISSING | Move an initialized simulator into a destroyed destination while a deterministic delayed datagram is queued; assert pending order and underlying adapter binding transfer. (Canonical replacement for NED-S17.) |
| NET-LX27 | MISSING | Move from an uninitialized simulator into an initialized destination; expect lifecycle abort before destination state or queue changes. (Canonical replacement for NED-S18.) |
| NET-LX28 | MISSING | Move from a destroyed simulator into a distinct uninitialized destination; require successful destroyed-source propagation. Current implementation returns `FT_ERR_INVALID_STATE`, contrary to the lifecycle contract. State is not externally queryable on this class; an authorized test-only state observation seam is required to prove the destination ends D. (Canonical replacement for NED-S19.) |
| NET-LX30 | MISSING | Move an initialized message connection into an initialized destination; assert binding/id/generation transfer and source handle reset. |
| NET-LX31 | MISSING | Move an initialized UDP adapter into an initialized destination using local loopback; assert destination replaces prior socket ownership and source is destroyed. |
| NET-LX32 | MISSING | Move an initialized secure channel into itself; assert success/no-op and continued fixed-byte seal/open operation. |
| NET-LX33 | MISSING | Move an initialized handshake into itself; assert success/no-op and continued local hello operation. |
| NET-LX34 | MISSING | Move an initialized UDP adapter into itself using local loopback; assert success/no-op and descriptor remains valid. |
| NET-LX35 | MISSING | Move an initialized message connection into itself; assert success/no-op and its bound state remains usable. |
| NET-LX36 | MISSING | Move an uninitialized message transport into a distinct initialized destination; require lifecycle abort before the destination is destroyed. |
| NET-LX37 | MISSING | Move an uninitialized message connection into a distinct initialized destination; require lifecycle abort before the destination is destroyed. |
| NET-LX38 | MISSING | Move an uninitialized handshake into a distinct initialized destination; require lifecycle abort before the destination is destroyed. |
| NET-LX39 | MISSING | Move an uninitialized secure channel into a distinct initialized destination; require lifecycle abort before the destination is destroyed. |
| NET-LX40 | MISSING | Move an uninitialized UDP adapter into a distinct initialized destination; require lifecycle abort before the destination is destroyed. |
| NET-LX41 | MISSING | Move a destroyed message transport into a distinct uninitialized destination; require successful destroyed-source propagation and inspect resulting state through a test-visible lifecycle seam. |
| NET-LX42 | MISSING | Move a destroyed message connection into a distinct uninitialized destination; require successful destroyed-source propagation and inspect resulting state through a test-visible lifecycle seam. |
| NET-LX43 | MISSING | Move a destroyed handshake into a distinct uninitialized destination; require successful destroyed-source propagation and inspect resulting state through a test-visible lifecycle seam. |
| NET-LX44 | MISSING | Move a destroyed secure channel into a distinct uninitialized destination; require successful destroyed-source propagation and inspect resulting state through a test-visible lifecycle seam. |
| NET-LX45 | MISSING | Move a destroyed UDP adapter into a distinct uninitialized destination; require successful destroyed-source propagation and inspect resulting state through a test-visible lifecycle seam. |
| NET-LX46 | TRACKED | Covered by NED-S22 in [the simulator audit](networking_event_dns_followup.md). |
| NET-LX47 | TRACKED | Covered by NED-S23 in [the simulator audit](networking_event_dns_followup.md). |
| NET-LX48 | TRACKED | Covered by NED-S24 in [the simulator audit](networking_event_dns_followup.md). |

## Additional public receiver and argument states

Keep all lifecycle objects active except the object named in each row. U and D indicate a live default-constructed or explicitly destroyed object. The secure-channel initializer row uses an initialized receiver (I).

| ID | Status | Subject | Entry point | Required result |
|---|---|---|---|---|
| NET-LP01-U | MISSING | Transport receiver in U | `accept(1)` | Abort before connection lookup or command publication. |
| NET-LP01-D | MISSING | Transport receiver in D | `accept(1)` | Abort before connection lookup or command publication. |
| NET-LP02-U | MISSING | Transport receiver in U | `reject(1, APPLICATION)` | Abort before connection lookup or command publication. |
| NET-LP02-D | MISSING | Transport receiver in D | `reject(1, APPLICATION)` | Abort before connection lookup or command publication. |
| NET-LP03-U | MISSING | Transport receiver in U | `connect_peer(ticket, handle)` | Pass a valid local ticket and prepared output. Abort before the unsupported-overload return. |
| NET-LP03-D | MISSING | Transport receiver in D | `connect_peer(ticket, handle)` | Pass a valid local ticket and prepared output. Abort before the unsupported-overload return. |
| NET-LP04-U | MISSING | Transport receiver in U | `connect_peer(ticket, verifier, handle)` | Use a cooperative verifier and valid local ticket. Abort before invoking the verifier or touching the handle. |
| NET-LP04-D | MISSING | Transport receiver in D | `connect_peer(ticket, verifier, handle)` | Use a cooperative verifier and valid local ticket. Abort before invoking the verifier or touching the handle. |
| NET-LP05-U | MISSING | Transport receiver in U | `dispatch_callbacks()` | Abort before any callback dispatch. |
| NET-LP05-D | MISSING | Transport receiver in D | `dispatch_callbacks()` | Abort before any callback dispatch. |
| NET-LP06-U | MISSING | Transport receiver in U | `export_observability()` | Abort before publication to the metrics registry. |
| NET-LP06-D | MISSING | Transport receiver in D | `export_observability()` | Abort before publication to the metrics registry. |
| NET-LP07-U | MISSING | Connection receiver in U | `bind(transport, id)` | Pass a live initialized transport. Abort before changing the binding. |
| NET-LP07-D | MISSING | Connection receiver in D | `bind(transport, id)` | Pass a live initialized transport. Abort before changing the binding. |
| NET-LP08-U | MISSING | Transport argument in U | `bind(transport, id)` | Use an initialized connection and a live non-null argument. Abort before reading generation or replacing the binding. |
| NET-LP08-D | MISSING | Transport argument in D | `bind(transport, id)` | Use an initialized connection and a live non-null argument. Abort before reading generation or replacing the binding. |
| NET-LP09-U | MISSING | SocketConfig argument in U | `networking_udp_datagram_io::initialize(config)` | Use a fresh destination and valid loopback settings for the sibling fixture. Abort before copying configuration or opening a socket. |
| NET-LP09-D | MISSING | SocketConfig argument in D | `networking_udp_datagram_io::initialize(config)` | Use a fresh destination and valid loopback settings for the sibling fixture. Abort before copying configuration or opening a socket. |
| NET-LP10-U | MISSING | Simulator receiver in U | `advance(1)` | Abort before updating the simulated clock. |
| NET-LP10-D | MISSING | Simulator receiver in D | `advance(1)` | Abort before updating the simulated clock. |
| NET-LP11 | MISSING | Secure channel receiver in I | `initialize(key, key_length, iv, iv_length)` | Invoke this public overload with fixed valid local key and IV buffers after successful setup. Require duplicate-initialize abort. NET-T04 uses the directional entry point. |

The handle-producing connect and lookup APIs intentionally bind or initialize their output, and transport thread safety can be enabled before initialization (covered by the existing optional thread safety body). Preserve no-worker shutdown and mutex cleanup on inactive owners because destroy and partial setup paths rely on them. The polymorphic datagram interface has no readiness contract. Production accepts both immediately usable implementations and lifecycle-owning subclasses through the same abstract reference. Keep concrete argument state enforcement at these abstract boundaries for design review rather than assuming an inherited state field or triggering a virtual I/O operation for validation.

## Resource failure overlap and exact count

Ordinary local resource-failure evidence already exists and is not duplicated as missing work here: transport initialization allocation failure is covered by `test_networking_message_transport_allocation_failure_is_transactional`; handshake derivation state failure and secret clearing by `test_networking_handshake_state_failure_is_transactional`; secure output allocation retry and rotation/move rollback by `test_networking_secure_channel_retries_after_output_allocation_failure`, `test_networking_secure_channel_combined_rotation_is_transactional`, `test_networking_secure_channel_receive_rotation_is_transactional`, and `test_networking_secure_channel_move_failure_preserves_source`. The simulator script queue hook has a status-only body; NED-S22 strengthens its transactional assertions, while NED-S23 covers the separate pending datagram queue site and NED-S24 covers local underlying receive failure. A separate adapter initialization failure case should be added only if a deterministic local socket setup failure seam is confirmed in the native Windows test harness.

The six duplicate-initialize cases NET-T01–NET-T06 remain in [networking_socket_transport.md](networking_socket_transport.md) and are excluded. Existing transport reinitialize/stale-handle and move-invalidates-handles bodies are coverage, not missing IDs. No malicious wire inputs, packet mutation, or exploit workflow is proposed.

For `networking_received_message`, current positive message suites routinely receive into a default-constructed output; `receive_message_locked` assigns scalar fields then calls `message.payload.move(stored_message->payload)`, which initializes/transfers into the U output. This argument-state success path is covered and is not counted again. `get_state`, `get_id`, handshake state/role/peer-id queries, transport worker/thread-safety queries, passive descriptor queries, and key-epoch getters are treated as safe query exceptions.

**Count:** 104 original public receiver-state cases, 42 state and transfer cases, and 21 additional public boundary cases give **167 unique MISSING lifecycle cases**. Five simulator aliases remain in the table for traceability. The six destroyed-source propagation rows now state the AGENTS-required result; current source returns `FT_ERR_INVALID_STATE` and classes without test-visible lifecycle state need a test-only observation seam. Previously accepted NET-T01–T06 are excluded from this file; see the overlap note above.
