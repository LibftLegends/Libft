# Voxel generation configuration and scripting follow-up

[Completed implementation and verification](voxel_implementation_batch.md) / [Test names by case ID](voxel_implementation_index.md)

The original review below records the planning baseline.

Reconciliation of [`voxel_configuration.md`](voxel_configuration.md), [`voxel_nested_config_lifecycle.md`](voxel_nested_config_lifecycle.md), the declarations in `Modules/Voxel/voxel_config.hpp`, `voxel_generation.hpp`, and `voxel_scripting_bridge.hpp`, their implementations, and the matching `FT_TEST` bodies. This inventory covers generation config/context and the Voxel scripting bridge/runtime only. It does not change either source inventory, the broader Voxel census, source files, or tests. No tests were run.

Each proposed row below is one independently runnable `FT_TEST` for one method, state, argument, or ordinary fault. Use initialized supporting objects and fixed ordinary values so the behavior under review is the only expected failure. U means default constructed; D means initialized, then destroyed while the object remains alive.

## Confirmed missing cases already itemized in the source audits

These are source-audit cases whose corresponding body assertions were absent. They remain individual rows in the cited inventories; the table below disaggregates them from contract-mismatch and D-source cases.

| Area | Exact split | Status |
|---|---:|---|
| `voxel_generation_config` lifecycle | 7 non-D-source cases from VGC-L04, L08, L11, L13, L16, L17, and L18 | MISSING |
| `voxel_generation_config` copy/move from D source | 2 cases, VGC-L14 and VGC-L20; see the separately enumerated destination-state matrix below | MISSING |
| `voxel_generation_context` lifecycle | 7 cases, VXC-L01, L08, L11, L12, L13, L14, and L18 | MISSING |
| Six standalone nested configuration classes | 60 non-D-source lifecycle cases (six classes × ten U/I/D lifecycle transitions) from the 96-case nested audit | MISSING |
| Six standalone nested configuration classes, D-source paths | 36 cases (six classes × copy/move × three destination states); see D-source matrix below | MISSING |

The original audits therefore contain **112 confirmed missing lifecycle cases**: 16 outer config/context cases and 96 nested-class cases. Within that number, **38 are D-source propagation cases** (2 outer-config rows plus 36 nested rows). `VXC-L15` is a further D-source case but remains a contract/code mismatch pending implementation correction, so it is kept out of the 112 MISSING subtotal.

## Mandatory lifecycle abort behavior

The authoritative `Libft/AGENTS.md` lifecycle/error contract requires aborts for already-initialized `initialize()`, copy/move from a U source, and methods that require an initialized receiver. The source inventories correctly mark disputed cases provisional; tests must not be written to preserve the current error-return behavior.

| Owner surface | Exact independent cases | Status and current source behavior |
|---|---:|---|
| 33 `voxel_generation_config` setters × U/D | 66 | Contract-mismatch cases. Source currently returns `FT_ERR_NOT_INITIALISED`; no module exception is documented. The one existing U assertion is listed as a correction below. |
| 34 nested-class setters × U/D | 68 | Contract-mismatch cases across biome (6 setters), feature (4), ore (7), underground structure (7), fluids (6), and layers (4). Source returns `FT_ERR_NOT_INITIALISED` in both U and D. |
| `voxel_generation_context::config()`, `configuration_signature()`, and `region_configuration_signature()` × U/D | 6 | Missing guard behavior: current methods return the embedded config/zero signatures without checking context state. `is_initialised()` is the intentional state query and is excluded. |
| `voxel_script_execute` with script input in U or D | 2 | `script.c_str()` / `script.size()` require an initialized `ft_string` and follow its abort contract. Keep bridge, chunk, config, seed, and asset root valid and initialized so the script input state is the observed boundary. |
| Config/context and nested lifecycle guards | 25 | Contract-mismatch cases: config (3), context (3, including active-config input U), six nested classes (18), and active-config input D (1). Current bodies return error codes where AGENTS requires abort. |

The required mandatory-abort inventory is **167 independent cases** (66 + 68 + 6 + 2 + 25). **166 need new test registrations; one existing test body needs a correction**: the U `set_sea_level` assertion in `test_voxel_generation_config_lifecycle_and_mutator_methods` currently expects `FT_ERR_NOT_INITIALISED`. Once the source follows the contract, that assertion belongs in a subprocess abort test. The lifecycle guard cases remain source-correction obligations, not contract ambiguities.

## Destroyed-source propagation is a separate exception

AGENTS explicitly permits a D source in copy/move propagation and requires the destination to end D. These are ordinary success/state propagation cases, not mandatory abort tests. Keep each destination state separate:

| Owner and operation | Destination U | Destination D | Destination I | Total |
|---|---|---|---|---:|
| `voxel_generation_config::initialize(other)` with source D | success; destination ends D | success; destination remains D | success; destination becomes D | 3 |
| `voxel_generation_config::move(other)` with source D | success; both end D | success; both end D | success; both end D | 3 |
| `voxel_generation_context::move(other)` with source D | success; both end D | success; both end D | success; both end D | 3 |
| Six nested types, each copy-initialize from D source | success; destination D | success; destination D | success; destination D | 18 |
| Six nested types, each move from D source | success; both D | success; both D | success; both D | 18 |
| **Total** |  |  |  | **45** |

Thirty-nine of these state-specific rows are already represented by the two VGC D-source rows, the nested audit's 36 rows, and VXC-L15's U-destination move row. **Six additional destination-state rows** must be made explicit: four config D-source cases for destinations D/I and two context move D-source cases for destinations D/I. Context move from D currently returns `FT_ERR_INVALID_ARGUMENT`; keep this implementation mismatch visible and do not write tests that assert the current result. `voxel_generation_context::initialize(config)` requires an active config input; U/D config inputs are mandatory-abort cases and do not use D-source propagation.

### Atomic mandatory-abort test specifications

Every row below is a separate registration. For setters, pass a type-correct, otherwise valid fixture so receiver lifecycle is the only fault. These are required outcomes under AGENTS; current return-code guards are source defects, not a reason to assert the current code.

