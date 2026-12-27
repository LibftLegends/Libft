# Game inventory destroyed-state cases and fixture repairs

**Completed**  All four destroyed-state cases and 23 fixture corrections passed. [Batch evidence](game_spatial_inventory_regression_batch.md)

## Four missing registrations

For each case, construct an inventory normally, initialize it, destroy it, and verify those setup calls succeeded. The abort operation must run on that same live C++ object in the Libft destroyed state. [game_inventory.cpp](../../Modules/Game/game_inventory.cpp) contains the guards and the [public header](../../Modules/Game/game_inventory.hpp) identifies the test-only const overload.

| Case | Expected operation | Fixture requirements |
|---|---|---|
| GAME-L05a | `get_capacity()` aborts in state D before returning capacity. | Keep the constructed owner outside the abort callback. Its guard precedes any resource acquisition. |
| GAME-L06a | `get_items() const` aborts in state D before returning its map reference. | Bind a `const game_inventory &` so overload resolution reaches the intended test-build method. Mutable access remains GI-D01. |
| GAME-L07a | `add_item(item)` aborts in state D before item validation and before inventory mutation. | The caller owns a valid item. The receiver guard runs before the staged inventory is constructed. |
| GAME-L08a | `resize(12)` aborts in state D before the lock or capacity update. | Keep the owner outside the abort callback, and call only the guarded method inside it. |

The [destroyed operations](../../Test/Test/test_game_inventory_destroyed_operations.cpp) cover these four historical IDs one for one, with separate registrations for the fresh state.

## Existing registrations repaired

The 23 fixtures below use constructed C++ objects and the [guard fixture](../../Test/Test/test_lifecycle_guard_fixture.hpp). Owners, input handles and output containers stay alive in the caller through the abort check.

| File | Repaired registrations | Count |
|---|---|---:|
| [Uninitialized inventory lifecycle](../../Test/Test/test_game_inventory_lifecycle_uninitialised.cpp) | Mutable `get_items`, `get_capacity`, `resize`, `get_used`, `set_used_slots`, `is_full`, `get_weight_limit`, `set_weight_limit`, `get_current_weight`, `set_current_weight` | 10 |
| [Remaining uninitialized operations](../../Test/Test/test_game_inventory_lifecycle_uninitialised_remaining.cpp) | Const `get_items`, `add_item`, `remove_item`, `count_item`, `has_item`, `count_rarity`, `has_rarity`, `get_error`, `get_error_str` | 9 |
| [Additional lifecycle](../../Test/Test/test_game_inventory_lifecycle_additional.cpp) | Duplicate initialize, copy initialize from an uninitialized source, rvalue initialize from an uninitialized source, and `move` from an uninitialized source | 4 |

The [default destroy and destructor test](../../Test/Test/test_game_uninitialized_destroy_behavior.cpp) calls `destroy` on a constructed inventory and uses placement construction before calling the destructor in its separate probe. That registration is outside the raw-storage count above.

The duplicate initialize test checks the first call before invoking the abort harness. The copy and move tests keep both owners in the test frame. Snapshot, insertion and transfer guards now run before the method creates nontrivial local objects. This removes the destructor hazard that originally prompted the Windows child-process recommendation. The Windows tests observe the abort signal and any asserted caller state. They do not check diagnostic text.

The additional lifecycle file now registers `test_game_inventory_resize_from_default_capacity`. The core test retains `test_game_inventory_resize_updates_capacity`. The rename adds no registration.
