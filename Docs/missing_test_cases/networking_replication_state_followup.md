# Networking replication lifecycle boundaries

[Networking replication arguments draft registrations](networking_rep_arguments_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking replication owners draft registrations](networking_rep_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking replication receivers draft registrations](networking_rep_receivers_drafts.md) are awaiting compilation and execution. The original audit follows.

The [replication operation checklist](networking_replication_followup.md) owns ordinary revision and budget outcomes. This companion covers lifecycle receiver and argument states separately. Use cooperative in-memory fixtures and the [native lifecycle child fixture](errno_diagnostic_cases.md). U is default uninitialized. D is explicitly destroyed. All other owners and arguments must be valid.

## Receiver aborts

RC rows exercise the replication client, RR the revision tracker, and RW the retention window. Each row asserts a receiver diagnostic and abort before an operation, callback, or return of a state-dependent value. These ordinary revision and readiness accessors read live object state. For post-destroy checks use test-visible lifecycle and ownership fields.

| ID | Status | Method | Receiver |
|---|---|---|---|
| NET-RC-01-U | MISSING | `set_callbacks` | U |
| NET-RC-01-D | MISSING | `set_callbacks` | D |
| NET-RC-02-U | MISSING | `reset_budget` | U |
| NET-RC-02-D | MISSING | `reset_budget` | D |
| NET-RC-03-U | MISSING | `apply_snapshot` | U |
| NET-RC-03-D | MISSING | `apply_snapshot` | D |
| NET-RC-04-U | MISSING | `apply_block_delta` | U |
| NET-RC-04-D | MISSING | `apply_block_delta` | D |
| NET-RC-05-U | MISSING | `apply_light_delta` | U |
| NET-RC-05-D | MISSING | `apply_light_delta` | D |
| NET-RC-06-U | MISSING | `get_block_revision` | U |
| NET-RC-06-D | MISSING | `get_block_revision` | D |
| NET-RC-07-U | MISSING | `get_light_revision` | U |
| NET-RC-07-D | MISSING | `get_light_revision` | D |
| NET-RC-08-U | MISSING | `get_snapshot_generation` | U |
| NET-RC-08-D | MISSING | `get_snapshot_generation` | D |
| NET-RC-09-U | MISSING | `is_snapshot_ready` | U |
| NET-RC-09-D | MISSING | `is_snapshot_ready` | D |
| NET-RR-01-U | MISSING | `accept_snapshot` | U |
| NET-RR-01-D | MISSING | `accept_snapshot` | D |
| NET-RR-02-U | MISSING | `can_accept_snapshot` | U |
| NET-RR-02-D | MISSING | `can_accept_snapshot` | D |
| NET-RR-03-U | MISSING | `accept_block_delta` | U |
| NET-RR-03-D | MISSING | `accept_block_delta` | D |
| NET-RR-04-U | MISSING | `can_accept_block_delta` | U |
| NET-RR-04-D | MISSING | `can_accept_block_delta` | D |
| NET-RR-05-U | MISSING | `accept_light_delta` | U |
| NET-RR-05-D | MISSING | `accept_light_delta` | D |
| NET-RR-06-U | MISSING | `can_accept_light_delta` | U |
| NET-RR-06-D | MISSING | `can_accept_light_delta` | D |
| NET-RR-07-U | MISSING | `get_block_revision` | U |
| NET-RR-07-D | MISSING | `get_block_revision` | D |
| NET-RR-08-U | MISSING | `get_light_revision` | U |
| NET-RR-08-D | MISSING | `get_light_revision` | D |
| NET-RR-09-U | MISSING | `get_snapshot_generation` | U |
| NET-RR-09-D | MISSING | `get_snapshot_generation` | D |
| NET-RR-10-U | MISSING | `is_snapshot_ready` | U |
| NET-RR-10-D | MISSING | `is_snapshot_ready` | D |
| NET-RW-01-U | MISSING | `append_revision` | U |
| NET-RW-01-D | MISSING | `append_revision` | D |
| NET-RW-02-U | MISSING | `acknowledge` | U |
| NET-RW-02-D | MISSING | `acknowledge` | D |
| NET-RW-03-U | MISSING | `can_replay_from` | U |
| NET-RW-03-D | MISSING | `can_replay_from` | D |
| NET-RW-04-U | MISSING | `needs_snapshot` | U |
| NET-RW-04-D | MISSING | `needs_snapshot` | D |
| NET-RW-05-U | MISSING | `get_oldest_revision` | U |
| NET-RW-05-D | MISSING | `get_oldest_revision` | D |
| NET-RW-06-U | MISSING | `get_latest_revision` | U |
| NET-RW-06-D | MISSING | `get_latest_revision` | D |
| NET-RW-07-U | MISSING | `get_acknowledged_revision` | U |
| NET-RW-07-D | MISSING | `get_acknowledged_revision` | D |
| NET-RW-08-U | MISSING | `get_retained_count` | U |
| NET-RW-08-D | MISSING | `get_retained_count` | D |