#### Generation-config setter guards

| ID | Exact FT_TEST | Receiver | Required outcome |
|---|---|---|---|
| VGC-S-001 | `test_voxel_generation_config_set_sea_level_rejects_uninitialized` | `voxel_generation_config::set_sea_level`, U | Abort before mutation. |
| VGC-S-002 | `test_voxel_generation_config_set_sea_level_rejects_destroyed` | `voxel_generation_config::set_sea_level`, D | Abort before mutation. |
| VGC-S-003 | `test_voxel_generation_config_set_noise_scales_rejects_uninitialized` | `voxel_generation_config::set_noise_scales`, U | Abort before mutation. |
| VGC-S-004 | `test_voxel_generation_config_set_noise_scales_rejects_destroyed` | `voxel_generation_config::set_noise_scales`, D | Abort before mutation. |
| VGC-S-005 | `test_voxel_generation_config_set_biome_size_control_enabled_rejects_uninitialized` | `voxel_generation_config::set_biome_size_control_enabled`, U | Abort before mutation. |
| VGC-S-006 | `test_voxel_generation_config_set_biome_size_control_enabled_rejects_destroyed` | `voxel_generation_config::set_biome_size_control_enabled`, D | Abort before mutation. |
| VGC-S-007 | `test_voxel_generation_config_set_biome_size_range_rejects_uninitialized` | `voxel_generation_config::set_biome_size_range`, U | Abort before mutation. |
| VGC-S-008 | `test_voxel_generation_config_set_biome_size_range_rejects_destroyed` | `voxel_generation_config::set_biome_size_range`, D | Abort before mutation. |
| VGC-S-009 | `test_voxel_generation_config_set_biome_size_range_for_biome_rejects_uninitialized` | `voxel_generation_config::set_biome_size_range_for_biome`, U | Abort before mutation. |
| VGC-S-010 | `test_voxel_generation_config_set_biome_size_range_for_biome_rejects_destroyed` | `voxel_generation_config::set_biome_size_range_for_biome`, D | Abort before mutation. |
| VGC-S-011 | `test_voxel_generation_config_set_biome_size_override_enabled_rejects_uninitialized` | `voxel_generation_config::set_biome_size_override_enabled`, U | Abort before mutation. |
| VGC-S-012 | `test_voxel_generation_config_set_biome_size_override_enabled_rejects_destroyed` | `voxel_generation_config::set_biome_size_override_enabled`, D | Abort before mutation. |
| VGC-S-013 | `test_voxel_generation_config_set_water_chance_percent_rejects_uninitialized` | `voxel_generation_config::set_water_chance_percent`, U | Abort before mutation. |
| VGC-S-014 | `test_voxel_generation_config_set_water_chance_percent_rejects_destroyed` | `voxel_generation_config::set_water_chance_percent`, D | Abort before mutation. |
| VGC-S-015 | `test_voxel_generation_config_set_biome_count_rejects_uninitialized` | `voxel_generation_config::set_biome_count`, U | Abort before mutation. |
| VGC-S-016 | `test_voxel_generation_config_set_biome_count_rejects_destroyed` | `voxel_generation_config::set_biome_count`, D | Abort before mutation. |
| VGC-S-017 | `test_voxel_generation_config_set_biome_selector_rejects_uninitialized` | `voxel_generation_config::set_biome_selector`, U | Abort before mutation. |
| VGC-S-018 | `test_voxel_generation_config_set_biome_selector_rejects_destroyed` | `voxel_generation_config::set_biome_selector`, D | Abort before mutation. |
| VGC-S-019 | `test_voxel_generation_config_set_cross_chunk_writer_rejects_uninitialized` | `voxel_generation_config::set_cross_chunk_writer`, U | Abort before mutation. |
| VGC-S-020 | `test_voxel_generation_config_set_cross_chunk_writer_rejects_destroyed` | `voxel_generation_config::set_cross_chunk_writer`, D | Abort before mutation. |
| VGC-S-021 | `test_voxel_generation_config_set_cross_chunk_reader_rejects_uninitialized` | `voxel_generation_config::set_cross_chunk_reader`, U | Abort before mutation. |
| VGC-S-022 | `test_voxel_generation_config_set_cross_chunk_reader_rejects_destroyed` | `voxel_generation_config::set_cross_chunk_reader`, D | Abort before mutation. |
| VGC-S-023 | `test_voxel_generation_config_set_biome_rejects_uninitialized` | `voxel_generation_config::set_biome`, U | Abort before mutation. |
| VGC-S-024 | `test_voxel_generation_config_set_biome_rejects_destroyed` | `voxel_generation_config::set_biome`, D | Abort before mutation. |
| VGC-S-025 | `test_voxel_generation_config_set_biome_profile_rejects_uninitialized` | `voxel_generation_config::set_biome_profile`, U | Abort before mutation. |
| VGC-S-026 | `test_voxel_generation_config_set_biome_profile_rejects_destroyed` | `voxel_generation_config::set_biome_profile`, D | Abort before mutation. |
| VGC-S-027 | `test_voxel_generation_config_set_biome_height_profile_rejects_uninitialized` | `voxel_generation_config::set_biome_height_profile`, U | Abort before mutation. |
| VGC-S-028 | `test_voxel_generation_config_set_biome_height_profile_rejects_destroyed` | `voxel_generation_config::set_biome_height_profile`, D | Abort before mutation. |
| VGC-S-029 | `test_voxel_generation_config_set_biome_block_palette_rejects_uninitialized` | `voxel_generation_config::set_biome_block_palette`, U | Abort before mutation. |
| VGC-S-030 | `test_voxel_generation_config_set_biome_block_palette_rejects_destroyed` | `voxel_generation_config::set_biome_block_palette`, D | Abort before mutation. |
| VGC-S-031 | `test_voxel_generation_config_set_biome_decoration_policy_rejects_uninitialized` | `voxel_generation_config::set_biome_decoration_policy`, U | Abort before mutation. |
| VGC-S-032 | `test_voxel_generation_config_set_biome_decoration_policy_rejects_destroyed` | `voxel_generation_config::set_biome_decoration_policy`, D | Abort before mutation. |
| VGC-S-033 | `test_voxel_generation_config_set_biome_snow_caps_enabled_rejects_uninitialized` | `voxel_generation_config::set_biome_snow_caps_enabled`, U | Abort before mutation. |
| VGC-S-034 | `test_voxel_generation_config_set_biome_snow_caps_enabled_rejects_destroyed` | `voxel_generation_config::set_biome_snow_caps_enabled`, D | Abort before mutation. |
| VGC-S-035 | `test_voxel_generation_config_set_biome_mountain_ridges_enabled_rejects_uninitialized` | `voxel_generation_config::set_biome_mountain_ridges_enabled`, U | Abort before mutation. |
| VGC-S-036 | `test_voxel_generation_config_set_biome_mountain_ridges_enabled_rejects_destroyed` | `voxel_generation_config::set_biome_mountain_ridges_enabled`, D | Abort before mutation. |
| VGC-S-037 | `test_voxel_generation_config_set_biome_tree_template_override_rejects_uninitialized` | `voxel_generation_config::set_biome_tree_template_override`, U | Abort before mutation. |
| VGC-S-038 | `test_voxel_generation_config_set_biome_tree_template_override_rejects_destroyed` | `voxel_generation_config::set_biome_tree_template_override`, D | Abort before mutation. |
| VGC-S-039 | `test_voxel_generation_config_set_feature_rejects_uninitialized` | `voxel_generation_config::set_feature`, U | Abort before mutation. |
| VGC-S-040 | `test_voxel_generation_config_set_feature_rejects_destroyed` | `voxel_generation_config::set_feature`, D | Abort before mutation. |
| VGC-S-041 | `test_voxel_generation_config_set_ore_rule_rejects_uninitialized` | `voxel_generation_config::set_ore_rule`, U | Abort before mutation. |
| VGC-S-042 | `test_voxel_generation_config_set_ore_rule_rejects_destroyed` | `voxel_generation_config::set_ore_rule`, D | Abort before mutation. |
| VGC-S-043 | `test_voxel_generation_config_set_underground_structures_rejects_uninitialized` | `voxel_generation_config::set_underground_structures`, U | Abort before mutation. |
| VGC-S-044 | `test_voxel_generation_config_set_underground_structures_rejects_destroyed` | `voxel_generation_config::set_underground_structures`, D | Abort before mutation. |
| VGC-S-045 | `test_voxel_generation_config_set_fluids_rejects_uninitialized` | `voxel_generation_config::set_fluids`, U | Abort before mutation. |
| VGC-S-046 | `test_voxel_generation_config_set_fluids_rejects_destroyed` | `voxel_generation_config::set_fluids`, D | Abort before mutation. |
| VGC-S-047 | `test_voxel_generation_config_set_layers_rejects_uninitialized` | `voxel_generation_config::set_layers`, U | Abort before mutation. |
| VGC-S-048 | `test_voxel_generation_config_set_layers_rejects_destroyed` | `voxel_generation_config::set_layers`, D | Abort before mutation. |
| VGC-S-049 | `test_voxel_generation_config_set_feature_count_rejects_uninitialized` | `voxel_generation_config::set_feature_count`, U | Abort before mutation. |
| VGC-S-050 | `test_voxel_generation_config_set_feature_count_rejects_destroyed` | `voxel_generation_config::set_feature_count`, D | Abort before mutation. |
| VGC-S-051 | `test_voxel_generation_config_set_ore_rule_count_rejects_uninitialized` | `voxel_generation_config::set_ore_rule_count`, U | Abort before mutation. |
| VGC-S-052 | `test_voxel_generation_config_set_ore_rule_count_rejects_destroyed` | `voxel_generation_config::set_ore_rule_count`, D | Abort before mutation. |
| VGC-S-053 | `test_voxel_generation_config_set_biome_transitions_enabled_rejects_uninitialized` | `voxel_generation_config::set_biome_transitions_enabled`, U | Abort before mutation. |
| VGC-S-054 | `test_voxel_generation_config_set_biome_transitions_enabled_rejects_destroyed` | `voxel_generation_config::set_biome_transitions_enabled`, D | Abort before mutation. |
| VGC-S-055 | `test_voxel_generation_config_set_biome_transition_settings_rejects_uninitialized` | `voxel_generation_config::set_biome_transition_settings`, U | Abort before mutation. |
| VGC-S-056 | `test_voxel_generation_config_set_biome_transition_settings_rejects_destroyed` | `voxel_generation_config::set_biome_transition_settings`, D | Abort before mutation. |
| VGC-S-057 | `test_voxel_generation_config_set_mountain_ridges_enabled_rejects_uninitialized` | `voxel_generation_config::set_mountain_ridges_enabled`, U | Abort before mutation. |
| VGC-S-058 | `test_voxel_generation_config_set_mountain_ridges_enabled_rejects_destroyed` | `voxel_generation_config::set_mountain_ridges_enabled`, D | Abort before mutation. |
| VGC-S-059 | `test_voxel_generation_config_set_erosion_enabled_rejects_uninitialized` | `voxel_generation_config::set_erosion_enabled`, U | Abort before mutation. |
| VGC-S-060 | `test_voxel_generation_config_set_erosion_enabled_rejects_destroyed` | `voxel_generation_config::set_erosion_enabled`, D | Abort before mutation. |
| VGC-S-061 | `test_voxel_generation_config_set_mountain_ridge_settings_rejects_uninitialized` | `voxel_generation_config::set_mountain_ridge_settings`, U | Abort before mutation. |
| VGC-S-062 | `test_voxel_generation_config_set_mountain_ridge_settings_rejects_destroyed` | `voxel_generation_config::set_mountain_ridge_settings`, D | Abort before mutation. |
| VGC-S-063 | `test_voxel_generation_config_set_erosion_settings_rejects_uninitialized` | `voxel_generation_config::set_erosion_settings`, U | Abort before mutation. |
| VGC-S-064 | `test_voxel_generation_config_set_erosion_settings_rejects_destroyed` | `voxel_generation_config::set_erosion_settings`, D | Abort before mutation. |
| VGC-S-065 | `test_voxel_generation_config_set_cross_chunk_features_enabled_rejects_uninitialized` | `voxel_generation_config::set_cross_chunk_features_enabled`, U | Abort before mutation. |
| VGC-S-066 | `test_voxel_generation_config_set_cross_chunk_features_enabled_rejects_destroyed` | `voxel_generation_config::set_cross_chunk_features_enabled`, D | Abort before mutation. |

