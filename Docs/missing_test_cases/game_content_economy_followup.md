# Game catalog and economy initial review

For accepted counts and case IDs, use the [atomic economy ledger](game_economy_atomic_followup.md) and [nested component ledger](game_content_economy_components_followup.md). The preliminary tallies below are historical notes.

Scope: `game_data_catalog`, `game_economy_table`, `game_currency_rate`, `game_price_definition`, `game_vendor_profile`, and `game_rarity_band`. Source-only review of the declarations/implementations, `Libft/AGENTS.md`, and bodies registered in the matching Game test files. The unit is one public method/overload and one receiver state (U or D). Existing tests are body-checked by named behavior, not inferred from filenames alone. Ordinary fixtures use finite record values and local allocation/lock controls. No code, tests, builds, or rollups were changed.

## Existing coverage reconciliation

- `game_data_catalog` has direct U-state bodies for six mutable/const catalog getters, three registrations, three fetches, error queries, and thread-safety controls. Successful registrations/fetches, empty fetches, catalog replacement rollback, lock failure preservation, copy/move and basic lifecycle transitions also have registered bodies. There is no destroyed-receiver body for the catalog's normal getters, register, or fetch methods.
- `game_economy_table` has U-state bodies for all four register/fetch pairs, all four mutable/const getters, four setters, and thread-safety/lock operations. D-state bodies currently cover only mutable `get_price_definitions`, `register_price_definition`, `enable_thread_safety`, and `lock` (`test_game_lifecycle_destroyed_state_aborts_additional.cpp`). Table copy/move, replacement rollback, ordinary fetch-not-found, and lifecycle retry are already tested.
- The four economy record classes have dense U accessor coverage. Their D-state bodies are intentionally narrower: Price covers item-id get/set, enable, and lock; Rarity covers rarity get/set, enable, and lock; Vendor covers vendor-id get/set, enable, and lock; Currency covers currency-id get/set, enable, and lock. The corresponding source checks guard all remaining scalar accessors too. Record constructors, default/explicit values, copy/fetch, setter behavior, mutex movement, and selected catalog lock failures have normal registered bodies.
- `game_item_definition`, `game_recipe_blueprint`, `game_loadout_entry`, and `game_loadout_blueprint` are nested value owners declared in `game_data_catalog.hpp`; this sidecar counts the catalog API only. Their separate component lifecycle bodies remain with the component owner inventory.

## Catalog method/state census

U cells marked COVERED have a direct matching body in `test_game_data_catalog_lifecycle_uninitialised.cpp` or `test_game_data_catalog_lifecycle_abort_additional.cpp`. D is missing for the guarded operational methods below. `get_error` and `get_error_str` in D are valid diagnostic queries under the lifecycle contract and need successful-result assertions, not abort tests.

| Method / overload | U | D |
|---|---|---|
| `get_item_definitions()` mutable | COVERED | MISSING — `FT_TEST(test_game_data_catalog_get_item_definitions_destroyed_aborts)` |
| `get_item_definitions()` const | COVERED | MISSING — `FT_TEST(test_game_data_catalog_get_item_definitions_const_destroyed_aborts)` |
| `get_recipes()` mutable | COVERED | MISSING — `FT_TEST(test_game_data_catalog_get_recipes_destroyed_aborts)` |
| `get_recipes()` const | COVERED | MISSING — `FT_TEST(test_game_data_catalog_get_recipes_const_destroyed_aborts)` |
| `get_loadouts()` mutable | COVERED | MISSING — `FT_TEST(test_game_data_catalog_get_loadouts_destroyed_aborts)` |
| `get_loadouts()` const | COVERED | MISSING — `FT_TEST(test_game_data_catalog_get_loadouts_const_destroyed_aborts)` |
| `register_item_definition` | COVERED | MISSING — `FT_TEST(test_game_data_catalog_register_item_definition_destroyed_aborts)` |
| `register_recipe` | COVERED | MISSING — `FT_TEST(test_game_data_catalog_register_recipe_destroyed_aborts)` |
| `register_loadout` | COVERED | MISSING — `FT_TEST(test_game_data_catalog_register_loadout_destroyed_aborts)` |
| `fetch_item_definition` | COVERED | MISSING — `FT_TEST(test_game_data_catalog_fetch_item_definition_destroyed_aborts)` |
| `fetch_recipe` | COVERED | MISSING — `FT_TEST(test_game_data_catalog_fetch_recipe_destroyed_aborts)` |
| `fetch_loadout` | COVERED | MISSING — `FT_TEST(test_game_data_catalog_fetch_loadout_destroyed_aborts)` |
| `enable_thread_safety` | U no-op covered | MISSING — `FT_TEST(test_game_data_catalog_enable_thread_safety_destroyed_aborts)` |
| `disable_thread_safety` | U no-op covered | D no-op behavior not asserted directly |
| `is_thread_safe` | U false covered | D false behavior not asserted directly |
| `get_error` | U abort covered | MISSING — `FT_TEST(test_game_data_catalog_get_error_destroyed_is_valid)` |
| `get_error_str` | U abort covered | MISSING — `FT_TEST(test_game_data_catalog_get_error_str_destroyed_is_valid)` |

