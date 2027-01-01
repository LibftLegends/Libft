# FullLibft

FullLibft collects the project's reusable C and C++ helper modules under a single build.
Each module below has a short purpose statement to clarify its role in the tree.

## Find an engine feature

Start with the [Engine guide](Modules/Engine/README.md) for the application loop
and the [feature index](Modules/README.md) for related modules. Search a
name or header to find build commands, contracts and examples.

```sh
python3 -B tools/build_signature_catalog.py --engine Engine/Entity
python3 -B tools/build_signature_catalog.py --engine Texture --json
make Engine/Entity
make test-Engine-Entity
```

Build the [standalone visual tester](Test/Visual/README.md) with `make visual-tester`.
Launch it explicitly to check windowed and fullscreen presentation.

[Input](Modules/Input/README.md) translates device snapshots into Engine/Input actions.
[Multiplayer](Modules/Multiplayer/README.md) provides host session management,
replication, timing, prediction and matchmaking. The game supplies its transport.
[Development](Modules/Development/README.md) adds optional profiling, capture,
asset validation, inspection, replay, scenarios and documentation.

## Play Lanterns

[Build the 2D game](Examples/lanterns/README.md) to collect lanterns in
a Linux window or run a seeded headless game. Both use the same fixed-step
movement, scene changes and rendering.

## Play Beacon Vault

[Explore the 3D vault](Examples/beacon_vault/README.md), collect two
keys and unlock the gate. Save and resume from the pause menu.

## Profile a crowd

The [interactive crowd](Examples/sprite_crowd/README.md) runs 10,000 actors
with independent stats. Click an actor to inspect it. See the [CPU and
window timings](Docs/code_first_game_engine_crowd.md).

## Development

[Development/Replay](Modules/Development/Replay/README.md) records fixed ticks
and reports the first field that differs after a restart.

[Development/Scenario](Modules/Development/Scenario/README.md) runs scripted
inputs and checks game properties. Try the [wall collision CLI](Examples/development_scenario/main.cpp).

[Development/Inspector](Modules/Development/Inspector/README.md) reads
committed game state in development builds. Try the [score example](Examples/development_inspector/main.cpp)
with `make Development/Inspector` and run `make test-Development-Inspector`.

## UI

[UI/Layout](Modules/UI/Layout/README.md) positions controls and maps window
clicks to their visible bounds. Try the [menu](Examples/ui_layout/main.cpp)
with `make UI/Layout UI/Font` and run `make test-UI-Layout`.

[UI/Font](Modules/UI/Font/README.md) measures UTF-8 text and draws bitmap
labels. Build the [centered label](Examples/ui_font/main.cpp) with
`make UI/Font` and run `make test-UI-Font`.

[UI controls](Modules/UI/README.md) cover buttons, checkboxes, sliders,
UTF-8 editing, focus, styling and alternate bindings. Build all four
control features together with `make UI/Accessibility`.

## Physics

[Physics](Modules/Physics/README.md) sweeps a moving box against static
geometry and resolves sliding along walls, floors and ceilings. Build with
`make -j1 Physics/Character` and check with `make -j1 test-Physics`.

[Raycast](Modules/Physics/Raycast/README.md) selects objects and tests
visibility. [RigidBody](Modules/Physics/RigidBody/README.md) integrates
forces, gravity and impulses with swept collision response.

[World](Modules/Physics/World/README.md) coordinates moving bodies and
[constraints](Modules/Physics/Constraint/README.md). [SpatialPartition](Modules/Physics/SpatialPartition/README.md)
supports proximity searches and [Trigger](Modules/Physics/Trigger/README.md)
emits zone transitions. Build both dependency chains with
`make Physics/World Physics/Trigger`.

## Graphics

[Graphics/RenderTarget](Modules/Graphics/RenderTarget/README.md) scales and transforms offscreen images on CPU or GPU.
[Development/Project](Modules/Development/Project/README.md) builds a standalone game kit and imports sprites.

