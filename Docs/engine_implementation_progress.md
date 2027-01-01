# Engine implementation checks

The [architecture](code_first_game_engine_architecture.md) defines the targets.
At `be244ab2`, 23 named features in section 3 lacked selectors. This inventory
counts proposed capabilities, not the proof needed for release. Existing
selectors remain subject to the acceptance work below.

## Engine expansion batches

1. World runtime. WorldTime, Origin, WorldPartition, Persistence, Scheduler, EntityStreaming and World are available as independent targets. The 14 new cases and 16 streaming cases passed standalone Windows GCC and Ubuntu ASan/UBSan checks. The independent [traversal benchmark](../Test/Reference/test_world_traversal.cpp) verified 100,000 ticks with 64 actors, nine slots and 10,000 scheduled actions in 37.787 ms on Ubuntu at -O2. This includes reference checks and excludes disk I/O, rendering and audio.

The complete Ubuntu tester passed 29,242/29,242 from Test after fixing the case of two CMA includes. Run there to resolve fixtures.

2. AI. Memory, Relationships, Needs, Schedule, Utility, Communication, Group, Navigation2D and WorldSimulation passed 18 focused Windows and Ubuntu sanitizer tests. [Independent route checks](../Test/Reference/test_ai_platform_routes.cpp) compared 64,000 first hops and route costs against all-pairs distances in 21.826 ms on Ubuntu at -O2.

The Ubuntu suite passed 29,260/29,260 after adding AI.

3. Gameplay. Interaction, Consequences, Faction, WorldEvent, Spawn, Survival, Ability, Discovery and SaveMigration passed 18 focused Windows and Ubuntu sanitizer checks. [Elapsed survival checks](../Test/Reference/test_survival_elapsed.cpp) compared 100,000 intervals to 4,950,000 individual updates in 34.066 ms including both paths.

The Ubuntu suite passed 29,278/29,278 after adding gameplay.

4. Background assets, detail selection, sprite visibility and batching, lighting, skeletal animation, particles and debug geometry passed 16 focused Windows and Ubuntu sanitizer tests. [Batch reference](../Test/Reference/test_visible_batches.cpp) checked 10,000 frames in 30.827 ms on Ubuntu. Each frame culled half of 1,024 sprites and emitted eight ordered groups. The measurement excludes GPU submission.

The Ubuntu suite passed 29,294/29,294 after Batch 4.

5. Continuous collision, platform connectivity, rope constraints, buoyancy, breakable terrain, contact materials, climate and weather passed 16 focused Windows and Ubuntu sanitizer checks. The [moving contact benchmark](../Test/Reference/test_moving_contacts.cpp) verified 100,100 cases including receding walls in 2.353 ms.

Ubuntu passed 29,310/29,310 through Batch 5 and 29,320/29,320 through Batch 6.

6. Occlusion, ambience, adaptive music, streaming PCM and surface cues passed ten Windows and Ubuntu sanitizer checks. [Decode and blend](../Test/Reference/test_audio_decode_blocks.cpp) processed 5,120,000 stereo frames in 36.065 ms without opening an audio device.
7. Mesh validation, projection, deferred light validation and depth reconstruction passed five Windows and Ubuntu sanitizer cases. The [hidden GPGR scene check](../Test/Reference/test_gpgr_scene.cpp) ran 2,048 frames at 128 by 128 on Intel Raptor Lake mobile graphics (258.85 ms), RTX 4080 Laptop (448.59 ms) and Ubuntu software GL (18,849.74 ms). First-run shader costs and synchronization affect these results. The Windows check linked existing Minecraft Libft test dependencies with the new graphics and GPGR sources. No visible fullscreen check was performed.

Ubuntu passed 29,325/29,325 after the GPU changes.

8. Development tools. HotReload, WorldInspector, PerformanceBudget, ScenarioBuilder, Headless, Regression and AssetValidation passed 14 focused Windows and Ubuntu sanitizer tests. [Hot reload churn](../Test/Reference/test_hot_reload_churn.cpp) balanced two million allocations and releases with ASan leak checks. All 14 Ubuntu project tests passed, including relocated graphical and headless kits and compilation of imported CSV and WAV data. The [silent device probe](../Test/Reference/test_audio_hardware_silent.cpp) drained three 4,096-frame cycles on Windows.

The complete Ubuntu tester passed 29,339/29,339 from Test. Focused Windows checks are separate. The branch adds 53 selectors for a total of 168. Physical controller, visible fullscreen and two-machine multiplayer checks remain manual.

