# CardGame/Trigger

Resolve queued effects using the resolution stack.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [resolution_stack.hpp](resolution_stack.hpp) |
| Direct gameplay dependencies | [CardGame/Turn](../../CardGame/Turn/README.md) |
| Build | `make CardGame/Trigger` |
| Default archive | `build/features/CardGame/Trigger.a` |
| Focused tests | `make test-CardGame-Trigger` |

See the [CardGame overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Running a resolution pass

Choose the tie breaker and admission policy when initializing the stack.
Use distinct nonzero entry IDs. Call `begin_resolution`, pop ready entries
with `pop_next`, then call `end_resolution`. Higher numeric priority runs
first. Equal priorities follow the configured FIFO or LIFO order.

| Admission during a pass | Result of a valid push with space available |
| --- | --- |
| `CARD_GAME_RESOLUTION_CLOSED` | Returns `FT_ERR_PERMISSION_DENIED` |
| `CARD_GAME_RESOLUTION_OPEN_CURRENT_BATCH` | Competes for the next pop |
| `CARD_GAME_RESOLUTION_OPEN_DEFERRED` | Joins the heap at the next `begin_resolution` |

An empty ready queue returns `FT_ERR_EMPTY` even if `deferred_size()` is
positive. End the pass and begin another to process deferred work.
Calling `clear()` discards both queues and exits resolution.

The [ordering tests](../../../Test/Test/test_card_game_resolution_stack.cpp)
show the priority and tie cases.