For each abort case, initialize and destroy a live catalog outside the abort callback; use a valid ordinary definition/recipe/loadout and output for methods that take arguments so the receiver guard is the first failing condition. For diagnostics, assert the returned value follows the valid D-state error query contract.

## Economy-table method/state census

U rows are covered by `test_game_economy_table_lifecycle_additional.cpp` and `test_game_economy_table.cpp`. The D table currently has four direct method-state assertions, listed in the coverage section; all remaining independently guarded methods below are missing.

| Method / overload | U | D |
|---|---|---|
| `get_price_definitions()` mutable | COVERED | COVERED |
| `get_price_definitions()` const | COVERED | MISSING — `FT_TEST(test_game_economy_table_const_price_definitions_destroyed_aborts)` |
| `get_rarity_bands()` mutable | COVERED | MISSING — `FT_TEST(test_game_economy_table_get_rarity_bands_destroyed_aborts)` |
| `get_rarity_bands()` const | COVERED | MISSING — `FT_TEST(test_game_economy_table_const_rarity_bands_destroyed_aborts)` |
| `get_vendor_profiles()` mutable | COVERED | MISSING — `FT_TEST(test_game_economy_table_get_vendor_profiles_destroyed_aborts)` |
| `get_vendor_profiles()` const | COVERED | MISSING — `FT_TEST(test_game_economy_table_const_vendor_profiles_destroyed_aborts)` |
| `get_currency_rates()` mutable | COVERED | MISSING — `FT_TEST(test_game_economy_table_get_currency_rates_destroyed_aborts)` |
| `get_currency_rates()` const | COVERED | MISSING — `FT_TEST(test_game_economy_table_const_currency_rates_destroyed_aborts)` |
| `set_price_definitions` | COVERED | MISSING — `FT_TEST(test_game_economy_table_set_price_definitions_destroyed_aborts)` |
| `set_rarity_bands` | COVERED | MISSING — `FT_TEST(test_game_economy_table_set_rarity_bands_destroyed_aborts)` |
| `set_vendor_profiles` | COVERED | MISSING — `FT_TEST(test_game_economy_table_set_vendor_profiles_destroyed_aborts)` |
| `set_currency_rates` | COVERED | MISSING — `FT_TEST(test_game_economy_table_set_currency_rates_destroyed_aborts)` |
| `register_price_definition` | COVERED | COVERED |
| `register_rarity_band` | COVERED | MISSING — `FT_TEST(test_game_economy_table_register_rarity_band_destroyed_aborts)` |
| `register_vendor_profile` | COVERED | MISSING — `FT_TEST(test_game_economy_table_register_vendor_profile_destroyed_aborts)` |
| `register_currency_rate` | COVERED | MISSING — `FT_TEST(test_game_economy_table_register_currency_rate_destroyed_aborts)` |
| `fetch_price_definition` | COVERED | MISSING — `FT_TEST(test_game_economy_table_fetch_price_definition_destroyed_aborts)` |
| `fetch_rarity_band` | COVERED | MISSING — `FT_TEST(test_game_economy_table_fetch_rarity_band_destroyed_aborts)` |
| `fetch_vendor_profile` | COVERED | MISSING — `FT_TEST(test_game_economy_table_fetch_vendor_profile_destroyed_aborts)` |
| `fetch_currency_rate` | COVERED | MISSING — `FT_TEST(test_game_economy_table_fetch_currency_rate_destroyed_aborts)` |
| `enable_thread_safety` | COVERED | COVERED |
| `disable_thread_safety` | U abort covered | D abort behavior not asserted directly |
| `is_thread_safe` | U false covered | D false behavior not asserted directly |
| `lock` | COVERED | COVERED |
| `unlock` | COVERED | MISSING — `FT_TEST(test_game_economy_table_unlock_destroyed_aborts)` |
| `get_error` | COVERED in normal operations | MISSING — `FT_TEST(test_game_economy_table_get_error_destroyed_is_valid)` |
| `get_error_str` | COVERED in normal operations | MISSING — `FT_TEST(test_game_economy_table_get_error_str_destroyed_is_valid)` |

