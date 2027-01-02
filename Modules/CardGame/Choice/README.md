# CardGame/Choice

Record and validate pending player choices.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [choices.hpp](choices.hpp) |
| Direct gameplay dependencies | [CardGame/Card](../../CardGame/Card/README.md) |
| Build | `make CardGame/Choice` |
| Default archive | `build/features/CardGame/Choice.a` |
| Focused tests | `make test-CardGame-Choice` |

See the [CardGame overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Resolving deadlines

Use one epoch clock for opening, choosing and expiring choices. With a
deadline of 10, an owner can still choose at epoch 9. At epoch 10 the
same call returns `FT_ERR_TIMEOUT`. A deadline of zero disables expiry.
Player ID zero is valid here.

Register each default as a real option. The ledger checks every expired
choice before committing any defaults. If a default is missing,
`resolve_expired` returns `FT_ERR_TIMEOUT` and leaves the choices pending.
If the configured default is nonzero and space remains, add that option
before retrying.

| Call | Count output |
| --- | --- |
| `card_game_choice_ledger::resolve_expired` | Optional |
| `card_game_engine::resolve_expired_choices` | Required |
| `card_game_choice_ledger::resolve_all_pending_to_default` | Required |
| `card_game_engine::resolve_all_pending_choices_to_default` | Required |

The last two calls can close the session before individual deadlines.
See the [deadline and rollback tests](../../../Test/Test/test_card_game_choices.cpp).
