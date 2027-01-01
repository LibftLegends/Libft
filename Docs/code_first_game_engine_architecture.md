# A code-first game engine for Libft

See the [implementation tracker](engine_implementation_progress.md) for the
current feature list and verification results. Start with
[Lanterns](../Examples/lanterns/README.md) for a working 2D game,
[Beacon Vault](../Examples/beacon_vault/README.md) for 3D or the
[collision scenario](../Modules/Development/Scenario/README.md) for a
reproducible failure. Sections 2–4 describe the target architecture.
[Section 9](#9-migration-and-acceptance) separates implemented features
from outstanding acceptance work.

**Decision.** Keep Libft useful as a standalone C++ library. Build a game
runtime from independently selectable parts and expose the same public APIs to
people and coding agents. A developer can write a game with a text editor, a
compiler, Make and a debugger. An agent can build, inspect, reproduce and test
that same game without controlling a graphical editor.

**Foundation migration.** The [source family index](../Modules/README.md)
records the implemented layout. The [Make map](../mk/module_families.mk)
places 48 reusable modules in 13 families and DUMB and GPGR in Backends.
See the [implementation tracker](engine_implementation_progress.md) for
pending feature work and focused verification. Run `python3 -B tools/module_families.py` to audit the
current checkout. Keep compatibility paths through migration.

[Engine map](#3-target-module-map) · [Writing a game](#5-writing-a-game-by-hand) ·
[Build and tests](#6-build-and-test-selection) · [Development workflow](#7-development-workflow) ·
[Migration](#9-migration-and-acceptance)

## 1. Design constraints

- Ordinary C++ is the primary authoring interface. Every public engine feature
  must be callable from C++. Keep startup, update order, resource ownership and
  shutdown visible in code. A breakpoint in a gameplay function should lead
  directly back to the code that scheduled it.
- A game can use a plain player class, an inventory and a window independently.
  Entity registries, component systems, scripting, reflection, code generation,
  editors and AI integrations are optional. Avoid mandatory base classes,
  global service lookup and macros that silently register behaviour.
- Use the existing [AGENTS.md](../AGENTS.md) as the authority for code,
  lifecycle, errors, concurrency and testing. This proposal does not change it.
  Keep examples and generated skeletons subject to the same rules as hand-written code.
- Preserve existing callers during migration. Keep the Minecraft integration,
  older tests, public includes and standalone module builds working throughout.
- Treat a small working example, documented failure behaviour and a repeatable
  test as part of delivering each public feature.

## 2. Boundaries and dependency direction

| Layer | Owns | Can be used independently |
| --- | --- | --- |
| Libft foundations | Memory, types, containers, maths, time, files, threading, platform services and data formats | Existing programs can keep linking just their chosen libraries |
| Game runtime | Engine coordination, simulation, presentation and optional domain modules | A game can own the loop or use the supplied runner |
| Development tools | Project creation, inspection, validation, profiling, capture, packaging and agent adapters | Shipping games can omit these tools |

A parent module groups related capabilities. A **submodule** here means a source
directory and selectable build unit within Libft. It has no separate Git history.
Minecraft continues to pin Libft as a Git submodule.

The following edges connect selectable features in the
[Make manifests](../mk/modules). Arrows point from the consumer to its
direct dependencies. Foundation libraries and game callbacks are omitted.

```text
Engine/Input, Engine/Scene -> Engine/Simulation
Engine/Prefab -> Engine/Entity + Engine/Resource
Game/Crafting -> Game/Inventory
AI/Navigation -> Physics/Collision
Physics/Character -> Physics/Collision
Physics/Raycast -> Physics/Collision
Physics/RigidBody -> Physics/Collision
Physics/World -> Physics/Constraint -> Physics/RigidBody
Physics/Trigger -> Physics/SpatialPartition -> Physics/Collision
UI/Accessibility -> UI/Menu + UI/Theme
UI/Menu -> UI/Widget -> UI/Layout
UI/Theme -> UI/Widget + UI/Font
UI/Layout -> Graphics/Renderer
UI/Font -> Graphics/Render2D -> Graphics/Renderer
Graphics/Animation -> Graphics/Render2D
Audio/Device -> Audio/Mixer, Backends/DUMB
Audio/Sound -> Audio/Mixer, Backends/DUMB
Audio/Spatial -> Audio/Mixer
Audio/Effects -> Audio/Mixer
Audio/Music -> Audio/Mixer
Audio/WavStream -> Audio/Music, Backends/DUMB
Graphics/Render3D -> Graphics/Camera -> Graphics/Renderer + Engine/Transform
Development/Scenario -> Development/Inspector + Engine/Simulation
Development/Inspector -> Engine/Simulation
Development/Replay -> Engine/Simulation
```

Engine/Core can run on its own. A game supplies callbacks to coordinate
Simulation, gameplay and rendering. The collision example links Character
itself. Adding Physics to Scenario would force unrelated scenarios to pay
for a dependency their games may never use.

The executable chooses services and connects them. The generic runner knows
how to advance a tick and call registered functions. It has no hard dependency
on a renderer, a specific game genre, a network connection or development tools.
A layout calculation can run without a GPU. A crafting recipe can run without
a scene. A platform adapter translates native events into portable data.

Keep new edges acyclic. Use small value types, explicit callbacks or an adapter
owned by the consumer when two features need to cooperate. For example, a game
can grant inventory items after a card effect through an integration callback.
Inventory never needs to know what a card is. Preserve the existing
[card, scripting and inventory contracts](card_game_scripting_inventory_crafting_integration_design.md).

Check the [current dependency graph](module_dependency_graph.md),
[layering notes](module_layering.md) and [existing cycle analysis](module_dependency_cycle_resolution.md)
before moving code. Track pre-existing cycles separately. A migration must not
introduce a new cycle or grow an existing one.

## 3. Target module map

Use at most two module levels by default, such as `Game/Inventory`. Keep small
modules flat. Split a capability when it has a clear responsibility, useful
independent consumers and a testable boundary. The table is a destination,
not a request to create empty directories.

| Parent under `Modules/` | Proposed submodules | Responsibility |
| --- | --- | --- |
| Engine | Core, Scene, Entity, Transform, Input, Event, Resource, Prefab, Simulation, Streaming, WorldTime, Origin, WorldPartition, Persistence, Scheduler, EntityStreaming, World, ResourceStreaming, LOD, Environment | Startup, scene transitions, identity, hierarchies, dispatch, assets, templates and ticking |
| Graphics | Renderer, Render2D, Render3D, Camera, Shader, Texture, Material, Mesh, Lighting, Shadow, Particle, Animation, PostProcessing, RenderTarget, Camera2D, Parallax, Tilemap, Sprite, AnimationController, Culling, Batching, Lighting2D, Animation2D, Particle2D, DebugDraw, Weather | Drawing, views, geometry, animation and effects across supported backends |
| UI | Layout, Widget, Font, Theme, Menu, Accessibility | Responsive sizing, controls, text measurement, styling, focus and navigation |
| Audio | Device, Mixer, Sound, Music, WavStream, Spatial, Effects, Occlusion, Ambience, AdaptiveMusic, Streaming, Surface | Playback, streaming, mixing, positioning and processing |
| Input | Keyboard, Mouse, Controller, Touch | Translate host snapshots into Engine/Input actions. The host owns polling, focus and device lifetimes. |
| Physics | Collision, RigidBody, Character, Constraint, Raycast, SpatialPartition, World, Trigger, TileCollision, Platformer, ContinuousCollision, PlatformNavigation, Rope, Fluid, Destruction, Material | Broad phase, collision queries, movement and resolution |
| Game | Character, Inventory, Equipment, Crafting, Economy, Combat, Skill, Effect, Quest, Dialogue, Achievement, Progression, World, Save, Combat2D, Projectile, Feedback, Level, Checkpoint, Interaction, Consequences, Faction, WorldEvent, Spawn, Survival, Ability, Discovery, SaveMigration | Reusable game rules, including optional RPG systems |
| AI | BehaviourTree, StateMachine, Pathfinding, Navigation, Perception, Decision, Steering, Memory, Relationships, Needs, Schedule, Utility, Group, Navigation2D, WorldSimulation, Communication | In-game actors and movement |
| CardGame | Card, Deck, Board, Effect, Trigger, Turn, Replay | Card definitions, zones, choices, resolution, resource limits and match history |
| Voxel | Block, Chunk, Generation, Lighting, Mesh, Storage, Streaming | Block registry, terrain, chunk lifecycle, mesh generation and persistence |
| Multiplayer | Session, Replication, Synchronisation, Prediction, Matchmaking | Game-specific state exchange, reconciliation and session management |
| Development | Inspector, Profiler, Scenario, Replay, Capture, Validation, Documentation, AssetPipeline, HotReload, WorldInspector, PerformanceBudget, ScenarioBuilder, Headless, Regression, AssetValidation | Optional diagnostics and verification for people and coding agents |

### Responsibilities that cross boundaries

See the [2D platformer guide](platformer_library.md) for assembly order,
asset formats, collision conventions and an example using the public headers.

- **Engine/Core** offers a convenient runner and a single-step API. A scene
  owns its local objects. Initialise a replacement scene before committing a
  transition. On failure retain the active scene and release partial resources.
- **Entity and Transform** support ordinary classes first. Use stable IDs for
  persisted references and generation-checked handles for live objects. Reject
  stale handles after destruction or reuse. A transform stores local position,
  rotation and scale. Reject cycles when changing a parent.
- **Resource and Prefab** distinguish asset IDs, live handles and instances.
  The resource manager owns cached assets. Document when borrows expire and
  release dependent objects before unloading their assets. A prefab supplies
  versioned defaults and explicit overrides. Hand-written construction remains valid.
- **Graphics and UI** share logical window size, framebuffer size, scale and
  viewport information. Recompute layout on resize, DPI or fullscreen changes.
  Use the same coordinate conversion for drawing and hit testing. Advertise
  backend capabilities and return a clear error for unsupported features.
- **Game/Save** owns the versioned game schema and migrations. Storage owns
  durable writes and recovery. Voxel and CardGame provide domain serializers.
  Failed loading must leave the active game usable.
- **Engine/Simulation** owns tick order and replay mechanics. Game, CardGame and
  Voxel supply their own state and rules. **Input/Simulation** supplies recorded
  actions. **Development/Replay** persists ordered ticks and compares named
  fields after a restart. **Development/Scenario** drives the public simulation API and checks
  expectations. A game can ship replay support without the test runner.
- **AI** is gameplay logic. Coding assistants use the same Development and CLI
  facilities as human developers. No model or remote service is required.

## 4. Evolve the existing library

Reuse the [module catalogue](module_catalog.md) and current implementations.
The first column names existing modules. The second describes proposed changes.

| Existing module | Direction |
| --- | --- |
| Game | Group inventory and items, equipment, recipe books, currencies, vendors, characters, buffs, skills, quests, dialogue, achievements and worlds by capability. Move reusable actor logic to AI and general replay mechanics to Engine only after extracting stable interfaces. |
| DUMB | Keep the lightweight software backend, controls and sound usable directly. Expose adapters for portable rendering, input and audio. |
| GPGR | [GPGR](../Modules/Backends/GPGR/README.md) owns OpenGL windows, shaders and the GPU sprite canvas. Verify texture and framebuffer lifetimes with the [hardware checks](gpu_canvas_validation.md). |
| Compatebility | Isolate native displays, controllers, GPU contexts, clocks and file watching. Keep the existing directory spelling. |
| Math | Reuse vectors, matrices and quaternions. Fill demonstrated gaps in projection, transformation and interpolation. |
| Geometry | Extend existing shapes and intersections with reusable bounds and ray queries. Physics owns simulation and response. |
| Time | Provide clock and pacing primitives for fixed steps, pause and time scaling. Keep game policy in Simulation. |
| RNG | Extend deterministic streams with versioned state capture and restoration. Give independent systems named streams. |
| Threading | Support explicit job dependencies, cancellation, frame barriers and deterministic result collection. |
| Scripting | Extend bounded expressions and typed callbacks through opt-in bindings. Preserve execution budgets and avoid exposing raw host pointers. |
| Observability | Reuse counters, histograms, traces and game metrics for frame budgets, entity counts and subsystem timing. |
| Debug | Attach symbolic crash context, assertions and reproduction information where available. |
| CLI | Build engine commands on existing parsing, help, completion and option handling. Keep command implementations in tools. |
| Config | Validate versioned project settings, display choices and input bindings. Document default and override order. |
| Storage | Provide version-aware persistence primitives, safe replacement and corruption recovery. |
| Command | Reuse undo and redo for reversible edits. Record gameplay inputs separately, including actions that cannot be undone. |

Preserve CardGame and Voxel as independently usable specialist modules.
Keep Application focused on application services such as authentication.
Retain existing foundational APIs for Basic, Advanced, CMA, SCMA, Template,
CPP_class, Buffer, Errno, Printf, File, Filesystem, GetNextLine, Compression,
Encoding, JSon, YAML, XML, CSV, Parser, Regex, Logger, Networking, Crypto,
Encryption, API, CrossProcess and other general utilities. No general rewrite
is needed for the engine.

### Foundation grouping on main

The initial 53 modules comprised 48 reusable libraries, two backends and
three independent domain roots. AI, Engine, Development, Graphics, Physics
and UI have since joined those roots. Use the family index for navigation
and the individual feature manifests for dependencies.

| Family | Existing modules | What belongs here |
| --- | --- | --- |
| Core | Basic, Errno, Advanced, CPP_class, Template | Shared primitives, errors, utility classes and general containers |
| Memory | CMA, SCMA, Buffer | Allocation, handles and byte storage |
| System | Compatebility, System_utils, Time | OS access, process utilities, clocks and timers |
| Concurrency | PThread, Threading, CrossProcess | Synchronisation, scheduling and communication between processes |
| Numerics | Math, Geometry, RNG | Calculations, shapes, intersections and random streams |
| IO | File, Filesystem, GetNextLine, Printf, ReadLine | Files, paths, streams and terminal input and output |
| Text | Parser, Regex, Encoding | Parsing primitives, pattern matching and encoding conversions |
| Formats | BMP, CSV, HTML, JSon, XML, YAML | Readers and writers for named formats, including image data |
| Data | Compression, Storage, Config | Compression, persistence and configuration management |
| Network | Networking, API, URI | Transports, HTTP clients and resource identifiers |
| Security | Crypto, Encryption | Existing cryptographic and encryption interfaces |
| Diagnostics | Debug, Logger, Sink, Observability, Analytics | Debugging, log destinations, metrics and analysis |
| Services | Application, CLI, Command, Scripting | Application workflows, command-line parsing, undo/redo and script execution |
| Backends | DUMB, GPGR | Existing presentation backends, kept usable outside the engine |
| Independent parents | Game, CardGame, Voxel, AI, Engine, Development, Graphics, Physics, UI | Use the second level for independently selectable features |

A family describes where to find code. It does not impose a dependency, a
link order or a single archive. For example, putting Basic and Advanced under
Core must never make Basic pull in allocators. BMP belongs in Formats because
it decodes pixels without requiring a window. A GPU texture uploader belongs
in Graphics. The two can be used together through an explicit adapter.

### Directory and build contracts

```text
Modules/
  Formats/
    README.md
    BMP/
      README.md
      bmp.hpp
    CSV/
      README.md
      csv.hpp
  Numerics/
    Math/
    Geometry/
    RNG/
  Game/
    Inventory/
    Crafting/
```

- Target paths are `Modules/<family>/<module>/` for grouped foundations and
  `Modules/<domain>/<feature>/` for gameplay. Avoid a further `Foundation/`
  wrapper. Keep the two-level limit. Families have an index and no runtime
  initialisation. Do not generate a header that includes the whole family.
- Keep existing module IDs, archive names and Make entry points. Resolve
  physical paths from an explicit map instead of assuming that the first
  directory under `Modules/` is the module ID. A new selector such as
  `Formats/BMP` resolves to the same build unit as `BMP`. Selecting a whole
  family is an explicit convenience target.
- Keep old public includes working through forwarding headers. Redirect
  internal includes to the canonical location. Apply AGENTS.md naming to
  nested implementations, for example `Formats/CSV/formats_csv.cpp`.
  Preserve the public `csv.hpp` header and existing symbols. Never compile
  both old and moved implementations. Exclude forwarding directories from
  module discovery and dependency counts.
- Make the build map the source for module discovery, documentation indexes,
  dependency reporting, test grouping and scaffolding. Keep each leaf's
  explicit source list. Report edges between actual modules, even inside a
  family. Check generated headers, include audits, archive checks and
  out-of-tree consumers for assumptions about the old paths.

### How to place a new feature

1. Find the smallest existing module that owns the behaviour. A new vector
   operation normally goes in Numerics/Math. Give it a focused source file and test.
2. Add a sibling when it has a distinct public contract, useful independent
   consumers and its own dependencies. A PNG decoder could join Formats/BMP
   as Formats/PNG. It should work in a command-line conversion tool.
3. Introduce a new family only when existing families cannot describe a
   coherent group of independently useful modules. Document the boundary,
   dependencies, build selection, examples and tests with the change.
4. Keep game policy out of reusable foundations. Numerics/RNG supplies streams,
   CardGame decides when to shuffle, and Engine/Simulation records replay state.

### Internal organisation within larger modules

Use the following as source, documentation and test groupings inside each
leaf. They do not create a third directory level or additional link targets.

| Parent | Possible groups |
| --- | --- |
| Math | Vector, Matrix, Quaternion, Statistics, Interpolation, Calculus |
| Geometry | Shape2D, Shape3D, Intersection, Distance, BoundingVolume |
| Networking | TCP, UDP, HTTP, WebSocket, DNS, Socket |
| Threading | Thread, Mutex, Atomic, Scheduler, ThreadPool |
| Template | Container, Iterator, Algorithm, Utility |
| CMA | Allocation, Tracking, Arena, Pool, Diagnostics |
| Time | Clock, Timer, Date, Formatting, Simulation |
| RNG | Stream, Distribution, Sampling, Deck, Loot |
| Scripting | Lexer, Parser, Runtime, Binding, Validation |
| Observability | Metrics, Tracing, Profiling, Reporting |
| Analytics | Collection, Aggregation, Reporting, Export |

## 5. Writing a game by hand

A minimal project can start with one C++ entry point and a Makefile. A larger
project could use this layout. Text assets and project settings are
version-controlled. Generated builds and captures live outside the source tree.

```text
MyGame/
  Makefile
  game.yaml
  AGENTS.md
  Source/
    main.cpp
    player.cpp
    combat.cpp
    world.cpp
  Scenes/
  Prefabs/
  Assets/
  Scripts/
  Tests/
  Scenarios/
```

For an existing game, start with the [Lanterns entry point](../Examples/lanterns/main.cpp).
The following helper uses its actual [public declarations](../Examples/lanterns/game.hpp).
The caller has already checked renderer initialisation and `lantern_start`.
The pilot or a device adapter supplies a held-action mask. The helper
propagates the first failure without repeating lifecycle checks.

```cpp
#include "Examples/lanterns/game.hpp"

int32_t play_one_tick(ft_input &input, ft_simulation &simulation,
    ft_scene_manager &scenes, uint64_t held) noexcept
{
    int32_t status = lantern_sample(input, held);

    if (status == FT_ERR_SUCCESS)
        status = input.submit(simulation);
    if (status == FT_ERR_SUCCESS)
        status = simulation.step();
    if (status == FT_ERR_SUCCESS)
        status = scenes.present();
    return (status);
}
```

A short click can start and finish between samples. Forward the ordered
press and release through `feed` as [lantern_click](../Examples/lanterns/game.cpp)
does. On a render failure the simulation has already committed. Retry
presentation of the committed state without applying the action again.
A simulation callback failure has different recovery rules. Restore the
game and clock together before resuming after a partial update.

### Ownership and the loop

1. The entry point creates the selected services and calls `initialize(...)`
   on each owner. Check each result before handing an object to another function.
   An owner initialises its own members explicitly. A borrowed argument remains
   the caller's responsibility.
2. Connect actions, scenes and callbacks in source code. Either run the supplied
   loop or drive the same operations manually. Expose the order in both modes.
3. Poll input, map device events to actions and assign them to ticks. Consume
   edge-triggered actions once even when several ticks run in a frame.
4. Advance fixed simulation steps. Apply actions, update gameplay, resolve
   physics if enabled, dispatch queued events and commit deferred changes in
   documented order. Break ties with stable IDs. Queue structural changes made
   during iteration for a defined boundary.
5. Present a read-only view of committed state when a renderer is active.
   Wall-clock pacing and visual interpolation must never advance game rules.
6. Stop jobs and callbacks before their targets are destroyed. Release owned
   resources in reverse dependency order. On failure unwind completed steps,
   preserve the first failure and report cleanup failures separately.

### C++ contracts

- Keep constructors non-fallible. Use explicit `initialize()`, `destroy()`
  and `move(...)` under the lifecycle contract. Do not return lifecycle objects
  by value. Prefer simple value types for plain data where permitted.
- A receiving function assumes its class arguments are ready. Call the relevant
  method directly. For example, delegate assignment to `assign()`. The class
  enforces misuse with the prescribed abort. Avoid duplicate state checks and
  implicit initialisation. Recoverable errors such as a missing asset use the
  normal error contract.
- Prefer direct `int32_t` statuses for fallible operations. Follow the instance
  error and thread-safety rules in AGENTS.md. Document thread affinity,
  synchronisation, callback lifetime and which state changes on failure.
- Use explicit names, fixed-width types, `ft_bool`, `ft_nullptr`, four-space
  indentation and the existing return style. Avoid `for`, ternaries and
  `switch`. Prefer composition and ordinary functions over deep inheritance.
- Keep production platform-specific code in Compatebility helpers. Test-only
  visibility and hooks must stay out of production builds.

## 6. Build and test selection

### Source layout and naming

Use [Inventory](../Modules/Game/Inventory/README.md) as a small example.
Its public headers are `inventory.hpp` and `item.hpp`. The implementations
live in `game_inventory.cpp` and `game_inventory_item.cpp`. A feature can
split operations into more files as it grows. Each source belongs to one
feature in the parent manifest.

Use class names for public class headers, prefix internal headers and keep
umbrella headers optional. Keep public includes narrow. Preserve legacy paths
with forwarding headers during transitions.

### Available Make targets

```sh
make Game
make Game/Inventory
make Game/Crafting
make Graphics/Render2D
make Graphics/Animation
make Audio/Mixer
make Audio/Device
make Audio/Sound
make Audio/Spatial
make Audio/Effects
make Audio/Music
make Audio/WavStream
make test-Game
make test-Game-Inventory
make test-Graphics-Render2D
make test-Graphics-Animation
make test-Audio-Mixer
make test-Audio-Device
make test-Audio-Sound
make test-Audio-Spatial
make test-Audio-Effects
make test-Audio-Music
make test-Audio-WavStream
```

[Game.mk](../mk/modules/Game.mk) declares each feature's sources, headers,
dependencies and test filters. The [global graph](../mk/global_graph.mk)
builds the objects. The [feature rules](../mk/features.mk) select those
objects and their dependencies for each standalone archive.

- Declare sources, direct dependencies, test groups and supported backends once
  per selectable unit. Derive parent builds and focused targets from that data.
  Mark directory-shaped targets phony. Reject unknown selections and report
  dependency cycles with the complete path.
- Compute the transitive dependency closure. Crafting should pull in Inventory
  and required foundations while leaving unrelated quests and dialogue out.
  Keep object identities unique across groups, build options and test modes.
- Preserve parent archive names and link each implementation once. Test clean,
  incremental, no-op and configuration-switch builds. Check for duplicate
  archive members, missing symbols and unnecessary rebuilds.
- A focused test command selects the requested group. The full tester includes
  legacy registrations and new groups exactly once. Compare test identities
  before and after each move. List platform or dependency exclusions explicitly.
  Keep lifecycle, failure, allocation, abort and concurrency cases where relevant.

## 7. Development workflow

Make the terminal interface useful to a developer first. Every command should
offer concise human output, stable exit codes and a versioned `--json` format.
Today the [scenario example](../Modules/Development/Scenario/README.md)
builds a local executable named `build/bin/libft`. After the linked build
steps, try these two calls from the Libft root.

```sh
./build/bin/libft scenario run player_cannot_walk_through_wall --seed 42 --json
./build/bin/libft scenario run player_cannot_walk_through_wall --seed 42 --no-wall --json
```

The first should complete 121 ticks and two checks with exit code 0. The
second deliberately removes the wall. Expect exit code 1 and a replay
command for the failed check. Bad arguments return 2. This binary knows
one compiled fixture. Lanterns has its own `run --headless` entry point.

### Proposed project commands

The following list describes the longer-term interface. The project generator writes editable
sources and never needs to run again for a hand-written change.

```sh
libft new my_game --template 2d
libft doctor
libft build
libft validate --json
libft run
libft run --headless --ticks 10000 --seed 42
libft test --failed-only --json
libft scenario run player_cannot_walk_through_wall --seed 42
libft inspect entity player --json
libft profile
libft capture main_menu --resolution 1920x1080 --frame 60
libft capture main_menu --fullscreen --frame 60
libft docs --search collision
libft docs ft_inventory
libft docs ft_inventory::add_item
libft package --platform windows
```

Project generation, asset import, documentation and packaging belong in the
existing `tools/` area. Validate asset IDs, file paths, case, formats, prefab
references and schema versions before runtime. Convert changed assets
incrementally and record dependencies. Package only selected backends and
required assets with their runtime dependencies. Smoke-test the resulting
distribution outside the source tree.

### Reproduce a gameplay failure

The [example CLI](../Examples/development_scenario/main.cpp) accepts the
compiled fixture name or `--file Examples/development_scenario/player_cannot_walk_through_wall.yaml`.
Both use the same runner. The [file reader](../Modules/Development/Scenario/README.md)
accepts this bounded subset of YAML. The game binds names locally.
The character's collision shape limits its centre to Z = 4.5.
Verify that it moved as well as that it stopped, so a broken input binding
cannot pass the test.

```yaml
version: 1
name: player_cannot_walk_through_wall
seed: 42
scene: collision_test
tick_rate: 60
content_version: 1
ticks: 121
actions:
  - { tick: 0, action: move_forward, state: pressed }
  - { tick: 120, action: move_forward, state: released }
expect:
  - { tick: 19, entity: player, property: position.z, minimum: 1.0, maximum: 1.0 }
  - { tick: 120, entity: player, property: position.z, minimum: 4.49, maximum: 4.5 }
```

Resolve `move_forward` to action ID 0 in content version 1. Apply actions
before their zero-based tick and evaluate checks after commit. The scene
sets the starting position. The Inspector reports metres. With `--no-motion`
the first check catches a stationary player after 20 ticks. With `--no-wall`
the second catches a player at 6 m after 121 ticks.

The [Lanterns tap trace](../Examples/lanterns/README.md#replay-a-short-menu-tap)
uses the same importer with a second game-owned schema. Its live comparison
passes mouse hits and keyboard changes through Engine/Input. Verify that
a press and release between steps reaches the next tick once, then compare
the committed scene and pixels. A deliberate dropped press must leave the
game on the menu and fail the first scene check at tick zero.

### Replay and recovery

A **game save** holds durable progress. A **replay checkpoint** also
preserves the next tick, pending input, time accumulator and game-owned
random streams. A **performance trace** measures work and samples output.
It cannot reconstruct missing simulation state.

The [Vault restore reference](../Test/Reference/test_beacon_vault_replay.cpp)
loads a BV1 save into a fresh room. Its clock still has zero completed
ticks. Restoring the matching `ft_simulation_snapshot` recovers the held
action, pending press and fractional tick. The reference then replays
`ft_simulation_record` values and compares each tick with uninterrupted
play. Both routes cover startup, wall contact, each key, the locked exit,
victory and the final idle state. [Run the check](code_first_game_engine_pilots.md#checkpoint-replay).

[Development/Replay](../Modules/Development/Replay/README.md) owns the bounded
file format, snapshot restoration and first-difference reporting. Games own
action mappings, state fields, invariants and callback binding. The
[Lanterns reference](../Test/Reference/test_lanterns_replay.cpp) verifies a
second binding across gameplay and menu scenes.

[Beacon Vault bundles](../Examples/beacon_vault/README.md#persistent-replay)
now carry a simulation snapshot, game state and ordered tick inputs across
processes. The [first-key fixture](../Test/Fixtures/beacon_vault/first_key.bvr)
locks in movement after a pickup. Replay reports the first differing tick,
entity, field, expected value, actual value and a repeat command. The demo
uses one versioned movement binding and no random streams. Games using
random streams must also persist their state. Never serialize host pointers.

Hash canonical gameplay state in stable order, excluding addresses, padding,
wall-clock values and presentation. Check each game and target separately
before promising bit-identical replay across platforms.

### First file-based scenario increment

The [importer](../Modules/Development/Scenario/scenario_file.hpp) binds the
scene, actions and properties before publishing a fixture. The host owns the
storage until it has formatted any failing check. The runner also works with
C++ arrays alone. Use these acceptance checks when extending the format.

| Boundary | Required behaviour | Regression to add before shipping the importer |
| --- | --- | --- |
| Decode | Apply explicit file, string, tick and record limits before allocation. Preserve integer seeds exactly. | Reject truncated data, duplicate keys, overflow, unknown versions and non-finite bounds before setup. Accept seeds 0 and `UINT64_MAX`. |
| Bind | Resolve stable names locally. Reject missing scenes, actions or properties. | Verify an unknown binding causes zero gameplay callbacks and leaves the active scene unchanged. |
| Schedule | Keep same-tick order, starting with released controls. Reject descending or out-of-range ticks. | Press and release on tick 0. Check both edges once, a released hold and no new edge on tick 1. |
| Run | Create a fresh game context. Reuse the compiled runner and its typed inclusive checks. | Compare success, `--no-motion` and `--no-wall` against the compiled fixture, including the first failed tick and exit code. |
| Report | Preserve the first failure. Add source location for file input and a reproducible command with the actual fault settings. | Run the command from a clean process and match its structured result. Exercise paths with spaces, missing files and write failures. |
| Teardown | Release game state before borrowed fixture storage. Keep the primary error when cleanup fails. | Inject failed setup, denied allocations and callback failures. Retry successfully and repeat in one process under memory checks. |

Keep this increment independent of persistent game snapshots. A scenario
starts from a known scene. Resuming an arbitrary session additionally needs
a game-specific state codec and a compatible clock snapshot.

### Inspect a running game

Expose a read-only local query interface in development builds. A query can
return entity identity, position, health, inventory count, active animation,
scene, tick and recent events. Sample committed state at a tick boundary.
Keep mutation opt-in and route it through validated, recorded gameplay actions.
An optional MCP adapter can wrap these commands later.

The current compiled scenario reports this result with `--no-wall --json`.
The reproduction command omits `--json` so it can also be run by hand.

```json
{
    "schema_version": 1,
    "code": "SCENARIO_RANGE_FAILED",
    "tick": 120,
    "entity": "player",
    "property": "position.z",
    "expected": { "minimum": 4.49, "maximum": 4.5 },
    "actual": 6.00,
    "reproduce": "./build/bin/libft scenario run player_cannot_walk_through_wall --seed 42 --no-wall"
}
```

Attach relevant logs, traces and crash context on failure. Profile CPU and GPU
time separately where supported, along with allocations, peak memory, draw
calls, entity counts and job stalls. Keep performance baselines tied to a
specified workload and machine profile.

### Verify the menu resize regression

1. Open a centred menu at 1280 × 720, resize the same window to 1920 × 1080
   and 3840 × 2160, enter fullscreen and return to windowed mode.
2. Check the selected scaling policy, centre position, text bounds, clipping
   and overlap. Verify each button responds at its visible centre and rejects
   clicks outside its bounds. Include a non-16:9 window and a high-DPI case.
3. Run layout and input checks without a window. Separately capture rendered
   frames on supported backends after each transition. Compare against approved
   images with documented tolerances. Retain the actual image and diff on failure.
4. Exercise real platform fullscreen transitions on a display-capable runner.
   Report unavailable coverage separately. A headless layout pass cannot
   establish that a display mode switch worked.

## 8. Documentation and discovery

| Location | Responsibility |
| --- | --- |
| [AGENTS.md](../AGENTS.md) | Authoritative project rules, exceptions and lifecycle requirements |
| [Root README](../README.md) | First build, minimal example and module index |
| Parent README | Submodule map, supported combinations and shared contracts |
| Submodule README | Purpose, public types and methods, dependencies, examples, ownership, failure behaviour and focused tests |
| [Dependency graph](module_dependency_graph.md) | Actual source dependencies, updated with dependency changes |
| API catalogue | Searchable signatures, contracts, usage examples and related tests in human and machine-readable form |

Extend [the signature catalogue tool](../tools/build_signature_catalog.py)
with reviewed metadata for preconditions, borrowing, thread safety, side
effects, errors, invalid usage and examples. Signatures alone cannot establish
these contracts. Generate CLI help and machine-readable entries from the same
source. Compile examples in CI and flag stale references. Use the [scaffold generator](../tools/generate_scaffold.py) in a checkout
to start a nested feature under an existing parent. For example, run
`python -B tools/generate_scaffold.py feature Engine/ClockDemo` to create
a header, implementation, README and two focused tests. The command refuses
to overwrite a feature or its tests. Replace the sample validation contract,
add lifecycle tests for any owners and review the printed manifest entries.
Add them before source expansion in the parent manifest, declare dependencies,
then refresh the catalogue and verify the feature build and test targets.

A developer changing Inventory should be able to start with the global rules,
Game overview, Inventory README and one example. Include a minimal window,
a small 2D game, a card match, a voxel exploration scene and a multiplayer
example. The [multiplayer race](../Examples/multiplayer_race/README.md)
demonstrates prediction and correction in memory. Keep each example runnable
from a clean checkout.

## 9. Migration and acceptance

Land small, reversible changes. Keep mechanical moves separate from behaviour
changes. Reuse Minecraft functionality only once an independent example
demonstrates the same need. Minecraft retains its own game rules and content.

The phases record dependency order. A later prototype can answer a design
question while earlier acceptance work remains open. Link the run that
closes each check and name its platform and revision.

| Phase | Present on main | Evidence still needed for acceptance |
| --- | --- | --- |
| 0. Baseline | Original inventory of 53 modules, including Game, CardGame and Voxel | Keep the exact revision and configuration for standalone Libft, DUMB and both Minecraft builds with each release comparison. |
| 1–3. Index and group | The [family index](../Modules/README.md) covers 48 foundation modules and two backends. BMP and CSV have independent selectors. | On each move, compare registrations, old and new includes, archive members and clean and incremental build plans. |
| 4. Split gameplay | Game, AI, CardGame and Voxel expose independent features. | Verify a crafting consumer excludes unrelated systems, a seeded card match replays and a voxel chunk survives saving, loading and meshing on supported targets. |
| 5. First playable game | Lanterns shares rules between the headless pilot and a Linux window. Inspector and Scenario have separate examples. | Check physical display transitions, measure sustained play and reproduce a game failure from a saved input trace. |
| 6. Generalise from examples | Entity, Camera, Render3D, Collision and Character exist. Beacon Vault combines motion, inventory, menus and persistence. | Run the persisted Vault replay checks and measure supported devices. Verify prefab overrides and slot reuse with the patrol example. |
| 7. Distribution | A release aggregate can exclude Development. | Package and launch a selected game outside the checkout with no development dependencies. Verify a clean build and a standalone install. |

### Phase 4 implementation

[Game](../Modules/Game/README.md) is a parent module. Inventory and Crafting
are separately buildable features. The [crafting example](../Examples/crafting/main.cpp)
uses both. [AI](../Modules/AI/README.md) owns behaviour trees and pathfinding.
Legacy Game headers and Game.a still provide access to those implementations.
[CardGame](../Modules/CardGame/README.md) keeps tightly coupled match operations
together in Turn. [Voxel](../Modules/Voxel/README.md) separates chunk storage,
generation, lighting and meshing. Each feature lists dependencies and test
selectors in its parent's Make manifest. The feature build follows dependencies
and rejects cycles. Focused test targets filter the shared tester by name.

### First Engine/Core implementation

[Engine/Core](../Modules/Engine/Core/README.md) provides explicit initialization,
single stepping, bounded and continuous runs, stop requests and teardown.
The [headless example](../Examples/engine_core/main.cpp) combines manual and
automatic updates in one session. Input and presentation are optional callbacks.
One successful update commits one tick. Presentation cannot advance the tick.
The caller owns callback targets and services.

### Fixed-time simulation

[Engine/Simulation](../Modules/Engine/Simulation/README.md) can be used
independently or inside the Core update callback. A Core step then represents
one frame. The simulation owns the tick index and advances by integer elapsed
nanoseconds. The [example](../Examples/engine_simulation/main.cpp) demonstrates
input edges, bounded catch-up, checkpoint restoration and replay verification.
The simulation stores scheduler state and tick records. The game supplies its
own state, random streams and canonical hash. [Development/Replay](../Modules/Development/Replay/README.md) persists
replays and reports the first field that diverges.

### Shared transforms and entity identity

[Engine/Transform](../Modules/Engine/Transform/README.md) provides a fixed-capacity
hierarchy shared by planar and spatial objects. Game code owns stable IDs. Live handles survive
tree moves and expire on removal or destruction. Parent changes preserve local
values and reject cycles. The [lantern example](../Examples/engine_transform/main.cpp)
and [point reference](../Test/Reference/test_engine_transform_points.cpp) use only
the public feature archive. Rotations apply in X, Y, Z order, with the
original planar angle around Z. The tree indexes IDs and tracks direct
children. The [link reference](../Test/Reference/test_engine_transform_links.cpp)
checks 100,000 changes. The [population benchmark](../Test/Reference/test_engine_transform_population.cpp)
times creation, lookup, world matrices and removal for 10,000 nodes.
The [camera](../Modules/Graphics/Camera/README.md) consumes a snapshot of
the same world matrix to project points and compute picking rays.

[Engine/Entity](../Modules/Engine/Entity/README.md) supplies optional identity
for ordinary game objects. A scene can resolve saved IDs to live handles and
defer removals until the simulation commit phase. The
[actor example](../Examples/engine_entity/main.cpp) keeps stats in game storage.
Tests cover 10,000 live entities, stale references, visit rollback and event
visibility. An independent flat table checks 100,000 seeded operations.

### Gameplay events

[Engine/Event](../Modules/Engine/Event/README.md) has no dependency on
a game or the simulation controller. The [example](../Examples/engine_event/main.cpp)
dispatches key pickups after physics and before commit. Follow-up events
wait for the next dispatch. The game owns type IDs, subscriber lifetimes
and any deferred state that needs to survive a checkpoint.

### Digital input

[Engine/Input](../Modules/Engine/Input/README.md) maps device events and
polled button lists to the existing Simulation action masks. The
[menu example](../Examples/engine_input/main.cpp) exercises click and key
bindings without a display. Real device polling belongs to optional backend
adapters. Analog axes, pointer coordinates and gestures are separate from
the digital action contract.

### Asset lifetime

[Engine/Resource](../Modules/Engine/Resource/README.md) owns assets through a
game-supplied loader and release callback. Handles survive cache moves and
expire when their asset is replaced. A failed reload preserves the current
version. The [menu example](../Examples/engine_resource/main.cpp) keeps the
atlas alive until its icon is released. The first implementation supports
one parent per asset and synchronous loading.

### Spawning from a prefab

[Engine/Prefab](../Modules/Engine/Prefab/README.md) checks versioned
defaults, per-instance overrides and an optional preloaded asset before
creating an entity. The [patrol example](../Examples/engine_prefab/main.cpp)
shows how the game copies resolved values into its own storage, then
reuses a slot without inheriting the defeated actor's overrides.
The first implementation supports up to 32 signed integer fields and one
optional asset. The game chooses its own identifiers and owns migrations.

### Rendering and pointer coordinates

[Graphics/Renderer](../Modules/Graphics/Renderer/README.md) fits a logical
canvas inside the framebuffer and maps window input through that viewport.
The software path supports clipping, frame capture and optional presentation.
The [menu](../Examples/graphics_renderer/main.cpp) exercises resize and DPI
changes. A [DUMB adapter](../Examples/graphics_renderer/window/main.cpp)
checks presentation across fullscreen transitions.

### 2D sprites

[Graphics/Render2D](../Modules/Graphics/Render2D/README.md) draws borrowed
atlas regions into the software renderer. Clipping and scaling use the
same canvas cells as hit testing. The [icon example](../Examples/graphics_render2d/main.cpp)
draws two button states without a window. The [pixel reference](../Test/Reference/test_graphics_render2d_pixels.cpp)
checks the result against pointer positions.

### Hardware presentation and offscreen passes

Use [GPGR canvas windows](../Modules/Backends/GPGR/README.md#canvas-windows)
for automatic Intel composition and direct presentation on other adapters.
Keep raw window creation for clients managing their own OpenGL swaps.
The game owns resident textures, material descriptors and GLSL diagnostics.
Use [distinct targets](../Modules/Graphics/RenderTarget/README.md) to apply
lighting and color transforms before presenting the final canvas. Run
the [hardware probe](gpu_canvas_validation.md) separately from CPU tests.

[Development/Project](../Modules/Development/Project/README.md) is a
build-time CLI. Its starter game packages selected public headers and
archives and can be rebuilt after relocation.

### Sprite animation

[Graphics/Animation](../Modules/Graphics/Animation/README.md) selects an atlas
region from integer simulation ticks. The caller owns the frame tables and
decides when to advance time. Drawing twice leaves the pose unchanged.
Use `queue` for one cut at the next cycle boundary or `play` for an immediate
restart. The [fox example](../Examples/graphics_animation/main.cpp) queues
a jump and returns to a run. Its movement arc belongs to the game, so the
player has no dependency on physics or the engine clock.

### Audio integration

The [headless audio scene](../Examples/audio_scene/README.md) exercises the
seven audio features at 60 game updates per second. A relocated kit builds
the scene and a 32-voice [stress check](../Test/Reference/test_audio_scene_stress.cpp)
without internal headers. The [package test](../Test/Reference/test_audio_scene.py)
compares the captured device queue with an independent sample calculation.
The simulated sink provides deterministic output. Verify scheduling,
latency and driver behavior separately on target devices.

### Sound assets

[Audio/Sound](../Modules/Audio/Sound/README.md) loads 16-bit PCM WAV files or
copies stereo samples. Opt-in [rate conversion](../Examples/audio_resample/main.cpp)
accepts a caller-supplied output frame limit. A voice retains its original buffer through reloads
and asset destruction. The last owner releases the buffer on the control
thread. Direct mixer callers can still use borrowed data.

### Offline audio mixing

[Audio/Mixer](../Modules/Audio/Mixer/README.md) combines borrowed stereo PCM
effects on one owning thread. The caller chooses stable voice IDs and supplies
output buffers. The mixer advances in audio frames independently of rendering
and never opens a device. Independent volume and stereo fades use audio
frames so the [crossfade](../Examples/audio_fades/main.cpp) is independent
of buffer sizes. Sound assets handle rate conversion before playback.
Compare output with the [reference check](../Test/Reference/test_audio_mixer.cpp)
before attaching a backend.

### Spatial audio

[Audio/Spatial](../Modules/Audio/Spatial/README.md) takes world positions
and a listener right axis as values. It applies distance attenuation and
stereo balance to a mixer voice before rendering the next buffer. A game
can copy the camera's right axis or use its own listener. The
[example](../Examples/audio_spatial/main.cpp) moves a source across the
listener without any graphics or sound device dependency.

### Streaming tracks

[Audio/Music](../Modules/Audio/Music/README.md) reads fixed-capacity blocks
from a game-owned source on the control thread. A failed read leaves the
current mix and playback position unchanged. The [example](../Examples/audio_music/main.cpp)
plays an intro, repeats a range and continues into an outro.
[Audio/WavStream](../Modules/Audio/WavStream/README.md) supplies the optional
file reader. It shares WAV validation with short effects and reads only
the requested sample ranges.

### Audio effects

[Audio/Effects](../Modules/Audio/Effects/README.md) processes caller-owned
buffers between mixing and device submission. The [delay example](../Examples/audio_effects/main.cpp)
keeps the effect alive after the last voice finishes. The device callback
only reads finished samples.

### Audio output

[Audio/Device](../Modules/Audio/Device/README.md) connects Audio/Mixer to
the DUMB streaming callback. One control thread produces complete stereo
frames from the mixer or copies already processed PCM blocks. The callback
drains a bounded queue and fills shortages with silence.
The [silent example](../Examples/audio_device/main.cpp) checks startup,
refill and restart. Audible quality and latency require target hardware.

### Bitmap labels

[UI/Font](../Modules/UI/Font/README.md) measures UTF-8 labels without a
window or pixel storage and draws them through Render2D. The [example](../Examples/ui_font/main.cpp)
centers a label from its measured size. The [reference](../Test/Reference/test_ui_font_pixels.cpp)
checks scaling, multiline text and clipping.

### Responsive controls

[UI/Layout](../Modules/UI/Layout/README.md) positions measured controls and
maps window hits through the current viewport. The [menu](../Examples/ui_layout/main.cpp)
and [software comparison](../Test/Reference/test_ui_layout_menu.cpp)
exercise resize, letterboxing and DPI changes. Real display transitions
still require a windowed run.

[UI/Widget](../Modules/UI/Widget/README.md) keeps button, checkbox, slider
and text field state in caller-owned values. [UI/Theme](../Modules/UI/Theme/README.md)
paints controls with bitmap text. [UI/Menu](../Modules/UI/Menu/README.md)
routes pointer events and keyboard or controller actions. [UI/Accessibility](../Modules/UI/Accessibility/README.md)
maps alternate bindings and adjusts scale and contrast. The
[Beacon Vault menu](../Examples/beacon_vault/menu.hpp) uses this action path.

### Continuous worlds

[Engine/Streaming](../Modules/Engine/Streaming/README.md) keeps a bounded working set of signed 2D or 3D regions around a moving focus. The host owns the payloads and can load them on a worker. The owner thread publishes completed regions, saves changed payloads before eviction and retries failed transfers. Games can also store changes separately and apply them to immutable regions on demand.

Use logical distance and elapsed simulation ticks to schedule distant actors independently of worker completion. A game can keep a journey in its save state while releasing terrain along the route.

### Scene transitions

[Engine/Scene](../Modules/Engine/Scene/README.md) owns a scene and queues
one replacement for an explicit commit boundary. Setup failure retains
the active scene. The [example](../Examples/engine_scene/main.cpp) connects
transitions to Simulation.

### Local gameplay inspection

[Development/Inspector](../Modules/Development/Inspector/README.md) samples
a named game property and the committed simulation tick count. The
[example](../Examples/development_inspector/main.cpp) inspects a score.
The ordinary release aggregate excludes development tools.

[Development/Scenario](../Modules/Development/Scenario/README.md) runs
versioned C++ fixtures. The [scenario CLI](../Examples/development_scenario/main.cpp)
checks forward movement and the collision boundary, with reproducible
faults and versioned JSON. It also loads versioned scenario files.
[Development/Project](../Modules/Development/Project/README.md) creates,
checks and builds standalone consumers and imports static sprites. Scenario
and replay commands still live in their respective examples.

### Playable games and workloads

[Lanterns](../Examples/lanterns/README.md) is a hand-written 2D game using
public headers. The headless pilot and Linux window share the game rules,
bindings, menu, level and sprite renderer. The virtual Linux display test
compares captured menu images across resize, fullscreen and restore, then
exercises keyboard input and primary clicks, including short taps after
each resize. Physical display tests and other desktop backends remain open. The game and
scenario CLI currently build as separate examples.

The [crowd example](../Examples/sprite_crowd/README.md) updates actor
positions and stats without Graphics. Its sprite view converts that
state into an ordered batch. The same simulation can supply a ground
plane view in 3D. [Graphics/Render3D](../Modules/Graphics/Render3D/README.md)
shares frame ownership, resize, presentation and input mapping with the
existing renderer. Its optional depth buffer supports opaque flat-colored
triangles. The [cube example](../Examples/graphics_render3d/scene.cpp)
draws a 2D crosshair over geometry and uses the visible depth for picking.
It runs headlessly and in an interactive Linux window. The
[plane reference](../Test/Reference/test_graphics_render3d.cpp) checks
clipping and depth in perspective and orthographic views.
[Physics/Character](../Modules/Physics/README.md) resolves swept motion and
sliding against static boxes. The wall scenario uses the actual physics
callback and verifies that the player moves before stopping at Z = 4.5.
A [replay regression](../Test/Test/test_physics_character_replay.cpp)
detects the first divergent tick after removing the wall. [Beacon Vault](../Examples/beacon_vault/README.md)
uses the same character controller in a playable 3D room. It combines
fixed-step movement, collision, inventory, menus and versioned save/load.
Its headless pilot solves both routes. A virtual Linux window check
compares the gameplay frame before saving and after loading.

[Physics/Raycast](../Modules/Physics/Raycast/README.md) selects the nearest
box and checks sight lines. [Physics/RigidBody](../Modules/Physics/RigidBody/README.md)
adds forces, impulses, gravity and swept collision response for linear motion.
The game supplies static obstacles and any contacts between moving bodies.
The [reference check](../Test/Reference/test_physics_queries.cpp) compares
box queries with discrete samples and repeated bounces with exact positions.

### World simulation and overlap events

[Physics/World](../Modules/Physics/World/README.md) stages moving bodies in
caller-owned scratch storage. It applies [constraints](../Modules/Physics/Constraint/README.md),
sweeps static walls and moving pairs, and commits one tick on success.
The exact moving-pair search checks every pair. Use small active sets.
[SpatialPartition](../Modules/Physics/SpatialPartition/README.md) provides
a separate snapshot for proximity, box and pair queries. After each tick,
rebuild it in stable ID order to drive [Trigger](../Modules/Physics/Trigger/README.md).
The [integrated reference](../Test/Reference/test_physics_triggers.cpp)
compares events with direct membership checks on every tick.

### Next acceptance work

1. **Measure on target devices.** Start from the [headless workloads](code_first_game_engine_pilots.md)
   and follow the [performance review](code_first_game_engine_performance.md).
   Collect actual presentation, input latency and long-session memory data
   separately from CPU work.
2. **Turn a failure into a regression.** Use the file-based wall and
   Lanterns traces as examples. Reproduce the reported issue, then verify
   the corrected game against the same trace and game-owned bindings. Keep file parsing and diagnostics in Development.
3. **Prove the package boundary.** Build a game from the selected archives
   and installed public headers. The [Beacon Vault build](../Examples/beacon_vault/README.md)
   now compiles with narrow public lifecycle and mutex headers. The
   [header tests](../Test/Reference/test_engine_public_headers.py) check
   the private guards and public includes. The [kit installer](../tools/install_engine_kit.py)
   discovers public dependencies with the consumer compiler and records
   relative paths in `kit.json`. The [package check](../Test/Reference/test_engine_package.py)
   moves four independent kits before compiling their consumers. It checks
   Vault navigation and both routes, all 120 fox animation frames and the
   corrected multiplayer race result. Repeat this
   check on each target toolchain before distributing its archives.

Keep hardware checks open when only headless or virtual display runs are
available. Rerun affected checks after changing a backend or target device.

### Release checks

- Use GitHub Actions for focused builds and the full existing tester, including
  older suites. Exercise Windows, Linux and macOS where supported. Publish the
  actual platform, compiler, configuration, selected features, exclusions and
  test totals. Keep CPU-only jobs separate from GPU and display-dependent jobs.
- On changes affecting Minecraft, verify normal and analytics builds against
  the candidate Libft revision. Keep a working pinned revision available until
  integration passes. Change the parent Git pointer in a separate reviewed step.
- Have a person implement a small gameplay change using the public examples
  with generation and AI tools disabled. Then give a fresh coding agent the
  same checkout and a feature request. Both should be able to locate the API,
  build, exercise the change, diagnose a failure and produce a passing test
  without private headers or undocumented setup.
- Defer removing compatibility headers until callers have migrated and the
  removal is explicitly scheduled. If a split fails its acceptance checks,
  retain the prior interface and revert the isolated move before expanding it.

### Decisions to revisit with measurements

The feature build already assembles dependency closures. Measure final link
size, duplicate members across archives and incremental rebuild time before
changing that policy. Software rendering with an optional presenter is the
first adapter. Require the same viewport, capture and input checks of each
new adapter. Limit replay guarantees to verified configurations until
matching traces have been compared across compilers and platforms.

## 10. Design references

- [Bevy MinimalPlugins](https://docs.rs/bevy/latest/bevy/struct.MinimalPlugins.html)
  illustrates a small runtime with a schedule runner for use without a window.
- [Bevy Remote Protocol](https://docs.rs/bevy/latest/bevy/remote/)
  provides examples of component inspection and structured world queries.
- [Godot command-line tutorial](https://docs.godotengine.org/en/stable/tutorials/editor/command_line_tutorial.html)
  illustrates headless operation, fixed frame rates and bounded capture runs.

These are design references. Libft takes no dependency on either engine.
