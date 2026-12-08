# Game voxel bridge follow-up

Scoped source/body audit of `Libft/Modules/Game/game_voxel_chunk.{hpp,cpp}`, `game_voxel_region.{hpp,cpp}`, and `game_block_edit_op.{hpp,cpp}`. Read `Libft/AGENTS.md`, the Game/Voxel rows in `Libft/Docs/missing_test_case_count.md`, relevant census notes, and all matching `FT_TEST` bodies. `Modules/Voxel` is outside scope. No tests were run and no code or rollup files were changed.

## Reconciliation

The existing `VX-L01`–`VX-L12` ledger coverage establishes chunk/region lifecycle transitions and selected U/D guards. It does not cover every public guarded operation on `game_voxel_chunk` or direct `game_voxel_chunk_section` state queries. Region lifecycle suites similarly omit `write_generated_block` receiver-state coverage. The table lists one registration per row, separating buffer arguments from receivers. Keep the row count separate from the historical ledger.

| ID | Owner | Operation | Fixture | Required assertion |
|---|---|---|---|---|
| GVB-01 | `game_voxel_chunk` | `apply_block_edit` | receiver U | Require the receiver lifecycle abort. Default chunk; valid coordinates; initialized/valid edit value; child reaches receiver guard. |
| GVB-02 | `game_voxel_chunk` | `apply_block_edit` | receiver D | Require the receiver lifecycle abort. Initialize then destroy receiver; valid coordinates/edit. |
| GVB-03 | `game_voxel_chunk` | `apply_authoritative_block_change` | receiver U | Require the receiver lifecycle abort. Valid request and writable delta output; verify abort at chunk guard. |
| GVB-04 | `game_voxel_chunk` | `apply_authoritative_block_change` | receiver D | Require the receiver lifecycle abort. Valid request and writable delta output; verify abort at chunk guard. |
| GVB-05 | `game_voxel_chunk` | `apply_authoritative_block_delta` | receiver U | Require the receiver lifecycle abort. Valid delta; verify abort at chunk guard. |
| GVB-06 | `game_voxel_chunk` | `apply_authoritative_block_delta` | receiver D | Require the receiver lifecycle abort. Valid delta; verify abort at chunk guard. |
| GVB-07 | `game_voxel_chunk` | `write_generated_block` | receiver U | Require the receiver lifecycle abort. In-bounds coordinates and ordinary block ID. |
| GVB-08 | `game_voxel_chunk` | `write_generated_block` | receiver D | Require the receiver lifecycle abort. In-bounds coordinates and ordinary block ID. |
| GVB-09 | `game_voxel_chunk` | `apply_player_blocks_if` | receiver U | Require the receiver lifecycle abort. One in-bounds block and a non-reentrant accepting predicate. |
| GVB-10 | `game_voxel_chunk` | `apply_player_blocks_if` | receiver D | Require the receiver lifecycle abort. One in-bounds block and a non-reentrant accepting predicate. |
| GVB-11 | `game_voxel_chunk` | `write_generated_blocks_if` | receiver U | Require the receiver lifecycle abort. One in-bounds block and valid predicate. |
| GVB-12 | `game_voxel_chunk` | `write_generated_blocks_if` | receiver D | Require the receiver lifecycle abort. One in-bounds block and valid predicate. |
| GVB-13 | `game_voxel_chunk` | `write_generated_column` basic overload | receiver U | Require the receiver lifecycle abort. Valid local X/Z and one valid Y/block entry. |
| GVB-14 | `game_voxel_chunk` | `write_generated_column` basic overload | receiver D | Require the receiver lifecycle abort. Valid local X/Z and one valid Y/block entry. |
| GVB-15 | `game_voxel_chunk` | `write_generated_column` checked overload | receiver U | Require the receiver lifecycle abort. Valid check bounds, predicate, and `applied` output. |
| GVB-16 | `game_voxel_chunk` | `write_generated_column` checked overload | receiver D | Require the receiver lifecycle abort. Valid check bounds, predicate, and `applied` output. |
| GVB-17 | `game_voxel_chunk` | `clear_generated_blocks` | receiver U | Require the receiver lifecycle abort. Direct state guard; no mutation expectation is needed after child abort. |
| GVB-18 | `game_voxel_chunk` | `clear_generated_blocks` | receiver D | Require the receiver lifecycle abort. Direct state guard; no mutation expectation is needed after child abort. |
| GVB-19 | `game_voxel_chunk` | `set_generation_metadata` | receiver U | Require the receiver lifecycle abort. Valid metadata record. |
| GVB-20 | `game_voxel_chunk` | `set_generation_metadata` | receiver D | Require the receiver lifecycle abort. Valid metadata record. |
| GVB-21 | `game_voxel_chunk` | `get_generation_metadata` | receiver U | Require the receiver lifecycle abort. Verify direct guard before reference access. |
| GVB-22 | `game_voxel_chunk` | `get_generation_metadata` | receiver D | Require the receiver lifecycle abort. Verify direct guard before reference access. |
| GVB-23 | `game_voxel_chunk` | `get_biome_id` | receiver U | Require the receiver lifecycle abort. Scalar getter reaches direct guard. |
| GVB-24 | `game_voxel_chunk` | `get_biome_id` | receiver D | Require the receiver lifecycle abort. Scalar getter reaches direct guard. |
| GVB-25 | `game_voxel_chunk` | `set_biome_id` | receiver U | Require the receiver lifecycle abort. Ordinary biome ID. |
| GVB-26 | `game_voxel_chunk` | `set_biome_id` | receiver D | Require the receiver lifecycle abort. Ordinary biome ID. |
| GVB-27 | `game_voxel_chunk` | `is_block_player_modified` | receiver U | Require the receiver lifecycle abort. In-bounds coordinates. |
| GVB-28 | `game_voxel_chunk` | `is_block_player_modified` | receiver D | Require the receiver lifecycle abort. In-bounds coordinates. |
| GVB-29 | `game_voxel_chunk` | `get_generated_block` | receiver U | Require the receiver lifecycle abort. In-bounds coordinates and non-null output sentinel. |
| GVB-30 | `game_voxel_chunk` | `get_generated_block` | receiver D | Require the receiver lifecycle abort. In-bounds coordinates and non-null output sentinel. |
| GVB-31 | `game_voxel_chunk` | `find_highest_column_block` | receiver U | Require the receiver lifecycle abort. In-bounds X/Z, valid predicate and non-null height output. |
| GVB-32 | `game_voxel_chunk` | `find_highest_column_block` | receiver D | Require the receiver lifecycle abort. In-bounds X/Z, valid predicate and non-null height output. |
| GVB-33 | `game_voxel_chunk` | `copy_blocks` | receiver U | Require the receiver lifecycle abort. Full-size output storage and exact block count. |
| GVB-34 | `game_voxel_chunk` | `copy_blocks` | receiver D | Require the receiver lifecycle abort. Full-size output storage and exact block count. |
| GVB-35 | `game_voxel_chunk` | `copy_region` | receiver U | Require the receiver lifecycle abort. Valid nonempty in-bounds rectangle and correctly sized output. |
| GVB-36 | `game_voxel_chunk` | `copy_region` | receiver D | Require the receiver lifecycle abort. Valid nonempty in-bounds rectangle and correctly sized output. |
| GVB-37 | `game_voxel_chunk` | `copy_x_border` | receiver U | Require the receiver lifecycle abort. Valid X and correctly sized output. |
| GVB-38 | `game_voxel_chunk` | `copy_x_border` | receiver D | Require the receiver lifecycle abort. Valid X and correctly sized output. |
| GVB-39 | `game_voxel_chunk` | `copy_z_border` | receiver U | Require the receiver lifecycle abort. Valid Z and correctly sized output. |
| GVB-40 | `game_voxel_chunk` | `copy_z_border` | receiver D | Require the receiver lifecycle abort. Valid Z and correctly sized output. |
| GVB-41 | `game_voxel_chunk` | `get_player_override_count` | receiver U | Require the receiver lifecycle abort. Getter has direct lifecycle guard before lock handling. |
| GVB-42 | `game_voxel_chunk` | `get_player_override_count` | receiver D | Require the receiver lifecycle abort. Getter has direct lifecycle guard before lock handling. |
| GVB-43 | `game_voxel_chunk` | `get_player_override` | receiver U | Require the receiver lifecycle abort. Non-null output sentinel and in-range index on an initialized control fixture; receiver is U/D in the abort child. |
| GVB-44 | `game_voxel_chunk` | `get_player_override` | receiver D | Require the receiver lifecycle abort. Non-null output sentinel and in-range index on an initialized control fixture; receiver is U/D in the abort child. |
| GVB-45 | `game_voxel_chunk` | `get_revision` | receiver U | Require the receiver lifecycle abort. Getter has direct lifecycle guard before lock handling. |
| GVB-46 | `game_voxel_chunk` | `get_revision` | receiver D | Require the receiver lifecycle abort. Getter has direct lifecycle guard before lock handling. |
| GVB-47 | `game_voxel_chunk_section` | `get_block` | receiver U | Require the receiver lifecycle abort. Directly construct the section; use an in-range local index. |
| GVB-48 | `game_voxel_chunk_section` | `get_block` | receiver D | Require the receiver lifecycle abort. Directly construct the section; use an in-range local index. |
| GVB-49 | `game_voxel_chunk_section` | `set_block` | receiver U | Require the receiver lifecycle abort. Directly construct the section; use an in-range index and ordinary block ID. |
| GVB-50 | `game_voxel_chunk_section` | `set_block` | receiver D | Require the receiver lifecycle abort. Directly construct the section; use an in-range index and ordinary block ID. |
| GVB-51 | `game_voxel_chunk_section` | `get_error` | receiver U | Require the receiver lifecycle abort. Assert abort only for U; destroyed query is contractually valid. |
| GVB-52 | `game_voxel_chunk_section` | `get_error` | receiver D | Require valid destroyed-state diagnostic read. Assert abort only for U; destroyed query is contractually valid. |
| GVB-53 | `game_voxel_chunk_section` | `get_error_str` | receiver U | Require the receiver lifecycle abort. Assert abort only for U; destroyed query is contractually valid. |
| GVB-54 | `game_voxel_chunk_section` | `get_error_str` | receiver D | Require valid destroyed-state diagnostic read. Assert abort only for U; destroyed query is contractually valid. |
| GVB-55 | `game_voxel_region` | `write_generated_block` | receiver U | Require the receiver lifecycle abort. Valid world coordinates and block ID; isolate the region receiver guard. |
| GVB-56 | `game_voxel_region` | `write_generated_block` | receiver D | Require the receiver lifecycle abort. Valid world coordinates and block ID; isolate the region receiver guard. |
| GVB-57 | `game_voxel_chunk_section` | `is_uniform` | receiver U | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-58 | `game_voxel_chunk_section` | `is_uniform` | receiver D | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-59 | `game_voxel_chunk_section` | `is_materialized` | receiver U | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-60 | `game_voxel_chunk_section` | `is_materialized` | receiver D | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-61 | `game_voxel_chunk_section` | `get_uniform_block` | receiver U | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-62 | `game_voxel_chunk_section` | `get_uniform_block` | receiver D | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-63 | `game_voxel_chunk_section` | `get_palette_size` | receiver U | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-64 | `game_voxel_chunk_section` | `get_palette_size` | receiver D | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-65 | `game_voxel_chunk_section` | `get_palette_block` | receiver U | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-66 | `game_voxel_chunk_section` | `get_palette_block` | receiver D | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-67 | `game_voxel_chunk_section` | `serialize` | receiver U | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-68 | `game_voxel_chunk_section` | `serialize` | receiver D | Require the lifecycle abort with a valid supporting argument. Guard must precede reading storage or appending payload. |
| GVB-69 | `game_voxel_chunk_section` | `serialize` | buffer argument U | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-70 | `game_voxel_chunk_section` | `serialize` | buffer argument D | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-71 | `game_voxel_chunk_section` | `deserialize` | buffer argument U | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-72 | `game_voxel_chunk_section` | `deserialize` | buffer argument D | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-73 | `game_voxel_chunk` | `serialize` | buffer argument U | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-74 | `game_voxel_chunk` | `serialize` | buffer argument D | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-75 | `game_voxel_chunk` | `deserialize` | buffer argument U | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-76 | `game_voxel_chunk` | `deserialize` | buffer argument D | Use a live initialized owner and require the buffer guard before staging, mutating or consuming data. |
| GVB-77 | `game_voxel_chunk_section` | `deserialize` | destination D | Use valid serialized section data from the local serializer. Require successful destination establishment and verify the resulting block value. |

