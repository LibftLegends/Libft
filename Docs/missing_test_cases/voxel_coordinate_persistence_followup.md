# Voxel world coordinates and persistence review

[Completed implementation and verification](voxel_implementation_batch.md) / [Test names by case ID](voxel_implementation_index.md)

The original review below records the planning baseline.

Scope covers `voxel_world_coordinate.cpp`, the coordinate argument in `voxel_generate_chunk_at_world_coordinate`, binary configuration I/O in `voxel_save.cpp`, and the JSON entry points in `voxel_json.cpp`. U is never initialized, D is destroyed, I is initialized. Each ID denotes one test registration. Abort fixtures initialize unrelated lifecycle inputs and establish the intended call site before checking child termination.

The binary deserializer treats config as an initializing output, but reads an ordinary lifecycle buffer. JSON serializers stage the entire result and explicitly move into their string output, so its U and D states are legal. Binary stdio cases need a deterministic test-only seam and a hit assertion. The JSON file-mode backend already has targeted file-operation and staging/commit fixtures; do not credit it for binary stdio.

## Lifecycle or ownership cases (73)

| ID | Operation | Setup and assertion |
|---|---|---|
| VXP-L01 | `set_chunk_coordinates` | Call on U coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L02 | `set_chunk_coordinates` | Call on D coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L03 | `chunk_x` | Call on U coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L04 | `chunk_x` | Call on D coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L05 | `chunk_z` | Call on U coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L06 | `chunk_z` | Call on D coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L07 | `hash` | Call on U coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L08 | `hash` | Call on D coordinate. Verify abort with the method and receiver diagnostic. For the setter pass two valid decimal strings. |
| VXP-L09 | `initialize()` | Call with an I coordinate. Verify the double-initialization abort. |
| VXP-L10 | `initialize(const coordinate &)` | With an I destination and U source, verify the source guard aborts. |
| VXP-L11 | `initialize(const coordinate &)` | Pass a D source to a U destination. Verify success and D propagation, and verify that the source remains D. |
| VXP-L12 | `initialize(const coordinate &)` | Pass a D source to a D destination. Verify success and D propagation, and verify that the source remains D. |
| VXP-L13 | `initialize(const coordinate &)` | Pass a D source to a I destination. Verify success and D propagation, and verify that the source remains D. |
| VXP-L14 | `initialize(const coordinate &)` | Transfer a populated I source into a distinct D destination. Verify both decimal axes and hash; source remains I for copy and becomes D for move. |
| VXP-L15 | `initialize(const coordinate &)` | Transfer a populated I source into a distinct I destination. Verify both decimal axes and hash; source remains I for copy and becomes D for move. |
| VXP-L16 | `initialize(const coordinate &)` | Transfer an I coordinate to itself and verify both axes, hash and active state are preserved. |
| VXP-L17 | `move` | With an I destination and U source, verify the source guard aborts. |
| VXP-L18 | `move` | Pass a D source to a U destination. Verify success and D propagation, and verify that the source remains D. |
| VXP-L19 | `move` | Pass a D source to a D destination. Verify success and D propagation, and verify that the source remains D. |
| VXP-L20 | `move` | Pass a D source to a I destination. Verify success and D propagation, and verify that the source remains D. |
| VXP-L21 | `move` | Transfer a populated I source into a distinct D destination. Verify both decimal axes and hash; source remains I for copy and becomes D for move. |
| VXP-L22 | `move` | Transfer a populated I source into a distinct I destination. Verify both decimal axes and hash; source remains I for copy and becomes D for move. |
| VXP-L23 | `move` | Transfer an I coordinate to itself and verify both axes, hash and active state are preserved. |
| VXP-L24 | `destroy` | Destroy U, verify success and prove it remains U with the source guard in a child process. |
| VXP-L25 | `destroy` | Repeat destroy on D, verify success and D propagation into a separate initialized copy destination. |
| VXP-L26 | `initialize(const coordinate &)` | Copy populated, independently allocated source axes into an I destination. Fail exactly the nested X copy allocation, verify NO_MEMORY, D destination, intact I source, reclamation of any staged allocation and success on a clean retry. |
| VXP-L27 | `initialize(const coordinate &)` | Copy populated, independently allocated source axes into an I destination. Fail exactly the nested Z copy allocation, verify NO_MEMORY, D destination, intact I source, reclamation of any staged allocation and success on a clean retry. |
| VXP-L28 | `voxel_generate_chunk_at_world_coordinate` | Pass a U coordinate with an I chunk and config and valid seed. Verify the coordinate argument aborts. |
| VXP-L29 | `voxel_generate_chunk_at_world_coordinate` | Pass a D coordinate with an I chunk and config and valid seed. Verify the coordinate argument aborts. |
| VXP-L30 | `voxel_generation_config_serialize` | Use U input config and valid other argument. Verify input config abort before buffer mutation or file open. |
| VXP-L31 | `voxel_generation_config_serialize` | Use D input config and valid other argument. Verify input config abort before buffer mutation or file open. |
| VXP-L32 | `voxel_generation_config_save_file` | Use U input config and valid other argument. Verify input config abort before buffer mutation or file open. |
| VXP-L33 | `voxel_generation_config_save_file` | Use D input config and valid other argument. Verify input config abort before buffer mutation or file open. |
| VXP-L34 | `voxel_generation_config_serialize` | Use U byte buffer and valid other arguments. Require the buffer guard abort; serialization requires an existing buffer and deserialization only initializes its config output. |
| VXP-L35 | `voxel_generation_config_serialize` | Use D byte buffer and valid other arguments. Require the buffer guard abort; serialization requires an existing buffer and deserialization only initializes its config output. |
| VXP-L36 | `voxel_generation_config_deserialize` | Use U byte buffer and valid other arguments. Require the buffer guard abort; serialization requires an existing buffer and deserialization only initializes its config output. |
| VXP-L37 | `voxel_generation_config_deserialize` | Use D byte buffer and valid other arguments. Require the buffer guard abort; serialization requires an existing buffer and deserialization only initializes its config output. |
| VXP-L38 | `voxel_generation_config_deserialize` | Read valid saved configuration into a D config output. Verify the operation initializes the output and restores known fields, with I buffer or valid file path respectively. |
| VXP-L39 | `voxel_generation_config_load_file` | Read valid saved configuration into a D config output. Verify the operation initializes the output and restores known fields, with I buffer or valid file path respectively. |
| VXP-L41 | `voxel_biome_definition::save_json_file` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L42 | `voxel_biome_definition::serialize_json` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L43 | `voxel_biome_definition::save_json_file` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L44 | `voxel_biome_definition::serialize_json` | Start with a destroyed string output. Verify a successful call explicitly installs an active output and expected JSON fields. |
| VXP-L45 | `voxel_feature_rule::serialize_json` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L46 | `voxel_feature_rule::save_json_file` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L47 | `voxel_feature_rule::serialize_json` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L48 | `voxel_feature_rule::save_json_file` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L49 | `voxel_feature_rule::serialize_json` | Start with a destroyed string output. Verify a successful call explicitly installs an active output and expected JSON fields. |
| VXP-L50 | `voxel_ore_rule::serialize_json` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L51 | `voxel_ore_rule::save_json_file` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L52 | `voxel_ore_rule::serialize_json` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L53 | `voxel_ore_rule::save_json_file` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L54 | `voxel_ore_rule::serialize_json` | Start with a destroyed string output. Verify a successful call explicitly installs an active output and expected JSON fields. |
| VXP-L55 | `voxel_underground_structure_config::serialize_json` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L56 | `voxel_underground_structure_config::save_json_file` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L57 | `voxel_underground_structure_config::serialize_json` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L58 | `voxel_underground_structure_config::save_json_file` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L59 | `voxel_underground_structure_config::serialize_json` | Start with a destroyed string output. Verify a successful call explicitly installs an active output and expected JSON fields. |
| VXP-L60 | `voxel_fluid_config::serialize_json` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L61 | `voxel_fluid_config::save_json_file` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L62 | `voxel_fluid_config::serialize_json` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L63 | `voxel_fluid_config::save_json_file` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L64 | `voxel_fluid_config::serialize_json` | Start with a destroyed string output. Verify a successful call explicitly installs an active output and expected JSON fields. |
| VXP-L65 | `voxel_layer_config::serialize_json` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L66 | `voxel_layer_config::save_json_file` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L67 | `voxel_layer_config::serialize_json` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L68 | `voxel_layer_config::save_json_file` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L69 | `voxel_layer_config::serialize_json` | Start with a destroyed string output. Verify a successful call explicitly installs an active output and expected JSON fields. |
| VXP-L70 | `voxel_generation_config::serialize_json` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L71 | `voxel_generation_config::save_json_file` | Use U receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L72 | `voxel_generation_config::serialize_json` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L73 | `voxel_generation_config::save_json_file` | Use D receiver with an initialized sentinel string or valid path respectively. Verify receiver abort and identify the public operation or shared guard in diagnostics. |
| VXP-L74 | `voxel_generation_config::serialize_json` | Start with a destroyed string output. Verify a successful call explicitly installs an active output and expected JSON fields. |

