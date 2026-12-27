# Voxel API, block registry, and placement follow-up

[Completed implementation and verification](voxel_implementation_batch.md) / [Test names by case ID](voxel_implementation_index.md)

The original review below records the planning baseline.

Native Windows source and test-body audit for `voxel_api.hpp`, `voxel_block_registry.{hpp,cpp}`, and the tree placement implementation in `voxel_data.cpp`. Reconciled [voxel_registration_and_placement.md](voxel_registration_and_placement.md), matching test bodies in `test_voxel_block_registry.cpp`, `test_terrain_runtime_blocks.cpp`, `test_voxel_generator.cpp`, and `test_voxel_block_metadata.cpp`, and historical VX-O06–O08 rows. Read `Libft/AGENTS.md`. `Modules/Voxel` generation configuration/context lifecycle (VX-L13) is outside this slice. No tests/builds were run; no source, test, or rollup files were changed.

## Exact independently runnable MISSING cases

Each row below is one method, one lifecycle state, one argument, or one ordinary fault. Use test-owned ordinary registration assets and in-bounds placement data. For abort cases, use the existing native Windows child-process abort harness with the stated receiver state and otherwise-valid inputs.

### Block registry API

| ID | Owner / operation | Suggested FT_TEST | Independent setup and assertion |
|---|---|---|---|
| VXB-R01 | unregister then same-name registration | `test_voxel_unregister_reregister_same_registration_reuses_slot` | Register one ordinary runtime block, unregister it, register the identical registration again; assert same first-free ID, name resolution, metadata, asset path and bytes. |
| VXB-R02 | unregister built-in ID | `test_voxel_unregister_builtin_is_not_found` | Call unregister with a valid built-in ID; assert `FT_ERR_NOT_FOUND` and unchanged built-in name/metadata. |
| VXB-R03 | unregister first ID above runtime capacity | `test_voxel_unregister_first_id_above_runtime_capacity_is_not_found` | Register one runtime block; unregister `VOXEL_BUILTIN_BLOCK_COUNT + VOXEL_RUNTIME_BLOCK_CAPACITY`; assert not found and the registered block still resolves. |
| VXB-R04 | unregister released slot twice | `test_voxel_unregister_released_slot_preserves_name_output` | Register then unregister one block; unregister the same ID again; assert not found and name lookup output sentinel remains unchanged. |
| VXB-R05 | `register_block_from_root`, null root | `test_voxel_register_block_from_root_null_root_preserves_id_output` | Valid registration and `UINT32_MAX` output sentinel; null root returns `FT_ERR_INVALID_PATH`, leaves sentinel unchanged and publishes no name. |
| VXB-R06 | `register_block_from_root`, empty root | `test_voxel_register_block_from_root_empty_root_preserves_id_output` | Valid registration and output sentinel; empty root returns invalid path with no publication. |
| VXB-R07 | `register_block_from_root`, absent directory | `test_voxel_register_block_from_root_missing_directory_rolls_back` | Use a unique missing directory under the test-owned temporary root, valid relative asset names and ID sentinel; assert file-open failure, unchanged output/no name, then create ordinary files and retry successfully. |
| VXB-R08 | `register_block_from_root`, late missing face | `test_voxel_register_block_from_root_late_missing_face_rolls_back` | Create the root and all but the last face asset; assert open failure and no publication; create the last asset, retry, and verify stored bytes. |
| VXB-R09 | `register_block_from_root`, asset-buffer allocation failure | `test_voxel_register_block_from_root_asset_buffer_failure_rolls_back` | Preinitialize the registry mutex; use short names and a regular 1,025-byte fixture asset with the documented CMA limit of 1,024; assert the selected asset-size allocation failure, unchanged output/no publication, reset the hook and verify retry. |
| VXB-R10 | `register_block`, null ID output | `test_voxel_register_block_null_id_output_does_not_publish` | Valid registration/assets with a null output pointer; assert invalid argument and no name publication. |
| VXB-R11 | `register_block`, empty face path | `test_voxel_register_block_empty_face_path_does_not_consume_slot` | Otherwise-valid registration with exactly one empty face path; assert invalid argument and a subsequent valid registration receives the first runtime ID. |
| VXB-R12 | `find_block_id_by_name`, null name | `test_voxel_find_block_id_null_name_preserves_output` | Pass null name and a sentinel output; assert invalid argument and unchanged sentinel. |
| VXB-R13 | `find_block_id_by_name`, null output | `test_voxel_find_block_id_null_output_is_invalid_argument` | Pass a valid built-in name and null output; assert invalid argument. |
| VXB-R14 | raw asset getter output initialization | `test_voxel_get_block_asset_data_unknown_id_zeros_size` | With no runtime block at the first runtime ID, pass a valid face and nonzero size sentinel; assert null data and size reset to zero. |
| VXB-R15 | raw asset getter null output argument | `test_voxel_get_block_asset_data_null_size_output_returns_null` | Pass a valid/unknown block ID and face with null size output; assert null data without dereferencing or acquiring a borrowed view. |