[Graphics/Camera](Modules/Graphics/Camera/README.md) projects world points
and generates picking rays in perspective and orthographic views.
[Graphics/Render3D](Modules/Graphics/Render3D/README.md) draws depth-tested
triangles alongside sprites and UI. Build with `make -j1 Graphics/Render3D`
and run `make -j1 test-Graphics-Render3D`. Try the
[interactive cube](Modules/Graphics/Render3D/README.md#interactive-window).

[Graphics/Render2D](Modules/Graphics/Render2D/README.md) draws scaled,
clipped sprites with alpha blending. Try the [icon example](Examples/graphics_render2d/main.cpp)
with `make Graphics/Render2D` and run `make test-Graphics-Render2D`.

The [headless audio scene](Examples/audio_scene/README.md) combines streaming,
spatial effects, fades and device output in a testable game loop.

[Audio/Music](Modules/Audio/Music/README.md) plays long tracks in blocks.
See the [intro, loop and outro example](Examples/audio_music/main.cpp).
[Audio/WavStream](Modules/Audio/WavStream/README.md) supplies a seekable WAV reader.

[Audio/Effects](Modules/Audio/Effects/README.md) adds stereo echoes to a
mixed buffer. Try the [delay example](Examples/audio_effects/main.cpp).

[Audio/Spatial](Modules/Audio/Spatial/README.md) positions effects with distance
attenuation and listener-relative stereo balance.

[Audio/Sound](Modules/Audio/Sound/README.md) loads mono or stereo WAV effects.
[Convert sample rates](Examples/audio_resample/main.cpp) when loading a clip.
The [example](Examples/audio_sound/main.cpp) shows how playback survives asset destruction.

[Audio/Device](Modules/Audio/Device/README.md) streams queued stereo frames to
the sound backend. Try the [silent playback example](Examples/audio_device/main.cpp).

[Audio/Mixer](Modules/Audio/Mixer/README.md) mixes overlapping stereo effects
with per-voice looping, volume and pause. Build it with `make Audio/Mixer`.

[Graphics/Animation](Modules/Graphics/Animation/README.md) plays fixed-tick
sprite clips. The [fox example](Examples/graphics_animation/main.cpp) renders
a run, jump and landing without opening a window.

[Graphics/Renderer](Modules/Graphics/Renderer/README.md) draws software frames
with matching pointer coordinates and optional presentation. Try the
[menu](Examples/graphics_renderer/main.cpp). Build with `make Graphics/Renderer`
and check with `make test-Graphics-Renderer`.

## Engine

[Engine/Prefab](Modules/Engine/Prefab/README.md) spawns entities from
versioned defaults and field overrides. See the [patrol example](Examples/engine_prefab/main.cpp).

[Engine/Event](Modules/Engine/Event/README.md) sends queued gameplay events
to subscribers. The [door example](Examples/engine_event/main.cpp) connects
two systems to the same pickup. Run `make test-Engine-Event`.

- [Engine/WorldTime](Modules/Engine/WorldTime/README.md) — Advance a caller-owned ft_world_clock with world_advance.
- [Engine/Origin](Modules/Engine/Origin/README.md) — Store absolute positions in ft_world_point in integer subunits.
- [Engine/WorldPartition](Modules/Engine/WorldPartition/README.md) — ft_partition defines cell size, load radius, lookahead ticks and maximum lead.
- [Engine/Persistence](Modules/Engine/Persistence/README.md) — Give ft_world_journal a caller-owned ft_world_edit array and count zero.
- [Engine/Scheduler](Modules/Engine/Scheduler/README.md) — Give ft_task_queue zero-initialized ft_scheduled_task slots.
- [Engine/EntityStreaming](Modules/Engine/EntityStreaming/README.md) — Give ft_actor_set a fixed roster of ft_world_actor records with unique nonzero IDs and game callbacks.
- [Engine/World](Modules/Engine/World/README.md) — ft_world_runtime borrows one region pool, journal, actor set, task queue and clock.

- [AI/Memory](Modules/AI/Memory/README.md) — Give each observer a zeroed ft_ai_memory array through ft_ai_memories.
- [AI/Relationships](Modules/AI/Relationships/README.md) — Give each observer a zeroed ft_ai_bond array.
- [AI/Needs](Modules/AI/Needs/README.md) — ft_ai_needs describes hunger, fatigue, danger and exposure from zero to 1000.
- [AI/Schedule](Modules/AI/Schedule/README.md) — ai_routine_at selects the highest priority active ft_ai_routine for a recurring period.
- [AI/Utility](Modules/AI/Utility/README.md) — ai_prioritize scores each available ft_ai_option by adding base to the weighted sum of four needs.
- [AI/Group](Modules/AI/Group/README.md) — ai_formation selects the highest leadership among available ft_ai_member records.
- [AI/Navigation2D](Modules/AI/Navigation2D/README.md) — ai_platform_route searches directed ft_platform_link edges by travel ticks.
- [AI/WorldSimulation](Modules/AI/WorldSimulation/README.md) — ai_population_step applies signed growth to each distant ft_population over a coarse interval.
- [AI/Communication](Modules/AI/Communication/README.md) — ai_broadcast shares a sighting with ft_ai_listener records within a circular range.

- [Game/Interaction](Modules/Game/Interaction/README.md) — game_interaction filters ft_interaction offers by inclusive reach, required context bits and forbidden bits.
- [Game/Consequences](Modules/Game/Consequences/README.md) — game_apply_choice evaluates ft_consequence rules matching an action in table order.
- [Game/Faction](Modules/Game/Faction/README.md) — Use one ft_faction_link per directed pair.
- [Game/WorldEvent](Modules/Game/WorldEvent/README.md) — Poll game_trigger with world flags and time.
- [Game/Spawn](Modules/Game/Spawn/README.md) — ft_spawn_site limits concurrent residents.
- [Game/Survival](Modules/Game/Survival/README.md) — game_survive updates ft_survivor needs using AI/Needs.
- [Game/Ability](Modules/Game/Ability/README.md) — game_unlock spends points only once after checking required and forbidden story flags.
- [Game/Discovery](Modules/Game/Discovery/README.md) — ft_exploration uses a zeroed row-major bit map.
- [Game/SaveMigration](Modules/Game/SaveMigration/README.md) — game_migrate copies ft_save_buffer into disjoint scratch storage.

- [Engine/ResourceStreaming](Modules/Engine/ResourceStreaming/README.md) — Use one stationary ft_asset_request per in-flight asset.
- [Engine/LOD](Modules/Engine/LOD/README.md) — Pass a near-to-far array of ft_detail_band and a per-object level initially SIZE_MAX.

- [Graphics/Culling](Modules/Graphics/Culling/README.md) — cull_visible tests a sprite or chunk against a positive ft_render_rect viewport.
- [Graphics/Batching](Modules/Graphics/Batching/README.md) — batch_visible culls ft_batch_item bounds and merges consecutive visible instances sharing an atlas.
- [Graphics/Lighting2D](Modules/Graphics/Lighting2D/README.md) — light_sample accumulates movable ft_point_light sources over ambient darkness.
- [Graphics/Animation2D](Modules/Graphics/Animation2D/README.md) — blend_skeleton interpolates local ft_bone_pose translations and shortest-angle rotations, then composes parent transforms.
- [Graphics/Particle2D](Modules/Graphics/Particle2D/README.md) — emit_sparks copies an ft_spark prototype into an ft_emitter using deterministic signed velocity spread.
- [Graphics/DebugDraw](Modules/Graphics/DebugDraw/README.md) — Append colored ft_debug_line segments to an ft_debug_lines buffer with debug_path for routes or debug_bounds for collision and streaming boxes.

- [Physics/ContinuousCollision](Modules/Physics/ContinuousCollision/README.md) — sweep_tiles returns the earliest ft_sweep_hit for a moving box against solid rectangles and translating platforms.
- [Physics/PlatformNavigation](Modules/Physics/PlatformNavigation/README.md) — platform_connections builds candidate ft_platform_connection edges from top surfaces, ladder rectangles and ft_platform_limits in positive-down coordinates.
- [Physics/Rope](Modules/Physics/Rope/README.md) — rope_step advances a chain of ft_rope_node positions one fixed tick with Verlet integration.
- [Physics/Fluid](Modules/Physics/Fluid/README.md) — fluid_step computes submerged area against an ft_fluid rectangle, blends velocity toward the current by drag and applies upward lift per fixed tick.
- [Physics/Destruction](Modules/Physics/Destruction/README.md) — damage_terrain reduces durability of an ft_breakable.
- [Physics/Material](Modules/Physics/Material/README.md) — material_response takes normal and tangential contact velocities.

- [Engine/Environment](Modules/Engine/Environment/README.md) — climate_transition interpolates two ft_climate samples.

- [Graphics/Weather](Modules/Graphics/Weather/README.md) — weather_layer converts local climate into an ft_weather_layer for a rain or snow emitter and a fog overlay.

- [Audio/Occlusion](Modules/Audio/Occlusion/README.md) — audio_occlusion multiplies gain by transmission in thousandths for each ft_sound_wall segment crossed between source and listener.
- [Audio/Ambience](Modules/Audio/Ambience/README.md) — audio_ambience updates independent ft_ambient_layer gains in thousandths per tick according to environment flags.
- [Audio/AdaptiveMusic](Modules/Audio/AdaptiveMusic/README.md) — audio_transition retargets an ft_track_blend from its current mix toward 0 for the first track or 65536 for the second.
- [Audio/Streaming](Modules/Audio/Streaming/README.md) — Use audio_read_pcm as an ft_music_source reader over ft_raw_audio mono or stereo unsigned 8-bit, big-endian signed 16-bit or little-endian signed 24-bit samples.
- [Audio/Surface](Modules/Audio/Surface/README.md) — audio_surface chooses a sound ID for a material and event from ft_surface_cue records.

- [Development/HotReload](Modules/Development/HotReload/README.md) — Start ft_live_asset with a provider, nonzero ID, null payload and zero revision.
- [Development/WorldInspector](Modules/Development/WorldInspector/README.md) — Call inspect_world from the owner thread to snapshot counts in ft_world_report without touching in-flight payloads.
- [Development/PerformanceBudget](Modules/Development/PerformanceBudget/README.md) — check_budget compares ft_frame_cost measurements with inclusive limits.
- [Development/ScenarioBuilder](Modules/Development/ScenarioBuilder/README.md) — Start an ft_scenario_builder with empty action storage and a fixed duration.
- [Development/Headless](Modules/Development/Headless/README.md) — headless_advance turns held-action masks into fixed simulation ticks without a display or clock.
- [Development/Regression](Modules/Development/Regression/README.md) — compare_frame compares game digests and packed pixels.
- [Development/AssetValidation](Modules/Development/AssetValidation/README.md) — validate_asset_content validates IDs, paths and dependencies before opening assets.

[Engine/Streaming](Modules/Engine/Streaming/README.md) loads bounded windows of world data, predicts travel and schedules distant simulation. Build with `make Engine/Streaming` and test with `make test-Engine-Streaming`.

[Engine/Scene](Modules/Engine/Scene/README.md) commits scene changes at a game-defined
boundary. Try the [menu to level example](Examples/engine_scene/main.cpp)
with `make Engine/Scene` and run `make test-Engine-Scene`.

[Engine/Resource](Modules/Engine/Resource/README.md) caches assets by ID
and releases dependent assets first. Try the [menu atlas example](Examples/engine_resource/main.cpp)
with `make Engine/Resource` and run `make test-Engine-Resource`.

[Engine/Input](Modules/Engine/Input/README.md) maps events and polled controls
to fixed-tick actions. Try the [menu example](Examples/engine_input/main.cpp)
with `make Engine/Input` and run `make test-Engine-Input`.

[Engine/Entity](Modules/Engine/Entity/README.md) provides optional live handles,
stable IDs and deferred removals for game-owned objects in any dimension.
Try the [actor example](Examples/engine_entity/main.cpp) with `make Engine/Entity`.

[Engine/Transform](Modules/Engine/Transform/README.md) provides 2D and 3D local and
world transforms, stable IDs and cycle-safe parenting. See the
[lantern example](Examples/engine_transform/main.cpp). Build with
`make Engine/Transform` and run `make test-Engine-Transform`.

[Engine/Core](Modules/Engine/Core/README.md) provides the single-threaded
`ft_engine` runner. Initialize it with `ft_engine_callbacks` and a borrowed
game context. Call `step()` manually or use `run()` for the same sequence of
input, update and optional presentation. No window is required.
See the [public API](Modules/Engine/README.md) and
[headless example](Examples/engine_core/main.cpp).

Build with `make Engine/Core` and run `make test-Engine-Core`.

[Engine/Simulation](Modules/Engine/Simulation/README.md) adds fixed-rate
updates, pause and single stepping, input edges, checkpoints and replay
verification. Run `make Engine/Simulation` or `make test-Engine-Simulation`.
The [combined example](Examples/engine_simulation/main.cpp) shows how to
drive the simulation from Core and verify the resulting ticks.

## Gameplay features

[Game](Modules/Game/README.md), [CardGame](Modules/CardGame/README.md),
[Voxel](Modules/Voxel/README.md) and [AI](Modules/AI/README.md) are parent modules.
Each overview lists selectable features. For example, `make Game/Crafting`
builds `build/features/Game/Crafting.a` with Inventory and required foundation
code. Use `make test-Game-Crafting` to filter the full tester or `make test-Game`
to exercise the group. Existing flat includes and the combined archive remain available.

Feature archives contain Libft objects. When a consumer pulls in networking
with OpenSSL enabled, link the system libraries after the archive with
`-lssl -lcrypto`. Voxel consumers also define `GAME_USE_VOXEL_REGION_BACKEND`.

The [crafting example](Examples/crafting/main.cpp) uses the new headers.
On Linux, build and run it from the root with the following commands.

```sh
make Game/Crafting
g++ -std=c++17 -DLIBFT_INTERNAL_HEADERS Examples/crafting/main.cpp build/features/Game/Crafting.a -pthread -o build/crafting
./build/crafting
```

[Game/Save](Modules/Game/Save/save.hpp) declares `serialize_character`,
`serialize_inventory`, `serialize_equipment`, `serialize_quest` and their
corresponding `deserialize_*` functions.

## Standalone engine kits

Build a selected feature and copy its archive and public headers into a new
directory. For example, from the Libft root on Linux run

```sh
make Graphics/Animation
python3 -B tools/install_engine_kit.py build/fox-kit Graphics/Animation
```

Add the kit root to the compiler include path and include
`<Modules/Graphics/Animation/animation.hpp>`. Apply the `compile_flags`
from the manifest when compiling (Voxel requires
`-DGAME_USE_VOXEL_REGION_BACKEND=1`). Link the archives listed in
`kit.json` in order, followed by platform libraries. All paths in the manifest
are relative to the kit root. The kit can move as a unit. The installer refuses
existing destinations.

Use a GCC-compatible C++17 compiler (`CXX`) matching the target build. The
installer uses its dependency output to follow active includes. Rebuild and
reinstall for a different platform or ABI. The kit does not bundle system
libraries, example sources or assets. See the [Beacon Vault instructions](Examples/beacon_vault/README.md#public-package-check)
for multiple features and additional foundation libraries.

## Source families

Browse the [family index](Modules/README.md) or start with the
[architecture and migration plan](Docs/code_first_game_engine_architecture.md).
The module ID is stable across source moves. From this directory, `make Formats`
builds all format archives and `make Formats/BMP` or `make BMP` selects the BMP
archive alone. Consumers can continue to use `Modules/BMP/bmp.hpp`. New code
can include `Modules/Formats/BMP/bmp.hpp`. The archive remains `Modules/BMP/bmp.a`.

## Campus builds

Run `make -j1 campus` for normal and analytics builds, `make -j1 campus-analytics`
for analytics alone, or `make -j1 campus-tests` to build the tests.
Use `make -j1 campus-plan` to preview the normal build.

Each checkout gets its own `~/goinfre/voxel-build-*` directory for objects,
dependencies, intermediate archives and compiler scratch space. The target
stops if `~/goinfre` is unavailable. The combined archives are under `Libft/build/archives/` in that cache. The test executable stays in `Test/`.
Run `make -j1 campus-clean` in the same checkout to remove its campus cache.
Run `make -j1 clean-logs` to remove Libft diagnostics under `tmp/build_logs/`.

## GNU Make build and validation

The canonical build is one GNU Make dependency graph. It schedules individual
objects across modules, then creates module archives and `build/archives/Full_Libft.a`.
Module Makefiles remain compatibility wrappers; the repository root is the
canonical build entry point.
GNU Make 3.81 or newer is supported. GNU Make 4.0 and newer may optionally
use `--output-sync=target` for grouped parallel output; it is not required.

```sh
make -j2 all
make plan
make -j2 tests
FT_TEST_HIDE_SUCCESSFUL=1 make run-tests
make -j2 archive-integrity
make -j2 performance_benchmarks
make run_performance_benchmarks
```

Public build targets first run a read-only Make dry run and report the exact
number of stale compile targets selected by the dependency graph, grouped by
project and module. The actual build then prints concise compile, archive, and
link messages while keeping compiler diagnostics visible. After each successful
compile, the build prints a session-local `completed/total` counter for the
active module, and each successful archive advances the archive counter. Those
totals come from the same complete graph evaluation; the build never counts
objects in directories and never creates a repository-wide counter. A file
changed between planning and compilation can make the actual work differ from
the initial summary. The initial count is the number of compile targets Make
considered out of date at the start, not the number of source files or objects
present in a module. Archive and link work are reported separately from the
compile count. Public targets perform one read-only plan pass followed by one
actual graph build; the extra dry run is intentional and is especially useful
for avoiding repeated filesystem scans on Windows.

With GNU Make 4.0 or newer, `--output-sync=target` can be added to parallel
commands when grouped output is preferred.

Use `make debug` to build the debug archive. Use `make debug-tests` and
`make run-debug-tests` to build and execute the debug tester. The corresponding
sanitizer commands are `make run-asan-tests`, `make run-ubsan-tests`, and
`make run-asan-ubsan-tests`; each builds the requested instrumented tester
before executing it. Build artifacts are isolated under configuration-specific
directories in `build/libft/`, so different compiler flags cannot reuse
incompatible objects. The Makefile probes compiler and linker runtime support
before starting a sanitizer build and reports unsupported toolchains without
compiling the full graph. `make -n`, `make -pn`, and `make --trace` can be used to
inspect scheduling and prerequisites without changing source files. For
build-system diagnostics that intentionally bypass the summary wrapper, use
`make internal-all` or `make internal-tests`.

Release and debug archives are stored in `build/archives/`. Test diagnostics
are written to `tmp/build_logs/` under the test working directory, normally
`Test/tmp/build_logs/` when started with `make run-tests`.

## Modules

- `API/`: Provides the glue between networking protocols, serialization formats, and business logic so clients and servers expose cohesive endpoints.
  This module hides low-level socket management, request routing, and payload marshaling behind helpers tailored to FullLibft patterns.
  It documents typical data flows such as accepting a request, parsing headers, and delivering structured responses reliably.
  API/ exists so other modules can mount services without re-implementing the repeating plumbing and error handling that networking requires.

- `Application/`: Provides the first application-services layer for login and credential workflows on top of storage and encryption.
  It keeps username/password persistence and verification in one place so later services can add sessions, roles, resets, and audit hooks without redesigning the credential path.
  The module is intentionally small at first and uses the existing database and encryption primitives instead of inventing a parallel identity stack.
  Application/ exists as the home for higher-level service orchestration that is specific to FullLibft applications rather than the reusable engine layers.

- `Advanced/`: Collects allocation-returning convenience helpers such as string duplication, string mapping, text hashing, and higher-level UTF helpers.
  The module sits above `Basic/` and reuses the allocator and C++ object layers when results need ownership transfer.
  Advanced/ keeps richer text conversion utilities away from the lower-level primitive layer so callers can choose the API tier they need.
  It exists as the shared home for helpers that are convenient but not primitive enough to stay in `Basic/`.

- `CMA/`: Supplies a unified custom memory allocator layer that tracks statistics, enforces limits, and reports errors consistently across the tree.
Every module that allocates through this layer inherits the same mechanisms for throttling and alignment rules.
  CMA/ centralizes backend selection so switching between allocators or enabling debug instrumentation happens in one place.
  The goal is to shield the rest of the codebase from platform allocator quirks while still exposing enough hooks for tuning.

- `CPP_class/`: Wraps core C primitives in C++ classes, offering safer lifetime and ownership helpers without hiding the underlying semantics.
  It mixes in convenience helpers, move-aware containers, and RAII wrappers that keep the codebase modern yet lightweight.
  Each wrapper carefully translates the FullLibft naming/convention style into C++ idioms so consumers stay consistent.
  This module exists to let higher-level C++ projects build on the library without re-implementing their own bridging layers.

- `CLI/`: Provides a small command-line parser for tools, demos, and service entry points.
  It handles long and short options, boolean flags, typed option values, defaults, environment fallbacks, recursive subcommands, positional arguments, config merging, completion generation, and richer help output.
  Typed getters expose parsed bool, string, int64, uint64, and double values through `FT_ERR_*` return codes.
  CLI/ also formats help text so command-line surfaces can stay consistent without duplicating usage strings.

- `Compatebility/`: Keeps OS-specific code isolated so the library can stay portable across Linux, macOS, and Windows with minimal ifdefs.
  It provides consistent fallbacks and shims for filesystem details, locking primitives, and other APIs that vary between platforms.
  Platform-dependent path behavior such as native separators and canonical path resolution is kept here so higher layers stay portable.
  Rather than scattering platform checks in every module, Compatebility/ encapsulates the behavior and exposes clean, stable helpers.
  The net result is that higher layers can call uniform helpers and trust the module to handle quirks like different error codes or required structs.

- `Compression/`: Houses compression and decompression helpers for working with compact binary formats and reducing I/O costs.
  The code provides adapters for multiple algorithms while maintaining the FullLibft error and buffer patterns.
  Modules that ship data, store logs, or build snapshots rely on Compression/ to encapsulate detail about algorithm choice, streaming, and chunking.
  It exists to keep the rest of the project focused on data semantics instead of the mechanics of compressing or expanding byte streams.

- `CSV/`: Provides a lightweight CSV document wrapper plus field escaping and row parsing helpers for tabular text data.
  It handles quoted fields, custom delimiters, header metadata, and serialization back to strings, files, or document backends.
  CSV/ sits between raw text utilities and the heavier structured formats already present in the tree.
  The module is useful for imports, exports, spreadsheets, logs, and other simple table-shaped data.

- `Crypto/`: Provides Libft-owned cryptographic primitives and session-key helpers in the deliberately lowercase-named `crypto` module.
  It contains SHA-256, HMAC-SHA-256, HKDF-SHA-256, ChaCha20, Poly1305, ChaCha20-Poly1305, X25519, secure randomness, and directional key derivation.
  Crypto/ is independent of Networking; transport code consumes it only through a narrow adapter, and the later Ed25519 implementation remains release-gated.

- `Config/`: Loads and interprets configuration files, environment overrides, and runtime knobs that control FullLibft behavior.
  It understands different formats, merges defaults with overrides, and exposes typed accessors for modules to read settings safely.
  The module tracks modification timestamps and validation rules so configuration errors surface early in startup paths.
  Config/ guarantees there is a single source of truth for runtime state rather than duplicating parsing logic throughout the tree.

- `CrossProcess/`: Provides helpers for shared memory, interlocking primitives, and cross-process signaling so parallel services can coordinate.
  It wraps mutexes, semaphores, and event notification patterns into reusable abstractions that align with the shared allocator and error stack requirements.
  The helpers are designed for reliability when multiple processes contend for the same resources, handling cleanup and lifetime gracefully.
  CrossProcess/ exists to reduce the burden on modules that need inter-process coordination, letting them focus on the data being shared.

- `DUMB/`: Contains legacy or experimental helpers that prove useful for reference but are not part of the main sanctioned APIs.
  These helpers may have looser contracts, and they are kept separate to avoid introducing accidental dependencies for mainline code.
  DUMB/ doubles as a sandbox for prototypes that may graduate into other modules once their shape stabilizes.
  The folder reminds maintainers where compatibility shims or older implementations live so migration paths stay visible.

- `Docs/`: Captures design notes, module overviews, and user-facing documentation, keeping the project story aligned with the implementation.
  It includes notes on behavior guarantees, module interactions, and architecture diagrams that help contributors understand why each component exists.
  Docs/ ensures that knowledge does not live only inside source comments but is accessible through markdown that mirrors the code layout.
  The current module-to-module dependency map lives in [Docs/module_dependency_graph.md](Docs/module_dependency_graph.md).
  The coarse layer map lives in [Docs/module_layering.md](Docs/module_layering.md).
  Candidate extension ideas for existing modules are now folded into the module READMEs and tests.
  Updating Docs/ keeps onboarding smoother and gives module authors a place to explain trade-offs or future directions.

- `Encryption/`: Supplies hashing, cryptographic primitives, and key handling utilities so security-sensitive modules share consistent implementations.
  The helpers cover symmetric/asymmetric hashes, HMAC, and key serialization logic tailored to the rest of the library's conventions.
  Modules that require authentication, signing, or secure communication build on Encryption/ so they avoid rolling their own cryptography.
  Its purpose is to provide vetted algorithms through FullLibft patterns rather than letting every module re-develop similar utilities.

- `Encoding/`: Provides low-dependency binary/text encoding helpers for transport and parser boundaries.
  It covers base64, base64url, hexadecimal, percent-encoding, and UTF-8 validation/codepoint iteration with `FT_ERR_*` reporting.
  Modules that need wire-safe text representations can use Encoding/ without depending on compression, encryption, or networking internals.
  Keeping these helpers central avoids duplicated ad hoc encoders across API signing, storage, file parsing, and protocol code.

- `URI/`: Parses, normalizes, and inspects URI and URL-style references for modules that exchange links or endpoint paths.
  It exposes component parsing, URI normalization, percent-encoding/decoding for URI components, and query value lookup helpers.
  URI/ uses explicit allocation ownership and `FT_ERR_*` reporting so callers can compose it with Networking, API, HTML, Config, and CLI code.
  Keeping URI handling separate avoids each protocol or parser module inventing slightly different escaping and query parsing rules.

- `Errno/`: Implements the shared global error stack, mutex wrappers, and the conventions that every class or module follows for reporting failure.
  It exposes helpers for pushing entries, querying depths, and mirroring results between the global and local stacks so errors stay consistent.
  Errno/ also documents the locking contract and operation ID generation that every consumer recreates when reporting issues.
  The module exists to keep the rest of the codebase synchronized on error identifiers and to simplify low-level error instrumentation.

- `File/`: Wraps filesystem interactions, path utilities, and attribute queries into safer helpers built on top of the standard C APIs.
  It understands common patterns such as reading/writing safely, walking directories, and handling special file types with predictable behavior.
  Low-level path helpers cover normalization, joining, basename/dirname, extension/stem extraction, root containment checks, filtered recursive copy/move, file hashing, and metadata diff helpers.
  File/ ensures that the rest of the project does not repeat error handling for file descriptors or manual retries.
  By centralizing filesystem quirks, the module keeps higher layers focused on the data being stored rather than the underlying syscall dance.

- `Filesystem/`: Provides higher-level filesystem path utilities on top of File/ and Compatebility/.
  It exposes normalized joins, canonical paths for existing filesystem entries, basename/dirname/extension/stem helpers, safe relative path checks, glob matching, and wildcard inspection.
  The module includes root-containment validation, safe joining for workflows that accept user-provided relative paths, and temporary-path/atomic-write helpers for portable staging flows.
  Filesystem/ gives callers a compact path-focused API while keeping platform-specific canonicalization inside Compatebility/.

- `Game/`: Contains game-specific data structures, simulation helpers, and server-side logic that model stateful interactions over shared primitives.
  It leverages core features like RNG, networking, and storage to deliver deterministic simulations and replay-friendly data formats.
  The module organizes rules, event queues, and validation routines so the flagship game projects have a stable foundation.
  Game/ exists to namespace game logic away from the engine utilities while still permitting reuse of general-purpose helpers.

- `GPGR/`: Provides the OpenGL-backed renderer demo path with a minimal window abstraction, shader wrapper, and platform-specific GL loader.
  It owns the cross-platform window creation flow while keeping platform quirks hidden behind one small API.
  GPGR/ exists as the rendering surface for the demo path without pulling the rest of the library into a heavier graphics stack.
  The module keeps backend-specific GL setup isolated from the code that consumes window and shader helpers.

- `Voxel/`: Generates biome-aware voxel terrain and greedy chunk meshes when the voxel region backend is enabled.
  It owns the seeded heightmap logic, biome selection, tree templates, and frustum-aware mesh generation for chunked voxel worlds.
  Voxel/ sits beside Game/ so domain code can build on the same voxel primitives without carrying the implementation details everywhere.
  The module exists as the shared terrain generator and meshing layer for voxel-based worlds.

- `Geometry/`: Offers vector math, shape handling, and transform helpers for building spatial reasoning layers on top of the library.
  It defines data structures for points, planes, and matrices along with functions for intersections, projections, and conversions.
  Geometry/ keeps the rest of the repository from recreating duplicated math when modeling positional data for games, networking, or storage.
  The goal is to provide battle-tested formulas and type-safe containers that can be reused across modules needing spatial math.

- `GetNextLine/`: Implements an incremental line reader that can consume arbitrary streams without buffering entire files into memory.
  The helpers manage internal buffers, handle partial reads, and expose a simple iterator-style interface for line-based workloads.
  This module is intended for tooling or services that parse line-delimited inputs without re-implementing the incremental logic each time.
  It exists to provide a drop-in replacement for repeated read/parse loops, ensuring consistent error handling in streaming scenarios.

- `HTML/`: Parses, models, and serializes HTML documents to support modules that operate on markup without reinvention.
  The module provides helpers for DOM traversal, attribute access, and safe serialization that respect the library error conventions.
  HTML/ also documents how to handle streaming inputs, sanitization, and tree modifications so other modules can focus on policy rather than parsing.
  It exists to keep markup processing centralized and consistent when multiple parts of the project generate or consume HTML.

- `JSon/`: Handles JSON parsing, validation, and serialization in a way that mirrors the rest of the library's style and error reporting.
  The helpers cover strict parsing, builder-style serialization, and helper macros that make structured data round-trippable.
  JSon/ lets callers define schemas and reuse typed accessors while leaving format details to the shared utilities.
  The module exists because the project routinely exchanges structured data and needs a single trusted implementation.

- `Basic/`: Provides the classic set of string, memory, character, numeric parsing, and low-level UTF-8 decode/encode helpers inspired by the original Libft curriculum.
  It includes normalized naming and the project `ft_nullptr` stand-in so every module can rely on the same baseline.
  Core helpers such as comparison, length, parsing, and primitive UTF code-point decoding live here and underpin the rest of the codebase.
  Basic/ exists to anchor the project with a collection of well-known helpers that maintainers already understand and trust.

- `Sink/`: Stores formatted log records in a small in-memory sink so low-level and high-level modules can capture messages without depending on the full logger stack.
  It keeps the record store simple and dependency-light so other modules can write into it without pulling in formatting or transport code.
  Sink/ exists to give the logging stack a clean destination layer that can be reused without dragging in the rest of the logging machinery.

- `Logger/`: Implements logging formatting, routing logic, and higher-level policy so runtime events can be emitted in a consistent, configurable manner.
  It supports multiple log levels, structured contexts, and the ability to forward output to files, sinks, or remote destinations.
  Logger/ now records formatted messages into Sink/ as part of its dispatch path so downstream code can inspect captured logs without coupling to the formatter.
  The module exists to centralize what would otherwise be a fragmented mess of printf and fprintf calls scattered across the tree.

- `Math/`: Supplies general math helpers, statistical routines, and linear algebra primitives used by computation-heavy modules.
  The helpers span basic arithmetic, vector operations, and numerical methods that are not specific to any single domain.
  Math/ keeps everyone from copy-pasting the same approximations, clamp functions, or distribution helpers while ensuring consistent naming.
  It exists to provide reliable implementations for performance-sensitive calculations without dragging in a heavyweight dependency.

- `Networking/`: Encapsulates sockets, HTTP helpers, and protocol utilities so modules that need to talk over the network can reuse the same foundations.
  This module understands connection lifetimes, framing, and serialization rules while integrating with the API and logging helpers.
  Networking/ hides port details, blocking modes, and error translation so callers can concentrate on request/response semantics.
  Its goal is to serve as the single source for transport code that other subsystems can tap without duplicating effort.

- `Observability/`: Provides metrics, tracing, and diagnostics utilities that give insights into runtime performance and behavior.
  The module follows the shared error conventions while exposing helpers that publish counters, histograms, and trace spans.
  Observability/ keeps samples and events in sync with the rest of the tree so instrumentation never feels like an afterthought.
  It exists to let service authors wire up telemetry without per-module experimentation, ensuring consistent visibility across deployments.

- `Analytics/`: Provides low-overhead runtime timing for frames and named scopes, including invocation counts, rolling samples, percentiles, and export callbacks.
  It is intended for game render and world-generation profiling, with collection controlled by the build and runtime session configuration.

- `CardGame/`: Provides a configuration-driven card-game state engine.
- `Scripting/`: Provides a deterministic, sandboxed custom scripting runtime
  with typed native callbacks. It is the replacement target for the legacy Lua
  integration and does not expose raw host pointers.
  Card definitions, board limits, turn limits, and effect function pointers are supplied by the game, so the library dispatches mechanics without hard-coding a particular ruleset.

- `PThread/`: Wraps the low-level threading and synchronization primitives such as mutexes, condition variables, rwlocks, and native thread helpers.
  Every helper normalizes platform differences and integrates with the error/runtime conventions so concurrent modules share consistent safety practices.
  PThread/ exists to hide the raw pthread or platform APIs while letting callers still express locking intent directly.
  It ensures concurrency tools follow the same naming and lock/unlock rules mandated throughout the project.
- `Threading/`: Builds the higher-level thread, cancellation, queue, barrier, latch, and scheduler helpers on top of `PThread/`.
  The module keeps orchestration separate from primitives so the dependency graph stays cleaner.
  Threading/ is where callable-based thread wrappers, thread pools, and task scheduling live.
  It exists to provide reusable concurrency workflows without pushing that complexity into the primitive layer.

- `Parser/`: Offers reusable parsing utilities, tokenizers, and grammar helpers that are consumed by format-specific modules.
  Parsers in this module expose consistent error reporting, lookahead strategies, and backtracking helpers for complex formats.
  Parser/ exists to avoid re-implementing lexing logic every time a new data format is introduced.
  By centralizing these pieces, the repository can share functionality between JSON, HTML, XML, and other format modules.

- `Printf/`: Builds consistent printf-style formatting helpers that respect buffer limits and thread-safety contracts.
  It exposes variadic helpers, format parsing routines, and destination-agnostic renderers used across other helpers.
  Printf/ exists to deliver deterministic formatting with the FullLibft error and allocator conventions.
  The module saves the rest of the codebase from juggling snprintf edge cases or recreated format parsers.

- `RNG/`: Holds random number generators, deterministic seeds, and distribution helpers that depend on the shared allocator and logging helpers.
  RNG/ provides multiple engines, entropy collection strategies, and helpers for shuffling or sampling data.
  It exists to keep simulations, games, and protocol flows synchronized with repeatable randomness without copy-pasting the same helper code.
  The module also exposes diagnostics to verify generator health when reproducing issues.

- `ReadLine/`: Implements readline-style interactive input helpers, command history, reverse incremental search, and suggestion helpers for terminal tooling.
  Its goal is to offer a predictable line-editing experience that integrates with the shared allocator, logging, and error stack rules.
  ReadLine/ handles character-by-character input, history persistence, Ctrl-R search, and ranked/fuzzy autocompletion so other modules can build REPLs.
  By centralizing the interface, the rest of the project avoids duplicating interactive input handling while still enjoying consistent behavior.

- `Regex/`: Provides pattern validation, full matches, substring search, replacement, and capture-span extraction for text workflows.
  It uses standard ECMAScript regex semantics so callers can validate input, rewrite text, and inspect match groups without introducing another parser.
  Regex/ sits between low-level string helpers and higher-level format parsers when wildcard matching is not expressive enough.
  The module exists to cover a common text-processing primitive that many other modules can build on.

- `SCMA/`: Manages shared and secure memory allocation for scenarios where control over lifetime, growth, and instrumentation matters most.
  It layers on top of CMA/ but adds access control, snapshotting, and thread-safety guarantees required for shared memory use cases.
  SCMA/ exists to supply clients with predictable allocation limits, metadata tracking, and diagnostics for shared segments.
  The module is vital for any feature that needs coordinated access to chunks of memory across isolation boundaries.

- `Storage/`: Focuses on persistence, storage abstraction, and data handling utilities so storage behaviors are consistent across formats.
  Helpers manage serialization, checkpointing, and streaming data between memory and disk while respecting the error conventions.
  Storage/ exists to keep all persistence logic centralized so backups, caches, and durable objects share the same behavior.
  The module exposes hooks for custom backends, metadata tracking, and format-agnostic readers/writers.

- `System_utils/`: Contains OS wrappers, environment helpers, and runtime utilities such as process management and environment access.
  It unifies platform-specific behavior for fetching configurations, spawning subprocesses, or reading system properties.
  System_utils/ exists so modules do not duplicate logic for common tasks that depend on the current execution environment.
  The helpers keep the codebase in sync with lifecycle expectations without leaking platform conditionals everywhere.

- `Template/`: Hosts generic template-based utilities, containers, and type helpers shared across the C++ surface.
  It includes helpers for tuple-like behavior, type traits, and compile-time algorithms that respect the project's naming conventions.
  Template/ exists to provide reusable metaprogramming building blocks without coupling to other components.
  These templates help C++ modules remain expressive while still conforming to FullLibft error/logging contracts.

- `Test/`: Collects the test suite sources, runners, and helpers that validate module behavior before release.
  It provides harnesses for regression tests, fixture management, and command-line runners that mirror production expectations.
  Test/ exists to ensure every release candidate is exercised consistently with the rest of the project's configuration.
  The module also documents how to add new tests and interpret failure outputs so contributors can expand coverage confidently.

- `Time/`: Includes time and date helpers for scheduling, formatting, measuring durations, and performing relative calendar arithmetic consistently.
  It wraps platform differences, exposes monotonic clocks, and now includes fixed-span and calendar-aware add/floor/ceiling helpers for month, quarter, and year boundaries alongside timestamp formatting.
  Time/ exists to keep time-aware logic synchronized across modules that need consistent scheduling, logging semantics, and calendar-safe adjustments.
  The helpers prevent modules from duplicating conversions, misusing stopwatch-style timers, or reinventing month, quarter, and year rollover rules.

- `XML/`: Provides XML parsing, document modeling, and serialization helpers focused on structured markup handling.
  This module outlines canonical parsing paths, namespace handling, and validation helpers for consistent tree manipulation.
  XML/ exists to keep the tricky aspects of XML (like entities and encodings) centralized for the rest of the project.
  Its helpers let other modules treat XML as a well-behaved data format without re-implementing the parser.

- `YAML/`: Handles YAML parsing, serialization, and validation to support human-readable configuration exchanges.
  The module exposes a schema-aware parser, emit helpers, and conversions that keep indentation and tags predictable.
  YAML/ exists to give modules a reliable way to consume or emit YAML while staying within the FullLibft style.
  It is especially useful for configuration, scripting, or metadata where YAML's readability is preferred.

- `tools/`: Houses developer scripts, build helpers, and documentation utilities that make building and testing easier.
  These scripts wrap repetitive commands, expose shortcuts for the toolchain, and keep the repository developer-friendly.
  tools/ exists to reduce friction when working on the project by giving quick access to linting, formatting, and release automation.
  Keeping these utilities isolated means contributors can evolve the workflows without touching the core library.

[2D platformer features](Docs/platformer_library.md) cover rendering, movement, combat, rooms and asset import.
