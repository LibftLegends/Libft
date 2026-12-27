# Game economy and catalog argument reconciliation

**Implemented 99/99**  [First batch](game_cardgame_1000_implementation_batch.md) covers GEA-001 to 053. [Current batch](game_spatial_inventory_regression_batch.md) covers GEA-054 to 099 and verifies the three original corrections. The [79 supplemental economy cases](game_spatial_inventory_regression_batch.md#economy-lookups-and-inventory-boundaries) cover prepared outputs, price locks, error propagation and busy teardown.

This ledger replaces the first-pass table/record count and ordinary proposals in the [original economy note](game_content_economy_followup.md). The [nested component checklist](game_content_economy_components_followup.md) owns all 60 catalog and component receiver cases; its 15 shared catalog rows replace the original rows. This ledger gives one independent registration per remaining row. U, D and I indicate live default-constructed, destroyed and initialized C++ objects. Use native child fixtures for abort cases with valid remaining operands.

The table reader copies into active output operands. The catalog fetch explicitly initializes its output. Match fault sites after earlier stages have succeeded. Hold nonfinite price/rate proposals until the owning classes define a rejected-value contract; they currently store the input as supplied.

| ID | Owner and operation | Exact fixture | Required result | Progress |
|---|---|---|---|---|
| GEA-001 | `game_economy_table::get_price_definitions()` const` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-002 | `game_economy_table::get_rarity_bands()` mutable` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-003 | `game_economy_table::get_rarity_bands()` const` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-004 | `game_economy_table::get_vendor_profiles()` mutable` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-005 | `game_economy_table::get_vendor_profiles()` const` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-006 | `game_economy_table::get_currency_rates()` mutable` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-007 | `game_economy_table::get_currency_rates()` const` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-008 | `game_economy_table::set_price_definitions` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-009 | `game_economy_table::set_rarity_bands` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-010 | `game_economy_table::set_vendor_profiles` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-011 | `game_economy_table::set_currency_rates` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-012 | `game_economy_table::register_rarity_band` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-013 | `game_economy_table::register_vendor_profile` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-014 | `game_economy_table::register_currency_rate` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-015 | `game_economy_table::fetch_price_definition` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-016 | `game_economy_table::fetch_rarity_band` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-017 | `game_economy_table::fetch_vendor_profile` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-018 | `game_economy_table::fetch_currency_rate` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-019 | `game_economy_table::unlock` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-020 | `game_economy_table::get_error` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-021 | `game_economy_table::get_error_str` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-022 | `game_currency_rate::get_rate_to_base` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-023 | `game_currency_rate::set_rate_to_base` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-024 | `game_currency_rate::get_display_precision` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-025 | `game_currency_rate::set_display_precision` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-026 | `game_currency_rate::get_error` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-027 | `game_currency_rate::get_error_str` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-028 | `game_price_definition::get_rarity` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-029 | `game_price_definition::set_rarity` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-030 | `game_price_definition::get_base_value` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-031 | `game_price_definition::set_base_value` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-032 | `game_price_definition::get_minimum_value` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-033 | `game_price_definition::set_minimum_value` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-034 | `game_price_definition::get_maximum_value` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-035 | `game_price_definition::set_maximum_value` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-036 | `game_price_definition::get_error` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-037 | `game_price_definition::get_error_str` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-038 | `game_vendor_profile::get_buy_markup` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-039 | `game_vendor_profile::set_buy_markup` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-040 | `game_vendor_profile::get_sell_multiplier` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-041 | `game_vendor_profile::set_sell_multiplier` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-042 | `game_vendor_profile::get_tax_rate` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-043 | `game_vendor_profile::set_tax_rate` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-044 | `game_vendor_profile::get_error` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-045 | `game_vendor_profile::get_error_str` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-046 | `game_rarity_band::get_value_multiplier` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-047 | `game_rarity_band::set_value_multiplier` | receiver D | Require lifecycle abort before ordinary processing. | IMPLEMENTED |
| GEA-048 | `game_rarity_band::get_error` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-049 | `game_rarity_band::get_error_str` | receiver D | Require valid destroyed-state diagnostic read with an exact previously set error. | IMPLEMENTED |
| GEA-050 | `game_economy_table::disable_thread_safety` | receiver D | Require the lifecycle abort at this guarded method. | IMPLEMENTED |
| GEA-051 | `game_economy_table::is_thread_safe` | receiver D | Require the safe state query to return false after cleanup. | IMPLEMENTED |
| GEA-052 | `game_economy_table::get_error` | receiver U | Require the uninitialized diagnostic access to abort. | IMPLEMENTED |
| GEA-053 | `game_economy_table::get_error_str` | receiver U | Require the uninitialized diagnostic access to abort. | IMPLEMENTED |
| GEA-054 | `game_data_catalog::register_item_definition` | item definition in U | Use an active catalog. Require abort before locking or entering its insertion path. | IMPLEMENTED |
| GEA-055 | `game_data_catalog::register_item_definition` | item definition in D | Use an active catalog. Require abort before locking or entering its insertion path. | IMPLEMENTED |
| GEA-056 | `game_data_catalog::register_recipe` | recipe blueprint in U | Use an active catalog. Require abort before locking or entering its insertion path. | IMPLEMENTED |
| GEA-057 | `game_data_catalog::register_recipe` | recipe blueprint in D | Use an active catalog. Require abort before locking or entering its insertion path. | IMPLEMENTED |
| GEA-058 | `game_data_catalog::register_loadout` | loadout blueprint in U | Use an active catalog. Require abort before locking or entering its insertion path. | IMPLEMENTED |
| GEA-059 | `game_data_catalog::register_loadout` | loadout blueprint in D | Use an active catalog. Require abort before locking or entering its insertion path. | IMPLEMENTED |
| GEA-060 | `game_economy_table::register_price_definition` | record in U | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-061 | `game_economy_table::fetch_price_definition` | output in U | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-062 | `game_economy_table::register_price_definition` | record in D | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-063 | `game_economy_table::fetch_price_definition` | output in D | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-064 | `game_economy_table::register_rarity_band` | record in U | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-065 | `game_economy_table::fetch_rarity_band` | output in U | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-066 | `game_economy_table::register_rarity_band` | record in D | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-067 | `game_economy_table::fetch_rarity_band` | output in D | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-068 | `game_economy_table::register_vendor_profile` | record in U | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-069 | `game_economy_table::fetch_vendor_profile` | output in U | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-070 | `game_economy_table::register_vendor_profile` | record in D | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-071 | `game_economy_table::fetch_vendor_profile` | output in D | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-072 | `game_economy_table::register_currency_rate` | record in U | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-073 | `game_economy_table::fetch_currency_rate` | output in U | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-074 | `game_economy_table::register_currency_rate` | record in D | Require abort before cloning the input record or changing table entries. | IMPLEMENTED |
| GEA-075 | `game_economy_table::fetch_currency_rate` | output in D | Use a known registration and require abort before table work. This copy-into API requires an initialized output. | IMPLEMENTED |
| GEA-076 | `game_economy_table::set_price_definitions` | map in U | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-077 | `game_economy_table::set_price_definitions` | map in D | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-078 | `game_economy_table::initialize` | price_definitions map allocation | Allow all earlier maps to allocate, deny this map allocation, and assert exact failure, D and complete cleanup before retry. | IMPLEMENTED |
| GEA-079 | `game_economy_table::set_rarity_bands` | map in U | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-080 | `game_economy_table::set_rarity_bands` | map in D | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-081 | `game_economy_table::initialize` | rarity_bands map allocation | Allow all earlier maps to allocate, deny this map allocation, and assert exact failure, D and complete cleanup before retry. | IMPLEMENTED |
| GEA-082 | `game_economy_table::set_vendor_profiles` | map in U | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-083 | `game_economy_table::set_vendor_profiles` | map in D | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-084 | `game_economy_table::initialize` | vendor_profiles map allocation | Allow all earlier maps to allocate, deny this map allocation, and assert exact failure, D and complete cleanup before retry. | IMPLEMENTED |
| GEA-085 | `game_economy_table::set_currency_rates` | map in U | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-086 | `game_economy_table::set_currency_rates` | map in D | Use an active table containing an earlier value and require abort before replacing the map. | IMPLEMENTED |
| GEA-087 | `game_economy_table::initialize` | currency_rates map allocation | Allow all earlier maps to allocate, deny this map allocation, and assert exact failure, D and complete cleanup before retry. | IMPLEMENTED |
| GEA-088 | `game_recipe_blueprint::initialize(configured)` | ingredients vector in U | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-089 | `game_recipe_blueprint::initialize(configured)` | ingredients vector in D | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-090 | `game_recipe_blueprint::set_ingredients` | ingredients vector in U | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-091 | `game_recipe_blueprint::set_ingredients` | ingredients vector in D | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-092 | `game_loadout_blueprint::initialize(configured)` | entries vector in U | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-093 | `game_loadout_blueprint::initialize(configured)` | entries vector in D | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-094 | `game_loadout_blueprint::set_entries` | entries vector in U | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-095 | `game_loadout_blueprint::set_entries` | entries vector in D | Require an argument abort before initializing or mutating owner storage. | IMPLEMENTED |
| GEA-096 | `game_data_catalog::register_item_definition` | map growth allocation | Fill to the actual existing insertion capacity. Deny only the next map growth with a valid new record. Preserve earlier records and retry. | IMPLEMENTED |
| GEA-097 | `game_data_catalog::fetch_recipe` | destination ingredient copy allocation | Use a recipe whose ingredients exceed inline capacity. Fail their copy after destination setup. Require D destination, unchanged stored source and successful retry. | IMPLEMENTED |
| GEA-098 | `game_economy_table::register_rarity_band` | rarity map growth allocation | Fill to the actual map capacity and fail only insertion growth. Confirm prior bands and retry. | IMPLEMENTED |
| GEA-099 | `game_economy_table::fetch_currency_rate` | destination lock failure | Enable only the caller-prepared output mutex. Fail its lock after successful lookup and reading of the source record. Preserve both records and retry. | IMPLEMENTED |

The renamed test_game_economy_table_destroy_uninitialised_preserves_state now verifies success and unchanged U state. Both catalog enable fixtures already check for an abort, including the renamed test_game_data_catalog_enable_thread_safety_uninitialised_rejects_allocation.

**Original audit count.** 99 missing cases, including 95 lifecycle or ownership cases, and three existing-body corrections. The 60 receiver cases in the nested component checklist are additional to these 99.