### Runtime block handle lifecycle and output behavior

| ID | State or behavior | Suggested FT_TEST | Independent setup and assertion |
|---|---|---|---|
| VXB-H01 | `initialize` with U source | `test_voxel_runtime_block_handle_initialize_from_uninitialised_source_aborts` | Default source and destination; native abort child around destination initialization. |
| VXB-H02 | `move` with U source | `test_voxel_runtime_block_handle_move_from_uninitialised_source_aborts` | Default source and destination; native abort child around destination move. |
| VXB-H03 | `initialize` with D source | `test_voxel_runtime_block_handle_initialize_from_destroyed_source_propagates_destroyed` | Acquire and destroy distinct source and destination handles. Initialize the D destination from the D source. Assert success and destination D. |
| VXB-H04 | `move` with D source | `test_voxel_runtime_block_handle_move_from_destroyed_source_propagates_destroyed` | Acquire and destroy distinct source and destination handles. Move to the D destination and assert success and both remain D. |
| VXB-H05 | `initialize` self-copy | `test_voxel_runtime_block_handle_self_initialize_preserves_reference` | Acquire a valid runtime block handle; initialize it from itself; assert success, ID, metadata and validity are unchanged. |
| VXB-H06 | self-move | `test_voxel_runtime_block_handle_self_move_preserves_reference` | Acquire one runtime handle; move it to itself; assert success and valid ID/data remain. |
| VXB-H07 | ordinary copy initialization | `test_voxel_runtime_block_handle_copy_keeps_block_alive_after_unregister` | Acquire source; initialize destination from source; unregister the block and destroy source; assert destination still exposes the original ID/name/asset bytes until destination destroy. |
| VXB-H08 | ordinary move transfer | `test_voxel_runtime_block_handle_move_transfers_reference` | Acquire source and move into a U destination; assert destination retains valid data and source becomes D. |
| VXB-H09 | Superseded by VXR-L10 | — | The destroyed receiver requires a lifecycle abort. See [runtime block handle contract](voxel_runtime_handle_followup.md). |
| VXB-H10 | invalid face output initialization | `test_voxel_runtime_block_handle_invalid_face_zeros_size` | Use a valid handle and an out-of-range face enum; assert null data and size reset to zero. |
| VXB-H11 | `get_asset_data`, null size output | `test_voxel_runtime_block_handle_null_size_output_returns_null` | Use a valid handle but null output pointer; assert null return. |

### Tree placement API

