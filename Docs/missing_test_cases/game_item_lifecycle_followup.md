# `game_item` and `game_item_modifier` Lifecycle Follow-up

**Implemented 81/81**  The [first batch](game_cardgame_1000_implementation_batch.md) covered GILF-01 through GILF-17. GILF-18 was already covered. The [item batch](game_spatial_inventory_regression_batch.md) covers GILA-01 through GILA-64 and corrects 44 fixtures.

Bounded lifecycle audit of `Modules/Game/game_item.{hpp,cpp}` and the directly relevant lifecycle FT_TEST bodies. The two receivers are audited independently: `game_item` and `game_item_modifier`. Serialization, inventory behavior, character snapshots, and ordinary item-value coverage are outside this note. Read `Libft/AGENTS.md` and the complete neighboring lifecycle test bodies. No source or tests were changed or run.

## Existing lifecycle bodies inspected

- `test_game_item_lifecycle.cpp`, `test_game_item_lifecycle_additional.cpp`, `test_game_item_lifecycle_uninitialised_basic.cpp`, `test_game_item_lifecycle_uninitialised_modifiers.cpp`, and `test_game_item_lifecycle_uninitialised_remaining.cpp`.
- `test_game_item_modifier_lifecycle.cpp`, `test_game_item_modifier_lifecycle_additional.cpp`, and `test_game_item_modifier_lifecycle_uninitialised.cpp`.
- `test_game_lifecycle_helpers.hpp` and the native/Unix abort branches in `Test/test_internal.hpp`.

The existing uninitialised bodies reveal a naming trap: several registrations ending in `_is_safe` assert `expect_game_lifecycle_sigabrt(...) == 1`, which means they require an abort. The eight modifier-object getter/setter registrations expect abort but can reach a nested modifier guard. Their fixture and diagnostic need to identify the item receiver. The other registrations show 36 ordinary-operation and thread-safety-enable expectations that require correction. Keep no-mutex cleanup and the state-only is-thread-safe query valid: both are useful during explicit lifecycle transitions. This is a body-level correction, not a new independent test.

## Existing-body corrections

| Scope | Corrections | Evidence |
|---|---:|---|
| `game_item` uninitialised value access | 30 | `uninitialised_basic` has 14 scalar/stack API bodies; `uninitialised_modifiers` has 16 modifier ID/value getters/setters. Each currently expects no abort. |
| `game_item` uninitialised thread-safety enable | 1 | Correct the enable operation. Keep no-mutex cleanup and the safety query valid. |
| `game_item_modifier` uninitialised value access | 4 | Its uninitialised lifecycle body expects no abort from get/set ID and get/set value. |
| `game_item_modifier` uninitialised thread-safety enable | 1 | Correct the enable operation. Keep no-mutex cleanup and the safety query valid. |
| **Total assertion corrections** | **36** | Change expected abort outcome to match the authoritative lifecycle precondition; ensure the production entry points guard state first. |

Eight modifier-object U receiver registrations also require fixture evidence changes. Initialize setter inputs, and assert the item receiver diagnostic so a nested source failure cannot satisfy the expected abort. Rename them to match the verified expectation. The same eight registrations are counted once.

## Missing independent lifecycle cases

Each row below is one FT_TEST registration. Do not collapse distinct overloads into a single indirect fixture: each invocation must exercise the named public receiver and overload.

