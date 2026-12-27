# Voxel generation runtime argument-state cases

[Completed implementation and verification](voxel_implementation_batch.md) / [Test names by case ID](voxel_implementation_index.md)

The original review below records the planning baseline.

Each row names one public operation, one lifecycle operand, and one state. U means default-constructed; D means initialized and explicitly destroyed; I means initialized. Pass an ordinary seed, coordinate, template or stage mask as appropriate. For script execution, use an initialized script containing a valid callback expression and a valid asset root. Each non-target lifecycle operand should be fully initialized. Assert the child reached the targeted API and that the abort came from its lifecycle precondition rather than a nested mutation. Shared helpers may enforce the precondition if they do so before any side effects. A distinct public overload still gets a direct test.

The explicit coordinate argument itself is in the [coordinate and persistence review](voxel_coordinate_persistence_followup.md). Separate [receiver probes](voxel_generation_broader_followup.md) cover the generation config and context methods. The ordinary config-validity predicate reads configuration contents and requires an active input. `voxel_generation_context_is_initialised` is a state-only query. A differently typed config source to the context initializer requires an active config. Destroyed-source propagation applies to same-type copy and move operations.

| ID | Operation | Target operand and state | Expected outcome |
|---|---|---|---|
| VGRA-01 | `voxel_generate_chunk(chunk, seed)` | chunk, U | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-02 | `voxel_generate_chunk(chunk, seed)` | chunk, D | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-03 | `voxel_generate_chunk(chunk, x, z, seed)` | chunk, U | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-04 | `voxel_generate_chunk(chunk, x, z, seed)` | chunk, D | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-05 | `voxel_generate_chunk(chunk, x, z, seed, config)` | chunk, U | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-06 | `voxel_generate_chunk(chunk, x, z, seed, config)` | chunk, D | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-07 | `voxel_generate_chunk(chunk, x, z, seed, config)` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-08 | `voxel_generate_chunk(chunk, x, z, seed, config)` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-09 | `voxel_generate_chunk_with_context` | chunk, U | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-10 | `voxel_generate_chunk_with_context` | chunk, D | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-11 | `voxel_generate_chunk_with_context` | context, U | Require the context lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-12 | `voxel_generate_chunk_with_context` | context, D | Require the context lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-13 | `voxel_generate_chunk_with_stage_mask` | chunk, U | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-14 | `voxel_generate_chunk_with_stage_mask` | chunk, D | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-15 | `voxel_generate_chunk_with_stage_mask` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-16 | `voxel_generate_chunk_with_stage_mask` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-17 | `voxel_generate_chunk_at_world_coordinate` | chunk, U | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-18 | `voxel_generate_chunk_at_world_coordinate` | chunk, D | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-19 | `voxel_generate_chunk_at_world_coordinate` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-20 | `voxel_generate_chunk_at_world_coordinate` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-21 | `voxel_generate_chunk_in_region` | region, U | Require the region lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-22 | `voxel_generate_chunk_in_region` | region, D | Require the region lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-23 | `voxel_generate_chunk_in_region` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-24 | `voxel_generate_chunk_in_region` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-25 | `voxel_generate_chunk_in_region_with_context` | region, U | Require the region lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-26 | `voxel_generate_chunk_in_region_with_context` | region, D | Require the region lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-27 | `voxel_generate_chunk_in_region_with_context` | context, U | Require the context lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-28 | `voxel_generate_chunk_in_region_with_context` | context, D | Require the context lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-29 | `voxel_script_register_api` | bridge, U | Require the bridge lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-30 | `voxel_script_register_api` | bridge, D | Require the bridge lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-31 | `voxel_script_execute` | bridge, U | Require the bridge lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-32 | `voxel_script_execute` | bridge, D | Require the bridge lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-33 | `voxel_script_execute` | chunk, U | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-34 | `voxel_script_execute` | chunk, D | Require the chunk lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-35 | `voxel_script_execute` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-36 | `voxel_script_execute` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-37 | `voxel_generation_config_add_tree_template` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-38 | `voxel_generation_config_add_tree_template` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-39 | `voxel_generation_config_remove_tree_template` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-40 | `voxel_generation_config_remove_tree_template` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-41 | `voxel_generation_config_clear_tree_templates` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-42 | `voxel_generation_config_clear_tree_templates` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-43 | `voxel_generation_config_assign_tree_template_to_biome` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-44 | `voxel_generation_config_assign_tree_template_to_biome` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-45 | `voxel_generation_config_remove_tree_template_from_biome` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-46 | `voxel_generation_config_remove_tree_template_from_biome` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-47 | `voxel_generation_config_get_tree_template` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-48 | `voxel_generation_config_get_tree_template` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-49 | `voxel_generation_config_signature` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-50 | `voxel_generation_config_signature` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-51 | `voxel_generation_config_is_valid` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-52 | `voxel_generation_config_is_valid` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-53 | `voxel_select_biome` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-54 | `voxel_select_biome` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-55 | `voxel_get_biome_zone_width` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-56 | `voxel_get_biome_zone_width` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-57 | `voxel_get_biome_zone_width_for_biome` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-58 | `voxel_get_biome_zone_width_for_biome` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-59 | `voxel_get_biome_index` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-60 | `voxel_get_biome_index` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-61 | `voxel_generation_context_initialize` | config, U | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-62 | `voxel_generation_context_initialize` | config, D | Require the config lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-63 | `voxel_default_generation_config` | config output, D | Verify the output is explicitly reinitialized with clean defaults. |
| VGRA-64 | `voxel_default_generation_config` | config output, I | Verify duplicate initialization aborts before changing the active config. |
| VGRA-65 | `voxel_generation_config::set_biome` | nested config argument, U | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-66 | `voxel_generation_config::set_biome` | nested config argument, D | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-67 | `voxel_generation_config::set_feature` | nested config argument, U | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-68 | `voxel_generation_config::set_feature` | nested config argument, D | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-69 | `voxel_generation_config::set_ore_rule` | nested config argument, U | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-70 | `voxel_generation_config::set_ore_rule` | nested config argument, D | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-71 | `voxel_generation_config::set_underground_structures` | nested config argument, U | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-72 | `voxel_generation_config::set_underground_structures` | nested config argument, D | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-73 | `voxel_generation_config::set_fluids` | nested config argument, U | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-74 | `voxel_generation_config::set_fluids` | nested config argument, D | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-75 | `voxel_generation_config::set_layers` | nested config argument, U | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |
| VGRA-76 | `voxel_generation_config::set_layers` | nested config argument, D | Require the nested config argument lifecycle abort before allocating, invoking callbacks or mutating outputs. Initialize all other required operands. |

**Review tally:** 76 lifecycle additions. This table replaces the earlier eight representative VXR runtime rows. No scripting input, coordinate argument, binary/JSON serializer, or receiver rows are repeated here.
