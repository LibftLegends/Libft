# Game/Inventory

Store items and enforce inventory capacity and weight constraints.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [inventory.hpp](inventory.hpp), [item.hpp](item.hpp) |
| Direct gameplay dependencies | None |
| Build | `make Game/Inventory` |
| Default archive | `build/features/Game/Inventory.a` |
| Focused tests | `make test-Game-Inventory` |

See the [crafting example](../../../Examples/crafting/main.cpp) for initialization and error handling.

See the [Game overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Selecting an item safely

Use `get_snapshot` for a display or a crafting query. Its values remain
usable after the inventory changes. For a live item, call
`copy_item_at_revision` with the selected slot and the revision from that
view. On `FT_ERR_INVALID_STATE`, refresh the view before selecting again.
On success the caller owns the returned shared-pointer wrapper. Delete the
wrapper after use. The underlying item is shared.

## Retrying a transfer

Capture both inventory revisions before submitting a positive quantity.
Use the scoped `transfer_to` overload for independent request streams.
An exact retry must preserve the scope, nonzero transaction ID, destination,
slot, quantity and both original revisions. Changing those parameters under
the same key is rejected. The overload without a transaction ID offers no
retry protection.

The source inventory caches up to 4,096 transfer requests in memory.
A full cache rejects new keys with `FT_ERR_FULL`. Restoring a value snapshot
retains that cache. Reinitializing the owner or restarting the process loses
the retry history. Keep a durable journal in the game if requests can be
retried across restarts.

See [request replay](../../../Test/Test/test_game_inventory_request_replay.cpp)
and [transaction tests](../../../Test/Test/test_game_inventory_transaction.cpp).