A second pass added 29 registered cases, plus assertions in existing tests.
The complete Ubuntu tester passed 29,368/29,368. The UDP loopback probe
also passed its packet loss, delay and reconnect checks.
See the [coverage audit](engine_regression_audit.md#world-and-engine-expansion).
A hidden Windows stress run at 640 by 360 drew 524,288 depth and shadow
frames on each adapter. Intel took 93.71 seconds and NVIDIA took 48.59.
Process private memory at the last sample was 694,668 KiB and 102,384 KiB
respectively. These measurements include driver allocations and do not
measure fullscreen stability, game frame rate or dedicated video memory.

## World streaming

Engine/Streaming supports bounded region windows, prediction, background work, dirty eviction and distance-based simulation. The 16 focused Windows cases include 600 moving windows checked against an independent model and a real worker completing a stale request. Full-suite and Linux results remain unverified.

## Section 3 implementation status

All 23 missing selectors now have public APIs, implementations and focused
tests. The [catalogue checks](../Test/Reference/test_engine_catalog.py) verify
that each of the 108 entries including the 13 platformer features, RenderTarget and the four device adapters has source files and a test selector.
Six more entries bring the catalogue to 114. They are Game/Event, Game/Terrain,
Game/Session, Voxel/Scripting, CardGame/Scripting and CardGame/Choice.

On Windows, GCC recorded 1,031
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

The separate [Input parent](../Modules/Input/README.md) adds four host
snapshot adapters and preserves Engine/Input. All 105 device tests passed
Windows GCC and Ubuntu ASan/UBSan. Windows exercised 106/106 lines and
108/108 branches in these adapters. Public archive checks ran on both
platforms with synthetic device samples.

| Device | Tests | Independent checks |
| --- | ---: | --- |
| Keyboard | 23 | 4,096 chord and modifier combinations |
| Mouse | 25 | 21,056 window positions across eight resizes |
| Controller | 28 | 196,608 signed axis samples across three calibrations |
| Touch | 29 | 19,600 contact pairs with overlapping regions |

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
| [Development/Documentation](../Modules/Development/Documentation/README.md) | 19 | Windows GCC and Ubuntu ASan/UBSan. 96 public entries and four command-line and design map checks. |
| [AI/Navigation](../Modules/AI/Navigation/README.md) | 46 | Windows GCC and Ubuntu ASan/UBSan. A* detour, 4,097 distance samples, lock failure and retry. |
| [AI/Steering](../Modules/AI/Steering/README.md) | 54 | Windows GCC and Ubuntu ASan/UBSan. Acceleration limits, 4,097 arrival samples and redirected wall impacts. |
| [AI/Perception](../Modules/AI/Perception/README.md) | 48 | Windows GCC and Ubuntu ASan/UBSan. 1,681 integer cone cases, visibility failures and retry. |

[Borrowed vector lifecycle checks](../Test/Reference/test_ai_borrow_lifecycle.py)
run 16 separate processes per platform. Navigation step, shortcut, steering
avoidance and perception must abort in vector3::get_components with each
wall endpoint fresh or destroyed. The 148 registered tests also exercise
both endpoint lock failures, output preservation, caller reinitialization
and successful retries. All passed on Windows and Ubuntu.

## Integration evidence

The complete suite through the 2D platformer features passed 28,616 cases
on Windows and 29,203 on Ubuntu. The visible program and the hidden
GPU probe are independent of these totals. See the [run history](missing_test_case_count.md).

The unfiltered suites through `d1d6c011` passed **28,226/28,226** on Windows
and **28,813/28,813** on Ubuntu under WSL. Both include legacy regressions.
The 542 additions since `9bed0707` comprise 254 Graphics, 28 Voxel, 165
Multiplayer, 79 Development, 9 Steering and 7 Perception cases. Separate
consumer, catalogue and scaffold checks are excluded.

| Design phase | Local evidence |
| --- | --- |
| 1 to 3, layout and selection | The family map covers 62 modules in 14 families. The catalogue checks public paths, dependency lists and test selectors. |
| 4, gameplay | The Ubuntu crafting example links Inventory and Crafting. The registered authoritative replay test seeds both card engines with 77891. The [voxel consumer](../Test/Reference/test_voxel_chunk_roundtrip.cpp) restores all eight corners and an interior block in separate chunks, then checks every face and index against the selected Mesh archive on Windows and Ubuntu. |
| 5, gameplay failures | Ubuntu ran the Lanterns replay and 16 scenario CLI checks, including deliberate movement and missing wall failures. |
| 6, 3D and prefabs | Ubuntu passed 18 persisted Beacon Vault replay checks, patrol variants and 100,000 prefab failure and retry comparisons. |
| 7, distribution | Windows and Ubuntu passed 11 installer tests and four relocated kit checks. The examples exercise both Vault routes and menu, 120 animation frames and a multiplayer race corrected to a draw. |
| Tooling | Six scaffold checks on each platform compile generated code and exercise invalid selectors, collisions, rollback and retry. |

## Windows GPU and standalone project follow-up

The default [canvas window](../Modules/Backends/GPGR/README.md#canvas-windows)
uses a composed output for Intel WGL and direct presentation on NVIDIA.
Native OpenGL callers can still use the original factory. The hidden probes
cover shader diagnostics, resident texture revisions, material blending,
[offscreen color passes](../Modules/Graphics/RenderTarget/README.md)
and [lighting](../Modules/Graphics/Lighting/README.md#gpu-lighting).
[Projected shadows](../Modules/Graphics/Shadow/README.md#projected-shadows)
use CPU depth rendering and camera projection with GPU mask application.
A GPU-only geometry and depth path remains separate work.

The [project CLI](../Modules/Development/Project/README.md) creates a
standalone game with a local kit. Its 11 Windows integration and error
tests include relocation and headless checks with built-in and imported
sprites. Image import supports static PNG, BMP and PPM. The existing
feature scaffold still generates features within Libft.

The [performance measurements](code_first_game_engine_performance.md#windows-library-pipeline-sample-2026-12-31)
cover 40,000 hidden frames across both Windows GPUs, including repeats
after the build. They measure CPU wall time and sampled process resources.

The [UDP loopback test](../Test/Reference/test_multiplayer_transport.cpp)
passed on Windows and Ubuntu. It exchanges real datagrams, discards tick
two at the receiver, rejects a dependent delta, recovers with a snapshot
and rejects late and duplicate packets. It reopens the sender and rejoins
the same player with a new handle. The consumer assigns a new stream ID
before accepting the first snapshot to exclude old traffic.

## 2D platformer features

The [platformer guide](platformer_library.md) lists the 13 additions.
The registered tests cover 52 rendering cases, 49 gameplay cases and 43
asset, room and checkpoint cases. All 144 passed in a combined Windows
build and in a separate Ubuntu ASan and UBSan build. Existing dependencies
linked from the test archives retained their ordinary test flags.

The new APIs use caller-owned data records and buffers. AnimationController
borrows the existing animation player. Its tests exercise fresh, destroyed
and failed-initialization misuse, pause, transition refusal and event edges.
Room and checkpoint tests exercise unload, reload, stale revisions, invalid
links and preservation of the live session on failure.

The [geometry reference](../Test/Reference/test_platformer_geometry.cpp)
checked 3,185 camera rectangles against exhaustive map traversal and 8,514
axis-aligned projectile paths against half-unit samples on both platforms.
The [example](../Examples/platformer/README.md) linked the 13 optimized
feature archives on Windows and Ubuntu, performed a room change and
respawn and checked pixels during 169 jumps on each platform.
These separate programs are excluded from the registered counts.

## Further library work

The GPU backend now supports retained indexed geometry and single-light deferred rendering. Further work includes comparing filtered CPU and GPU shadows over more camera angles, multi-light accumulation, and adding scenario and replay commands to the optional project CLI.

Hardware validation also covers Engine/Input with Input/Keyboard, Mouse,
Controller and Touch, and Audio/Device, Mixer and WavStream. Cross-host
checks cover Multiplayer/Session, Replication, Synchronisation and Prediction.
These checks are separate from implementing the features above.

## Remaining acceptance work

- Verify visible fullscreen transitions after the Windows tester change.
  Check physical input latency, audio hardware and sustained device
  performance. [GPGR validation](gpu_canvas_validation.md) covers the new
  GPU canvas. Graphics/Shader supports CPU callbacks and GLSL sources for GPGR.
- Measure multiplayer across hosts under sustained loss and jitter.
  The race example runs in memory and Session supports up to 64 players.
- Verify kit relocation across supported toolchains, extend asset import
  beyond sprites, PCM and tile layers and finish reviewed per-method documentation.
- Run hosted platform jobs, including supported macOS checks. Verify the
  consuming Minecraft builds before changing its pinned revision.
- Run the independent human and fresh-agent exercises in the
  [release checks](code_first_game_engine_architecture.md#release-checks).
