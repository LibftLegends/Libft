# Game inventory destroyed-state cases and fixture repairs

## Four missing registrations

For each case, construct an inventory normally, initialize it, destroy it, and verify those setup calls succeeded. The abort operation must run on that same live C++ object in the Libft destroyed state. [game_inventory.cpp](../../Modules/Game/game_inventory.cpp) contains the guards and the [public header](../../Modules/Game/game_inventory.hpp) identifies the test-only const overload.

| Case | Expected operation | Fixture requirements |
|---|---|---|
| GAME-L05a | `get_capacity()` aborts in state D before returning capacity. | Keep the constructed owner outside the abort callback. Its guard precedes any resource acquisition. |
| GAME-L06a | `get_items() const` aborts in state D before returning its map reference. | Bind a `const game_inventory &` so overload resolution reaches the intended test-build method. Mutable access remains GI-D01. |
| GAME-L07a | `add_item(item)` aborts in state D before item validation and before inventory mutation. | Construct a valid item and owner. Use process isolation: `add_item_transactional` constructs a nontrivial local `game_inventory` before the guard, which makes the current Windows in-process jump unsuitable. The case requires confirmed entry into the operation followed by the expected abort. Parent state after a child abort cannot demonstrate absence of mutation in the child. |
| GAME-L08a | `resize(12)` aborts in state D before the lock or capacity update. | Keep the owner outside the abort callback, and call only the guarded method inside it. |

The named uninitialized-state tests target a different lifecycle state and have the fixture problem described below. The successful resize tests initialize their receivers and check capacity changes. A test-body search found no destroyed-state assertion for these four methods. The four registrations replace the four historical entries one-for-one. GAME-L07a has a native Windows fixture dependency.

## Existing registrations that need repair

[The Game helper](../../Test/Test/test_game_lifecycle_helpers.hpp) forwards to `test_expect_sigabrt_signal_uninitialised`. That helper calls the operation on zero-filled bytes without beginning the C++ object's lifetime. This affects both its POSIX and Windows implementations. The following file-level groups identify every affected inventory registration by the operation asserted in its body.

| File | Existing registrations to repair | Count |
|---|---|---:|
| [Uninitialized inventory lifecycle](../../Test/Test/test_game_inventory_lifecycle_uninitialised.cpp) | Mutable `get_items`, `get_capacity`, `resize`, `get_used`, `set_used_slots`, `is_full`, `get_weight_limit`, `set_weight_limit`, `get_current_weight`, `set_current_weight` | 10 |
| [Remaining uninitialized operations](../../Test/Test/test_game_inventory_lifecycle_uninitialised_remaining.cpp) | Const `get_items`, `add_item`, `remove_item`, `count_item`, `has_item`, `count_rarity`, `has_rarity`, `get_error`, `get_error_str` | 9 |
| [Additional lifecycle](../../Test/Test/test_game_inventory_lifecycle_additional.cpp) | Duplicate initialize, copy initialize from an uninitialized source, rvalue initialize from an uninitialized source, and `move` from an uninitialized source | 4 |

The [default destroy and destructor test](../../Test/Test/test_game_uninitialized_destroy_behavior.cpp) calls `destroy` on a constructed inventory and uses placement construction before calling the destructor in its separate probe. That registration is outside the raw-storage count above.

For duplicate initialize, assert the first initialize succeeds before invoking the abort harness. For copy and move source guards, keep both owners alive outside the callback. In the existing `add_item` case, the callback also creates a local shared pointer. Even moving that pointer into the caller's frame leaves the local staged inventory inside the product method, so this repair needs the same process isolation as GAME-L07a.

The four snapshot guards (GI-U01/02 and GI-D09/10), the two revisioned add guards (GI-U05 and GI-D13), and the twelve source/destination transfer guards (GI-U10–15 and GI-D19–24) also construct nontrivial local objects before aborting. These 18 existing missing cases keep their individual IDs and gain the same fixture dependency. The two snapshot overloads construct a snapshot containing a vector. The transfer implementation creates staged maps and a shared pointer before reaching either receiver guard.

On POSIX, the existing process-isolated helper can run a callback on an object that was actually constructed. For native Windows, use an isolated child fixture that verifies successful setup and operation entry and observes the abort without jumping across C++ destructors. That helper still needs implementation and verification. An existing raw-storage registration counts as one repair even when it also needs process isolation. These 23 fixture repairs are separate from the four missing registrations.

The two `test_game_inventory_resize_updates_capacity` bodies have the same registered name. Both are normal initialized capacity tests, and both are present because the registrar appends each entry. Give them unambiguous names during fixture maintenance so each can be selected individually. This naming issue adds no missing test case or raw-storage repair to this review.
