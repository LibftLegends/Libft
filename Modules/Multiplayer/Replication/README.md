# Multiplayer/Replication

[replication.hpp](replication.hpp) sends a caller-defined set of 64 unsigned
fields for one nonzero entity ID at increasing nonzero ticks. Agree on field
meaning and protocol version in the host. Send a full snapshot first with a
null baseline. Use the last acknowledged state as the baseline for deltas.
A later full snapshot recovers from missed updates.

The wire format starts with four little-endian 64-bit words holding ID,
baseline tick (zero for full), target tick and changed-field mask. Each set
bit contributes one 64-bit value in increasing field order. An unchanged
tick advance takes 32 bytes and a full snapshot takes 544. Give encode a
separate output buffer. The host owns transport and peer authorization.

Start the receiver with `ft_replica state = {};` and call replica_apply for
each complete message. Reset explicitly before changing IDs. Replays, gaps
in the delta chain and malformed messages preserve prior state. Encode
errors preserve the buffer and written count. See the [round trip](../../../Test/Reference/test_multiplayer_replication.cpp).

Run `make Multiplayer/Replication` and `make test-Multiplayer-Replication`.
