# A code-first game engine for Libft

**Status — proposed architecture.** Baseline reviewed at `c1da7b26` on
`agent/compression-analytics-cardgame-scripting`. This document describes the
direction of travel. Paths, types, commands and schemas labelled as proposals
are design examples. They do not imply that a feature ships today.

**Decision.** Keep Libft useful as a standalone C++ library. Build a game
runtime from independently selectable parts and expose the same public APIs to
people and coding agents. A developer can write a game with a text editor, a
compiler, Make and a debugger. An agent can build, inspect, reproduce and test
that same game without controlling a graphical editor.

**Foundation migration.** The [source family index](../Modules/README.md)
records the implemented layout. The [Make map](../mk/module_families.mk)
places 48 reusable modules in 13 families and DUMB and GPGR in Backends.
Game, CardGame and Voxel retain their own roots. The remaining gameplay and
engine sections are proposals. Keep the compatibility paths through migration.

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

Arrows below point from a consumer to what it uses. These are sample target
edges, not a transcription of the current include graph.

```text
Game executable
  -> Engine/Core runner -> Engine/Simulation + Engine/Event
  -> Physics/Character -> Physics/Collision -> Geometry + Math
  -> Game/Crafting -> Game/Inventory -> foundation modules
  -> CardGame/Turn -> CardGame/Board
  -> UI/Menu -> UI/Widget -> UI/Layout
  -> Graphics/Render2D -> Graphics/Renderer
  -> Graphics/Render3D -> Graphics/Camera -> Graphics/Renderer + Engine/Transform
  -> selected backend adapter -> DUMB or GPGR

Development/Scenario -> Development/Inspector + Engine/Simulation + game-provided actions and queries
Development/Inspector -> game-provided queries + Observability
```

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
| Engine | Core, Scene, Entity, Transform, Event, Resource, Prefab, Simulation | Startup, scene transitions, identity, hierarchies, dispatch, assets, templates and ticking |
| Graphics | Renderer, Render2D, Render3D, Camera, Shader, Texture, Material, Mesh, Lighting, Shadow, Particle, Animation, PostProcessing | Drawing, views, geometry, animation and effects across supported backends |
| UI | Layout, Widget, Font, Theme, Menu, Accessibility | Responsive sizing, controls, text measurement, styling, focus and navigation |
| Audio | Device, Mixer, Sound, Music, Spatial, Effects | Playback, streaming, mixing, positioning and processing |
| Input | Keyboard, Mouse, Controller, Touch, Binding, Simulation | Convert devices and recorded events into named actions |
| Physics | Collision, RigidBody, Character, Constraint, Raycast, SpatialPartition | Broad phase, collision queries, movement and resolution |
| Game | Character, Inventory, Equipment, Crafting, Economy, Combat, Skill, Effect, Quest, Dialogue, Achievement, Progression, World, Save | Reusable game rules, including optional RPG systems |
| AI | BehaviourTree, StateMachine, Pathfinding, Navigation, Perception, Decision, Steering | In-game actors and movement |
| CardGame | Card, Deck, Board, Effect, Trigger, Turn, Replay | Card definitions, zones, choices, resolution, resource limits and match history |
| Voxel | Block, Chunk, Generation, Lighting, Mesh, Storage, Streaming | Block registry, terrain, chunk lifecycle, mesh generation and persistence |
| Multiplayer | Session, Replication, Synchronisation, Prediction, Matchmaking | Game-specific state exchange, reconciliation and session management |
| Development | Inspector, Profiler, Scenario, Capture, Validation, Documentation | Optional diagnostics and verification for people and coding agents |

### Responsibilities that cross boundaries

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
  actions. **Development/Scenario** drives the public simulation API and checks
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
| GPGR | Build on existing GPU window and shader support for buffers, textures, framebuffers and resource lifetime management. |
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

### Group the foundations before engine work

**First milestone.** Give the current library a stable directory map
before adding engine modules. Start with the index and build metadata, then move
one family at a time. The table assigns all 53 current directories exactly one
home. The first 13 families cover 48 reusable modules. The last two rows
account for the five existing backend and game modules.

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
| Independent domain roots | Game, CardGame, Voxel | Keep their own top-level names and use the second level for gameplay features |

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