## Argument aborts

Each row requires an argument-state diagnostic and abort before any setup, callback or output mutation. For client application cases, seed valid existing revisions and use an otherwise valid next update. For sender cases, use the test transport's memory endpoints. The sender itself is a documented stateless utility, and envelopes, cursors and budgets are metadata records.

| ID | Status | Public operation | Argument | State |
|---|---|---|---|---|
| NET-RARG-01-U | MISSING | `send_reliable_control` | connection | U |
| NET-RARG-01-D | MISSING | `send_reliable_control` | connection | D |
| NET-RARG-02-U | MISSING | `send_reliable_control` | payload | U |
| NET-RARG-02-D | MISSING | `send_reliable_control` | payload | D |
| NET-RARG-03-U | MISSING | `send_reliable_delta` | connection | U |
| NET-RARG-03-D | MISSING | `send_reliable_delta` | connection | D |
| NET-RARG-04-U | MISSING | `send_reliable_delta` | payload | U |
| NET-RARG-04-D | MISSING | `send_reliable_delta` | payload | D |
| NET-RARG-05-U | MISSING | `send_reliable_snapshot` | connection | U |
| NET-RARG-05-D | MISSING | `send_reliable_snapshot` | connection | D |
| NET-RARG-06-U | MISSING | `send_reliable_snapshot` | payload | U |
| NET-RARG-06-D | MISSING | `send_reliable_snapshot` | payload | D |
| NET-RARG-07-U | MISSING | `send_unreliable_sequenced` | connection | U |
| NET-RARG-07-D | MISSING | `send_unreliable_sequenced` | connection | D |
| NET-RARG-08-U | MISSING | `send_unreliable_sequenced` | payload | U |
| NET-RARG-08-D | MISSING | `send_unreliable_sequenced` | payload | D |
| NET-RARG-09-U | MISSING | `networking_replication_envelope_serialize` | buffer | U |
| NET-RARG-09-D | MISSING | `networking_replication_envelope_serialize` | buffer | D |
| NET-RARG-10-U | MISSING | `networking_replication_envelope_deserialize` | buffer | U |
| NET-RARG-10-D | MISSING | `networking_replication_envelope_deserialize` | buffer | D |
| NET-RARG-11-U | MISSING | `networking_replication_decode_message` | message | U |
| NET-RARG-11-D | MISSING | `networking_replication_decode_message` | message | D |
| NET-RARG-12-U | MISSING | `networking_replication_decode_message` | destination payload | U |
| NET-RARG-12-D | MISSING | `networking_replication_decode_message` | destination payload | D |
| NET-RARG-13-U | MISSING | `networking_replication_hash_payload` | payload | U |
| NET-RARG-13-D | MISSING | `networking_replication_hash_payload` | payload | D |
| NET-RARG-14-U | MISSING | `networking_replication_peer_cursor_serialize` | buffer | U |
| NET-RARG-14-D | MISSING | `networking_replication_peer_cursor_serialize` | buffer | D |
| NET-RARG-15-U | MISSING | `networking_replication_peer_cursor_deserialize` | buffer | U |
| NET-RARG-15-D | MISSING | `networking_replication_peer_cursor_deserialize` | buffer | D |
| NET-RARG-16-U | MISSING | `apply_snapshot` | payload | U |
| NET-RARG-16-D | MISSING | `apply_snapshot` | payload | D |
| NET-RARG-17-U | MISSING | `apply_block_delta` | payload | U |
| NET-RARG-17-D | MISSING | `apply_block_delta` | payload | D |
| NET-RARG-18-U | MISSING | `apply_light_delta` | payload | U |
| NET-RARG-18-D | MISSING | `apply_light_delta` | payload | D |

