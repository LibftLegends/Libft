# Voxel registry and tree placement test cases

## Runtime block removal and reuse

[The registry implementation](../../Modules/Voxel/voxel_block_registry.cpp) distinguishes out-of-range IDs from empty runtime slots. Unregistration removes the name and ID mappings and lowers the first-free cursor. [Existing registry tests](../../Test/Test/test_terrain_runtime_blocks.cpp) cover successful unregister, ID reuse under a different name, and a handle that retains the former block's data. The cases below assert other outcomes through direct public calls.

| ID | Independent case and expected assertions |
|---|---|
| VX-R01 | Register a block with fixture metadata and asset bytes, unregister it, then register the identical registration again without resetting the registry. The original name resolves to the reused slot and the new record exposes the configured metadata and asset bytes. |
| VX-R02 | Unregister a built-in ID. Expect `FT_ERR_NOT_FOUND` and unchanged built-in name, ID, and metadata. |
| VX-R03 | Unregister the first ID above the runtime range (`VOXEL_BUILTIN_BLOCK_COUNT + VOXEL_RUNTIME_BLOCK_CAPACITY`). Expect `FT_ERR_NOT_FOUND` and confirm a previously registered runtime block still resolves to its original ID. |
| VX-R04 | Register and unregister a temporary block, then unregister its released slot again before reusing it. Expect `FT_ERR_NOT_FOUND` and unchanged name lookup output sentinel. |

Use the existing test-only registry reset outside the calls under test, and keep borrowed asset views within the current registration's lifetime. These four cases replace VX-O06.

## Registration from an asset root

Use a fully initialized registration with a unique valid name, relative filenames, and valid metadata. Set an output ID sentinel before the call. For loading failures, verify the name remains absent and the same registration can use the first runtime slot after repair. Existing `test_voxel_runtime_block_registration_rejects_missing_asset` calls the unrooted API with a missing file. The rooted cases below exercise its input guard or the path joining and rollback path.

| ID | Independent case and expected assertions |
|---|---|
| VX-R05 | Pass a null root. Expect `FT_ERR_INVALID_PATH` and unchanged output sentinel. |
| VX-R06 | Pass a nonnull empty root. Expect `FT_ERR_INVALID_PATH` and unchanged output sentinel. |
| VX-R07 | Pass a nonempty root naming a missing directory in a test-owned temporary location. Expect `FT_ERR_FILE_OPEN_FAILED` and no publication. Create the directory and supply the named assets before retry. |
| VX-R08 | Use an existing root with the initial face assets present and the final face file absent. Expect `FT_ERR_FILE_OPEN_FAILED`, unchanged output, and no publication after a partial load. Create the missing face asset and verify the retry succeeds and exposes its bytes. |
| VX-R09 | With the registry mutex already initialized, use short names and paths and a fixture asset with a distinctive byte length greater than every earlier CMA request. For example, a 1,025-byte regular file with a cap of 1,024 selects the direct `cma_malloc(file_size)` in `ft_byte_buffer::initialize_from_reader` via `voxel_runtime_load_asset`. Require that earlier fixture requests fit within the chosen cap. Clear and snapshot the CMA failure record around the call, restore the cap, then assert the recorded asset-size request, `FT_ERR_NO_MEMORY`, `allocation limit`, unchanged output and no published name. Retry normally and assert the stored size and bytes. |

VX-R09 targets the asset buffer after a successful open and seek. The block owner itself uses `std::malloc`. Keep the VX-O07 parent open for a read failure after a successful seek: the current asset reader goes through `su_fread` and no read-injection seam was established.

## Tree placement at chunk edges and after a late failure

[Tree placement](../../Modules/Voxel/voxel_data.cpp) prechecks target coordinates. Templates up to `VOXEL_MAX_TREE_TEMPLATE_BLOCKS` apply through the batch API. Larger templates preflight, then write one block at a time. [Existing tests](../../Test/Test/test_voxel_generator.cpp) assert in-bounds placement, wrapped coordinates, collision preflight, and short-template allocation rollback. The following cases exercise exact local edges and a failure after the sequential path has actually written a block.

For each out-of-range case, use its own small template with a valid first target and an offset on the second target that reaches the named boundary. Assert `FT_ERR_INVALID_OPERATION`, unchanged first target, unchanged revision, and clear dirty state. This proves that coordinate preflight happens before the first write.

| ID | Independent case |
|---|---|
| VX-T01 | Place one block with zero offset at the last valid X, Y, and Z coordinates. Assert success, the exact block ID at that location, and one revision increment. |
| VX-T02 | Second target X is `-1`, with Y and Z in range. |
| VX-T03 | Second target X is `GAME_VOXEL_CHUNK_WIDTH`, with Y and Z in range. |
| VX-T04 | Second target Y is `-1`, with X and Z in range. |
| VX-T05 | Second target Y is `GAME_VOXEL_CHUNK_HEIGHT`, with X and Z in range. |
| VX-T06 | Second target Z is `-1`, with X and Y in range. |
| VX-T07 | Second target Z is `GAME_VOXEL_CHUNK_DEPTH`, with X and Y in range. |
| VX-T08 | Create a template with `VOXEL_MAX_TREE_TEMPLATE_BLOCKS + 1` distinct, in-bounds, initially replaceable targets. Set the test-visible chunk revision to `UINT64_MAX - 1` before placement. The first changed block increments the revision to its ceiling. The [second write's revision guard](../../Modules/Game/game_voxel_chunk.cpp) returns `FT_ERR_OUT_OF_RANGE` before mutation. Assert the error, revision `UINT64_MAX`, one published override, the first block written, and all later targets unchanged. |

The sequential case reaches the documented partial-write path using the revision ceiling and ordinary in-bounds coordinates. The eight independent tree cases replace VX-O08. Overall this review adds 17 ordinary cases, replaces VX-O06 and VX-O08, and leaves VX-O07 open for the unresolved read path. No code, tests, or builds were run.