A proposed gameplay function shows the intended amount of ceremony. The caller
has already initialised both objects and checked the results. Here the input
method returns an operation status and writes the action state to an output
argument. A successful query with no press is distinct from a failed query.

```cpp
int32_t player_update(ft_player &player, ft_input &input) noexcept
{
    int32_t error_code;
    ft_bool jump_pressed;

    error_code = input.was_pressed(GAME_ACTION_JUMP, jump_pressed);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    if (jump_pressed == FT_TRUE)
        return (player.jump());
    return (FT_ERR_SUCCESS);
}
```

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

```text
Modules/Game/
  README.md
  game.hpp
  Inventory/
    README.md
    inventory.hpp
    item.hpp
    game_inventory_internal.hpp
    game_inventory_initialize.cpp
    game_inventory_destroy.cpp
    game_inventory_add_item.cpp
    game_inventory_remove_item.cpp
    game_inventory_move_item.cpp
    game_inventory_sort.cpp
    game_inventory_serialize.cpp
  Crafting/
    README.md
    recipe.hpp
    recipe_book.hpp
    game_crafting_execute.cpp
  Equipment/
    README.md
    equipment.hpp
    game_equipment_equip.cpp
```

Follow the existing parent and nested prefix rule for implementation files.
Use class names for public class headers, prefix internal headers and keep
umbrella headers optional. Keep public includes narrow. Preserve legacy paths
with forwarding headers during transitions.

### Proposed Make interface

```sh
make Game
make Game/Inventory
make Game/Crafting
make Graphics/Render2D
make test-Game
make test-Game-Inventory
make test-Graphics-Render2D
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
The following commands are **proposed**. The project generator writes editable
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

Use a versioned scenario format. This example fixture places a wall at a known
position. The character's collision shape limits its centre to Z = 4.5.
Verify that it moved as well as that it stopped, so a broken input binding
cannot pass the test.

```yaml
version: 1
name: player_cannot_walk_through_wall
seed: 42
scene: collision_test
tick_rate: 60
setup:
  player_position: [0, 0, 0]
actions:
  - { tick: 0, action: move_forward, state: pressed }
  - { tick: 120, action: move_forward, state: released }
expect:
  - { tick: 120, entity: player, property: position.z, minimum: 4.49, maximum: 4.5 }