## Initialization, cleanup and transfer

| ID | Status | Test case |
|---|---|---|
| NET-RL01 | MISSING | Initialize a live replication client again with valid identities and limits. Assert lifecycle abort before replacing the current revision tracker. |
| NET-RL02 | MISSING | Destroy a fresh replication client. Assert no-op success and unchanged uninitialized state. |
| NET-RL03 | MISSING | Initialize a live retention window again with a valid capacity. Assert lifecycle abort preserving the existing retained range. |
| NET-RL04 | MISSING | Destroy a fresh retention window. Assert no-op success and unchanged uninitialized state. |
| NET-RL05 | MISSING | Destroy a retention window twice. Assert the second call succeeds and leaves destroyed state stable. |
| NET-RL06 | MISSING | Reinitialize a destroyed retention window. Assert success, a clean retained range and the new maximum. |
| NET-RL07 | MISSING | Move from an uninitialized retention window into a distinct live destination. Assert source-state abort before the destination is modified. |
| NET-RL08 | MISSING | Move from a destroyed retention window into a live destination. Assert destroyed-state propagation. |
| NET-RL09 | MISSING | Move an initialized populated retention window into an initialized destination. Assert full transfer and destroyed source. |
| NET-RL10 | MISSING | Self-move a live retention window. Assert successful no-op preserving its range and acknowledgement. |
| NET-RL11 | MISSING | Initialize a live revision tracker again. Assert lifecycle abort before replacing its snapshot state. |
| NET-RL12 | MISSING | Destroy a fresh revision tracker. Assert successful no-op and unchanged uninitialized state. |
| NET-RL13 | MISSING | Destroy a revision tracker twice. Assert success and stable cleared destroyed state. |
| NET-RL14 | MISSING | Reinitialize a destroyed revision tracker. Assert zero revisions, cleared snapshot readiness, and subsequent successful ordinary snapshot acceptance. |
| NET-RL15 | MISSING | Move from a fresh revision tracker into a distinct live destination. Assert abort before changing destination. |
| NET-RL16 | MISSING | Move a destroyed revision tracker into a live destination. Assert successful destroyed-state propagation. |
| NET-RL17 | MISSING | Move an initialized revision tracker into an initialized destination. Assert replacement with the source revisions and source destruction. The existing move body uses a fresh destination. |
| NET-RL18 | MISSING | Self-move a live revision tracker. Assert no-op success and unchanged revisions. |

The status checks that currently return an ordinary error on an inactive receiver or payload need to be reconciled with the lifecycle contract. State assertions use actual initialized and explicitly destroyed fixtures. [Client](../../Modules/Networking/networking_replication_client.cpp), [revision tracker](../../Modules/Networking/networking_replication_revision_tracker.cpp), [retention window](../../Modules/Networking/networking_replication_retention_window.cpp), [protocol public declarations](../../Modules/Networking/networking_replication_protocol.hpp)

**Count.** 108 additional lifecycle cases. Native execution is pending.
