# Voxel regression progress

The original review counts are planning figures. This batch covers all 710 additions and eight existing registration corrections. Test sources live under `Test/Test`.

| Ledger | Cases | Evidence |
| --- | ---: | --- |
| VXB | 49 | Registry boundaries, registration from root, runtime handle guards and transfers, tree placement. H09 superseded. |
| VXR | 25 | Runtime handle guards and transfers |
| VMR | 114 | Chunk mesh arguments, mesh receiver lifecycle and render contracts, shadow receiver. O25 excluded. |
| VML | 58 | Light section, chunk and build operation contracts. L31 through L34 exercise fresh and destroyed outputs because both builders initialize their own output. |
| VXN | 96 | Six nested config lifecycle files with 16 cases each |
| VGC and VXC | 16 | Generation config and context lifecycle |
| VXD and VXS and guard rows | 180 | Seven generation lifecycle cases, seven script configuration cases and 166 guard cases |
| VGRA | 76 | Generation, script, config and nested runtime argument files |
| VXP | 96 | 33 coordinate, 34 JSON and 29 binary cases. L40 reuses the existing JSON test. R06 is excluded. |

## Existing regressions

| Source | Changes | Net registrations |
| --- | --- | ---: |
| [Generator](../../Test/Test/test_voxel_generator.cpp) | Split seven configuration behaviors and four context policies. Assert setup results for the frozen policy and verify coordinate rollback on invalid Z. | +9 |
| [Scripts](../../Test/Test/test_terrain_script_execute.cpp) | Separate null root, null seed, short write and negative ID. Exercise generation, multiline parsing and long input independently. | +5 |
| [Runtime blocks](../../Test/Test/test_terrain_runtime_blocks.cpp) | Separate block assets from ore metadata. | +1 |
| [JSON](../../Test/Test/test_voxel_json_unsigned_roundtrip.cpp) | Retain VXP-L40 with an active sentinel string and a fresh biome. | 0 |

The 15 extra registrations from splits bring the net increase to 725. VGC-S-001 and VXP-L40 count as corrections. The linked index lists only additions.

## Verification

The unfiltered Windows run passed **16,866 of 16,866**, including the older tests. The test runner had no name filter or skip list. The native build excludes the template and four OpenSSL-dependent sources. The full log is `build/regression_20261219/voxel_all_complete.log`.

The focused Windows run passed 904 of 904 after all eight corrections. All 710 added names are unique and present in the compiled objects. Nine changed Voxel sources passed syntax checks with test hooks disabled. The Windows signal fixture checks termination. It does not match diagnostic text.

## [Case index](voxel_implementation_index.md)

The index pairs each accepted ID with the actual registration and source.
