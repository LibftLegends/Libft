# Voxel nested configuration lifecycle cases

[Completed implementation and verification](voxel_implementation_batch.md) / [Test names by case ID](voxel_implementation_index.md)

The original review below records the planning baseline.

This checklist covers standalone `voxel_biome_definition`, `voxel_feature_rule`, `voxel_ore_rule`, `voxel_underground_structure_config`, `voxel_fluid_config`, and `voxel_layer_config`. Their [declarations](../../Modules/Voxel/voxel_config.hpp) and [implementations](../../Modules/Voxel/voxel_data.cpp) show scalar, fixed-array, and borrowed-template state. None allocates memory during the lifecycle methods reviewed here. The generation config owns additional storage and has its own checklist.

[The existing nested configuration test](../../Test/Test/test_voxel_generator.cpp:2115) asserts initial success for all six classes, exercises selected setters, and asserts one destroy success per class. It does not assert the transitions below. [The JSON sweep](../../Test/Test/test_voxel_json_failure_sweep.cpp) and [unsigned roundtrip suite](../../Test/Test/test_voxel_json_unsigned_roundtrip.cpp) cover serialization and serialization failure. The [outer config copy test](../../Test/Test/test_voxel_config_copy.cpp) asserts rebasing of references in a full config copy. Those bodies provide neither standalone source/destination state coverage nor evidence that a standalone borrowed pointer should be rebased.

## Fixture and observations

Use normally constructed objects. U is default constructed, I is initialized successfully, and D is initialized then successfully destroyed. Check setup before making the operation under test. Each ID in the matrix is one `FT_TEST` for one class, operation, and source/destination state. Fixture helpers may be shared.

| Type | Source and distinct initialized destination markers | Reset marker |
|---|---|---|
| `voxel_biome_definition` | `set_profile` with surface heights 80 and 60, variation 4, and topsoil depth 3. Use a valid long-lived template when asserting pointer preservation. | Profile height 0, template null, and zero template count. |
| `voxel_feature_rule` | `set_chance` with 50 and 25. Use a valid long-lived template when asserting pointer preservation. | Chance 0, biome index -1, and template null. |
| `voxel_ore_rule` | `set_range(4, 80)` and `set_range(8, 40)`. | Zero height and depth bounds. |
| `voxel_underground_structure_config` | `set_chances(3, 2)` and `set_chances(6, 4)`. | Both chance fields zero. |
| `voxel_fluid_config` | `set_lake_settings(48, 4)` and `set_lake_settings(32, 8)`. | Zero lake scale and chance. River and lake surface depths are 0 in U/D and 1 following initialization. |
| `voxel_layer_config` | `set_snowline(84)` and `set_snowline(63)`. | Zero snowline. |

When a case requires exact U versus D evidence, add test-build state access in the existing `LIBFT_TEST_BUILD` member visibility pattern from AGENTS. The six fields are currently private, and `is_initialised()` intentionally gives false for both states. Use that query and public markers for ordinary checks. Check exact state through the test-only access in the relevant cases. Borrowed template pointers should retain their identity after copy or transfer and clear in a destroyed source. Keep the referenced template alive through all observations.

## Independent missing cases

| Operation and outcome | Biome | Feature | Ore | Underground | Fluid | Layer |
|---|---|---|---|---|---|---|
| Destroy U. Expect success, state U, and unchanged fields. | VXN-B01 | VXN-F01 | VXN-O01 | VXN-U01 | VXN-W01 | VXN-L01 |
| Destroy D. Expect success, state D, and unchanged reset fields. | VXN-B02 | VXN-F02 | VXN-O02 | VXN-U02 | VXN-W02 | VXN-L02 |
| Initialize D after destroying a configured object. Expect I and fresh initialization defaults. | VXN-B03 | VXN-F03 | VXN-O03 | VXN-U03 | VXN-W03 | VXN-L03 |
| Copy I to U. Expect I with copied markers and source left intact. | VXN-B04 | VXN-F04 | VXN-O04 | VXN-U04 | VXN-W04 | VXN-L04 |
| Copy I to I. Expect I with source markers replacing the destination's distinct markers and source left intact. | VXN-B05 | VXN-F05 | VXN-O05 | VXN-U05 | VXN-W05 | VXN-L05 |
| Copy I to D. Expect I with copied markers and source left intact. | VXN-B06 | VXN-F06 | VXN-O06 | VXN-U06 | VXN-W06 | VXN-L06 |
| Copy D to U. Expect success, destination D with reset markers and source D. | VXN-B07 | VXN-F07 | VXN-O07 | VXN-U07 | VXN-W07 | VXN-L07 |
| Copy D to I. Expect success, destination D with cleared old markers and source D. | VXN-B08 | VXN-F08 | VXN-O08 | VXN-U08 | VXN-W08 | VXN-L08 |
| Copy D to D. Expect success and both remain D with reset markers. | VXN-B09 | VXN-F09 | VXN-O09 | VXN-U09 | VXN-W09 | VXN-L09 |
| Self-copy of I. Expect success, state I, and the original markers and borrowed reference where present. | VXN-B10 | VXN-F10 | VXN-O10 | VXN-U10 | VXN-W10 | VXN-L10 |
| Move I to U. Expect destination I with copied markers and source D with reset markers. | VXN-B11 | VXN-F11 | VXN-O11 | VXN-U11 | VXN-W11 | VXN-L11 |
| Move I to I. Expect destination I with the source markers replacing its own and source D with reset markers. | VXN-B12 | VXN-F12 | VXN-O12 | VXN-U12 | VXN-W12 | VXN-L12 |
| Move I to D. Expect destination I with copied markers and source D with reset markers. | VXN-B13 | VXN-F13 | VXN-O13 | VXN-U13 | VXN-W13 | VXN-L13 |
| Move D to U. Expect success and both end D with reset markers. | VXN-B14 | VXN-F14 | VXN-O14 | VXN-U14 | VXN-W14 | VXN-L14 |
| Move D to I. Expect success, destination D with cleared old markers and source D. | VXN-B15 | VXN-F15 | VXN-O15 | VXN-U15 | VXN-W15 | VXN-L15 |
| Move D to D. Expect success and both stay D with reset markers. | VXN-B16 | VXN-F16 | VXN-O16 | VXN-U16 | VXN-W16 | VXN-L16 |

Each copy method checks the source, handles self-copy, replaces an initialized destination, and copies marker fields and state. Each move delegates to that copy method before destroying the source. These are **96 individual lifecycle gaps**. No separate registration is proposed for the status already asserted on initialization or the first destroy.

## Outstanding contract and coverage work

All six standalone classes currently return `FT_ERR_INVALID_OPERATION` on duplicate initialization and `FT_ERR_NOT_INITIALISED` for a U source. The Voxel README has no explicit exception to AGENTS for those paths. Initialized self-move passes the self-copy early return and then destroys the same object. Record these as source/contract issues pending lifecycle decisions. Keep setter and file/serialization state guards in the remaining coverage review. Allocation failures during serialization are independent of these allocation-free lifecycle methods.

The VXN cases add to the accepted census. The residual VX-L13 parent retains the unresolved lifecycle and failure scope. No source, test, or build files were changed or executed during this review.