#### Nested configuration setter guards

| ID | Exact FT_TEST | Receiver | Required outcome |
|---|---|---|---|
| VXN-S-001 | `test_voxel_biome_definition_set_profile_rejects_uninitialized` | `biome config::set_profile`, U | Abort before mutation. |
| VXN-S-002 | `test_voxel_biome_definition_set_profile_rejects_destroyed` | `biome config::set_profile`, D | Abort before mutation. |
| VXN-S-003 | `test_voxel_biome_definition_set_block_palette_rejects_uninitialized` | `biome config::set_block_palette`, U | Abort before mutation. |
| VXN-S-004 | `test_voxel_biome_definition_set_block_palette_rejects_destroyed` | `biome config::set_block_palette`, D | Abort before mutation. |
| VXN-S-005 | `test_voxel_biome_definition_set_decoration_policy_rejects_uninitialized` | `biome config::set_decoration_policy`, U | Abort before mutation. |
| VXN-S-006 | `test_voxel_biome_definition_set_decoration_policy_rejects_destroyed` | `biome config::set_decoration_policy`, D | Abort before mutation. |
| VXN-S-007 | `test_voxel_biome_definition_set_snow_cap_policy_rejects_uninitialized` | `biome config::set_snow_cap_policy`, U | Abort before mutation. |
| VXN-S-008 | `test_voxel_biome_definition_set_snow_cap_policy_rejects_destroyed` | `biome config::set_snow_cap_policy`, D | Abort before mutation. |
| VXN-S-009 | `test_voxel_biome_definition_set_mountain_ridge_policy_rejects_uninitialized` | `biome config::set_mountain_ridge_policy`, U | Abort before mutation. |
| VXN-S-010 | `test_voxel_biome_definition_set_mountain_ridge_policy_rejects_destroyed` | `biome config::set_mountain_ridge_policy`, D | Abort before mutation. |
| VXN-S-011 | `test_voxel_biome_definition_set_tree_template_override_rejects_uninitialized` | `biome config::set_tree_template_override`, U | Abort before mutation. |
| VXN-S-012 | `test_voxel_biome_definition_set_tree_template_override_rejects_destroyed` | `biome config::set_tree_template_override`, D | Abort before mutation. |
| VXN-S-013 | `test_voxel_feature_rule_set_template_rejects_uninitialized` | `feature config::set_template`, U | Abort before mutation. |
| VXN-S-014 | `test_voxel_feature_rule_set_template_rejects_destroyed` | `feature config::set_template`, D | Abort before mutation. |
| VXN-S-015 | `test_voxel_feature_rule_set_biome_range_rejects_uninitialized` | `feature config::set_biome_range`, U | Abort before mutation. |
| VXN-S-016 | `test_voxel_feature_rule_set_biome_range_rejects_destroyed` | `feature config::set_biome_range`, D | Abort before mutation. |
| VXN-S-017 | `test_voxel_feature_rule_set_chance_rejects_uninitialized` | `feature config::set_chance`, U | Abort before mutation. |
| VXN-S-018 | `test_voxel_feature_rule_set_chance_rejects_destroyed` | `feature config::set_chance`, D | Abort before mutation. |
| VXN-S-019 | `test_voxel_feature_rule_set_requires_dry_land_rejects_uninitialized` | `feature config::set_requires_dry_land`, U | Abort before mutation. |
| VXN-S-020 | `test_voxel_feature_rule_set_requires_dry_land_rejects_destroyed` | `feature config::set_requires_dry_land`, D | Abort before mutation. |
| VXN-S-021 | `test_voxel_ore_rule_set_range_rejects_uninitialized` | `ore config::set_range`, U | Abort before mutation. |
| VXN-S-022 | `test_voxel_ore_rule_set_range_rejects_destroyed` | `ore config::set_range`, D | Abort before mutation. |
| VXN-S-023 | `test_voxel_ore_rule_set_depth_range_rejects_uninitialized` | `ore config::set_depth_range`, U | Abort before mutation. |
| VXN-S-024 | `test_voxel_ore_rule_set_depth_range_rejects_destroyed` | `ore config::set_depth_range`, D | Abort before mutation. |
| VXN-S-025 | `test_voxel_ore_rule_set_vein_rejects_uninitialized` | `ore config::set_vein`, U | Abort before mutation. |
| VXN-S-026 | `test_voxel_ore_rule_set_vein_rejects_destroyed` | `ore config::set_vein`, D | Abort before mutation. |
| VXN-S-027 | `test_voxel_ore_rule_set_vein_size_range_rejects_uninitialized` | `ore config::set_vein_size_range`, U | Abort before mutation. |
| VXN-S-028 | `test_voxel_ore_rule_set_vein_size_range_rejects_destroyed` | `ore config::set_vein_size_range`, D | Abort before mutation. |
| VXN-S-029 | `test_voxel_ore_rule_set_frequency_range_rejects_uninitialized` | `ore config::set_frequency_range`, U | Abort before mutation. |
| VXN-S-030 | `test_voxel_ore_rule_set_frequency_range_rejects_destroyed` | `ore config::set_frequency_range`, D | Abort before mutation. |
| VXN-S-031 | `test_voxel_ore_rule_set_enabled_rejects_uninitialized` | `ore config::set_enabled`, U | Abort before mutation. |
| VXN-S-032 | `test_voxel_ore_rule_set_enabled_rejects_destroyed` | `ore config::set_enabled`, D | Abort before mutation. |
| VXN-S-033 | `test_voxel_ore_rule_set_ore_replacement_rejects_uninitialized` | `ore config::set_ore_replacement`, U | Abort before mutation. |
| VXN-S-034 | `test_voxel_ore_rule_set_ore_replacement_rejects_destroyed` | `ore config::set_ore_replacement`, D | Abort before mutation. |
| VXN-S-035 | `test_voxel_underground_structure_config_set_enabled_rejects_uninitialized` | `voxel_underground_structure_config::set_enabled`, U | Abort before mutation. |
| VXN-S-036 | `test_voxel_underground_structure_config_set_enabled_rejects_destroyed` | `voxel_underground_structure_config::set_enabled`, D | Abort before mutation. |
| VXN-S-037 | `test_voxel_underground_structure_config_set_chances_rejects_uninitialized` | `voxel_underground_structure_config::set_chances`, U | Abort before mutation. |
| VXN-S-038 | `test_voxel_underground_structure_config_set_chances_rejects_destroyed` | `voxel_underground_structure_config::set_chances`, D | Abort before mutation. |
| VXN-S-039 | `test_voxel_underground_structure_config_set_height_range_rejects_uninitialized` | `voxel_underground_structure_config::set_height_range`, U | Abort before mutation. |
| VXN-S-040 | `test_voxel_underground_structure_config_set_height_range_rejects_destroyed` | `voxel_underground_structure_config::set_height_range`, D | Abort before mutation. |
| VXN-S-041 | `test_voxel_underground_structure_config_set_shape_rejects_uninitialized` | `voxel_underground_structure_config::set_shape`, U | Abort before mutation. |
| VXN-S-042 | `test_voxel_underground_structure_config_set_shape_rejects_destroyed` | `voxel_underground_structure_config::set_shape`, D | Abort before mutation. |
| VXN-S-043 | `test_voxel_underground_structure_config_set_cave_shape_rejects_uninitialized` | `voxel_underground_structure_config::set_cave_shape`, U | Abort before mutation. |
| VXN-S-044 | `test_voxel_underground_structure_config_set_cave_shape_rejects_destroyed` | `voxel_underground_structure_config::set_cave_shape`, D | Abort before mutation. |
| VXN-S-045 | `test_voxel_underground_structure_config_set_cave_entrances_rejects_uninitialized` | `voxel_underground_structure_config::set_cave_entrances`, U | Abort before mutation. |
| VXN-S-046 | `test_voxel_underground_structure_config_set_cave_entrances_rejects_destroyed` | `voxel_underground_structure_config::set_cave_entrances`, D | Abort before mutation. |
| VXN-S-047 | `test_voxel_underground_structure_config_set_cavern_rooms_rejects_uninitialized` | `voxel_underground_structure_config::set_cavern_rooms`, U | Abort before mutation. |
| VXN-S-048 | `test_voxel_underground_structure_config_set_cavern_rooms_rejects_destroyed` | `voxel_underground_structure_config::set_cavern_rooms`, D | Abort before mutation. |
| VXN-S-049 | `test_voxel_fluid_config_set_enabled_rejects_uninitialized` | `voxel_fluid_config::set_enabled`, U | Abort before mutation. |
| VXN-S-050 | `test_voxel_fluid_config_set_enabled_rejects_destroyed` | `voxel_fluid_config::set_enabled`, D | Abort before mutation. |
| VXN-S-051 | `test_voxel_fluid_config_set_underground_lakes_enabled_rejects_uninitialized` | `voxel_fluid_config::set_underground_lakes_enabled`, U | Abort before mutation. |
| VXN-S-052 | `test_voxel_fluid_config_set_underground_lakes_enabled_rejects_destroyed` | `voxel_fluid_config::set_underground_lakes_enabled`, D | Abort before mutation. |
| VXN-S-053 | `test_voxel_fluid_config_set_river_settings_rejects_uninitialized` | `voxel_fluid_config::set_river_settings`, U | Abort before mutation. |
| VXN-S-054 | `test_voxel_fluid_config_set_river_settings_rejects_destroyed` | `voxel_fluid_config::set_river_settings`, D | Abort before mutation. |
| VXN-S-055 | `test_voxel_fluid_config_set_lake_settings_rejects_uninitialized` | `voxel_fluid_config::set_lake_settings`, U | Abort before mutation. |
| VXN-S-056 | `test_voxel_fluid_config_set_lake_settings_rejects_destroyed` | `voxel_fluid_config::set_lake_settings`, D | Abort before mutation. |
| VXN-S-057 | `test_voxel_fluid_config_set_surface_water_depths_rejects_uninitialized` | `voxel_fluid_config::set_surface_water_depths`, U | Abort before mutation. |
| VXN-S-058 | `test_voxel_fluid_config_set_surface_water_depths_rejects_destroyed` | `voxel_fluid_config::set_surface_water_depths`, D | Abort before mutation. |
| VXN-S-059 | `test_voxel_fluid_config_set_underground_lake_settings_rejects_uninitialized` | `voxel_fluid_config::set_underground_lake_settings`, U | Abort before mutation. |
| VXN-S-060 | `test_voxel_fluid_config_set_underground_lake_settings_rejects_destroyed` | `voxel_fluid_config::set_underground_lake_settings`, D | Abort before mutation. |
| VXN-S-061 | `test_voxel_layer_config_set_enabled_rejects_uninitialized` | `voxel_layer_config::set_enabled`, U | Abort before mutation. |
| VXN-S-062 | `test_voxel_layer_config_set_enabled_rejects_destroyed` | `voxel_layer_config::set_enabled`, D | Abort before mutation. |
| VXN-S-063 | `test_voxel_layer_config_set_depths_rejects_uninitialized` | `voxel_layer_config::set_depths`, U | Abort before mutation. |
| VXN-S-064 | `test_voxel_layer_config_set_depths_rejects_destroyed` | `voxel_layer_config::set_depths`, D | Abort before mutation. |
| VXN-S-065 | `test_voxel_layer_config_set_snowline_rejects_uninitialized` | `voxel_layer_config::set_snowline`, U | Abort before mutation. |
| VXN-S-066 | `test_voxel_layer_config_set_snowline_rejects_destroyed` | `voxel_layer_config::set_snowline`, D | Abort before mutation. |
| VXN-S-067 | `test_voxel_layer_config_set_block_palette_rejects_uninitialized` | `voxel_layer_config::set_block_palette`, U | Abort before mutation. |
| VXN-S-068 | `test_voxel_layer_config_set_block_palette_rejects_destroyed` | `voxel_layer_config::set_block_palette`, D | Abort before mutation. |