## Evidence and exclusions

- Chunk source guards the listed operational methods directly with `errno_abort_if_uninitialised_or_destroyed`. Existing chunk U/D fixtures assert only selected operations: read/write block, dirty access, section access, two chunk serialization calls with incomplete or legacy expectations, and error queries. The listed direct operations have no matching per-method state assertion in the reviewed bodies.
- `game_voxel_chunk_section` has its own lifecycle state and direct guards on `get_block`, `set_block`, and uninitialized error queries. Existing section tests exercise materialization, palette behavior, movement, and partial-deserialization cleanup, but do not assert these state outcomes.
- `game_voxel_region::write_generated_block` directly guards receiver state. Existing region U/D suites cover `write_block` and persistence/chunk methods but not this generated-write entry point.
- `game_block_edit_op` is a POD compatibility record, not a lifecycle owner. Its tests already verify exact serialized bytes, a truncated record, and every-prefix transactional deserialization with cursor and destination sentinels. No independent missing case was established for that struct.
- No separate rows are proposed for safe operations whose implementations intentionally return a default/no-op outside initialized state (for example region `is_chunk_loaded`, chunk `get_generation_state`, and `clear_dirty`). No duplicate rows are counted for private locked helpers.

## Existing fixture corrections

- Update `test_game_voxel_chunk_destroyed_serialize_aborts` to require the lifecycle abort. Its assertion currently expects no abort, and source returns an invalid-state code when the chunk lock is absent. Serialization reads an existing owner.
- Replace the empty buffer in `test_game_voxel_chunk_destroyed_deserialize_aborts` with data serialized from an ordinary initialized chunk. Assert successful D-to-I replacement and exact state. Reading into the chunk is an explicit producer path and its existing empty-buffer test does not prove that result.

Section serializers and chunk serializers both accept caller-prepared buffers. Deserializers deliberately establish the receiving owner, but still require a prepared input buffer. Preserve the chunk's staging behavior on ordinary failed deserialization.

**Count.** 77 missing lifecycle cases and two existing-body corrections. GVB-01–56 are the initial scoped state cases. GVB-57–77 add section guards, buffer arguments, and a destroyed section output.