| ID | Receiver / entry point | Missing case | Progress |
|---|---|---|---|
| GILF-01 | `game_item::initialize(const game_item&)` | Copy from a destroyed source; destination ends destroyed and call returns success per the source-state propagation contract. | IMPLEMENTED |
| GILF-02 | `game_item::initialize(game_item&&)` | Move-initialize from a destroyed source; destination ends destroyed and call returns success. | IMPLEMENTED |
| GILF-03 | `game_item::move(game_item&)` | Explicit move from a destroyed source; destination ends destroyed and call returns success. | IMPLEMENTED |
| GILF-04 | `game_item::initialize(const game_item&)` | Initialize an already-initialised destination from a distinct initialized source; assert source values copied and destination replaced. | IMPLEMENTED |
| GILF-05 | `game_item::initialize(game_item&&)` | Move-initialize an already-initialised destination from a distinct initialized source; assert destination values and source's documented moved-from/destroyed state. | IMPLEMENTED |
| GILF-06 | `game_item::move(game_item&)` | Explicitly move into an already-initialised destination; assert destination replacement and source state. | IMPLEMENTED |
| GILF-07 | `game_item::initialize(const game_item&)` | Self-copy initialize is a no-op success and preserves values/state. | IMPLEMENTED |
| GILF-08 | `game_item::initialize(game_item&&)` | Self move-initialize is a no-op success and preserves values/state. | IMPLEMENTED |
| GILF-09 | `game_item::move(game_item&)` | Self `move` is a no-op success and preserves values/state. | IMPLEMENTED |
| GILF-10 | `game_item_modifier::initialize(const game_item_modifier&)` | Copy from a destroyed source; destination ends destroyed and call returns success. | IMPLEMENTED |
| GILF-11 | `game_item_modifier::initialize(game_item_modifier&&)` | Move-initialize from a destroyed source; destination ends destroyed and call returns success. | IMPLEMENTED |
| GILF-12 | `game_item_modifier::move(game_item_modifier&)` | Explicit move from a destroyed source; destination ends destroyed and call returns success. | IMPLEMENTED |
| GILF-13 | `game_item_modifier::initialize(const game_item_modifier&)` | Initialize an already-initialised destination from a distinct initialized source; assert source remains intact and destination is replaced. | IMPLEMENTED |
| GILF-14 | `game_item_modifier::initialize(game_item_modifier&&)` | Move-initialize an already-initialised destination from a distinct initialized source; assert destination values and source state. | IMPLEMENTED |
| GILF-15 | `game_item_modifier::move(game_item_modifier&)` | Explicitly move into an already-initialised destination; assert destination replacement and source state. | IMPLEMENTED |
| GILF-16 | `game_item_modifier::initialize(const game_item_modifier&)` | Self-copy initialize is a no-op success and preserves values/state. | IMPLEMENTED |
| GILF-17 | `game_item_modifier::initialize(game_item_modifier&&)` | Self move-initialize is a no-op success and preserves values/state. | IMPLEMENTED |
| GILF-18 | `game_item_modifier::move(game_item_modifier&)` | Self `move` is a no-op success and preserves values/state. | PREVIOUSLY COVERED |

`game_item_modifier::move(value)` self-move is already covered by two existing modifier lifecycle bodies (`self_move_is_safe` and `move_self_preserves_value`), so GILF-18 is not a request to add a duplicate modifier test. **Net missing cases: 17**; GILF-18 is recorded as covered and omitted from that total.

The destroyed-source cases must use initialized source objects that are then destroyed, not default-constructed sources. Default-constructed uninitialised sources already have separate abort tests for copy initialization, move initialization, and `move` on both receiver classes. The already-initialised destination cases must be separate by overload because the contract explicitly requires destination cleanup and return handling on each path. The current item tests do not cover those replacement/self cases; modifier tests cover explicit self-`move` only, not the two initialize overloads.

## Additional receiver and nested modifier cases

All cases use one native child operation with valid supporting values. Modifier getters intentionally copy-initialize their destination. Modifier setters take ordinary prepared inputs. A D argument to a setter can propagate D into an otherwise usable item through the internal copy initializer, so the setter needs its own argument guard.

