# Voxel broader review

The broader review matches public declarations and the relevant test bodies for generation, configuration, coordinate ownership, persistence, runtime registration, mesh, lighting and shadow processing. The Game-side chunk/region owner tests belong to Game. Tests of Voxel functions that accept those owners belong here.

| Checklist | Lifecycle and ownership | Ordinary regressions | Accepted additions |
|---|---:|---:|---:|
| [Existing config/context](voxel_configuration.md) and [nested lifecycle](voxel_nested_config_lifecycle.md) | 112 | 0 | 112 |
| [Block registry and placement](voxel_api_blocks_followup.md), with VXB-H09 superseded | 12 | 37 | 49 |
| [Runtime handle and rooted asset read](voxel_runtime_handle_followup.md) | 24 | 1 | 25 |
| [Mesh, shadow and lighting](voxel_render_pipeline_followup.md), excluding held VMR-O25 | 82 | 32 | 114 |
| [Mesh and lighting lifecycle arguments](voxel_render_argument_followup.md) | 50 | 8 | 58 |
| [World coordinates, binary persistence and JSON](voxel_coordinate_persistence_followup.md) | 73 | 23 | 96 |
| [Config/context guard obligations and scripting](voxel_generation_broader_followup.md) | 173 | 7 | 180 |
| [Generation runtime entry points and config arguments](voxel_generation_runtime_arguments.md) | 76 | 0 | 76 |
| **Total** | **602** | **108** | **710** |

The 49 registry/placement cases replace the earlier 17-row slice. An exact native read case replaces the remaining VX-O07 grouped entry, and the audited configuration guard and state cases replace VX-L13. VX-O06 and VX-O08 were previously replaced. Eight named existing registrations need changes in the configuration, scripting, coordinate and JSON evidence. Use the registration reconciliation for their identities.

The coordinate setter can partially commit when the second axis is invalid or fails allocation. Configuration receivers and required lifecycle arguments need consistent guard order, before allocations, callbacks or output changes. The lighting getter currently derives a section index without checking the coordinate bounds used by the setter. Probe real objects and the named allocation or native call stages. Binary-file atomic replacement and the behavior of an invalid section-index reference remain design decisions. Native Windows builds and execution follow the review checkpoint.
