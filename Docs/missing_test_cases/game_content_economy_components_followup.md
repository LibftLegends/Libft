# Nested Catalog Component Lifecycle Follow-up

Scope: `game_data_catalog` and its four lifecycle-owned nested record types in `game_data_catalog.hpp`: `game_item_definition`, `game_recipe_blueprint`, `game_loadout_entry`, and `game_loadout_blueprint`. This ledger counts public operational methods by receiver state (`U` uninitialized, `D` destroyed). A cell is counted missing only when no registered `FT_TEST` body invokes that exact method/overload on that receiver state with the correct oracle. Lifecycle transition methods (`initialize`, `move`, `destroy`) are not included in this method-state subtotal; ordinary value validation/allocation failures are not included. `get_error`/`get_error_str` in D are valid diagnostic queries and require success assertions. Thread-safety methods are listed with the expected observed safe behavior where source lacks an abort guard.

## Existing registered body evidence

- Catalog U operational method bodies: `test_game_data_catalog_lifecycle_uninitialised.cpp` covers the six map getters, three registrations, three fetches, enable/disable/is-thread-safe, and both diagnostics. `test_game_data_catalog_lifecycle_abort_additional.cpp` adds a `get_items` U probe; its body is an alias-level assertion, not a substitute for any declared map getter overload.
- Catalog lifecycle/transition bodies: `test_game_data_catalog_lifecycle_additional.cpp`, `test_game_data_catalog_lifecycle_transition_additional.cpp`, and `test_game_data_catalog_lifecycle.cpp` cover initialization/move transitions, safe thread-safety cycle, retry and destruction. None assert the listed catalog operational methods against a destroyed receiver.
- Item-definition U bodies: `test_game_item_definition_lifecycle_uninitialised_basic.cpp` and `_remaining.cpp` cover all seven scalar getter/setter pairs, enable/disable/is-thread-safe, and both diagnostics. `test_game_item_definition_lifecycle_state.cpp` uses the uninitialized lifecycle helper for its remaining scalar/diagnostic/thread-safety probes; those names ending in `_aborts` are U-state probes, not D-state probes.
- Recipe-blueprint U bodies: `test_game_data_catalog_components_lifecycle_uninitialised.cpp` covers recipe/result IDs, both ingredient getters, ingredient setter, and `get_error`; `_uninitialised_remaining.cpp` covers enable/disable/is-thread-safe and both diagnostics. D bodies in `test_game_recipe_blueprint_destroyed_state.cpp` cover recipe/result ID getters/setters, mutable ingredients getter/setter, enable, and valid error/error-string reads. No D test invokes const `get_ingredients()`.
- Loadout-entry U bodies: `test_game_data_catalog_components_lifecycle_uninitialised.cpp` covers all three getter/setter pairs, enable/disable/is-thread-safe, and both diagnostics. The matrix file adds uninitialized-source copy/move and safe destroy cases. No public operational method is tested in D.
- Loadout-blueprint U bodies: `test_game_loadout_blueprint_lifecycle_uninitialised.cpp` covers loadout ID getter/setter, both entries getters, setter, enable/disable/is-thread-safe and both diagnostics. No public operational method is tested in D.

## Individually enumerated missing receiver-state assertions

Each row below is one missing assertion/test case. For scalar guarded methods, the expected result in D is a lifecycle abort. For `enable_thread_safety` and diagnostic reads, the expected D behavior follows the class implementation and lifecycle contract. `disable_thread_safety`/`is_thread_safe` do not require initialization in these component implementations; test the observed safe D result rather than expecting an abort.

### `game_data_catalog`: 17 missing cases

