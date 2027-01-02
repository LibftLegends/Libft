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
7. Mesh validation, projection, deferred light validation and depth reconstruction passed five Windows and Ubuntu sanitizer cases. The [hidden GPGR scene check](../Test/Reference/test_gpgr_scene.cpp) ran 2,048 frames at 128 by 128 on Intel Raptor Lake mobile graphics (258.85 ms), RTX 4080 Laptop (448.59 ms) and Ubuntu software GL (18,849.74 ms). First-run shader costs and synchronization affect these results. The Windows check linked prebuilt Libft test dependencies with the new graphics and GPGR sources. No visible fullscreen check was performed.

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

Extended Ubuntu ASan and UBSan runs completed 20 million world ticks
with two million scheduled actions and balanced region loads and releases.
The reload probe completed 100 million allocations and releases with
no outstanding payloads. Both checks ran with leak detection enabled.
All 156 focused cases also passed on Windows.

## World streaming

Engine/Streaming supports bounded region windows, prediction, background work, dirty eviction and distance-based simulation. The 16 focused Windows cases include 600 moving windows checked against an independent model and a real worker completing a stale request. The follow-up below includes Ubuntu and full-suite results.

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
The separate GPGR scene path below renders geometry and shadow depth on the GPU.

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

## World, streaming and rendering follow-up

A clean Ubuntu build of the updated cache and full test executable passed 29,378 of 29,378 registered cases. The run used private Linux temporary storage and no display. The focused Windows and Ubuntu sanitizer runs passed 37 world and region cases, five asset request and cache cases and five audio streaming cases. These counts overlap the full tester. The following independent checks are separate.

