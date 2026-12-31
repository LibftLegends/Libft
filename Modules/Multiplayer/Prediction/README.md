# Multiplayer/Prediction

[prediction_reconcile](prediction.hpp) starts from an authoritative
[replica](../Replication/README.md) and reapplies unacknowledged inputs.
Record nonzero ticks in strictly increasing order. Include a zero action
mask for idle ticks. Entries through the confirmed tick are skipped.
A gap in later ticks rejects the history before the first callback.

Use a deterministic game callback to update the 64 fields for one tick.
It may read the game context but should avoid externally visible effects
such as playing a sound twice. The caller owns history and context.
Only success publishes the complete predicted replica. Callback failures
propagate unchanged. A missing step is valid when no replay is needed.
Output can alias the authoritative replica, though keeping both makes
later corrections easier.

See the [consumer](../../../Test/Reference/test_multiplayer_prediction.cpp).
Run `make Multiplayer/Prediction` and `make test-Multiplayer-Prediction`.