| # | Receiver | Public method / overload | Exact body spec / oracle |
|---:|:---:|---|---|
| 1 | D | `get_item_definitions()` mutable | `FT_TEST(test_game_data_catalog_get_item_definitions_destroyed_aborts)` |
| 2 | D | `get_item_definitions()` const | `FT_TEST(test_game_data_catalog_get_item_definitions_const_destroyed_aborts)` |
| 3 | D | `get_recipes()` mutable | `FT_TEST(test_game_data_catalog_get_recipes_destroyed_aborts)` |
| 4 | D | `get_recipes()` const | `FT_TEST(test_game_data_catalog_get_recipes_const_destroyed_aborts)` |
| 5 | D | `get_loadouts()` mutable | `FT_TEST(test_game_data_catalog_get_loadouts_destroyed_aborts)` |
| 6 | D | `get_loadouts()` const | `FT_TEST(test_game_data_catalog_get_loadouts_const_destroyed_aborts)` |
| 7 | D | `register_item_definition(definition)` | `FT_TEST(test_game_data_catalog_register_item_definition_destroyed_aborts)` |
| 8 | D | `register_recipe(recipe)` | `FT_TEST(test_game_data_catalog_register_recipe_destroyed_aborts)` |
| 9 | D | `register_loadout(loadout)` | `FT_TEST(test_game_data_catalog_register_loadout_destroyed_aborts)` |
| 10 | D | `fetch_item_definition(id, out)` | `FT_TEST(test_game_data_catalog_fetch_item_definition_destroyed_aborts)` |
| 11 | D | `fetch_recipe(id, out)` | `FT_TEST(test_game_data_catalog_fetch_recipe_destroyed_aborts)` |
| 12 | D | `fetch_loadout(id, out)` | `FT_TEST(test_game_data_catalog_fetch_loadout_destroyed_aborts)` |
| 13 | D | `enable_thread_safety()` | `FT_TEST(test_game_data_catalog_enable_thread_safety_destroyed_aborts)`; require abort before allocating a mutex |
| 14 | D | `disable_thread_safety()` | `FT_TEST(test_game_data_catalog_disable_thread_safety_destroyed_is_noop)`; assert success |
| 15 | D | `is_thread_safe()` | `FT_TEST(test_game_data_catalog_is_thread_safe_destroyed_is_false)`; assert false |
| 16 | D | `get_error()` | `FT_TEST(test_game_data_catalog_get_error_destroyed_is_valid)`; assert success/error value |
| 17 | D | `get_error_str()` | `FT_TEST(test_game_data_catalog_get_error_str_destroyed_is_valid)`; assert non-null string |

For abort probes, first initialize and destroy the catalog. Provide initialized source records and initialized output records so receiver state is the first failing condition. Catalog U operational cells are covered and not counted here.

### `game_item_definition`: 19 missing cases

| # | Receiver | Public method | Exact body spec / oracle |
|---:|:---:|---|---|
| 18 | D | `get_item_id()` | `FT_TEST(test_game_item_definition_get_item_id_destroyed_aborts)` |
| 19 | D | `set_item_id(id)` | `FT_TEST(test_game_item_definition_set_item_id_destroyed_aborts)` |
| 20 | D | `get_rarity()` | `FT_TEST(test_game_item_definition_get_rarity_destroyed_aborts)` |
| 21 | D | `set_rarity(rarity)` | `FT_TEST(test_game_item_definition_set_rarity_destroyed_aborts)` |
| 22 | D | `get_max_stack()` | `FT_TEST(test_game_item_definition_get_max_stack_destroyed_aborts)` |
| 23 | D | `set_max_stack(value)` | `FT_TEST(test_game_item_definition_set_max_stack_destroyed_aborts)` |
| 24 | D | `get_width()` | `FT_TEST(test_game_item_definition_get_width_destroyed_aborts)` |
| 25 | D | `set_width(value)` | `FT_TEST(test_game_item_definition_set_width_destroyed_aborts)` |
| 26 | D | `get_height()` | `FT_TEST(test_game_item_definition_get_height_destroyed_aborts)` |
| 27 | D | `set_height(value)` | `FT_TEST(test_game_item_definition_set_height_destroyed_aborts)` |
| 28 | D | `get_weight()` | `FT_TEST(test_game_item_definition_get_weight_destroyed_aborts)` |
| 29 | D | `set_weight(value)` | `FT_TEST(test_game_item_definition_set_weight_destroyed_aborts)` |
| 30 | D | `get_slot_requirement()` | `FT_TEST(test_game_item_definition_get_slot_requirement_destroyed_aborts)` |
| 31 | D | `set_slot_requirement(value)` | `FT_TEST(test_game_item_definition_set_slot_requirement_destroyed_aborts)` |
| 32 | D | `enable_thread_safety()` | `FT_TEST(test_game_item_definition_enable_destroyed_is_safe)`; assert success/result, source has no lifecycle guard |
| 33 | D | `disable_thread_safety()` | `FT_TEST(test_game_item_definition_disable_destroyed_is_safe)`; assert success |
| 34 | D | `is_thread_safe()` | `FT_TEST(test_game_item_definition_is_thread_safe_destroyed_is_false)`; assert false |
| 35 | D | `get_error()` | `FT_TEST(test_game_item_definition_get_error_destroyed_is_valid)`; assert valid stored code |
| 36 | D | `get_error_str()` | `FT_TEST(test_game_item_definition_get_error_str_destroyed_is_valid)`; assert non-null string |

All 19 corresponding U operational methods have registered bodies, so no U cell is missing. For scalar abort probes use a valid initialized definition, destroy it, then call exactly the named method.

### `game_recipe_blueprint`: 3 missing cases

| # | Receiver | Public method / overload | Exact body spec / oracle |
|---:|:---:|---|---|
| 37 | D | `get_ingredients()` const | `FT_TEST(test_game_recipe_blueprint_get_ingredients_const_destroyed_aborts)` |
| 38 | D | `disable_thread_safety()` | `FT_TEST(test_game_recipe_blueprint_disable_thread_safety_destroyed_is_safe)`; assert success |
| 39 | D | `is_thread_safe()` | `FT_TEST(test_game_recipe_blueprint_is_thread_safe_destroyed_is_false)`; assert false |

