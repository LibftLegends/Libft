# CardGame/Replay

Record and replay match commands.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [replay.hpp](replay.hpp) |
| Direct gameplay dependencies | [CardGame/Turn](../../CardGame/Turn/README.md) |
| Build | `make CardGame/Replay` |
| Default archive | `build/features/CardGame/Replay.a` |
| Focused tests | `make test-CardGame-Replay` |

See the [CardGame overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Choosing a replay view

Keep a full-information replay for recovery. To prepare a viewer copy,
call `project_player_view` on that replay with a nonzero viewer ID and a
separate output object. Projection failure preserves the previous output.
If your game numbers players from zero, map those IDs to the replay's
viewer IDs explicitly. Calling `replay_into` on a player projection returns
`FT_ERR_PERMISSION_DENIED`.

For an in-memory round trip, call `serialized_size`, allocate that many
bytes, then pass the actual size written by `serialize` to `deserialize`.
For a file round trip, check both `save_file` and `load_file` results.
See the [projection and persistence tests](../../../Test/Test/test_card_game_replay.cpp).

Command replay runs callbacks again. Keep durable records of accepted
[host intents](../Turn/README.md) to avoid repeating external effects.
