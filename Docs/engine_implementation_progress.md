# Engine implementation checks

The [architecture](code_first_game_engine_architecture.md) defines the targets.
At `be244ab2`, 23 named features in section 3 lacked selectors. This inventory
counts proposed capabilities, not the proof needed for release. Existing
selectors remain subject to the acceptance work below.

## Remaining feature work

| Parent | Pending |
| --- | --- |
| AI | Perception, Decision, StateMachine |
| Graphics | Texture, Material, Mesh, Shader, Lighting, Shadow, Particle, PostProcessing |
| Voxel | Streaming |
| Multiplayer | Session, Replication, Synchronisation, Prediction, Matchmaking |
| Development | Profiler, Capture, Validation, Documentation |

Section 3 makes a separate Input parent conditional on device handling
outgrowing Engine/Input. Review keyboard, mouse, controller and touch support
against that condition. Preserve the existing action API.

## Focused evidence

Each row records the tests run before work begins on the next feature.
Recheck public headers, selected archives, release builds and the full
legacy tester at integration checkpoints. Keep results for platforms separate.

| Feature | Registered tests | Local verification |
| --- | ---: | --- |
| [AI/Navigation](../Modules/AI/Navigation/README.md) | 35 | Windows GCC and Ubuntu ASan/UBSan. A* detour, 4,097 distance samples, lock failure and retry. |
| [AI/Steering](../Modules/AI/Steering/README.md) | 41 | Windows GCC and Ubuntu ASan/UBSan. Acceleration limits, 4,097 arrival samples and redirected wall impacts. |

## Acceptance work

- Reconcile the existing selectors with the responsibilities and boundaries
  in sections 2 through 4. Check compatibility paths and build selection.
- Review sections 5 through 8 against the public examples, CLI, project
  generation, scenario importer, replay, inspection and API catalogue.
- Record evidence for every [phase](code_first_game_engine_architecture.md#9-migration-and-acceptance)
  including standalone builds, game pilots, fault reproduction, isolated
  packages, platform jobs and the old regression suites.
- Track physical display transitions, sustained device measurements and the
  human and fresh-agent usability trials separately from headless checks.