D mutable getter/setter and ID getter/setters already have direct abort bodies; D diagnostics are valid and covered. D enable is covered as a non-aborting/no-op result. The two missing safe D controls are counted because they are declared public methods and their source path does not abort.

### `game_loadout_entry`: 11 missing cases

| # | Receiver | Public method | Exact body spec / oracle |
|---:|:---:|---|---|
| 40 | D | `get_slot()` | `FT_TEST(test_game_loadout_entry_get_slot_destroyed_aborts)` |
| 41 | D | `set_slot(value)` | `FT_TEST(test_game_loadout_entry_set_slot_destroyed_aborts)` |
| 42 | D | `get_item_id()` | `FT_TEST(test_game_loadout_entry_get_item_id_destroyed_aborts)` |
| 43 | D | `set_item_id(value)` | `FT_TEST(test_game_loadout_entry_set_item_id_destroyed_aborts)` |
| 44 | D | `get_quantity()` | `FT_TEST(test_game_loadout_entry_get_quantity_destroyed_aborts)` |
| 45 | D | `set_quantity(value)` | `FT_TEST(test_game_loadout_entry_set_quantity_destroyed_aborts)` |
| 46 | D | `enable_thread_safety()` | `FT_TEST(test_game_loadout_entry_enable_thread_safety_destroyed_is_safe)`; assert observed result |
| 47 | D | `disable_thread_safety()` | `FT_TEST(test_game_loadout_entry_disable_thread_safety_destroyed_is_safe)`; assert success |
| 48 | D | `is_thread_safe()` | `FT_TEST(test_game_loadout_entry_is_thread_safe_destroyed_is_false)`; assert false |
| 49 | D | `get_error()` | `FT_TEST(test_game_loadout_entry_get_error_destroyed_is_valid)`; assert valid stored code |
| 50 | D | `get_error_str()` | `FT_TEST(test_game_loadout_entry_get_error_str_destroyed_is_valid)`; assert non-null string |

All 11 corresponding U operational methods have registered bodies. The component lifecycle matrix covers uninitialized-source copy/move and safe destroy; those transition checks are outside this method-state count.

### `game_loadout_blueprint`: 11 missing cases

| # | Receiver | Public method / overload | Exact body spec / oracle |
|---:|:---:|---|---|
| 51 | D | `get_loadout_id()` | `FT_TEST(test_game_loadout_blueprint_get_loadout_id_destroyed_aborts)` |
| 52 | D | `set_loadout_id(value)` | `FT_TEST(test_game_loadout_blueprint_set_loadout_id_destroyed_aborts)` |
| 53 | D | `get_entries()` mutable | `FT_TEST(test_game_loadout_blueprint_get_entries_destroyed_aborts)` |
| 54 | D | `get_entries()` const | `FT_TEST(test_game_loadout_blueprint_get_entries_const_destroyed_aborts)` |
| 55 | D | `set_entries(entries)` | `FT_TEST(test_game_loadout_blueprint_set_entries_destroyed_aborts)` |
| 56 | D | `enable_thread_safety()` | `FT_TEST(test_game_loadout_blueprint_enable_thread_safety_destroyed_is_safe)`; assert observed result |
| 57 | D | `disable_thread_safety()` | `FT_TEST(test_game_loadout_blueprint_disable_thread_safety_destroyed_is_safe)`; assert success |
| 58 | D | `is_thread_safe()` | `FT_TEST(test_game_loadout_blueprint_is_thread_safe_destroyed_is_false)`; assert false |
| 59 | D | `get_error()` | `FT_TEST(test_game_loadout_blueprint_get_error_destroyed_is_valid)`; assert valid stored code |
| 60 | D | `get_error_str()` | `FT_TEST(test_game_loadout_blueprint_get_error_str_destroyed_is_valid)`; assert non-null string |

All U operational methods are already covered. Existing component matrix cases cover source-uninitialized copy/move aborts and safe destroy; those transition checks are outside this method-state count.

## Count and exclusions

**Verified missing cases in this ledger: 60** (catalog 17; item definition 19; recipe blueprint 3; loadout entry 11; loadout blueprint 10). Each row is a separately named future `FT_TEST` case. The count excludes lifecycle transition matrices, ordinary setter argument validation, and allocation/copy failures. No cases were executed; this is a source and registered-body reconciliation only.

Nested owned values are purpose-built inputs/results: use initialized `game_crafting_ingredient` records inside recipe ingredients, and initialized `game_loadout_entry` records inside loadout entries. They are fixtures to exercise their owner APIs, not additional tests for plain fields. No `game_recipe_ingredient` type exists in the declarations.