| ID | Owner and operation | Fixture | Required result | Progress |
|---|---|---|---|---|
| GILA-01 | `game_item::get_max_stack` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-02 | `game_item::set_max_stack` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-03 | `game_item::get_stack_size` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-04 | `game_item::set_stack_size` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-05 | `game_item::add_to_stack` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-06 | `game_item::sub_from_stack` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-07 | `game_item::get_item_id` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-08 | `game_item::set_item_id` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-09 | `game_item::get_instance_id` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-10 | `game_item::set_instance_id` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-11 | `game_item::get_width` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-12 | `game_item::set_width` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-13 | `game_item::get_height` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-14 | `game_item::set_height` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-15 | `game_item::get_rarity` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-16 | `game_item::set_rarity` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-17 | `game_item::enable_thread_safety` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-18 | `game_item_modifier::get_id` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-19 | `game_item_modifier::set_id` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-20 | `game_item_modifier::get_value` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-21 | `game_item_modifier::set_value` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-22 | `game_item_modifier::enable_thread_safety` | receiver D | Require lifecycle abort before accessing state or acquiring resources. | IMPLEMENTED |
| GILA-23 | `game_item::get_modifier1` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-24 | `game_item::set_modifier1` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-25 | `game_item::get_modifier1_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-26 | `game_item::set_modifier1_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-27 | `game_item::get_modifier1_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-28 | `game_item::set_modifier1_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-29 | `game_item::set_modifier1` | input U | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-30 | `game_item::set_modifier1` | input D | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-31 | `game_item::get_modifier1` | destination D | Verify an initialized copy is produced, with exact ID and value and unchanged source. | IMPLEMENTED |
| GILA-32 | `game_item::get_modifier2` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-33 | `game_item::set_modifier2` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-34 | `game_item::get_modifier2_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-35 | `game_item::set_modifier2_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-36 | `game_item::get_modifier2_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-37 | `game_item::set_modifier2_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-38 | `game_item::set_modifier2` | input U | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-39 | `game_item::set_modifier2` | input D | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-40 | `game_item::get_modifier2` | destination D | Verify an initialized copy is produced, with exact ID and value and unchanged source. | IMPLEMENTED |
| GILA-41 | `game_item::get_modifier3` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-42 | `game_item::set_modifier3` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-43 | `game_item::get_modifier3_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-44 | `game_item::set_modifier3_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-45 | `game_item::get_modifier3_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-46 | `game_item::set_modifier3_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-47 | `game_item::set_modifier3` | input U | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-48 | `game_item::set_modifier3` | input D | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-49 | `game_item::get_modifier3` | destination D | Verify an initialized copy is produced, with exact ID and value and unchanged source. | IMPLEMENTED |
| GILA-50 | `game_item::get_modifier4` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-51 | `game_item::set_modifier4` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-52 | `game_item::get_modifier4_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-53 | `game_item::set_modifier4_id` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-54 | `game_item::get_modifier4_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-55 | `game_item::set_modifier4_value` | receiver D | Use an initialized input or output for the object overload. Require abort at the owner guard. | IMPLEMENTED |
| GILA-56 | `game_item::set_modifier4` | input U | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-57 | `game_item::set_modifier4` | input D | Use a populated live item. Require abort before locking or modifying its nested modifier. | IMPLEMENTED |
| GILA-58 | `game_item::get_modifier4` | destination D | Verify an initialized copy is produced, with exact ID and value and unchanged source. | IMPLEMENTED |
| GILA-59 | `game_item::get_instance_id` | receiver U | Require abort on the fresh item. | IMPLEMENTED |
| GILA-60 | `game_item::set_instance_id` | receiver U | Require abort on the fresh item. | IMPLEMENTED |
| GILA-61 | `game_item::enable_thread_safety` | mutex allocation fails | Deny the exact outer mutex allocation. Require no publication and successful retry. | IMPLEMENTED |
| GILA-62 | `game_item::enable_thread_safety` | native mutex creation fails | Allow wrapper allocation, consume native failure hook, verify cleanup and retry. | IMPLEMENTED |
| GILA-63 | `game_item_modifier::enable_thread_safety` | mutex allocation fails | Deny the exact outer mutex allocation. Require no publication and successful retry. | IMPLEMENTED |
| GILA-64 | `game_item_modifier::enable_thread_safety` | native mutex creation fails | Allow wrapper allocation, consume native failure hook, verify cleanup and retry. | IMPLEMENTED |

## Native Windows and fixture notes

Use the native child abort fixture with constructed item and modifier objects. Replace zeroed raw storage in existing fixture helpers before relying on their lifecycle assertions. For ownership transfers, create actual D sources by successful initialize and destroy.

**Original audit count.** 81 missing lifecycle cases, including 17 transition cases and 64 exact receiver, argument and mutex-failure cases. GILF-18 is already covered. There are 44 existing-body corrections including eight fixture and naming corrections.
