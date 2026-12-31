# Engine implementation checks

The [architecture](code_first_game_engine_architecture.md) defines the targets.
At `be244ab2`, 23 named features in section 3 lacked selectors. This inventory
counts proposed capabilities, not the proof needed for release. Existing
selectors remain subject to the acceptance work below.

## Section 3 implementation status

All 23 missing selectors now have public APIs, implementations and focused
tests. The catalogue contains 96 selectors. On Windows, GCC recorded 1,031
of 1,031 executable lines and 936 of 936 branches across the 23 new
implementations. Each of the 740 registered tests passed on Windows and
under Ubuntu ASan/UBSan. These totals exclude the nine earlier Engine
submodules, dependency code and separate consumer programs.

| Parent | Added features | Focused tests |
| --- | ---: | ---: |
| AI | 5 | 214 |
| Graphics | 8 | 254 |
| Voxel | 1 | 28 |
| Multiplayer | 5 | 165 |
| Development | 4 | 79 |

Section 3 makes a separate Input parent conditional on device handling
outgrowing Engine/Input. Review keyboard, mouse, controller and touch support
against that condition. Preserve the existing action API.

The [regression audit](engine_regression_audit.md) tracks lifecycle,
input/output and failure checks for the nine Engine submodules and each new design feature.
Earlier Libft modules keep their existing regression suites.

## Focused evidence

Each row records the tests run before work begins on the next feature.
Recheck public headers, selected archives, release builds and the full
legacy tester at integration checkpoints. Keep results for platforms separate.

| Feature | Registered tests | Local verification |
| --- | ---: | --- |
| [AI/Decision](../Modules/AI/Decision/README.md) | 31 | Windows GCC and Ubuntu ASan/UBSan. 20,480 public comparisons, callback errors and retry. |
| [AI/StateMachine](../Modules/AI/StateMachine/README.md) | 35 | Windows GCC and Ubuntu ASan/UBSan. 1,048,576 transitions, rejection and callback failure recovery. |
| [Graphics/Texture](../Modules/Graphics/Texture/README.md) | 43 | Windows GCC and Ubuntu ASan/UBSan. 16,900 public samples per platform and upload failure recovery. |
| [Graphics/Material](../Modules/Graphics/Material/README.md) | 24 | Windows GCC and Ubuntu ASan/UBSan. 131,072 public comparisons and borrowed texture recovery. |
| [Graphics/Mesh](../Modules/Graphics/Mesh/README.md) | 36 | Windows GCC and Ubuntu ASan/UBSan. 4,096 index lists, full affine transforms and unchanged output on errors. |
| [Graphics/Shader](../Modules/Graphics/Shader/README.md) | 22 | Windows GCC and Ubuntu ASan/UBSan. 65,536 checker pixels, callback failure and retry. |
| [Graphics/Lighting](../Modules/Graphics/Lighting/README.md) | 29 | Windows GCC and Ubuntu ASan/UBSan. 35,937 normal vectors, extreme magnitudes and error recovery. |
| [Graphics/Shadow](../Modules/Graphics/Shadow/README.md) | 31 | Windows GCC and Ubuntu ASan/UBSan. 13,824 visibility comparisons, invalid depths and recovery. |
| [Graphics/Particle](../Modules/Graphics/Particle/README.md) | 30 | Windows GCC and Ubuntu ASan/UBSan. 4,096 ticks and every three-slot survival pattern. |
| [Graphics/PostProcessing](../Modules/Graphics/PostProcessing/README.md) | 39 | Windows GCC and Ubuntu ASan/UBSan. 65,536 color comparisons and failure at each matrix position. |
| [Voxel/Streaming](../Modules/Voxel/Streaming/README.md) | 28 | Windows GCC and Ubuntu ASan/UBSan. 2,916 window moves plus restart at every failed callback. |
| [Multiplayer/Session](../Modules/Multiplayer/Session/README.md) | 67 | Windows GCC and Ubuntu ASan/UBSan. 49 move pairs and 16,384 player lifetimes. |
| [Multiplayer/Replication](../Modules/Multiplayer/Replication/README.md) | 26 | Windows GCC and Ubuntu ASan/UBSan. 4,096 snapshots and every truncated full message. |
| [Multiplayer/Synchronisation](../Modules/Multiplayer/Synchronisation/README.md) | 25 | Windows GCC and Ubuntu ASan/UBSan. 65,536 playback times, stale replies and tick overflow. |
| [Multiplayer/Prediction](../Modules/Multiplayer/Prediction/README.md) | 23 | Windows GCC and Ubuntu ASan/UBSan. 4,096 corrections, gaps and mid-replay failure. |
| [Multiplayer/Matchmaking](../Modules/Multiplayer/Matchmaking/README.md) | 24 | Windows GCC and Ubuntu ASan/UBSan. 46,080 queue permutations and invalid ticket recovery. |
| [Development/Profiler](../Modules/Development/Profiler/README.md) | 19 | Windows GCC and Ubuntu ASan/UBSan. 65,536 samples and callback recovery. |
| [Development/Capture](../Modules/Development/Capture/README.md) | 14 | Windows GCC and Ubuntu ASan/UBSan. Every pixel across 256 frame sizes and renderer lifecycle guards. |
| [Development/Validation](../Modules/Development/Validation/README.md) | 27 | Windows GCC and Ubuntu ASan/UBSan. 625 dependency graphs, path validation and callback failures. |
| [Development/Documentation](../Modules/Development/Documentation/README.md) | 19 | Windows GCC and Ubuntu ASan/UBSan. 96 public entries and three command-line catalogue checks. |
| [AI/Navigation](../Modules/AI/Navigation/README.md) | 46 | Windows GCC and Ubuntu ASan/UBSan. A* detour, 4,097 distance samples, lock failure and retry. |
| [AI/Steering](../Modules/AI/Steering/README.md) | 54 | Windows GCC and Ubuntu ASan/UBSan. Acceleration limits, 4,097 arrival samples and redirected wall impacts. |
| [AI/Perception](../Modules/AI/Perception/README.md) | 48 | Windows GCC and Ubuntu ASan/UBSan. 1,681 integer cone cases, visibility failures and retry. |

[Borrowed vector lifecycle checks](../Test/Reference/test_ai_borrow_lifecycle.py)
run 16 separate processes per platform. Navigation step, shortcut, steering
avoidance and perception must abort in vector3::get_components with each
wall endpoint fresh or destroyed. The 148 registered tests also exercise
both endpoint lock failures, output preservation, caller reinitialization
and successful retries. All passed on Windows and Ubuntu.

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