```

Record changes in tick order, the initial snapshot, seed and stream states,
engine and game revisions, asset versions and simulation settings. Persist
stable action IDs and payloads. Rebind callbacks by ID when loading. Reject
incompatible snapshots explicitly. Never serialize host pointers.

Hash canonical gameplay state in stable order, excluding addresses, padding,
wall-clock values and presentation. Compare a continuous run with one restored
midway. On divergence report the first differing tick, entity, field, expected
and actual values plus a replay command. Define which builds guarantee exact
replay. Test cross-platform numerical tolerances separately before promising
bit-identical behaviour across targets.

### Inspect a running game

Expose a read-only local query interface in development builds. A query can
return entity identity, position, health, inventory count, active animation,
scene, tick and recent events. Sample committed state at a tick boundary.
Keep mutation opt-in and route it through validated, recorded gameplay actions.
An optional MCP adapter can wrap these commands later.

Example diagnostic for a deliberately failing scenario result:

```json
{
    "schema_version": 1,
    "code": "SCENARIO_RANGE_FAILED",
    "file": "Scenarios/player_cannot_walk_through_wall.yaml",
    "line": 12,
    "tick": 120,
    "entity": "player",
    "property": "position.z",
    "expected": { "minimum": 4.49, "maximum": 4.5 },
    "actual": 5.2,
    "reproduce": "libft scenario run player_cannot_walk_through_wall --seed 42"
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
source. Compile examples in CI and flag stale references. Extend
[the scaffold generator](../tools/generate_scaffold.py) for nested modules,
focused tests and README templates.

A developer changing Inventory should be able to start with the global rules,
Game overview, Inventory README and one example. Include a minimal window,
a small 2D game, a card match, a voxel exploration scene and eventually a
multiplayer example. Keep each runnable from a clean checkout.

## 9. Migration and acceptance

Land small, reversible changes. Keep mechanical moves separate from behaviour
changes. Reuse Minecraft functionality only once an independent example
demonstrates the same need. Minecraft retains its own game rules and content.

| Phase | Work | Evidence required to move on |
| --- | --- | --- |
| 0. Baseline | Record public includes, dependencies, archive contents, test identities and build configurations. Inventory existing Game, CardGame and Voxel consumers. | Reproducible baseline for standalone Libft, the DUMB demo and Minecraft normal and analytics builds. Record existing failures separately. |
| 1. Index the library | Assign each current module to the map in section 4. Teach build and audit tools to resolve both old and planned paths before moving files. | All 53 baseline modules appear exactly once. Dry-run build plans and test registration lists match the baseline. |
| 2. Pilot Formats | Move BMP first, then CSV. Check each move separately. Exercise nested naming, old include paths, new selectors and standalone Makefiles. | Old and new clients compile and link. Selecting BMP leaves CSV out. Clean and incremental builds produce no duplicate objects. |
| 3. Complete foundation grouping | Finish Formats, then migrate the other families in small batches. Move shared Core, Memory and System code last, after testing consumers. Group Backends separately. | All 48 reusable modules and both backends have canonical homes. Verify the full tester, archives, dependency graph, demo and Minecraft builds before starting the game rework. |
| 4. Split gameplay features | Start with Game/Inventory and Game/Crafting. Then group CardGame and Voxel in small slices. Retain domain-specific replay data. | A crafting-only consumer excludes unrelated gameplay. A seeded card match replays successfully. A voxel chunk survives saving, loading and meshing. |
| 5. First playable game | Build Engine/Core, Transform, Input, Resource, Renderer, Render2D, Font, Layout, Scene, Simulation, Inspector and Scenario. Add minimal CLI support alongside them. | A developer writes a small 2D game by hand using public headers. It runs with and without a window and passes the menu and input checks. |
| 6. Generalise from examples | Add optional Entity, Event, Prefab, 3D rendering, physics, audio, animation, asset import, save migration and profiling as needed. | A small 3D exploration game supports movement, collision, inventory, menus and save/load. Reproduce a seeded failure and verify the fix. |
| 7. Distribution and extensions | Package selected targets. Add advanced navigation, particles, multiplayer and optional development adapters as demand warrants. | A packaged game runs outside the checkout with development tooling disabled. Optional features have isolated examples and tests. |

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
own state, random streams and canonical hash. Persistent files, field-level
diagnostics and device input adapters remain future work.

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
faults and versioned JSON. File import, persistent replay bundles and
the remaining CLI commands are still open.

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

### Performance review after the 2D game

Run the [engine performance review](code_first_game_engine_performance.md)
before expanding the example into 3D. Cover frame pacing, input latency,
loading, simulation recovery, long-session memory and CPU and GPU costs.
Keep repeatable fixtures, per-platform budgets and before/after traces.
Repeat the review for new backends and the 3D milestone.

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

### Decisions left open for the pilot

Measure build time and archive duplication before choosing separate archives
per group versus assembling selected objects into parent archives. Choose
the first rendering adapter from the minimal example's requirements. Document
the replay portability guarantee after comparing supported platforms. These
choices can evolve without changing how a person writes gameplay code.

## 10. Design references

- [Bevy MinimalPlugins](https://docs.rs/bevy/latest/bevy/struct.MinimalPlugins.html)
  illustrates a small runtime with a schedule runner for use without a window.
- [Bevy Remote Protocol](https://docs.rs/bevy/latest/bevy/remote/)
  provides examples of component inspection and structured world queries.
- [Godot command-line tutorial](https://docs.godotengine.org/en/stable/tutorials/editor/command_line_tutorial.html)
  illustrates headless operation, fixed frame rates and bounded capture runs.

These are design references. Libft takes no dependency on either engine.