| ID | Method/state/argument | Suggested FT_TEST | Independent setup and assertion |
|---|---|---|---|
| VXB-P01 | `voxel_can_place_tree_template`, U chunk | `test_voxel_can_place_tree_template_uninitialised_chunk_aborts` | Default chunk plus one valid in-bounds tree block; native abort child. |
| VXB-P02 | `voxel_can_place_tree_template`, D chunk | `test_voxel_can_place_tree_template_destroyed_chunk_aborts` | Initialized then destroyed chunk plus one valid in-bounds tree block; native abort child. |
| VXB-P03 | `voxel_place_tree_template`, U chunk | `test_voxel_place_tree_template_uninitialised_chunk_aborts` | Default chunk plus a nonempty one-block in-bounds template; native abort child. |
| VXB-P04 | `voxel_place_tree_template`, D chunk | `test_voxel_place_tree_template_destroyed_chunk_aborts` | Destroyed chunk plus valid nonempty in-bounds template; native abort child. |
| VXB-P05 | placement at maximum X | `test_voxel_place_tree_template_last_valid_x_succeeds` | One block at local X=`GAME_VOXEL_CHUNK_WIDTH - 1`, ordinary in-range Y/Z; assert that block and one revision increment. |
| VXB-P06 | placement at maximum Y | `test_voxel_place_tree_template_last_valid_y_succeeds` | One block at local Y=`GAME_VOXEL_CHUNK_HEIGHT - 1`, ordinary in-range X/Z; assert block/revision. |
| VXB-P07 | placement at maximum Z | `test_voxel_place_tree_template_last_valid_z_succeeds` | One block at local Z=`GAME_VOXEL_CHUNK_DEPTH - 1`, ordinary in-range X/Y; assert block/revision. |
| VXB-P08 | placement X lower boundary | `test_voxel_place_tree_template_x_minus_one_preflights` | Valid first target followed by second target at X=-1; assert invalid operation, first target unchanged, revision/dirty state unchanged. |
| VXB-P09 | placement X upper boundary | `test_voxel_place_tree_template_x_width_preflights` | Same fixture shape with second target X=`GAME_VOXEL_CHUNK_WIDTH`; assert no writes/revision. |
| VXB-P10 | placement Y lower boundary | `test_voxel_place_tree_template_y_minus_one_preflights` | Valid first target followed by Y=-1; assert no writes/revision. |
| VXB-P11 | placement Y upper boundary | `test_voxel_place_tree_template_y_height_preflights` | Second target Y=`GAME_VOXEL_CHUNK_HEIGHT`; assert no writes/revision. |
| VXB-P12 | placement Z lower boundary | `test_voxel_place_tree_template_z_minus_one_preflights` | Second target Z=-1; assert no writes/revision. |
| VXB-P13 | placement Z upper boundary | `test_voxel_place_tree_template_z_depth_preflights` | Second target Z=`GAME_VOXEL_CHUNK_DEPTH`; assert no writes/revision. |
| VXB-P14 | `can_place`, X lower boundary | `test_voxel_can_place_tree_template_x_minus_one_returns_false` | One-block template at target X=-1 with other coordinates in range; assert false. |
| VXB-P15 | `can_place`, X upper boundary | `test_voxel_can_place_tree_template_x_width_returns_false` | Target X=`GAME_VOXEL_CHUNK_WIDTH`; assert false. |
| VXB-P16 | `can_place`, Y lower boundary | `test_voxel_can_place_tree_template_y_minus_one_returns_false` | Target Y=-1; assert false. |
| VXB-P17 | `can_place`, Y upper boundary | `test_voxel_can_place_tree_template_y_height_returns_false` | Target Y=`GAME_VOXEL_CHUNK_HEIGHT`; assert false. |
| VXB-P18 | `can_place`, Z lower boundary | `test_voxel_can_place_tree_template_z_minus_one_returns_false` | Target Z=-1; assert false. |
| VXB-P19 | `can_place`, Z upper boundary | `test_voxel_can_place_tree_template_z_depth_returns_false` | Target Z=`GAME_VOXEL_CHUNK_DEPTH`; assert false. |
| VXB-P20 | sequential large-template late revision failure | `test_voxel_place_tree_template_large_template_late_revision_failure_is_partial` | Template has `VOXEL_MAX_TREE_TEMPLATE_BLOCKS + 1` distinct, in-bounds replaceable targets. Set test-visible revision to `UINT64_MAX - 1`; assert second write returns out of range, revision reaches max, exactly first target is written/overridden and later targets remain unchanged. |
| VXB-P21 | sequential large-template collision preflight | `test_voxel_place_tree_template_large_template_collision_is_atomic` | More than the batch threshold, distinct in-bounds targets, one later target occupied; assert invalid operation and every target/revision/dirty state remains unchanged. |
| VXB-P22 | `place`, null block array | `test_voxel_place_tree_template_null_blocks_is_invalid_operation` | Template has null `blocks` and nonzero count; assert invalid operation and unchanged initialized chunk. |
| VXB-P23 | `place`, empty template | `test_voxel_place_tree_template_empty_template_is_no_op` | Non-null fixture block storage with count zero; assert success and no chunk state/revision change. |
| VXB-P24 | `can_place`, null block array | `test_voxel_can_place_tree_template_null_blocks_returns_false` | Null `blocks`, nonzero count; assert false without accessing the chunk. |

