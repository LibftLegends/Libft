# Equipment, Crafting, Recipe Book, and Upgrade Test Follow-up

**Implemented 229/229**  The [first batch](game_cardgame_1000_implementation_batch.md) covers 93 cases. The [current batch](game_spatial_inventory_regression_batch.md) covers 136 and corrects row 40.

Scope: public lifecycle receiver-state cells for `game_equipment`, `game_crafting`, `game_crafting_ingredient`, `game_crafting_prepared`, `game_recipe_book`, and `game_upgrade`; plus separately counted ordinary failure checks whose behavior is explicit in the source and not already asserted by a matching registered body. Source declarations were read with `Libft/AGENTS.md`; registered tests were matched by method call and asserted outcome, not only filename. `U` means uninitialized receiver, `D` destroyed receiver, `I` already-initialized receiver. Guarded operations expect lifecycle abort in U/D. `game_recipe_book` currently returns ordinary errors on inactive receivers. The new cases require lifecycle abort for its ordinary operations. Valid diagnostic reads in D must succeed. Safe thread controls and prepared readiness queries are listed with their safe-result oracle.

## Registered coverage checked

- Equipment: registered U/D tests cover equip, unequip, mutable/const item lookup in D, U mutable lookup, enable, safe disable/is-thread-safe, valid destroyed diagnostics, slot boundaries, null item rejection, all slot reads, and move/lifecycle transitions. The const getter has no U-state case.
- Crafting: registered receiver-state tests cover recipe map getters (both overloads), one simple `register_recipe` overload, compatibility `craft_item`, enable, safe disable/is-thread-safe, diagnostics, destroy/idempotence and reinitialize. Transaction, query, snapshot, station, byproduct and output behavior tests are ordinary initialized-state cases. The U `craft_item` body currently asserts no abort despite the source guard; that body needs a corrected positive abort oracle.
- Ingredient: no registered U/D receiver-state body exists. Ordinary initialized-value tests cover direct values, scalar setters, copy/move, destroy reset, thread toggle, and one alternatives initializer in a prepared-craft scenario.
- Prepared transaction: prepared-craft behavior tests assert `is_ready()` during initialized workflows, but no direct U/D lifecycle body invokes `initialize`, `destroy`, or `is_ready`.
- Recipe book: registered cases cover event idempotence, seeded/invalid initial unlocks, indexes, serialization round trip, duplicate import preservation, malformed import rollback, export failure preservation, and unknown-ID quarantine. No U/D receiver matrix or null output-pointer test is registered.
- Upgrade: U tests cover id getter/setter, current-level setter/add/sub, max-level setter and modifier 1/2 getter/setters. U methods not named below are not represented by direct uninitialized calls. No D operational receiver case is registered.

## Individually enumerated receiver-state cases

### Equipment — 1 missing receiver cell

| # | State | Method / overload | Exact case and oracle | Progress |
|---:|:---:|---|---|---|
| 1 | U | `get_item(slot) const` | `FT_TEST(test_game_equipment_get_item_const_uninitialised_aborts)`; call via const receiver and assert abort. | IMPLEMENTED |

The D const overload is already directly covered. Existing initialized-state boundary tests already cover negative/large slots and null equipment handles; they are not repeated here.

### Crafting — 39 missing/incorrect receiver assertions

The two `get_recipes` overloads, simple `register_recipe(id, ingredients)`, and `craft_item` D path already have D probes. The U `craft_item` registration is present but asserts the wrong oracle (`0` from the abort helper) while the method begins with `errno_abort_if_uninitialised_or_destroyed`; row 2 is therefore a correction to an existing body, included in the missing-contract total. The other rows are absent U/D calls. Each fixture must pass valid ordinary arguments so receiver state is reached before argument validation.