Each D assertion uses a successfully initialized table followed by `destroy()`, and a live ordinary record/map fixture outside the assertion helper. Keep mutable and const overloads separate because each reaches a distinct guard path.

## Economy record accessor method/state census

Each row below is one missing D-state FT_TEST. U getter/setter rows are covered by the per-record lifecycle-uninitialized bodies. The row captures the method and receiver state separately, even where an initialized-value test already verifies the same field's ordinary functionality.

| Type | Method | U | D |
|---|---|---|---|
| `game_currency_rate` | `get_rate_to_base` | COVERED | MISSING — `FT_TEST(test_game_currency_rate_get_rate_to_base_destroyed_aborts)` |
| `game_currency_rate` | `set_rate_to_base` | COVERED | MISSING — `FT_TEST(test_game_currency_rate_set_rate_to_base_destroyed_aborts)` |
| `game_currency_rate` | `get_display_precision` | COVERED | MISSING — `FT_TEST(test_game_currency_rate_get_display_precision_destroyed_aborts)` |
| `game_currency_rate` | `set_display_precision` | COVERED | MISSING — `FT_TEST(test_game_currency_rate_set_display_precision_destroyed_aborts)` |
| `game_currency_rate` | `get_error` | COVERED | MISSING — `FT_TEST(test_game_currency_rate_get_error_destroyed_is_valid)` |
| `game_currency_rate` | `get_error_str` | COVERED | MISSING — `FT_TEST(test_game_currency_rate_get_error_str_destroyed_is_valid)` |
| `game_price_definition` | `get_rarity` | COVERED | MISSING — `FT_TEST(test_game_price_definition_get_rarity_destroyed_aborts)` |
| `game_price_definition` | `set_rarity` | COVERED | MISSING — `FT_TEST(test_game_price_definition_set_rarity_destroyed_aborts)` |
| `game_price_definition` | `get_base_value` | COVERED | MISSING — `FT_TEST(test_game_price_definition_get_base_value_destroyed_aborts)` |
| `game_price_definition` | `set_base_value` | COVERED | MISSING — `FT_TEST(test_game_price_definition_set_base_value_destroyed_aborts)` |
| `game_price_definition` | `get_minimum_value` | COVERED | MISSING — `FT_TEST(test_game_price_definition_get_minimum_value_destroyed_aborts)` |
| `game_price_definition` | `set_minimum_value` | COVERED | MISSING — `FT_TEST(test_game_price_definition_set_minimum_value_destroyed_aborts)` |
| `game_price_definition` | `get_maximum_value` | COVERED | MISSING — `FT_TEST(test_game_price_definition_get_maximum_value_destroyed_aborts)` |
| `game_price_definition` | `set_maximum_value` | COVERED | MISSING — `FT_TEST(test_game_price_definition_set_maximum_value_destroyed_aborts)` |
| `game_price_definition` | `get_error` | COVERED | MISSING — `FT_TEST(test_game_price_definition_get_error_destroyed_is_valid)` |
| `game_price_definition` | `get_error_str` | COVERED | MISSING — `FT_TEST(test_game_price_definition_get_error_str_destroyed_is_valid)` |
| `game_vendor_profile` | `get_buy_markup` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_get_buy_markup_destroyed_aborts)` |
| `game_vendor_profile` | `set_buy_markup` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_set_buy_markup_destroyed_aborts)` |
| `game_vendor_profile` | `get_sell_multiplier` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_get_sell_multiplier_destroyed_aborts)` |
| `game_vendor_profile` | `set_sell_multiplier` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_set_sell_multiplier_destroyed_aborts)` |
| `game_vendor_profile` | `get_tax_rate` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_get_tax_rate_destroyed_aborts)` |
| `game_vendor_profile` | `set_tax_rate` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_set_tax_rate_destroyed_aborts)` |
| `game_vendor_profile` | `get_error` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_get_error_destroyed_is_valid)` |
| `game_vendor_profile` | `get_error_str` | COVERED | MISSING — `FT_TEST(test_game_vendor_profile_get_error_str_destroyed_is_valid)` |
| `game_rarity_band` | `get_value_multiplier` | COVERED | MISSING — `FT_TEST(test_game_rarity_band_get_value_multiplier_destroyed_aborts)` |
| `game_rarity_band` | `set_value_multiplier` | COVERED | MISSING — `FT_TEST(test_game_rarity_band_set_value_multiplier_destroyed_aborts)` |
| `game_rarity_band` | `get_error` | COVERED | MISSING — `FT_TEST(test_game_rarity_band_get_error_destroyed_is_valid)` |
| `game_rarity_band` | `get_error_str` | COVERED | MISSING — `FT_TEST(test_game_rarity_band_get_error_str_destroyed_is_valid)` |

The ID and rarity/vendor scalar methods are already covered in D by `test_game_lifecycle_destroyed_state_aborts_additional.cpp`. For methods whose output depends on a lock, initialize and destroy normally, then invoke only the named method in the abort helper. D diagnostic methods must be tested as successful state queries.

## Deterministic ordinary failure cases

These are separate from U/D state probes and use local fixture state only.

| ID | Status | Exact future FT_TEST spec | Fixture and oracle |
|---|---|---|---|
| GCE-F01 | MISSING | `FT_TEST(test_game_data_catalog_item_registration_allocation_failure_preserves_catalog)`: seed one registered item, deny the next map-node allocation for a distinct valid item, assert `FT_ERR_NO_MEMORY`, existing item still fetches and new item remains not found, then retry successfully. | Direct `register_item_definition` transaction path; use `cma_set_alloc_limit` after both records are fully initialized. |
| GCE-F02 | MISSING | `FT_TEST(test_game_data_catalog_recipe_fetch_copy_failure_preserves_destination)`: seed a destination recipe, fail one selected destination-copy allocation during fetch, assert no-memory and unchanged destination fields, then retry. | Recipe value contains an ingredients vector; reuse the existing catalog copy-failure fixture with the recipe fetch path isolated. |
| GCE-F03 | MISSING | `FT_TEST(test_game_economy_table_rarity_registration_allocation_failure_preserves_table)`: seed a valid rarity record, deny the map insertion allocation for a second ordinary rarity, assert no-memory and retained original table contents, then retry. | Rarity registration has its own table path; price replacement rollback does not cover it. |
| GCE-F04 | MISSING | `FT_TEST(test_game_economy_table_fetch_currency_copy_failure_preserves_destination)`: seed a valid destination currency record, inject a selected destination lock error or exact internal copy allocation failure, assert the first error and unchanged destination/source values, then retry after clearing the selector. | Separate currency fetch branch; the existing currency lock-failure body covers store preservation, not this fetch output. |
| GCE-F05 | MISSING | `FT_TEST(test_game_currency_rate_rejects_nonfinite_rate_without_changing_record)`: initialize a valid rate, attempt NaN or positive infinity, and assert the documented validation error with all prior fields unchanged. | Use one finite fixed IEEE fixture at a time; ordinary value validation, no network/provider. |
| GCE-F06 | MISSING | `FT_TEST(test_game_vendor_profile_rejects_nonfinite_markup_without_changing_record)`: initialize a valid profile, set one non-finite numeric field, and assert its exact error and unchanged prior values. | Direct setters and initializer should have independently selected cases once source contract is reconciled; do not combine setter and initializer into this body. **HOLD** pending a read of exact source error conventions. |

**Count:** 61 missing U/D assertions in this slice (15 catalog, 27 table, 19 record cases) plus 5 confirmed ordinary failures (GCE-F01–05); 1 ordinary validation hold (GCE-F06). Native execution remains pending. The 61 subtotal counts the method/state cells explicitly marked MISSING above; unchanged safe no-op behavior and the four already-covered table D methods are excluded.


The verified lifecycle gaps for the nested catalog component owners (game_item_definition, game_recipe_blueprint, game_loadout_entry, and game_loadout_blueprint) are enumerated in the accompanying game_content_economy_components_followup.md. That ledger uses exact public methods and receiver states and is reported separately from the 61-case subtotal above.