#### Context access and script-input guards

| ID | Exact FT_TEST | Operation / state | Required outcome |
|---|---|---|---|
| VXC-A-01 | `test_voxel_generation_context_config_uninitialized_aborts` | `config()`, U context | Abort before returning the config/signature. |
| VXC-A-02 | `test_voxel_generation_context_config_destroyed_aborts` | `config()`, D context | Abort before returning the config/signature. |
| VXC-A-03 | `test_voxel_generation_context_configuration_signature_uninitialized_aborts` | `configuration_signature()`, U context | Abort before returning the config/signature. |
| VXC-A-04 | `test_voxel_generation_context_configuration_signature_destroyed_aborts` | `configuration_signature()`, D context | Abort before returning the config/signature. |
| VXC-A-05 | `test_voxel_generation_context_region_configuration_signature_uninitialized_aborts` | `region_configuration_signature()`, U context | Abort before returning the config/signature. |
| VXC-A-06 | `test_voxel_generation_context_region_configuration_signature_destroyed_aborts` | `region_configuration_signature()`, D context | Abort before returning the config/signature. |
| VXS-A-07 | `test_voxel_script_execute_uninitialized_script_aborts` | `voxel_script_execute` with script U; all other arguments initialized and valid | Abort at the `ft_string` lifecycle boundary. |
| VXS-A-08 | `test_voxel_script_execute_destroyed_script_aborts` | `voxel_script_execute` with script D; all other arguments initialized and valid | Abort at the `ft_string` lifecycle boundary. |

