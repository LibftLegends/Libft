# Game world and spatial API follow-up

**Implemented 155/155**  The [first batch](game_cardgame_1000_implementation_batch.md) covered GSP-001 through GSP-118 and corrected three fixtures. The [spatial batch](game_spatial_inventory_regression_batch.md) covers GSP-119 through GSP-155.

Source and test-body inventory for world replay, registry and region owners, region-definition backend selection, path steps/pathfinding, and 3D maps. The unit is one independently runnable `FT_TEST` for one public method and one relevant lifecycle state. I read `Libft/AGENTS.md`, the scoped declarations and implementations, matching `Libft/Test/Test/test_game_*.cpp` bodies, and the existing Game rows in the missing-test census. No tests were run and no source, test, build, or rollup files were changed.

## Scope and reconciliation

- `game_world_delta_history`, `game_world_delta_interest_set`, and `game_world_delta_channel` are excluded from new rows here. Their lifecycle U/D accounting is already atomized in [the world-delta section of the atomic census](../missing_test_atomic_census.md#game-world-delta-lifecycle-atomic-reconciliation): 55 MISSING and 2 COVERED cases replacing GAME-L11–L13. Do not count those again.
- `game_world_replay_session` already has focused uninitialized and destroyed guard tests for all seven guarded snapshot/replay/route operations. Its boundary tests cover empty payloads, invalid ordinary route/tick inputs, clear, and overwrite. No new operation-state rows identified.
- `game_region_backend.hpp` has no independent behavior: it selects an alias. The default, voxel, and test-build alias tests cover those compile-time selections; no runtime row applies.
- The remaining rows below concern direct public accessors/operations whose implementation uses `errno_abort_if_uninitialised_or_destroyed`. For each such method, test the uninitialized and destroyed receiver separately with valid inputs and initialized supporting values so the lifecycle guard is the observed result. Each proposed test name is a single exact FT_TEST specification.

## Independent receiver and argument cases

For receiver cases, initialize every other lifecycle operand. For argument cases, initialize the receiver except when testing an initializer, and keep the other operands active. For example, an inactive listener must abort before toggling the grid cell. Keep a null listener valid. The fetch helpers intentionally initialize their outputs from registered records. The pathfinding functions have caller-prepared output vectors.

| ID | Owner and entry point | Fixture | Required result | Progress |
|---|---|---|---|---|
| GSP-001 | `game_world_registry::register_region` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-002 | `game_world_registry::register_region` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-003 | `game_world_registry::register_world` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-004 | `game_world_registry::register_world` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-005 | `game_world_registry::fetch_region` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-006 | `game_world_registry::fetch_region` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-007 | `game_world_registry::fetch_world` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-008 | `game_world_registry::fetch_world` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-009 | `game_world_registry::get_regions mutable` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-010 | `game_world_registry::get_regions mutable` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-011 | `game_world_registry::get_regions const` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-012 | `game_world_registry::get_regions const` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-013 | `game_world_registry::set_regions` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-014 | `game_world_registry::set_regions` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-015 | `game_world_registry::get_world_regions mutable` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-016 | `game_world_registry::get_world_regions mutable` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-017 | `game_world_registry::get_world_regions const` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-018 | `game_world_registry::get_world_regions const` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-019 | `game_world_registry::set_world_regions` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-020 | `game_world_registry::set_world_regions` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-021 | `game_world_region::enable_thread_safety` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-022 | `game_world_region::enable_thread_safety` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-023 | `game_world_region::lock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-024 | `game_world_region::lock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-025 | `game_world_region::unlock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-026 | `game_world_region::unlock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-027 | `game_world_region::get_world_id` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-028 | `game_world_region::get_world_id` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-029 | `game_world_region::set_world_id` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-030 | `game_world_region::set_world_id` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-031 | `game_world_region::get_region_ids mutable` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-032 | `game_world_region::get_region_ids mutable` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-033 | `game_world_region::get_region_ids const` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-034 | `game_world_region::get_region_ids const` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-035 | `game_world_region::set_region_ids` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-036 | `game_world_region::set_region_ids` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-037 | `game_region_definition::enable_thread_safety` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-038 | `game_region_definition::enable_thread_safety` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-039 | `game_region_definition::lock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-040 | `game_region_definition::lock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-041 | `game_region_definition::unlock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-042 | `game_region_definition::unlock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-043 | `game_region_definition::get_region_id` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-044 | `game_region_definition::get_region_id` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-045 | `game_region_definition::set_region_id` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-046 | `game_region_definition::set_region_id` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-047 | `game_region_definition::get_name` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-048 | `game_region_definition::get_name` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-049 | `game_region_definition::set_name` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-050 | `game_region_definition::set_name` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-051 | `game_region_definition::get_description` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-052 | `game_region_definition::get_description` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-053 | `game_region_definition::set_description` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-054 | `game_region_definition::set_description` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-055 | `game_region_definition::get_recommended_level` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-056 | `game_region_definition::get_recommended_level` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-057 | `game_region_definition::set_recommended_level` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-058 | `game_region_definition::set_recommended_level` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-059 | `game_path_step::enable_thread_safety` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-060 | `game_path_step::enable_thread_safety` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-061 | `game_path_step::set_coordinates` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-062 | `game_path_step::set_coordinates` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-063 | `game_path_step::set_x` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-064 | `game_path_step::set_x` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-065 | `game_path_step::set_y` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-066 | `game_path_step::set_y` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-067 | `game_path_step::set_z` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-068 | `game_path_step::set_z` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-069 | `game_path_step::get_x` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-070 | `game_path_step::get_x` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-071 | `game_path_step::get_y` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-072 | `game_path_step::get_y` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-073 | `game_path_step::get_z` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-074 | `game_path_step::get_z` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-075 | `game_pathfinding::enable_thread_safety` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-076 | `game_pathfinding::enable_thread_safety` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-077 | `game_pathfinding::lock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-078 | `game_pathfinding::lock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-079 | `game_pathfinding::unlock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-080 | `game_pathfinding::unlock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-081 | `game_map3d::enable_thread_safety` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-082 | `game_map3d::enable_thread_safety` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-083 | `game_map3d::lock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-084 | `game_map3d::lock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-085 | `game_map3d::unlock` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-086 | `game_map3d::unlock` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-087 | `game_map3d::resize` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-088 | `game_map3d::resize` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-089 | `game_map3d::get` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-090 | `game_map3d::get` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-091 | `game_map3d::set` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-092 | `game_map3d::set` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-093 | `game_map3d::toggle_obstacle` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-094 | `game_map3d::toggle_obstacle` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-095 | `game_map3d::get_width` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-096 | `game_map3d::get_width` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-097 | `game_map3d::get_height` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-098 | `game_map3d::get_height` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-099 | `game_map3d::get_depth` | receiver in U | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-100 | `game_map3d::get_depth` | receiver in D | Require lifecycle abort before ordinary effects. | IMPLEMENTED |
| GSP-101 | `game_pathfinding::astar_grid` | receiver in D | Require lifecycle abort before clearing or publishing results. | IMPLEMENTED |
| GSP-102 | `game_pathfinding::dijkstra_graph` | receiver in D | Require lifecycle abort before clearing or publishing results. | IMPLEMENTED |
| GSP-103 | `game_pathfinding::update_obstacle` | receiver in D | Require lifecycle abort before clearing or publishing results. | IMPLEMENTED |
| GSP-104 | `game_pathfinding::recalculate_path` | receiver in D | Require lifecycle abort before clearing or publishing results. | IMPLEMENTED |
| GSP-105 | `game_map3d::is_obstacle` | receiver in U | Assert abort through guarded get when calling the public wrapper directly. | IMPLEMENTED |
| GSP-106 | `game_map3d::is_obstacle` | receiver in D | Assert abort through guarded get when calling the public wrapper directly. | IMPLEMENTED |
| GSP-107 | `game_world_registry::get_error` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-108 | `game_world_registry::get_error_str` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-109 | `game_world_region::get_error` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-110 | `game_world_region::get_error_str` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-111 | `game_region_definition::get_error` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-112 | `game_region_definition::get_error_str` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-113 | `game_path_step::get_error` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-114 | `game_path_step::get_error_str` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-115 | `game_pathfinding::get_error` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-116 | `game_pathfinding::get_error_str` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-117 | `game_map3d::get_error` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-118 | `game_map3d::get_error_str` | receiver in U | Require diagnostic access to abort on the fresh owner. | IMPLEMENTED |
| GSP-119 | `game_world_replay_session::get_error_str` | receiver in D | Read the current diagnostic string from the destroyed owner without aborting or modifying it. | IMPLEMENTED |
| GSP-120 | `game_world_registry::register_region` | region in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-121 | `game_world_registry::register_region` | region in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-122 | `game_world_registry::register_world` | world in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-123 | `game_world_registry::register_world` | world in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-124 | `game_world_registry::set_regions` | regions map in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-125 | `game_world_registry::set_regions` | regions map in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-126 | `game_world_registry::set_world_regions` | world regions map in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-127 | `game_world_registry::set_world_regions` | world regions map in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-128 | `game_world_region::initialize(configured)` | region IDs vector in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-129 | `game_world_region::initialize(configured)` | region IDs vector in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-130 | `game_world_region::set_region_ids` | region IDs vector in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-131 | `game_world_region::set_region_ids` | region IDs vector in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-132 | `game_region_definition::initialize(configured)` | name in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-133 | `game_region_definition::initialize(configured)` | name in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-134 | `game_region_definition::initialize(configured)` | description in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-135 | `game_region_definition::initialize(configured)` | description in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-136 | `game_region_definition::set_name` | name in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-137 | `game_region_definition::set_name` | name in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-138 | `game_region_definition::set_description` | description in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-139 | `game_region_definition::set_description` | description in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-140 | `game_map3d::toggle_obstacle` | non-null listener in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-141 | `game_map3d::toggle_obstacle` | non-null listener in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-142 | `game_pathfinding::astar_grid` | grid in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-143 | `game_pathfinding::astar_grid` | grid in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-144 | `game_pathfinding::astar_grid` | output path in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-145 | `game_pathfinding::astar_grid` | output path in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-146 | `game_pathfinding::dijkstra_graph` | graph in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-147 | `game_pathfinding::dijkstra_graph` | graph in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-148 | `game_pathfinding::dijkstra_graph` | output path in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-149 | `game_pathfinding::dijkstra_graph` | output path in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-150 | `game_pathfinding::recalculate_path` | grid in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-151 | `game_pathfinding::recalculate_path` | grid in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-152 | `game_pathfinding::recalculate_path` | output path in U | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-153 | `game_pathfinding::recalculate_path` | output path in D | Require abort before allocation, lock, output clearing or other mutation. Keep the receiver and other operands valid. | IMPLEMENTED |
| GSP-154 | `game_world_registry::fetch_region` | output in D | With an existing record, verify a destroyed definition destination receives a live copy via explicit initialization. | IMPLEMENTED |
| GSP-155 | `game_world_registry::fetch_world` | output in D | With an existing record, verify a destroyed world region destination receives a live copy via explicit initialization. | IMPLEMENTED |

## Deterministic ordinary behavior already present

- Registry coverage includes missing-key results, copy/move and self-transfer, direct map setters/access, failed registration preserving existing entries, and thread-safety lock cycles.
- Region-definition tests cover defaults, text field access and mutation, copy behavior, empty strings, and text-allocation failure preserving the existing value.
- Map tests cover cells/bounds/obstacle toggles, dimension changes, transactional resize allocation failure, and concurrent ordinary updates.
- Pathfinding tests cover A* and Dijkstra ordering, allocation failure followed by retry, route cache invalidation for endpoint changes/grid identity/revision, and output growth retry.
- Replay tests cover capture/restore/replay, route planning, import/export/clear, empty payload, overwrite, and ordinary invalid-input results.

These bodies are adequate for those cited normal/fault outcomes; no duplicate test suggestions are included. Region backend alias selection is already directly tested for default, voxel, and test-build configurations.

## Existing fixture corrections

Initialize the grid and output path in `test_game_pathfinding_astar_uninitialised_aborts` and `test_game_pathfinding_recalculate_uninitialised_aborts`. Initialize the graph and path in `test_game_pathfinding_dijkstra_uninitialised_aborts`. Current Dijkstra starts by clearing the path without checking the receiver, so the existing abort in the fresh-path fixture can pass for the wrong reason. Verify the operation-specific guard in the native Windows child.

**Original audit count.** 155 missing lifecycle cases and three existing-body corrections. The world-delta baseline retains its prior count. Replay operations already tested in U/D remain covered.
