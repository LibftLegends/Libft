# CardGame/Turn

Run match commands and turn transitions.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [card_game.hpp](card_game.hpp) |
| Direct gameplay dependencies | [CardGame/Board](../../CardGame/Board/README.md), [CardGame/Choice](../../CardGame/Choice/README.md), [CardGame/Deck](../../CardGame/Deck/README.md), [CardGame/Effect](../../CardGame/Effect/README.md) |
| Build | `make CardGame/Turn` |
| Default archive | `build/features/CardGame/Turn.a` |
| Focused tests | `make test-CardGame-Turn` |

See the [CardGame overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Consuming host intents

Register intent schemas before starting the match. A callback appends an
intent to its operation buffer. The engine publishes it only after the
event resolution succeeds.

1. Read the queue head with `peek_pending_host_intent`. Keep its sequence
   and originating request ID with the host's acceptance record.
2. Check that record before applying a host-side effect. Replaying a command
   can invoke the same callback again.
3. After accepting the effect, pass the head sequence to
   `acknowledge_host_intent`. A different sequence returns
   `FT_ERR_INVALID_STATE`. An empty queue returns `FT_ERR_NOT_FOUND`.

Snapshots and deltas preserve pending intents. A request ID of zero can
occur outside submitted actions, so the request ID alone cannot distinguish
all deliveries. See the [host intent tests](../../../Test/Test/test_card_game_host_intents.cpp)
and [snapshot tests](../../../Test/Test/test_card_game_host_intent_snapshot_delta.cpp).

Use `python -B tools/build_signature_catalog.py --engine card_game_engine::submit_host_action`
from the Libft root to look up a method and its examples.
