# Multiplayer/Synchronisation

[synchronisation.hpp](synchronisation.hpp) estimates a remote tick and selects
an interpolation pair. All counters must use the same fixed tick rate.
Start with `ft_tick_sync clock = {};` and reset on reconnect.

Use sync_observe with local send and receipt ticks and the server tick
at reply. Immediate replies and symmetric latency are assumed. Half of
the round trip is added to the server tick, rounding down. Old requests,
duplicate receipts and backwards estimates leave the last sample intact.

Pass a strictly increasing array of received snapshot ticks to sync_playback.
It advances the estimate by elapsed local ticks and subtracts a playback
delay, saturating at zero. Outside the available range it holds the nearest
snapshot. Exact samples return two identical indices and zero fraction.
Interpolate continuous fields between indices with the returned fraction.
Errors preserve the prior output. No array or network connection is retained.

Run `make Multiplayer/Synchronisation` and `make test-Multiplayer-Synchronisation`.
