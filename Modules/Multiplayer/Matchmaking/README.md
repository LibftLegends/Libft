# Multiplayer/Matchmaking

[matchmaking_select](matchmaking.hpp) finds one pair in a borrowed queue.
Use unique nonzero player IDs. A pair must share a mode and the absolute
rating gap must fit both tolerances. Among players with a compatible match,
the oldest ticket wins. Pick the closest eligible opponent, breaking ties
by queue time. Lower player IDs break equal timestamps.

The caller controls admission and can widen tolerance between calls.
Remove both tickets only after accepting the pair. The function leaves
the queue unchanged and uses constant storage and quadratic time.
Partition large queues by mode before calling. Invalid tickets, duplicate
players or no match leave the output unchanged.

Run `make Multiplayer/Matchmaking` and `make test-Multiplayer-Matchmaking`.