- [World traversal](../Test/Reference/test_world_traversal.cpp) compared the active roster with an independent window on every tick and compared saved values across indexed and linear runs. At Windows GCC -O2 the 100,000 ticks with 64 actors took 74.873 ms with linear lookup and 33.169 ms with both indexes. The [population check](../Test/Reference/test_world_population.cpp) verified 100,000 actors after 20,000 region visits. Rebuild consumers of ft_world_journal and ft_actor_set because the optional index fields change their sizes.
- [Journal restoration](../Test/Reference/test_world_restore.cpp) preserved 32,768 entries in saved order. Median Windows -O2 time across three runs fell from 183.254 ms to 2.950 ms by sorting keys in scratch. The [asset cache](../Test/Reference/test_engine_resource_streaming.cpp) completed one million working sets with 1,000,003 balanced allocations and releases. The population, restoration and asset checks passed Ubuntu ASan and UBSan with leak detection enabled.
- The [indexed asset cache](../Modules/Engine/ResourceStreaming/README.md#cache-storage) adds 32 bytes per slot. Rebuild consumers of ft_asset_slot. In the Windows GCC -O2 reference test with 8,192 slots, three half-overlapping working sets took 781.444 ms before indexing (one run) and 3.932 ms afterwards (median of five). Sixteen settled steps took 718.549 ms and 3.415 ms respectively. These local measurements use synthetic payloads. The small eight-slot million-set case varied from 189.127 to 360.319 ms over those five runs, compared with one earlier 211.013 ms run. Six registered Windows contracts passed after indexing. Ubuntu ASan/UBSan with leak detection and a separate ThreadSanitizer run passed the cache stress test, including four concurrent workers and a single reservation evicting 512 older payloads. The full Ubuntu run includes the updated layout and the new oversized-capacity contract.
- [Deferred lighting](../Modules/Backends/GPGR/README.md) now supports up to eight directional lights with separate shadow maps. The [hidden scene](../Test/Reference/test_gpgr_scene.cpp) checked 126 filtered CPU and GPU visibility results over two projections, seven light angles and nine radii. Intel, NVIDIA and Ubuntu llvmpipe passed. The Windows builds used current graphics sources and prebuilt Libft test dependency archives. The subsequent 65,536-frame hidden 128 Ã— 128 runs included single and dual lighting passes. Intel took 9.05 seconds and NVIDIA took 13.08 seconds. Sampled process private bytes peaked at 62,599,168 and 137,482,240 respectively. These samples include drivers and do not measure dedicated VRAM or visible fullscreen behavior. Both adapters also passed [one million hidden frames](gpu_canvas_validation.md#million-frame-windows-runs) with separate process and GPU memory counters.
- [Audio streaming](../Modules/Audio/Streaming/README.md) supports AU, G.711 and additional PCM sample orders. All 512 A-law and Âµ-law input codes matched FFmpeg on Windows. The silent Windows device drained three queues of 4,096 frames. The Ubuntu threaded backend verified 1,048,576 stereo frames per submission path. Controller checks covered all signed 16-bit values at three dead zones using synthetic samples.
- The [project CLI](../Modules/Development/Project/README.md) records and replays tick digests and imports AU and position-only triangulated OBJ files. The original 17 tests passed with relocated kits on Windows and Ubuntu. Windows GCC 13.2 and Clang 19.1.7 each passed all 12 installer and 19 project tests using MinGW archives. Clang targeted x86_64-w64-windows-gnu. For both relocated starters, the compilers produced byte-identical 100,000-tick recordings and each replayed the other's file without opening a window. The updated headless kit and invalid replay checks also passed on Ubuntu. Both Windows starters and the Ubuntu headless starter matched independent 100,000-tick reference outputs. Windows MinGW GCC 13.2 and Ubuntu GCC 13.3 each built the headless starter, recorded the same 100,000 inputs and replayed the other system's recording. Both files matched byte for byte and the final press count was 24,945. Ubuntu also replayed the earlier CRLF format. Eleven Ubuntu installer checks and four independent consumer kits passed.
- The [peer test](../Modules/Multiplayer/README.md#sustained-peer-check) ran two processes over loopback on each of Ubuntu and Windows. With 120 intentional drops it accepted 1,681 updates, rejected 1,800 dependent deltas and recovered 120 times. The longest arrival gaps were 37.25 ms on Ubuntu and 51.96 ms on Windows. The interpolation check uses synthetic round-trip time.
- In [acknowledgement mode](../Modules/Multiplayer/README.md#baseline-round-trips), Windows C++ peers returned 121 baseline replies with mean 0.475 ms and maximum 1.060 ms round-trip time. Ubuntu C++ peers linked against the new full test archive also returned 121 replies with mean 0.231 ms and maximum 0.839 ms round-trip time. Both systems accepted 1,681 updates, rejected 1,800 deltas and recovered 120 times. Ubuntu's longest arrival gap was 208.15 ms during concurrent linking. The independent Python receiver verified all 3,481 packets on Windows loopback. Windows builds used current multiplayer sources with the prebuilt Libft test archive for network dependencies. Direct Windows-to-WSL UDP timed out at tick one, so transport between hosts remains unverified.
- The [packet-by-packet UDP check](../Modules/Multiplayer/README.md#packet-by-packet-loss-and-jitter-check) ran for 60 seconds separately on Windows and Ubuntu loopback. A Python sender omitted 372 updates including 12 baselines, repeated 144 packets and introduced 40 backward jumps. Both C++ receivers returned all 3,373 expected replies, accepted 1,261 updates, rejected 2,112, recovered 108 times and finished at tick 3,601. Median and maximum round trips were 0.445 and 1.771 ms on Windows and 0.630 and 2.139 ms on Ubuntu. Windows used current networking, entity and multiplayer sources with a staged local archive for dependencies. Ubuntu used the full test archive. The original Windows acknowledgement run also passed with 121 replies. These are controlled single-machine results. The separate Windows-to-WSL virtual link timed out again.
- Windows and Ubuntu independently recorded and replayed each other's [4,096 replication packets](../Modules/Multiplayer/Replication/README.md#portable-recording-check). All 1,183,504 bytes matched a Python encoder. The Ubuntu driver ran under ASan and UBSan. This comparison used files.
- The [catalogue](../Modules/Development/Documentation/README.md) at the time of this check exposed reviewed contracts for 2,667 signatures across all 168 features. Clang 19.1.7 parsed all 215 distinct catalogue headers together in C++17 mode with GAME_USE_VOXEL_REGION_BACKEND enabled on Windows. The source declarations matched the catalogue by header, owner, name and normalized signature, including overloads. This checks declaration coverage. Runtime behavior and prose accuracy require separate review. Six catalogue tests passed on Windows and Ubuntu. The four public-header checks passed on each platform.

Hardware validation also covers Engine/Input with Input/Keyboard, Mouse,
Controller and Touch, and Audio/Device, Mixer and WavStream. Cross-host
checks cover Multiplayer/Session, Replication, Synchronisation and Prediction.
These checks are separate from implementing the features above.

The root Makefile now selects `all` by default, covering normal and analytics builds. The incremental-build check verifies the parsed default. The Windows and macOS CI jobs now include relocated headless starter replay, asset cache stress and replication recording checks. Local workflow syntax and default-goal checks passed. Hosted results remain outstanding.

The native CI build requests `ci-native-config` alongside `tests` in the
same Make invocation. The job summary uses the selected compiler, target,
build configuration, test flags, archive modules, individual features,
test source count and source exclusions. For a successful build, the
reported feature count and names must match the module manifests.
It reads the unfiltered full tester log separately
from focused runs. A successful tester step requires a nonzero, complete
pass count. Failure and interruption reports retain the native outcome.

The local Ubuntu full run passed 29,403 of 29,403 tests from 2,014
test sources without source exclusions. Windows selected
2,010 test sources and excluded four optional OpenSSL sources. The five
summary tests passed on Windows and Ubuntu, covering PowerShell UTF-16
output, interrupted output, mismatched totals and inconsistent feature
lists. The local Ubuntu test archive contained all 231 object filenames
expected from the 168 features listed in both native configurations.

The hosted Ubuntu [AddressSanitizer and UBSan run](https://github.com/LibftLegends/Libft/actions/runs/53344740517/job/165205261522)
and [ThreadSanitizer run](https://github.com/LibftLegends/Libft/actions/runs/53344437048/job/165204276220)
each passed 25,831 of 25,831 tests on separate revisions. These runs
filtered out allocation failure, abort and uninitialized-state cases.

Make now skips shell checks for missing module archives. In one local
Windows comparison, `make -s ci-native-config` took about 276 seconds
before and 138 seconds after, with byte-identical output. This comparison
measures configuration generation only. On Ubuntu, all 248 combinations
of module and archive variant retained their member and configuration
repair decisions. Isolated checks covered a missing archive, a valid one,
a missing member, a missing configuration marker and a stale marker.

[Windows GPU allocation tracing](gpu_canvas_validation.md#allocation-ownership-on-windows)
matched the full 11,010,048-byte rise in ordinary read/write pages in a
four-cycle repeat to one reservation. All 121 observed allocation requests
in that range came through NVIDIA's OpenGL module. A separate three-million-
frame run released 8,781,824 bytes from the largest reservation between the
second and third cycles. Libft tracked zero live bytes after teardown.
The original 32.4 MiB increase was not reproduced in that repeat and its
exact allocation stacks were never recorded.

### Sustained Windows audio

The [silent device probe](../Modules/Audio/Device/README.md#sustained-silent-device-check)
exposed slow callback delivery on the local WinMM default output. With
the previous two-buffer stream, a 256-frame request delivered just 77,696
frames in 9.126 seconds. A 1024-frame request took 7.638 seconds to deliver
four seconds of frames. Four buffers with at least 10 ms each allowed more
time for the worker to respond to completion events. This trades more
buffering for sustained throughput. Clip-only opens retain two buffers.

The Windows run compiled current device, mixer, DUMB and WinMM sources
against staged Libft dependencies. At 48 kHz the scratch sequence matched
all 960,000 frames per request. No missing or corrupt frames were observed.
Only silence went to the default device.

| Requested frames | Seconds | Callbacks | Maximum callback interval (ms) |
| ---: | ---: | ---: | ---: |
| 256 | 20.138 | 2000 | 28.538 |
| 512 | 20.156 | 2000 | 30.054 |
| 1024 | 20.153 | 2001 | 26.367 |

All 46 focused Windows playback fixtures passed, including startup failure
on the fourth header, refill, restart and rounding. The original silent
probe, restart example and concurrent 1,048,576-frame checks for both
submission paths passed. Ubuntu compiled the sustained probe. WinMM playback is
covered by the Windows checks.

### Windows controller input

The [XInput replay](../Modules/Input/Controller/README.md#windows-controller-check)
passed on all four synthetic slots, including independent button, stick and
trigger transitions, repeated input, error handling and disconnect recovery.
The existing exhaustive axis check passed on Windows too. The live probe
returned skip code 77. All four XInput slots reported disconnected, so
physical input delivery and latency remain unverified.

### Linux audio recovery

The ALSA streaming worker used to request the next callback after a partial
write or a recovered error, losing unsubmitted frames. Clip and streaming
workers now finish each period before advancing. Zero progress, impossible
write counts or a repeated error without progress stop the worker. Opening
a device rejects a period whose byte count exceeds the signed callback length.

All 12 focused Ubuntu ALSA tests passed. Four new regression cases failed
before the fix. The ALSA file plugin also captured two byte-exact plays each
of 1,033 mono frames and 1,035 stereo frames. The Ubuntu environment had
no sound device or PulseAudio socket for the sustained hardware check.

### CoreAudio queue recovery

The macOS backend now remembers when a stream needs a successful stop,
including after partial startup. A failed stop disables refills and prevents
queue reuse until a retry succeeds. Switching between clip and stream
playback follows the same rule. Rebuild the internal CoreAudio class.

The [fixture](../Test/Test/test_cmp_sound_coreaudio.cpp) now initializes
[AudioQueueBuffer](https://developer.apple.com/documentation/AudioToolbox/AudioQueueBuffer)
in field order. With temporary stand-in AudioToolbox types on Windows,
the two new stream retry checks failed before the fix. All 13 queue tests
then passed under MinGW, including clip and stream transitions. Clang also
passed syntax checks with those stand-ins. Native SDK compilation and
offline rendering on macOS remain unverified.

### Multiplayer outage recovery

The [outage check](../Modules/Multiplayer/README.md#recovery-after-an-outage)
passed on Ubuntu loopback with the C++ receiver and independent Python
sender. Over 60 seconds the receiver recovered from all three gaps,
accepted 2,476 updates, rejected 51 and reached tick 3,601. Its longest
arrival gap was 12,016.39 ms. All 2,527 replies matched. Median and maximum
application round trips were 0.704 and 1.758 ms. Separate hosts and
reconnection after session expiry remain outside this result.

### Save migration rollback

[Game/SaveMigration](../Modules/Game/SaveMigration/README.md) rejects partial
overlap among the save, scratch storage and buffer descriptor before any
write. The original implementation failed the overlapping-storage test.
All six focused Windows tests passed after the fix. A separate Ubuntu
AddressSanitizer and UndefinedBehaviorSanitizer check covered all pairs of
nonempty ranges in a 16-byte arena. It rejected 12,376 overlapping pairs
and preserved the original save on 6,120 disjoint failed upgrades.

### World journal rollback

[Engine/Persistence](../Modules/Engine/Persistence/README.md) checks journal
storage before restoring entries. An overlapping index previously caused
an error after the live edits had already changed. Reads and snapshots
also reject output variables that would overwrite journal storage or
the serialized record. The snapshot format is unchanged.

All nine focused Windows tests passed. Ubuntu AddressSanitizer and
UndefinedBehaviorSanitizer runs restored 32,768 edits and verified 100,000
actors across 20,000 region visits. The two runs took 8.376 ms and
67.211 ms respectively with instrumentation enabled.

### Actor transfer retries

[Entity streaming](../Modules/Engine/EntityStreaming/README.md) now rejects
lookup outputs that can overwrite actor IDs, the active count or index
links. It also checks index storage and active-list bounds. Five Windows
tests passed. The partial-transfer test fails the second spawn and second
retirement with and without indexing. Retrying completes each transfer
once and reconstructs the saved values after local actor state is replaced.

Ubuntu AddressSanitizer and UndefinedBehaviorSanitizer checks passed with
32,768 restored edits and 100,000 actors across 20,000 region visits.

### Background task collection

[Engine/Scheduler](../Modules/Engine/Scheduler/README.md) now collects
successful worker results even when an earlier slot failed. Subsequent
errors remain available to the caller. A mixed-result regression failed
before the change and all five focused Windows tests passed afterwards.

Workers check for ready slots before attempting an atomic claim. In three
Windows GCC -O2 runs per version, median elapsed time for four workers and
65,536 recurring deadlines fell from 252.044 ms to 30.308 ms. These are
local workload measurements. All seven intentional failures were retried.
The same workload passed Ubuntu AddressSanitizer, UndefinedBehaviorSanitizer
and ThreadSanitizer checks.

### Platform movement alternatives

[Platform navigation](../Modules/Physics/PlatformNavigation/README.md#choosing-between-actions)
can now emit multiple actions for one directed platform pair. The existing
single-action function retains its priority order. Five physics tests and
32 combined routes across 16 ability masks passed on Windows. The combined
routes and 64,000 independent route comparisons passed on Ubuntu with
AddressSanitizer and UndefinedBehaviorSanitizer. The public catalogue now
lists 2,671 signatures across 168 features including both transfer probes.

The [static transfer probe](../Modules/Physics/Platformer/README.md#checking-a-planned-move)
checks proposed inputs using the gameplay controller. All 14 Windows
controller tests passed. Windows and Ubuntu verified the four-tick jump
in open air, the five-tick climb under a low ceiling and rejection for a
jump-only actor beneath that ceiling. The Ubuntu run used AddressSanitizer
and UndefinedBehaviorSanitizer. Moving platforms require per-tick updates.

The [moving platform check](../Modules/Physics/Platformer/README.md#moving-platforms)
uses predicted tile layouts supplied by the game. All 16 focused Windows
controller tests passed. Windows and Ubuntu compared 4,860 jump plans
against direct gameplay steps and agreed on 1,088 landings and 3,772
misses. The comparison covered every prefix through arrival or the end
of the plan. Ubuntu ran with AddressSanitizer and UndefinedBehaviorSanitizer.

### AI rescue scenario

The [rescue example](../Examples/ai_rescue/README.md) passed on Windows
and under Ubuntu AddressSanitizer and UndefinedBehaviorSanitizer. It checks
a scheduled return home, warning delivery at the range boundary, a retry
after memory fills, group retreat and assistance based on remembered events,
trust and fatigue. The game changes the dog's target at tick 24. Delayed
delivery preserves the original warning expiry at tick 28.

### Distant population updates

[AI/WorldSimulation](../Modules/AI/WorldSimulation/README.md#catching-up-an-unloaded-region)
can replay a bounded number of missed ticks with the same growth and
migration order as continuous simulation. Five Windows contract tests
passed. Windows and Ubuntu each compared 32 linked regions over 100,000
ticks without growth and 100,000 with growth. All 63,110 wakeups matched
the per-tick populations. Ubuntu used AddressSanitizer and
UndefinedBehaviorSanitizer.

### Full Ubuntu regression after the streaming and AI updates

The rebuilt Ubuntu test executable passed **29,401 of 29,401** registered
tests, 23 more than the earlier full run. Display variables were unset and
the suite ran in private temporary storage under the checkout. The strict
build caught six floating-point comparisons in the platformer probes.
After correction, all 4,860 timeline comparisons and the 32 static route
cases passed again with AddressSanitizer and UndefinedBehaviorSanitizer.
Those standalone checks are separate from the registered test total.

All five [public header checks](../Test/Reference/test_engine_public_headers.py)
passed on Windows and Ubuntu. The new combined check compiles all 215
catalogue headers together in C++17 with the voxel region backend both
disabled and enabled. It also checks that the enabled block handle is a
complete type. The block registry now follows the same feature guard as
its implementation. Native macOS and hosted jobs still need verification.

## Region lifetime under repeated travel

The [region lifetime test](../Test/Reference/test_region_lifetime.cpp) edits
nine regions per visit across 63 keys. It interrupts detours, retries failed
saves and unloads, checks each reloaded value and drains all slots before
stopping the workers. The backing store is in memory.

Windows and Ubuntu passed 112,000 synchronous visits and 11,200 visits
with four workers. Each synchronous run released all 1,067,606 allocations
and recovered from 6,038 injected failures. Worker totals vary with queued
load cancellation. Ubuntu passed AddressSanitizer with leak detection,
UndefinedBehaviorSanitizer and a separate ThreadSanitizer run. The Linux
CI workflow includes the address and undefined behavior checks.

The four workers wait on a condition variable with a pending signal count.
Each wake drains requests until no claim succeeds. The test shuts down
sleeping workers after the owner has drained the pool.

On Windows with GCC -O2, 8,192 calls to stream_work_one on a synthetic
4,096-slot pool took 239.402 ms idle and 230.310 ms with only the final
slot queued before each call. Checking the phase before attempting the
atomic claim reduced those medians to 19.655 ms and 19.756 ms. Each
median covers five samples on one thread with a trivial load callback.
These timings isolate scanning and exclude world generation and I/O.

After the worker change, the rebuilt Ubuntu executable passed 29,401 of
29,401 registered tests. Separately, the lifetime test verified that
validating a null target leaves the pool intact and that a flush can
finish with a second region still queued. This passed on Windows and
under the Ubuntu sanitizers above. The public catalogue now explains
these results and how asset cache completion differs from draining.
All six catalogue checks passed on Windows and Ubuntu.

## World recovery across a delayed task failure

The [traversal test](../Test/Reference/test_world_traversal.cpp) now
dispatches a background job and invokes the worker entry point manually
to control when its failure arrives. After travel, a zero job budget
still collects the failure. Retrying preserves the first actor's saved
value, avoids another region load and advances the fractional clock once.
Draining the regions leaves the task result available for collection.

Both indexed and linear recovery cases passed on Windows and Ubuntu,
followed by 100,000 ticks per configuration. The new Linux CI commands
passed locally under AddressSanitizer with leak detection and
UndefinedBehaviorSanitizer. All six catalogue tests passed on each
platform after the world and scheduler guide updates.

## GPU memory across 30 context lifetimes

The [NVIDIA run](gpu_canvas_validation.md#thirty-context-lifetimes) passed
three million frames with 30 teardowns. Libft live bytes returned to zero
each time, but settled process private memory rose by 45.7 MiB. Attribution
remains open. All 15 report tests passed on Windows and Ubuntu. The new
summary option was checked by replaying the recorded Windows output.

The [single-context control](gpu_canvas_validation.md#thirty-scenes-in-one-context)
completed another three million frames. Settled private memory grew by
18.1 MiB across 30 scene releases with one context. Libft tracked 80
live bytes while the context was open and zero after destruction.
All 18 report tests passed on Windows and Ubuntu. Three short hidden
fresh-context cycles also returned to zero tracked live bytes.

The hidden scene probe now checks retired mesh and surface object names
after every replacement. All 30 cycles across NVIDIA, Intel and Ubuntu
llvmpipe passed with replacement every iteration. Separate negative
controls detected skipped index buffer, framebuffer and surface vertex
array deletion. The driver memory question remains open.

The [120-context run](gpu_canvas_validation.md#120-context-lifetimes)
passed another three million hidden NVIDIA frames. Private bytes fell
26.0 MiB from peak and ended 23.2 MiB above the first post-teardown
sample. The new pre-teardown allocation check passed 3,281 recorded
cycles and three live cycles. All 19 report tests passed on Windows
and Ubuntu.

## Background audio decoding

The queue now rejects a block larger than the addressable stereo PCM16
range before a worker can claim it. The original boundary probe queued
the oversized request. After the fix it returned FT_ERR_INVALID_ARGUMENT
and left the block empty. Five Windows streaming tests and all 29,401
registered Ubuntu tests passed after rebuilding.

The [silent reference test](../Test/Reference/test_audio_decode_blocks.cpp)
used two workers and two buffers near the end of a 64-bit frame range.
It checked 10,000 blocks of 512 stereo frames with out-of-order completion,
103 partial reader failures and retries. Separate checks compared both
in-place blend directions with an independent output buffer. Windows,
Ubuntu ASan with leak detection and UBSan, and a separate Ubuntu TSan run
passed. The Linux CI audio command passed locally. The six catalogue tests
passed on both systems. These tests do not exercise a physical device.

## Multiplayer acknowledgement loss

Separate Windows and Ubuntu loopback runs of the
[feedback fixture](../Modules/Multiplayer/README.md#withheld-acknowledgements-and-retries)
each completed in 60 seconds. Both C++ receivers rejected all 216
retransmissions without changing the retained state. Each reported
1,261 accepted updates, 2,328 rejections and 108 recoveries. Both
reached tick 3,601. All 12 fixture tests passed on each platform.
The sender simulated reply loss after validating the received bytes.
An actual two-computer run remains outstanding.

## Multiplayer with outstanding replies

The [pipelined test](../Modules/Multiplayer/README.md#keep-sending-while-replies-are-outstanding)
keeps the one-minute loss and jitter schedule while replies are outstanding.
Windows and Ubuntu loopback each verified 3,373 replies with 1,261 acceptances,
2,112 rejections, 108 recoveries and final tick 3,601. Both peaked at one
outstanding reply on plain loopback.

For a separate local experiment a temporary sender-side queue forwarded each
real C++ reply to a second loopback socket after `30 + (17 * n) % 53` ms,
numbering arrivals from one. Both runs took 60.08 seconds, peaked at six
outstanding replies and reproduced the same totals. Windows observed 1,064
adjacent reversals of reply order and Ubuntu observed 1,069. Median times
including the delay were 57.093 ms and 56.453 ms respectively. The queue
was local instrumentation outside the standard command. All 15 fixture
tests passed on both systems. Separate computers remain untested.

## Selectable project features

Both [project starters](../Modules/Development/Project/README.md#include-gameplay-features)
accept repeated `--feature` selections. The installer copies each archive
once and includes its public headers. A relocated headless kit using
Engine/WorldTime and Audio/Streaming decoded an imported AU sample in
memory and applied a daylight scoring bonus. Replay identified the first
changed score at tick 3 and passed with the updated recording.

Kits containing Audio/Device now include the custom sound backend header.
Generated builds link the native audio library automatically. After relocation
on Windows and Ubuntu, a silent backend verified 1,048,576 stereo frames
through each of the raw and mixer submission paths. This checks packaging
and sample delivery. Physical output latency and macOS remain unverified.

All 23 Windows project tests passed, including display-free checks of
the graphical starter. Ubuntu passed four focused tests for feature
selection, device integration, failure handling and headless relocation.
All 13 installer checks passed on both systems.

## Public audio backend documentation

The [catalogue](../Modules/Development/Documentation/README.md) includes
the explicit kit headers from the feature manifests. It lists 2,688 signatures
across 168 features and 216 distinct headers. A Windows Clang C++17 check
with MinGW headers matched all 17 public declarations in sound_device.hpp
to their catalogue signatures. This check covered the newly indexed header.
The eight catalogue tests passed on Windows and Ubuntu, including separate
lookups for the audio adapter, custom backend and platform factory.

## Graphical starter relocation

The native Windows and macOS CI step now builds the graphical starter's
archives and checks a relocated game with Engine/WorldTime. The test removes
extra compiler search paths, verifies a daylight calculation and runs the
4x4 sprite check without opening a window. The macOS graphical link command
explicitly includes the Objective-C runtime used by the GPGR window backend.

Five focused tests passed on Windows and Ubuntu. They covered graphical
relocation with WorldTime, standalone relocation with mesh and sprite imports,
failed rebuilds, invalid feature choices and the macOS link options for both
starters with and without Audio/Device. Checking command arguments locally
does not verify native macOS linking or execution. Hosted runs remain open.

## Relocated public examples

The [package check](../Test/Reference/test_engine_package.py) now runs in
the Windows, Ubuntu and macOS matrix. The [standalone instructions](../Examples/beacon_vault/README.md#public-package-check)
build all 14 targets. Each consumer builds after its kit moves. A temporary
rename denial on a Windows-mounted Ubuntu checkout prompted bounded retries.
A persistent denial still fails the check.

All 13 installer tests and four relocated consumers passed locally on
Ubuntu GCC 13.3 and Windows MinGW GCC 13.2. The consumers verified both
Vault routes, menu navigation, all 120 animation frames and the corrected
3-3 race. Windows Clang 19.1.7 targeting x86_64-w64-windows-gnu also passed
against the GCC archives. The default linker warned about duplicate RTTI
sections and malformed .drectve data. Repeating with `-fuse-ld=lld` passed
without these warnings. Native macOS results remain outstanding.

The [hosted Ubuntu job](https://github.com/LibftLegends/Libft/actions/runs/53344437048/job/165204276055)
on `bbb53d22` passed 29,415 of 29,415 full-suite tests and all four relocated
consumers. Its totals are separate from the local run and the sanitizer jobs.

## Native runtime checks

The [macOS job on 3b9c71a2](https://github.com/LibftLegends/Libft/actions/runs/53347444048/job/165213875631)
linked the tester successfully. It reported failures in HTTP concurrency,
the initial allocator state, stack trace formatting and directory watching.
The last test recorded before a segmentation fault initialized a texture
without a current context. Canvas and texture initialization now check for
a current CGL context before calling OpenGL on macOS. The allocator test
still requires zero live blocks and now reports its initial counts on failure.

A focused Ubuntu executable built from five test files and updated GPGR
sources passed 80 of 80 checks on a private Linux filesystem. The HTTP
concurrency and sibling notification cases passed 20 further repetitions
each. The sibling notification failed on the Windows-mounted checkout.
These results leave the macOS rerun and initial allocator failure open.

All 17 multiplayer impairment tests passed on Windows and Ubuntu. A final
reply read at or after its five-second deadline now fails, even when the
socket became readable during the wait. Ubuntu loopback verified 3,373
pipelined replies and 2,527 outage replies in separate one-minute runs.
Both peers agreed on the counts and recovered to tick 3,601.

## Remaining acceptance work

- Monitor memory on longer runs and other driver versions. The current
  measurements identify a driver allocation path but cannot establish a
  permanent leak or a stable upper bound.
- Verify visible fullscreen transitions after the Windows tester change.
  Check physical input latency, audible quality and end-to-end output latency.
  Repeat sustained audio checks on other devices and platforms. [GPGR validation](gpu_canvas_validation.md) covers the new
  GPU canvas. Graphics/Shader supports CPU callbacks and GLSL sources for GPGR.
- Measure multiplayer across hosts under sustained loss and jitter.
  The race example runs in memory and Session supports up to 64 players.
- Verify kit relocation on macOS and any additional supported toolchains. Review public API coverage when adding or changing declarations.
- Run hosted platform jobs, including supported macOS checks.
- Run the [independent gameplay exercise](engine_release_exercise.md) for the
  [release checks](code_first_game_engine_architecture.md#release-checks).
