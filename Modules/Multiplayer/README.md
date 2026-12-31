# Multiplayer

Host-owned session and state updates. The host chooses the transport
and authenticates peers before submitting gameplay commands.

| Feature | Responsibility |
| --- | --- |
| [Session](Session/README.md) | Track player handles, readiness, round starts, departures and rematches. |
| [Replication](Replication/README.md) | Encode and apply full snapshots and acknowledged state deltas. |
| [Synchronisation](Synchronisation/README.md) | Estimate server ticks and interpolate delayed snapshots. |
| [Prediction](Prediction/README.md) | Reapply unacknowledged inputs after an authoritative correction. |
| [Matchmaking](Matchmaking/README.md) | Match the oldest eligible ticket by mode, mutual tolerance and nearest rating. |
