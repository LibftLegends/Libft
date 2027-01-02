# Game/Crafting

Prepare and commit recipes against an inventory.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [crafting.hpp](crafting.hpp), [data_catalog.hpp](data_catalog.hpp), [recipe_book.hpp](recipe_book.hpp) |
| Direct gameplay dependencies | [Game/Inventory](../../Game/Inventory/README.md) |
| Build | `make Game/Crafting` |
| Default archive | `build/features/Game/Crafting.a` |
| Focused tests | `make test-Game-Crafting` |

See the [crafting example](../../../Examples/crafting/main.cpp) for initialization and error handling.

See the [Game overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Committing a batch

Register item tags before recipes so each tagged ingredient resolves to
its accepted item IDs. For a station-specific recipe, register it locked,
assign its station once and then unlock it. Station zero means no station.

Use `query_recipe_at_station_snapshot` for a preview against one immutable
inventory revision. A preview consumes nothing. Before committing, initialize
a `game_crafting_prepared` and choose the transaction that fits the job.

| Job | Prepare | Commit |
| --- | --- | --- |
| Immediate craft | `prepare_craft` or `prepare_craft_at_station` | `commit_craft` rechecks inventory and applies inputs, primary output and byproducts together. |
| Timed processing | `prepare_processing_at_station` | `commit_processing_inputs` consumes inputs only. Keep the product plan for later delivery and handle output capacity at completion. |

If inventory changed, query and prepare again. A failed capacity check for
an immediate craft leaves inputs intact. For a unique single-item primary
output, the host may mint an instance ID at commit time. Keep that ID out of
the recipe template.

See the [prepared transaction tests](../../../Test/Test/test_game_crafting_prepared_transaction.cpp)
and [instance ID cases](../../../Test/Test/test_game_crafting_commit_craft_instance_id.cpp).