## Ordinary regression cases (23)

| ID | Operation | Setup and assertion |
|---|---|---|
| VXP-R01 | `set_chunk_coordinates` | Pass null X with a valid other argument and populated I receiver. Assert INVALID_ARGUMENT and exact cached hash and axes preservation. |
| VXP-R02 | `set_chunk_coordinates` | Force the X digits allocation to fail with initialized sentinel values and valid growing input. Assert NO_MEMORY, both prior axes and hash intact, then disarm and successfully retry. Assert the selector was consumed at that axis. |
| VXP-R03 | `set_chunk_coordinates` | Pass null Z with a valid other argument and populated I receiver. Assert INVALID_ARGUMENT and exact cached hash and axes preservation. |
| VXP-R04 | `set_chunk_coordinates` | Force the Z digits allocation to fail with initialized sentinel values and valid growing input. Assert NO_MEMORY, both prior axes and hash intact, then disarm and successfully retry. Assert the selector was consumed at that axis. |
| VXP-R05 | `voxel_generation_config_save_file` | Pass a null path with I config. Assert INVALID_ARGUMENT. |
| VXP-R07 | `voxel_generation_config_save_file` | Inject failure at binary write-open after successful serialization. Assert IO and that no write or close is attempted on a missing handle. |
| VXP-R08 | `voxel_generation_config_save_file` | Inject a short write after successful open. Assert IO, confirm close was called exactly once and exercise retry. |
| VXP-R09 | `voxel_generation_config_save_file` | Inject close failure after a complete write. Assert IO, prove the close branch was reached and safely release the underlying test handle. |
| VXP-R10 | `voxel_generation_config_load_file` | Pass null path with I config, assert INVALID_ARGUMENT and preserve sentinel config. |
| VXP-R11 | `voxel_generation_config_load_file` | Pass a unique absent path, assert IO and preserve sentinel config. |
| VXP-R12 | `voxel_generation_config_load_file` | Fail the exact-read buffer allocation after successful stream-size discovery. Assert NO_MEMORY, no read attempt, one close, and unchanged config. |
| VXP-R13 | `voxel_generation_config_load_file` | Report fewer bytes from binary fread than the discovered size. Assert IO and verify config and cleanup. |
| VXP-R14 | `voxel_generation_config_load_file` | Return an extra byte from EOF probe after exact-size successful read. Assert IO, no decode or config change, and close. |
| VXP-R15 | `voxel_generation_config_load_file` | Return EOF with read error after the exact-size successful read. Assert IO, no decode or config change, and close. |
| VXP-R16 | `voxel_generation_config_load_file` | Force unavailable size for a normal file larger than 4096 bytes. Verify fallback consumes more than one read and fully restores fields. |
| VXP-R17 | `voxel_generation_config_load_file` | Force unavailable size and fail the first fallback append allocation, after a successful initial read. Assert NO_MEMORY, one close, and unchanged config. |
| VXP-R18 | `voxel_generation_config_load_file` | Force unavailable size and fail growth on the second streamed append. Verify NO_MEMORY, earlier append success, close, and unchanged config. |
| VXP-R19 | `voxel_generation_config_load_file` | Force unavailable size, return a final short read with stream error after prior progress. Assert IO and unchanged config. |
| VXP-R20 | `voxel_generation_config_load_file` | Inject close failure following successful valid read. Assert IO, prove no decode happened and retain prior config. |
| VXP-R21 | `voxel_generation_config_load_file` | Trigger exact-reader allocation failure and close failure together. Preserve the earlier NO_MEMORY and still attempt close once. |
| VXP-R22 | `voxel_generation_config_deserialize` | Provide correct magic, unsupported version and no payload. Verify INVALID_ARGUMENT, prior config intact, and cursor at end of version field. |
| VXP-R23 | `voxel_generation_config_serialize` | Use valid config, fail the first buffer growth at the header append. Verify NO_MEMORY after clear, and verify the buffer can be reused. |
| VXP-R24 | `voxel_generation_config_serialize` | Fail capacity growth at an identified nested template append after earlier successful header/record writes. Verify error and reusable I buffer. |

## Existing registrations to modify (two)

| Registration | Required change |
|---|---|
| `test_voxel_world_coordinate_hash_tracks_assign_copy_and_move` | Keep live-axis/hash/copy/move assertions. Observe inactive state via `is_initialised()` rather than calling a value accessor after destruction or before initialization. Update the existing invalid-Z case to assert both old axes and hash are preserved. The invalid-X case already asserts hash preservation. |
| `test_voxel_json_uninitialised_config_preserves_output` | Reuse this registration for VXP-L40, the U-receiver `voxel_biome_definition::serialize_json` abort with an initialized sentinel string. The other six original serializer calls have independent rows. The replaced assertion counts only as a modification. |

The binary writer currently truncates its target before the first write. Atomic replacement of an existing binary path would strengthen its file contract. It requires a documented decision, and no existing-target preservation oracle is counted for failure after write-open. The nested big-number move can fail only when it has a mutex or cleanup fails. Coordinate access exposes const references and no normal public API configures those nested mutexes. A synthetic nested move failure remains outside the count.

**Review tally:** 96 additions (73 lifecycle or ownership, 23 ordinary regression) and two existing registrations to modify. No source, test, or build files changed and no tests executed.