| # | State | Method / overload | Exact case and oracle | Progress |
|---:|:---:|---|---|---|
| 2 | U | `register_item_tag(tag_id, item_ids, count)` | `FT_TEST(test_game_crafting_register_item_tag_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 3 | D | `register_item_tag(tag_id, item_ids, count)` | `FT_TEST(test_game_crafting_register_item_tag_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 4 | U | `register_recipe(id, ingredients, initially_unlocked)` | `FT_TEST(test_game_crafting_register_recipe_with_unlock_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 5 | D | `register_recipe(id, ingredients, initially_unlocked)` | `FT_TEST(test_game_crafting_register_recipe_with_unlock_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 6 | U | `register_recipe(id, ingredients, output, quantity, initially_unlocked)` | `FT_TEST(test_game_crafting_register_recipe_with_output_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 7 | D | `register_recipe(id, ingredients, output, quantity, initially_unlocked)` | `FT_TEST(test_game_crafting_register_recipe_with_output_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 8 | U | `register_recipe(id, ingredients, output, quantity, byproducts, initially_unlocked)` | `FT_TEST(test_game_crafting_register_recipe_with_byproducts_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 9 | D | `register_recipe(id, ingredients, output, quantity, byproducts, initially_unlocked)` | `FT_TEST(test_game_crafting_register_recipe_with_byproducts_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 10 | U | `unlock_recipe(id)` | `FT_TEST(test_game_crafting_unlock_recipe_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 11 | D | `unlock_recipe(id)` | `FT_TEST(test_game_crafting_unlock_recipe_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 12 | U | `lock_recipe(id)` | `FT_TEST(test_game_crafting_lock_recipe_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 13 | D | `lock_recipe(id)` | `FT_TEST(test_game_crafting_lock_recipe_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 14 | U | `is_recipe_unlocked(id, out)` | `FT_TEST(test_game_crafting_is_recipe_unlocked_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 15 | D | `is_recipe_unlocked(id, out)` | `FT_TEST(test_game_crafting_is_recipe_unlocked_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 16 | U | `query_recipe(id, inventory, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 17 | D | `query_recipe(id, inventory, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 18 | U | `set_recipe_station(id, station)` | `FT_TEST(test_game_crafting_set_recipe_station_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 19 | D | `set_recipe_station(id, station)` | `FT_TEST(test_game_crafting_set_recipe_station_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 20 | U | `query_recipe_at_station(id, inventory, station, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_at_station_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 21 | D | `query_recipe_at_station(id, inventory, station, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_at_station_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 22 | U | `query_recipe_at_station_snapshot(id, snapshot, station, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 23 | D | `query_recipe_at_station_snapshot(id, snapshot, station, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 24 | U | `query_recipe_at_station_snapshot(id, snapshot, station, batch, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_batch_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 25 | D | `query_recipe_at_station_snapshot(id, snapshot, station, batch, result, missing)` | `FT_TEST(test_game_crafting_query_recipe_at_station_snapshot_batch_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 26 | U | `query_recipe_output_snapshot(id, batch, out)` | `FT_TEST(test_game_crafting_query_recipe_output_snapshot_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 27 | D | `query_recipe_output_snapshot(id, batch, out)` | `FT_TEST(test_game_crafting_query_recipe_output_snapshot_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 28 | U | `prepare_craft(inventory, id, batch, prepared)` | `FT_TEST(test_game_crafting_prepare_craft_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 29 | D | `prepare_craft(inventory, id, batch, prepared)` | `FT_TEST(test_game_crafting_prepare_craft_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 30 | U | `prepare_craft_at_station(inventory, id, station, batch, prepared)` | `FT_TEST(test_game_crafting_prepare_craft_at_station_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 31 | D | `prepare_craft_at_station(inventory, id, station, batch, prepared)` | `FT_TEST(test_game_crafting_prepare_craft_at_station_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 32 | U | `prepare_processing_at_station(inventory, id, station, batch, prepared, output)` | `FT_TEST(test_game_crafting_prepare_processing_at_station_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 33 | D | `prepare_processing_at_station(inventory, id, station, batch, prepared, output)` | `FT_TEST(test_game_crafting_prepare_processing_at_station_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 34 | U | `commit_craft(inventory, prepared)` | `FT_TEST(test_game_crafting_commit_craft_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 35 | D | `commit_craft(inventory, prepared)` | `FT_TEST(test_game_crafting_commit_craft_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 36 | U | `commit_craft(inventory, prepared, output_instance_id)` | `FT_TEST(test_game_crafting_commit_craft_instance_id_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 37 | D | `commit_craft(inventory, prepared, output_instance_id)` | `FT_TEST(test_game_crafting_commit_craft_instance_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 38 | U | `commit_processing_inputs(inventory, prepared)` | `FT_TEST(test_game_crafting_commit_processing_inputs_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 39 | D | `commit_processing_inputs(inventory, prepared)` | `FT_TEST(test_game_crafting_commit_processing_inputs_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 40 | U | `craft_item(inventory, id, result)` | A valid inventory and item now isolate the inactive receiver. The matching destroyed-state test was corrected too. | CORRECTED |

The listed missing operation rows total 38 (19 methods/overloads × U and D). Plus the U `craft_item` oracle correction, they produce 39 rows.

### Crafting ingredient — 30 missing receiver cells

All 15 public initialized-state operations below lack direct U/D state bodies. Expected aborts follow the lifecycle contract for ordinary accessors. `enable_thread_safety`, `disable_thread_safety`, and `is_thread_safe` have no receiver guard in current source; test their actual safe result explicitly in U and D, rather than expecting abort. Diagnostics abort in U and remain valid in D. These rows document current contract gaps without claiming those unguarded source paths already meet them.

| # | State | Method | Exact case and oracle | Progress |
|---:|:---:|---|---|---|
| 41 | U | `get_item_id()` | `FT_TEST(test_game_crafting_ingredient_get_item_id_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 42 | D | `get_item_id()` | `FT_TEST(test_game_crafting_ingredient_get_item_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 43 | U | `set_item_id(id)` | `FT_TEST(test_game_crafting_ingredient_set_item_id_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 44 | D | `set_item_id(id)` | `FT_TEST(test_game_crafting_ingredient_set_item_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 45 | U | `get_count()` | `FT_TEST(test_game_crafting_ingredient_get_count_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 46 | D | `get_count()` | `FT_TEST(test_game_crafting_ingredient_get_count_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 47 | U | `set_count(count)` | `FT_TEST(test_game_crafting_ingredient_set_count_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 48 | D | `set_count(count)` | `FT_TEST(test_game_crafting_ingredient_set_count_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 49 | U | `get_rarity()` | `FT_TEST(test_game_crafting_ingredient_get_rarity_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 50 | D | `get_rarity()` | `FT_TEST(test_game_crafting_ingredient_get_rarity_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 51 | U | `set_rarity(rarity)` | `FT_TEST(test_game_crafting_ingredient_set_rarity_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 52 | D | `set_rarity(rarity)` | `FT_TEST(test_game_crafting_ingredient_set_rarity_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 53 | U | `get_tag_id()` | `FT_TEST(test_game_crafting_ingredient_get_tag_id_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 54 | D | `get_tag_id()` | `FT_TEST(test_game_crafting_ingredient_get_tag_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 55 | U | `get_alternative_count()` | `FT_TEST(test_game_crafting_ingredient_get_alternative_count_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 56 | D | `get_alternative_count()` | `FT_TEST(test_game_crafting_ingredient_get_alternative_count_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 57 | U | `get_alternative_item_id(index)` | `FT_TEST(test_game_crafting_ingredient_get_alternative_item_id_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 58 | D | `get_alternative_item_id(index)` | `FT_TEST(test_game_crafting_ingredient_get_alternative_item_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 59 | U | `matches_item_id(id)` | `FT_TEST(test_game_crafting_ingredient_matches_item_id_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 60 | D | `matches_item_id(id)` | `FT_TEST(test_game_crafting_ingredient_matches_item_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 61 | U | `enable_thread_safety()` | `FT_TEST(test_game_crafting_ingredient_enable_thread_safety_uninitialised_safe_result)`; assert the non-aborting return/state result. | IMPLEMENTED |
| 62 | D | `enable_thread_safety()` | `FT_TEST(test_game_crafting_ingredient_enable_thread_safety_destroyed_safe_result)`; assert the non-aborting return/state result. | IMPLEMENTED |
| 63 | U | `disable_thread_safety()` | `FT_TEST(test_game_crafting_ingredient_disable_thread_safety_uninitialised_safe_result)`; assert the non-aborting return/state result. | IMPLEMENTED |
| 64 | D | `disable_thread_safety()` | `FT_TEST(test_game_crafting_ingredient_disable_thread_safety_destroyed_safe_result)`; assert the non-aborting return/state result. | IMPLEMENTED |
| 65 | U | `is_thread_safe()` | `FT_TEST(test_game_crafting_ingredient_is_thread_safe_uninitialised_safe_result)`; assert the non-aborting return/state result. | IMPLEMENTED |
| 66 | D | `is_thread_safe()` | `FT_TEST(test_game_crafting_ingredient_is_thread_safe_destroyed_safe_result)`; assert the non-aborting return/state result. | IMPLEMENTED |
| 67 | U | `get_error()` | `FT_TEST(test_game_crafting_ingredient_get_error_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 68 | D | `get_error()` | `FT_TEST(test_game_crafting_ingredient_get_error_destroyed_valid_diagnostic)`; assert the stored error/string is readable. | IMPLEMENTED |
| 69 | U | `get_error_str()` | `FT_TEST(test_game_crafting_ingredient_get_error_str_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 70 | D | `get_error_str()` | `FT_TEST(test_game_crafting_ingredient_get_error_str_destroyed_valid_diagnostic)`; assert the stored error/string is readable. | IMPLEMENTED |

### Prepared transaction — 7 missing direct lifecycle cases

| # | State / condition | Method | Exact case and oracle | Progress |
|---:|---|---|---|---|
| 71 | U | `initialize()` | `FT_TEST(test_game_crafting_prepared_initialize_uninitialised_succeeds)`; assert `success`. | IMPLEMENTED |
| 72 | D | `initialize()` | `FT_TEST(test_game_crafting_prepared_initialize_destroyed_succeeds)`; assert `success`. | IMPLEMENTED |
| 73 | U | `destroy()` | `FT_TEST(test_game_crafting_prepared_destroy_uninitialised_is_idempotent)`; assert `FT_ERR_SUCCESS`. | IMPLEMENTED |
| 74 | D | `destroy()` | `FT_TEST(test_game_crafting_prepared_destroy_destroyed_is_idempotent)`; assert `FT_ERR_SUCCESS`. | IMPLEMENTED |
| 75 | U | `is_ready()` | `FT_TEST(test_game_crafting_prepared_is_ready_uninitialised_is_false)`; assert `FT_FALSE`. | IMPLEMENTED |
| 76 | D | `is_ready()` | `FT_TEST(test_game_crafting_prepared_is_ready_destroyed_is_false)`; assert `FT_FALSE`. | IMPLEMENTED |
| 77 | I | `initialize() twice` | `FT_TEST(test_game_crafting_prepared_initialize_twice_is_invalid_state)`; assert `FT_ERR_INVALID_STATE`. | IMPLEMENTED |

Prepared transaction outputs and snapshot structs are purpose-initialized caller outputs/value records, not lifecycle receivers. The prepared object itself is lifecycle-owned and receives these direct tests. Existing `is_ready()` assertions in crafting workflows use prepared objects after successful prepare and do not cover U/D.

`game_crafting_query_result`, `game_crafting_missing_ingredient`, `game_crafting_byproduct`, `game_crafting_output_snapshot`, `game_crafting_product_snapshot`, `game_recipe_unlock_record`, and `game_recipe_unlock_result` are plain value/output records without lifecycle methods. They are intentionally excluded as receiver-state rows. `game_inventory`, `game_item`, inventory snapshots, vectors, and byte buffers are purpose-initialized inputs/outputs in these fixtures; their own lifecycle cases belong to their component inventories.

### Recipe book — 16 missing receiver-state cases

The seven ordinary APIs currently use error returns in U/D. They require lifecycle abort absent a documented exception. Each probe supplies otherwise valid initialized inputs and outputs.

| # | State | Method | Exact case and oracle | Progress |
|---:|:---:|---|---|---|
| 78 | U | `unlock_recipe_with_result(id,event,out)` | `FT_TEST(test_game_recipe_book_unlock_recipe_with_result_uninitialised_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 79 | D | `unlock_recipe_with_result(id,event,out)` | `FT_TEST(test_game_recipe_book_unlock_recipe_with_result_destroyed_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 80 | U | `unlock_recipe(id,event,out)` | `FT_TEST(test_game_recipe_book_unlock_recipe_uninitialised_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 81 | D | `unlock_recipe(id,event,out)` | `FT_TEST(test_game_recipe_book_unlock_recipe_destroyed_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 82 | U | `is_recipe_known(id,out)` | `FT_TEST(test_game_recipe_book_is_recipe_known_uninitialised_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 83 | D | `is_recipe_known(id,out)` | `FT_TEST(test_game_recipe_book_is_recipe_known_destroyed_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 84 | U | `get_revision(out)` | `FT_TEST(test_game_recipe_book_get_revision_uninitialised_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 85 | D | `get_revision(out)` | `FT_TEST(test_game_recipe_book_get_revision_destroyed_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 86 | U | `quarantined_unlock_count(out)` | `FT_TEST(test_game_recipe_book_quarantined_unlock_count_uninitialised_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 87 | D | `quarantined_unlock_count(out)` | `FT_TEST(test_game_recipe_book_quarantined_unlock_count_destroyed_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 88 | U | `export_book(output)` | `FT_TEST(test_game_recipe_book_export_book_uninitialised_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 89 | D | `export_book(output)` | `FT_TEST(test_game_recipe_book_export_book_destroyed_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 90 | U | `import_book(input)` | `FT_TEST(test_game_recipe_book_import_book_uninitialised_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 91 | D | `import_book(input)` | `FT_TEST(test_game_recipe_book_import_book_destroyed_aborts)`; require lifecycle abort before updating caller outputs or buffers. | IMPLEMENTED |
| 92 | U | `destroy()` | `FT_TEST(test_game_recipe_book_destroy_uninitialised_is_idempotent)`; assert `FT_ERR_SUCCESS`. | IMPLEMENTED |
| 93 | D | `destroy()` | `FT_TEST(test_game_recipe_book_destroy_destroyed_is_idempotent)`; assert `FT_ERR_SUCCESS`. | IMPLEMENTED |

### Upgrade — 52 missing receiver-state cases

The U suite has direct probes for id, level setters/add/sub, max-level setter and modifier1/2 getter/setters; it has no direct U probe for the methods listed below. No D receiver-state body exists for the public operational methods. Lock, unlock, scalar getters/setters and arithmetic methods are guarded and should abort. Diagnostics abort in U and are valid in D. Disable/is-thread-safe results should be asserted as safe control/query behavior.

| # | State | Method | Exact case and oracle | Progress |
|---:|:---:|---|---|---|
| 94 | U | `lock(out)` | `FT_TEST(test_game_upgrade_lock_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 95 | U | `unlock(acquired)` | `FT_TEST(test_game_upgrade_unlock_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 96 | U | `enable_thread_safety()` | `FT_TEST(test_game_upgrade_enable_thread_safety_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 97 | U | `disable_thread_safety()` | `FT_TEST(test_game_upgrade_disable_thread_safety_uninitialised_is_safe)`; assert safe result. | IMPLEMENTED |
| 98 | U | `is_thread_safe()` | `FT_TEST(test_game_upgrade_is_thread_safe_uninitialised_is_safe)`; assert safe result. | IMPLEMENTED |
| 99 | U | `get_current_level()` | `FT_TEST(test_game_upgrade_get_current_level_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 100 | U | `get_max_level()` | `FT_TEST(test_game_upgrade_get_max_level_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 101 | U | `add_modifier1(value)` | `FT_TEST(test_game_upgrade_add_modifier1_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 102 | U | `sub_modifier1(value)` | `FT_TEST(test_game_upgrade_sub_modifier1_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 103 | U | `add_modifier2(value)` | `FT_TEST(test_game_upgrade_add_modifier2_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 104 | U | `sub_modifier2(value)` | `FT_TEST(test_game_upgrade_sub_modifier2_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 105 | U | `get_modifier3()` | `FT_TEST(test_game_upgrade_get_modifier3_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 106 | U | `set_modifier3(value)` | `FT_TEST(test_game_upgrade_set_modifier3_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 107 | U | `add_modifier3(value)` | `FT_TEST(test_game_upgrade_add_modifier3_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 108 | U | `sub_modifier3(value)` | `FT_TEST(test_game_upgrade_sub_modifier3_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 109 | U | `get_modifier4()` | `FT_TEST(test_game_upgrade_get_modifier4_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 110 | U | `set_modifier4(value)` | `FT_TEST(test_game_upgrade_set_modifier4_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 111 | U | `add_modifier4(value)` | `FT_TEST(test_game_upgrade_add_modifier4_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 112 | U | `sub_modifier4(value)` | `FT_TEST(test_game_upgrade_sub_modifier4_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 113 | U | `get_error()` | `FT_TEST(test_game_upgrade_get_error_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 114 | U | `get_error_str()` | `FT_TEST(test_game_upgrade_get_error_str_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 115 | D | `lock(out)` | `FT_TEST(test_game_upgrade_lock_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 116 | D | `unlock(acquired)` | `FT_TEST(test_game_upgrade_unlock_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 117 | D | `get_id()` | `FT_TEST(test_game_upgrade_get_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 118 | D | `set_id(id)` | `FT_TEST(test_game_upgrade_set_id_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 119 | D | `get_current_level()` | `FT_TEST(test_game_upgrade_get_current_level_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 120 | D | `set_current_level(value)` | `FT_TEST(test_game_upgrade_set_current_level_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 121 | D | `add_level(value)` | `FT_TEST(test_game_upgrade_add_level_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 122 | D | `sub_level(value)` | `FT_TEST(test_game_upgrade_sub_level_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 123 | D | `get_max_level()` | `FT_TEST(test_game_upgrade_get_max_level_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 124 | D | `set_max_level(value)` | `FT_TEST(test_game_upgrade_set_max_level_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 125 | D | `get_modifier1()` | `FT_TEST(test_game_upgrade_get_modifier1_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 126 | D | `set_modifier1(value)` | `FT_TEST(test_game_upgrade_set_modifier1_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 127 | D | `add_modifier1(value)` | `FT_TEST(test_game_upgrade_add_modifier1_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 128 | D | `sub_modifier1(value)` | `FT_TEST(test_game_upgrade_sub_modifier1_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 129 | D | `get_modifier2()` | `FT_TEST(test_game_upgrade_get_modifier2_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 130 | D | `set_modifier2(value)` | `FT_TEST(test_game_upgrade_set_modifier2_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 131 | D | `add_modifier2(value)` | `FT_TEST(test_game_upgrade_add_modifier2_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 132 | D | `sub_modifier2(value)` | `FT_TEST(test_game_upgrade_sub_modifier2_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 133 | D | `get_modifier3()` | `FT_TEST(test_game_upgrade_get_modifier3_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 134 | D | `set_modifier3(value)` | `FT_TEST(test_game_upgrade_set_modifier3_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 135 | D | `add_modifier3(value)` | `FT_TEST(test_game_upgrade_add_modifier3_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 136 | D | `sub_modifier3(value)` | `FT_TEST(test_game_upgrade_sub_modifier3_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 137 | D | `get_modifier4()` | `FT_TEST(test_game_upgrade_get_modifier4_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 138 | D | `set_modifier4(value)` | `FT_TEST(test_game_upgrade_set_modifier4_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 139 | D | `add_modifier4(value)` | `FT_TEST(test_game_upgrade_add_modifier4_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 140 | D | `sub_modifier4(value)` | `FT_TEST(test_game_upgrade_sub_modifier4_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 141 | D | `enable_thread_safety()` | `FT_TEST(test_game_upgrade_enable_thread_safety_destroyed_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 142 | D | `disable_thread_safety()` | `FT_TEST(test_game_upgrade_disable_thread_safety_destroyed_is_safe)`; assert safe result. | IMPLEMENTED |
| 143 | D | `is_thread_safe()` | `FT_TEST(test_game_upgrade_is_thread_safe_destroyed_is_safe)`; assert safe result. | IMPLEMENTED |
| 144 | D | `get_error()` | `FT_TEST(test_game_upgrade_get_error_destroyed_is_valid)`; assert valid destroyed diagnostic. | IMPLEMENTED |
| 145 | D | `get_error_str()` | `FT_TEST(test_game_upgrade_get_error_str_destroyed_is_valid)`; assert valid destroyed diagnostic. | IMPLEMENTED |

## Focused ordinary failure rows

These rows are initialized-receiver argument/failure checks with distinct source branches. Existing craft transaction rollback, invalid item/slot boundaries, overflow-preservation, recipe-book malformed import and export allocation-failure cases are not duplicated.

| # | API / exact failure | Future case | Oracle and deterministic fixture | Progress |
|---:|---|---|---|---|
| 146 | game_crafting_ingredient::initialize(item_id,count,rarity), `item_id <= 0` | `FT_TEST(test_game_crafting_ingredient_initialize_rejects_nonpositive_item_id)` | `FT_ERR_INVALID_ARGUMENT`; prior initialized fields unchanged. | IMPLEMENTED |
| 147 | game_crafting_ingredient::initialize(item_id,count,rarity), `count <= 0` | `FT_TEST(test_game_crafting_ingredient_initialize_rejects_nonpositive_count)` | `FT_ERR_INVALID_ARGUMENT`; prior initialized fields unchanged. | IMPLEMENTED |
| 148 | game_crafting_ingredient::initialize(item_id,count,rarity), `rarity < -1` | `FT_TEST(test_game_crafting_ingredient_initialize_rejects_rarity_below_wildcard)` | `FT_ERR_INVALID_ARGUMENT`; prior initialized fields unchanged. | IMPLEMENTED |
| 149 | game_crafting_ingredient::initialize_alternatives, duplicate IDs | `FT_TEST(test_game_crafting_ingredient_initialize_alternatives_rejects_duplicate_ids)` | `FT_ERR_INVALID_ARGUMENT`; prior values preserved. | IMPLEMENTED |
| 150 | game_crafting_ingredient::initialize_tag, `tag_id <= 0` | `FT_TEST(test_game_crafting_ingredient_initialize_tag_rejects_nonpositive_tag_id)` | `FT_ERR_INVALID_ARGUMENT`; prior values preserved. | IMPLEMENTED |
| 151 | game_crafting_ingredient::get_alternative_item_id, index >= maximum | `FT_TEST(test_game_crafting_ingredient_alternative_item_id_rejects_out_of_range_index)` | zero value plus exact `_last_error` contract result, using initialized alternatives. | IMPLEMENTED |
| 152 | game_crafting::register_item_tag, duplicate member IDs | `FT_TEST(test_game_crafting_register_item_tag_rejects_duplicate_members)` | `FT_ERR_INVALID_ARGUMENT`; tag table remains unchanged. | IMPLEMENTED |
| 153 | game_crafting::register_item_tag after first recipe registration | `FT_TEST(test_game_crafting_register_item_tag_rejects_after_recipe_registration)` | `FT_ERR_INVALID_OPERATION`; existing recipe/tag state unchanged. | IMPLEMENTED |
| 154 | game_crafting::register_recipe with tagged ingredient whose tag is absent | `FT_TEST(test_game_crafting_register_recipe_rejects_unknown_ingredient_tag)` | `FT_ERR_NOT_FOUND`; no recipe/unlock entry is inserted. | IMPLEMENTED |
| 155 | game_recipe_book::unlock_recipe_with_result with null result pointer | `FT_TEST(test_game_recipe_book_unlock_with_result_rejects_null_output)` | `FT_ERR_INVALID_ARGUMENT`; event list and revision unchanged. | IMPLEMENTED |
| 156 | game_recipe_book::unlock_recipe with null output pointer | `FT_TEST(test_game_recipe_book_unlock_rejects_null_output)` | `FT_ERR_INVALID_ARGUMENT`; event list and revision unchanged. | IMPLEMENTED |
| 157 | game_recipe_book::is_recipe_known with null output pointer | `FT_TEST(test_game_recipe_book_is_known_rejects_null_output)` | `FT_ERR_INVALID_ARGUMENT`; book state unchanged. | IMPLEMENTED |
| 158 | game_recipe_book::get_revision with null output pointer | `FT_TEST(test_game_recipe_book_get_revision_rejects_null_output)` | `FT_ERR_INVALID_ARGUMENT`; book state unchanged. | IMPLEMENTED |
| 159 | game_recipe_book::quarantined_unlock_count with null output pointer | `FT_TEST(test_game_recipe_book_quarantine_count_rejects_null_output)` | `FT_ERR_INVALID_ARGUMENT`; book state unchanged. | IMPLEMENTED |
| 160 | game_recipe_book::initialize(recipe_ids, initial_unlocks, count) with null pointer and nonzero count | `FT_TEST(test_game_recipe_book_initialize_rejects_null_nonempty_unlocks)` | `FT_ERR_INVALID_ARGUMENT`; receiver ends destroyed after failed init. | IMPLEMENTED |
| 161 | game_recipe_book duplicate source event replayed for a different recipe | `FT_TEST(test_game_recipe_book_conflicting_event_replay_preserves_state)` | `FT_ERR_INVALID_STATE`; event set, known flags and revision unchanged. | IMPLEMENTED |

## Exact totals

- Equipment, crafting, ingredient, prepared, recipe-book, and upgrade receiver-state cases/corrections: **145** rows (1 + 39 + 30 + 7 + 16 + 52).
- Focused ordinary failure cases: **16** rows.
- Receiver-state plus focused ordinary failure rows: **161**.
- Rows use explicit names and one receiver state per row. No test execution was performed; this is declaration, source-guard, and exact registered-body reconciliation.

### Lifecycle-transition cases not represented by the U/D operational matrix

`game_crafting_ingredient` also has three missing source-uninitialized checks: `initialize(copy)` source U must abort; `initialize(move)` source U must abort; `move(source)` source U must abort. `game_crafting::move(source)` source U and source D propagation also lack direct checks. They are enumerated as a separate transition table so they are not confused with receiver-state cells.

| # | Source state | Method | Exact case and oracle | Progress |
|---:|:---:|---|---|---|
| 162 | U | `game_crafting_ingredient::initialize(copy)` | `FT_TEST(test_game_crafting_ingredient_copy_initialize_from_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 163 | U | `game_crafting_ingredient::initialize(move)` | `FT_TEST(test_game_crafting_ingredient_move_initialize_from_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 164 | U | `game_crafting_ingredient::move(source)` | `FT_TEST(test_game_crafting_ingredient_move_from_uninitialised_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 165 | U | `game_crafting::move(source)` | `FT_TEST(test_game_crafting_move_from_uninitialised_source_aborts)`; assert SIGABRT. | IMPLEMENTED |
| 166 | D | `game_crafting::move(source)` | `FT_TEST(test_game_crafting_move_from_destroyed_source_propagates)`; assert success and destroyed destination state. | IMPLEMENTED |

**All listed rows: 166** (145 receiver-state/correction + 16 focused ordinary failures + 5 source-state transitions). Existing initialized-source copy/move and ordinary crafting move behavior are already registered.

## Additional argument states

For each case use a live active receiver unless invoking an initializer. Hold all other arguments valid. A prepared output to a prepare operation can start inactive because that entry point explicitly initializes it. The commit APIs consume an already prepared, ready transaction. Their receiver tests must use an active ready transaction and check for the abort before inventory changes. Prepare receiver tests likewise check that no output preparation starts before rejecting an inactive crafting object. The nullable missing-groups outputs keep null as an opt-out. Supplied vectors must be usable.

| ID | Owner and entry point | Fixture | Required result | Progress |
|---|---|---|---|---|
| GCA-01 | `game_crafting::register_recipe (simple)` | ingredients vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-02 | `game_crafting::register_recipe (simple)` | ingredients vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-03 | `game_crafting::register_recipe (with unlock flag)` | ingredients vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-04 | `game_crafting::register_recipe (with unlock flag)` | ingredients vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-05 | `game_crafting::register_recipe (bound output)` | ingredients vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-06 | `game_crafting::register_recipe (bound output)` | ingredients vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-07 | `game_crafting::register_recipe (bound output)` | output shared handle in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-08 | `game_crafting::register_recipe (bound output)` | output shared handle in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-09 | `game_crafting::register_recipe (bound output)` | output item in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-10 | `game_crafting::register_recipe (bound output)` | output item in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-11 | `game_crafting::register_recipe (bound output and byproducts)` | ingredients vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-12 | `game_crafting::register_recipe (bound output and byproducts)` | ingredients vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-13 | `game_crafting::register_recipe (bound output and byproducts)` | output shared handle in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-14 | `game_crafting::register_recipe (bound output and byproducts)` | output shared handle in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-15 | `game_crafting::register_recipe (bound output and byproducts)` | output item in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-16 | `game_crafting::register_recipe (bound output and byproducts)` | output item in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-17 | `game_crafting::query_recipe` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-18 | `game_crafting::query_recipe` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-19 | `game_crafting::query_recipe` | non-null missing-groups vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-20 | `game_crafting::query_recipe` | non-null missing-groups vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-21 | `game_crafting::query_recipe_at_station` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-22 | `game_crafting::query_recipe_at_station` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-23 | `game_crafting::query_recipe_at_station` | non-null missing-groups vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-24 | `game_crafting::query_recipe_at_station` | non-null missing-groups vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-25 | `game_crafting::query_recipe_at_station_snapshot (default batch)` | non-null missing-groups vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-26 | `game_crafting::query_recipe_at_station_snapshot (default batch)` | non-null missing-groups vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-27 | `game_crafting::query_recipe_at_station_snapshot (explicit batch)` | non-null missing-groups vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-28 | `game_crafting::query_recipe_at_station_snapshot (explicit batch)` | non-null missing-groups vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-29 | `game_crafting::prepare_craft` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-30 | `game_crafting::prepare_craft` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-31 | `game_crafting::prepare_craft_at_station` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-32 | `game_crafting::prepare_craft_at_station` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-33 | `game_crafting::prepare_processing_at_station` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-34 | `game_crafting::prepare_processing_at_station` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-35 | `game_crafting::commit_craft (default physical ID)` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-36 | `game_crafting::commit_craft (default physical ID)` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-37 | `game_crafting::commit_craft (default physical ID)` | prepared transaction in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-38 | `game_crafting::commit_craft (default physical ID)` | prepared transaction in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-39 | `game_crafting::commit_craft (explicit physical ID)` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-40 | `game_crafting::commit_craft (explicit physical ID)` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-41 | `game_crafting::commit_craft (explicit physical ID)` | prepared transaction in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-42 | `game_crafting::commit_craft (explicit physical ID)` | prepared transaction in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-43 | `game_crafting::commit_processing_inputs` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-44 | `game_crafting::commit_processing_inputs` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-45 | `game_crafting::commit_processing_inputs` | prepared transaction in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-46 | `game_crafting::commit_processing_inputs` | prepared transaction in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-47 | `game_crafting::craft_item` | inventory in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-48 | `game_crafting::craft_item` | inventory in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-49 | `game_crafting::craft_item` | result shared handle in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-50 | `game_crafting::craft_item` | result shared handle in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-51 | `game_crafting::craft_item` | result item in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-52 | `game_crafting::craft_item` | result item in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-53 | `game_equipment::equip` | shared handle in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-54 | `game_equipment::equip` | shared handle in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-55 | `game_equipment::equip` | owned item in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-56 | `game_equipment::equip` | owned item in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-57 | `game_recipe_book::initialize (catalog only)` | recipe IDs vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-58 | `game_recipe_book::initialize (catalog only)` | recipe IDs vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-59 | `game_recipe_book::initialize (with seed events)` | recipe IDs vector in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-60 | `game_recipe_book::initialize (with seed events)` | recipe IDs vector in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-61 | `game_recipe_book::export_book` | output buffer in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-62 | `game_recipe_book::export_book` | output buffer in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-63 | `game_recipe_book::import_book` | input buffer in U | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |
| GCA-64 | `game_recipe_book::import_book` | input buffer in D | Require lifecycle abort before clearing, allocating, locking or publishing state. | IMPLEMENTED |

The original case table includes one existing-body correction at row 2. Use an initialized inventory and initialized result handle/pointee in test_game_crafting_craft_item_uninitialised_aborts, and verify a native child abort at the crafting receiver guard.

**Original reconciled count.** 229 additions, including 213 lifecycle or ownership cases and 16 ordinary cases. One existing-body correction. U/D cases refer to separate registrations.