## Mandatory abort, output initialization, and destroyed-source behavior

These scopes are not interchangeable. U-source misuse in handle `initialize`/`move` and U/D chunk receivers in placement helpers require native child abort assertions with valid remaining inputs. The handle’s copy/move from D is ordinary propagation: source methods explicitly accept D and leave the destination D. `get_asset_data` has an output-init result: when `size_out` is non-null, it zeros the output before invalid-handle/face results; this is a normal return assertion, not an abort probe. Keep raw `voxel_get_block_asset_data` output initialization (VXB-R14/R15) separate from the handle accessor rows (VXB-H09–H11).

VX-P20 tests the sequential path’s documented partial-write rule using valid coordinates and a controlled revision ceiling. VX-P21 is a distinct ordinary preflight case with valid non-overflowing coordinates. Neither is represented by short-template batch tests.

## Named evidence corrections to the prior focused note

| Existing body or prior row | Correction |
|---|---|
| `test_voxel_runtime_block_registration_rejects_missing_asset` in `test_terrain_runtime_blocks.cpp` | It exercises unrooted `voxel_register_block`; it is not evidence for `voxel_register_block_from_root` R05–R09. |
| `test_voxel_tree_placement_rejects_wrapped_coordinates` in `test_voxel_generator.cpp` | It covers signed-origin/offset overflow and combines both placement APIs. Credit only the existing overflow behavior; do not credit it for any of the six local X/Y/Z lower/upper boundaries or edge-success rows. |
| `test_voxel_place_tree_template_preserves_order_and_allocation_failure` in `test_voxel_generator.cpp` | It uses a three-block template and covers batch allocation failure plus successful ordering; it does not reach the large sequential path or the revision-ceiling partial-write case VXB-P20. |
| `test_voxel_place_tree_template_late_collision_keeps_chunk_unchanged` in `test_voxel_generator.cpp` | It covers a three-block batch collision. It does not cover VXB-P21's large-template sequential preflight branch. |
| `test_voxel_runtime_block_handle_survives_unregister` in `test_terrain_runtime_blocks.cpp` | It covers ownership retention through unregister/acquire and data after unregister. It does not call handle `initialize`/`move` or assert D-source propagation/output initialization. |

There are **5 named evidence corrections** above and **0 existing test-body repairs** required by this audit. They correct evidence attribution; they do not imply changes to existing test code.

## Held scope and count

A native read failure after successful file open/seek remains **HOLD**, outside the MISSING count: `voxel_runtime_load_asset` uses `su_fread`, and the reviewed tests/fixtures establish no deterministic read-failure hook. Borrowed raw name/asset views concurrent with unregister remain under the existing caller-synchronization rule (VX-O10 PROVISIONAL), also outside this count.

- Block registry API: **15 MISSING** (VXB-R01–R15).
- Runtime block handle: **11 MISSING** (VXB-H01–H11).
- Tree placement API: **24 MISSING** (VXB-P01–P24).
- **Total: 50 independent MISSING cases; 5 named evidence corrections; 0 body repairs.**
- Historical split: VX-O06 is represented by four independent unregister/reuse rows (R01–R04); VX-O07 by five rooted registrations (R05–R09) plus one held read-failure scope; VX-O08 by 16 ordinary placement rows (P05–P20) plus P21–P24 for distinct large-path, input, and lifecycle outcomes. These are local row splits only; no global or historical rollup is changed.
