# Multiplayer/Session

[ft_multiplayer_session](session.hpp) is a single-threaded host roster for
1 to 64 players. Initialize with capacity. Pass nonzero authenticated IDs
to join and keep the returned handles local. Resolve an incoming action
with identify. Reused slots never revive an old handle.

Call set_ready in the lobby and start with the minimum player count.
Everyone present must be ready. While playing, players can leave but new
joins and ready changes are rejected. The last departure returns to the
lobby. Finish keeps the roster and clears readiness for a rematch.
Move transfers the roster, handles and phase. Destroy releases the slots.
See the [consumer](../../../Test/Reference/test_multiplayer_session.cpp).

Run `make Multiplayer/Session` and `make test-Multiplayer-Session`.