#### Lifecycle misuse guards

| ID | Exact FT_TEST | Required outcome after source correction | Current implementation discrepancy |
|---|---|---|---|
| VGC-L03 | `test_voxel_generation_config_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VGC-L09 | `test_voxel_generation_config_copy_from_uninitialized_source_aborts` | Copy initialize from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VGC-L15 | `test_voxel_generation_config_move_from_uninitialized_source_aborts` | Move from U source aborts. | Delegates to copy initialize and returns FT_ERR_NOT_INITIALISED. |
| VXC-L04 | `test_voxel_generation_context_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VXC-L17-U | `test_voxel_generation_context_initialize_with_uninitialized_config_aborts` | `initialize(config)` with config U | Abort because this ordinary active-config argument must be initialized. |
| VXC-L10 | `test_voxel_generation_context_move_from_uninitialized_source_aborts` | Move from U context aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXC-L17-D | `test_voxel_generation_context_initialize_with_destroyed_config_aborts` | `initialize(config)` with config D | Abort because this ordinary active-config argument must be initialized. |
| VXN-biome-INIT | `test_voxel_biome_definition_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VXN-biome-COPY-U | `test_voxel_biome_definition_copy_from_uninitialized_source_aborts` | Copy initialize from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-biome-MOVE-U | `test_voxel_biome_definition_move_from_uninitialized_source_aborts` | Move from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-feature-INIT | `test_voxel_feature_rule_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VXN-feature-COPY-U | `test_voxel_feature_rule_copy_from_uninitialized_source_aborts` | Copy initialize from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-feature-MOVE-U | `test_voxel_feature_rule_move_from_uninitialized_source_aborts` | Move from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-ore-INIT | `test_voxel_ore_rule_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VXN-ore-COPY-U | `test_voxel_ore_rule_copy_from_uninitialized_source_aborts` | Copy initialize from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-ore-MOVE-U | `test_voxel_ore_rule_move_from_uninitialized_source_aborts` | Move from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-underground_structure-INIT | `test_voxel_underground_structure_config_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VXN-underground_structure-COPY-U | `test_voxel_underground_structure_config_copy_from_uninitialized_source_aborts` | Copy initialize from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-underground_structure-MOVE-U | `test_voxel_underground_structure_config_move_from_uninitialized_source_aborts` | Move from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-fluid-INIT | `test_voxel_fluid_config_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VXN-fluid-COPY-U | `test_voxel_fluid_config_copy_from_uninitialized_source_aborts` | Copy initialize from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-fluid-MOVE-U | `test_voxel_fluid_config_move_from_uninitialized_source_aborts` | Move from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-layer-INIT | `test_voxel_layer_config_initialize_twice_aborts` | Second initialize aborts. | Returns FT_ERR_INVALID_OPERATION. |
| VXN-layer-COPY-U | `test_voxel_layer_config_copy_from_uninitialized_source_aborts` | Copy initialize from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |
| VXN-layer-MOVE-U | `test_voxel_layer_config_move_from_uninitialized_source_aborts` | Move from U source aborts. | Returns FT_ERR_NOT_INITIALISED. |

**Lifecycle misuse guard count:** 25 rows (config 3; context 3 including U-config input; six nested classes 18; plus the D-config input row). All are mandatory contract obligations, not unresolved contract choices. The two context config-input rows are ordinary lifecycle argument validation, not D-source propagation.

### Atomic D-source propagation cases

D-source propagation is the explicit AGENTS exception to the initialized-source abort rule. Each row is a separate registration and expects success with exact DESTROYED-state observation. Current `is_initialised()` cannot distinguish U from D, so these tests need the documented test-build state inspection for source and destination.

| ID | Exact FT_TEST | Operation and states | Expected result |
|---|---|---|---|
| VXD-01 | `test_voxel_generation_config_copy_initialize_from_destroyed_source_to_u_destination` | `voxel_generation_config::initialize`; D source config, destination U | Success; destination ends D; source remains D. |
| VXD-02 | `test_voxel_generation_config_copy_initialize_from_destroyed_source_to_d_destination` | `voxel_generation_config::initialize`; D source config, destination D | Success; destination ends D; source remains D. |
| VXD-03 | `test_voxel_generation_config_copy_initialize_from_destroyed_source_to_i_destination` | `voxel_generation_config::initialize`; D source config, destination I | Success; destination ends D; source remains D. |
| VXD-04 | `test_voxel_generation_config_move_from_destroyed_source_to_u_destination` | `voxel_generation_config::move`; D source config, destination U | Success; destination ends D; source remains D. |
| VXD-05 | `test_voxel_generation_config_move_from_destroyed_source_to_d_destination` | `voxel_generation_config::move`; D source config, destination D | Success; destination ends D; source remains D. |
| VXD-06 | `test_voxel_generation_config_move_from_destroyed_source_to_i_destination` | `voxel_generation_config::move`; D source config, destination I | Success; destination ends D; source remains D. |
| VXD-07 | `test_voxel_generation_context_move_from_destroyed_source_to_u_destination` | `voxel_generation_context::move`; D source context, destination U | Success; destination ends D; source remains D. |
| VXD-08 | `test_voxel_generation_context_move_from_destroyed_source_to_d_destination` | `voxel_generation_context::move`; D source context, destination D | Success; destination ends D; source remains D. |
| VXD-09 | `test_voxel_generation_context_move_from_destroyed_source_to_i_destination` | `voxel_generation_context::move`; D source context, destination I | Success; destination ends D; source remains D. |
| VXD-10 | `test_voxel_biome_definition_copy_initialize_from_destroyed_source_to_u_destination` | `voxel_biome_definition::copy_initialize`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-11 | `test_voxel_biome_definition_copy_initialize_from_destroyed_source_to_d_destination` | `voxel_biome_definition::copy_initialize`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-12 | `test_voxel_biome_definition_copy_initialize_from_destroyed_source_to_i_destination` | `voxel_biome_definition::copy_initialize`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-13 | `test_voxel_biome_definition_move_from_destroyed_source_to_u_destination` | `voxel_biome_definition::move`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-14 | `test_voxel_biome_definition_move_from_destroyed_source_to_d_destination` | `voxel_biome_definition::move`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-15 | `test_voxel_biome_definition_move_from_destroyed_source_to_i_destination` | `voxel_biome_definition::move`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-16 | `test_voxel_feature_rule_copy_initialize_from_destroyed_source_to_u_destination` | `voxel_feature_rule::copy_initialize`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-17 | `test_voxel_feature_rule_copy_initialize_from_destroyed_source_to_d_destination` | `voxel_feature_rule::copy_initialize`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-18 | `test_voxel_feature_rule_copy_initialize_from_destroyed_source_to_i_destination` | `voxel_feature_rule::copy_initialize`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-19 | `test_voxel_feature_rule_move_from_destroyed_source_to_u_destination` | `voxel_feature_rule::move`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-20 | `test_voxel_feature_rule_move_from_destroyed_source_to_d_destination` | `voxel_feature_rule::move`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-21 | `test_voxel_feature_rule_move_from_destroyed_source_to_i_destination` | `voxel_feature_rule::move`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-22 | `test_voxel_ore_rule_copy_initialize_from_destroyed_source_to_u_destination` | `voxel_ore_rule::copy_initialize`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-23 | `test_voxel_ore_rule_copy_initialize_from_destroyed_source_to_d_destination` | `voxel_ore_rule::copy_initialize`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-24 | `test_voxel_ore_rule_copy_initialize_from_destroyed_source_to_i_destination` | `voxel_ore_rule::copy_initialize`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-25 | `test_voxel_ore_rule_move_from_destroyed_source_to_u_destination` | `voxel_ore_rule::move`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-26 | `test_voxel_ore_rule_move_from_destroyed_source_to_d_destination` | `voxel_ore_rule::move`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-27 | `test_voxel_ore_rule_move_from_destroyed_source_to_i_destination` | `voxel_ore_rule::move`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-28 | `test_voxel_underground_structure_config_copy_initialize_from_destroyed_source_to_u_destination` | `voxel_underground_structure_config::copy_initialize`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-29 | `test_voxel_underground_structure_config_copy_initialize_from_destroyed_source_to_d_destination` | `voxel_underground_structure_config::copy_initialize`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-30 | `test_voxel_underground_structure_config_copy_initialize_from_destroyed_source_to_i_destination` | `voxel_underground_structure_config::copy_initialize`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-31 | `test_voxel_underground_structure_config_move_from_destroyed_source_to_u_destination` | `voxel_underground_structure_config::move`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-32 | `test_voxel_underground_structure_config_move_from_destroyed_source_to_d_destination` | `voxel_underground_structure_config::move`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-33 | `test_voxel_underground_structure_config_move_from_destroyed_source_to_i_destination` | `voxel_underground_structure_config::move`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-34 | `test_voxel_fluid_config_copy_initialize_from_destroyed_source_to_u_destination` | `voxel_fluid_config::copy_initialize`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-35 | `test_voxel_fluid_config_copy_initialize_from_destroyed_source_to_d_destination` | `voxel_fluid_config::copy_initialize`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-36 | `test_voxel_fluid_config_copy_initialize_from_destroyed_source_to_i_destination` | `voxel_fluid_config::copy_initialize`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-37 | `test_voxel_fluid_config_move_from_destroyed_source_to_u_destination` | `voxel_fluid_config::move`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-38 | `test_voxel_fluid_config_move_from_destroyed_source_to_d_destination` | `voxel_fluid_config::move`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-39 | `test_voxel_fluid_config_move_from_destroyed_source_to_i_destination` | `voxel_fluid_config::move`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-40 | `test_voxel_layer_config_copy_initialize_from_destroyed_source_to_u_destination` | `voxel_layer_config::copy_initialize`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-41 | `test_voxel_layer_config_copy_initialize_from_destroyed_source_to_d_destination` | `voxel_layer_config::copy_initialize`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-42 | `test_voxel_layer_config_copy_initialize_from_destroyed_source_to_i_destination` | `voxel_layer_config::copy_initialize`; D source, destination I | Success; destination ends D; source remains D. |
| VXD-43 | `test_voxel_layer_config_move_from_destroyed_source_to_u_destination` | `voxel_layer_config::move`; D source, destination U | Success; destination ends D; source remains D. |
| VXD-44 | `test_voxel_layer_config_move_from_destroyed_source_to_d_destination` | `voxel_layer_config::move`; D source, destination D | Success; destination ends D; source remains D. |
| VXD-45 | `test_voxel_layer_config_move_from_destroyed_source_to_i_destination` | `voxel_layer_config::move`; D source, destination I | Success; destination ends D; source remains D. |

**D-source propagation count: 45 atomic cases.** Thirty-nine are represented in prior inventories: VGC-L14/L20 (2), VXC-L15 (1), and the nested audit's 36 rows. Six additional destination-state rows make config destinations D/I and context-move destinations D/I explicit. The two context `initialize(config)` input-state rows are not in this count.

## Public generation runtime argument-state cases

The [runtime argument-state ledger](voxel_generation_runtime_arguments.md) supersedes the earlier eight representative VXR rows and covers each public overload independently.

## Output initialization is documented behavior

Do not treat an uninitialized JSON output string as a lifecycle abort case. Voxel JSON serializers build into a staging string and commit through `ft_string::move`, which initializes a U destination. `test_voxel_json_unsigned_boundaries_and_transaction` exercises each of the six nested serializers and the generation-config serializer through helpers with default-constructed output strings. The first nested serializer in `test_voxel_config_json_serialization_and_file_modes` also uses the default output. This behavior is **covered for all seven serializers**. Preserve separate checks for the serialized result and output replacement; none belongs in the mandatory-abort count.

## Scripting bridge/runtime missing cases

Existing bodies cover API registration/idempotency and its callback count, file-backed generation, custom runtime selection, custom-runtime multiline normalization and buffer flushing, malformed block writes, and both 15- and 17-argument block-registration forms. The ordinary invalid-argument test already contains four direct calls; those are listed as a test-body correction, not recounted as missing behavior.

| ID | Owner / operation | Exact case and expected result | Status |
|---|---|---|---|
| VXS-01 | Script callback `voxel_set_biome_size_control` | Execute one valid call with `1`; assert the config flag changes and other config fields stay unchanged. | MISSING |
| VXS-02 | Script callback `voxel_set_biome_size_range` | Execute one valid call with an ordinary valid min/max pair; assert only the global biome-size range changes. | MISSING |
| VXS-03 | Script callback `voxel_set_biome_size_range_for_biome` | Execute one valid call for biome index 0; assert only that biome's override bounds change. | MISSING |
| VXS-04 | `voxel_script_execute` numeric parsing | Execute `voxel_set_sea_level('invalid')` with valid seed/root and initialized participants; assert `FT_ERR_INVALID_ARGUMENT` and unchanged config. | MISSING |
| VXS-05 | `voxel_script_execute` signed numeric parsing | Execute a sea-level literal outside `int32_t`; assert `FT_ERR_OUT_OF_RANGE` and unchanged config. | MISSING |
| VXS-06 | `voxel_script_execute` unsigned numeric parsing | Execute a block ID literal outside `uint32_t`; assert `FT_ERR_OUT_OF_RANGE` and unchanged chunk. | MISSING |
| VXS-07 | `voxel_script_execute` empty input | Pass an initialized empty script and otherwise valid initialized participants; assert success and unchanged config/chunk. | MISSING |

These are **7 ordinary script/runtime cases**. The preexisting null-seed and null-asset-root checks remain separate ordinary argument outcomes. The script object itself has its own U/D abort rows above and must be valid in all ordinary parsing cases.

## Named existing-body corrections

These corrections enforce atomic evidence and remove one currently contradictory lifecycle assertion; they do not add duplicate behavior rows.

| Existing `FT_TEST` body | Correction |
|---|---|
| `test_voxel_generation_config_lifecycle_and_mutator_methods` | Replace the U `set_sea_level` return-code assertion with the mandatory-abort registration after source correction. Split default-state, default initialization, initialized `set_sea_level`, initialized `set_water_chance_percent`, initialized destroy, and repeated destroy into their own registrations. |
| `test_voxel_context_signatures_match_direct_hashes_for_each_policy` | Split the four policy-loop iterations into four registrations, one writer/feature policy combination per test. |
| `test_voxel_generation_context_freezes_world_policy` | Assert every setup result (`voxel_default_generation_config` and each config setter) before using the context; currently several setup returns are ignored. |
| `test_voxel_script_execute_rejects_invalid_arguments` | Split null asset root, null seed, short `voxel_write_generated_block` arity, and negative block ID into four independent registrations. |
| `test_voxel_script_execute_uses_custom_runtime_when_selected` | Split callback configuration/generation, CR/LF multiline normalization, and the over-1024-byte normalization-buffer path into three registrations. |
| `test_voxel_runtime_block_registration_loads_assets` | Split the regular block registration and the ore metadata registration into two registrations. |

**Named correction count: 6 existing test bodies.** In the first body, the U-setter expectation is the only contract-contradicting assertion; the other corrections isolate existing independent evidence or check setup results. The six corrections yield 21 independent registrations across those bodies (7 + 4 + 1 + 4 + 3 + 2), with the U-setter child governed by the mandatory-abort case above.

## Accepted net additions over the original configuration ledger

- **166 new lifecycle-abort cases** from 167 individual guard rows. Correct the existing U-state sea-level assertion in its original test instead of adding a second registration for that check.
- **Seven added destroyed-source propagation cases.** Six destination state pairings are new, and the original VXC-L15 proposal is now accepted under the explicit transfer contract.
- **Seven ordinary scripting cases.**
- **Net additions from this ledger: 180**, including 173 lifecycle and seven ordinary. The original 112 configuration cases remain counted separately. The [runtime argument-state cases](voxel_generation_runtime_arguments.md) and [persistence review](voxel_coordinate_persistence_followup.md) are separate.
- **Six existing registrations** require changes as specified above. The mechanical split of already demonstrated behavior stays outside the missing-coverage tally.
