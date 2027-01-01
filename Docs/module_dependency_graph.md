# Module Dependency Graph

## Purpose
This document is generated from direct `#include` relationships in `Modules/`.
It tracks the direct module-to-module dependencies that are visible from the source tree.
The arrow direction always flows from the dependent module to the module it uses.
For a broader architecture view grouped by layer, see [Docs/module_layering.md](module_layering.md).

## Legend
- `A --> B` means module `A` depends on module `B`.

The Engine/Streaming feature uses Core/Errno. The host supplies payload storage and worker scheduling.

- Engine/WorldTime uses Core/Errno.
- Engine/Origin uses Core/Errno and Engine/Streaming.
- Engine/WorldPartition uses Core/Errno and Engine/Streaming.
- Engine/Persistence uses Core/Errno.
- Engine/Scheduler uses Core/Errno.
- Engine/EntityStreaming uses Core/Errno and Engine/Streaming, Engine/Persistence.
- Engine/World uses Core/Errno and Engine/EntityStreaming, Engine/WorldPartition, Engine/WorldTime, Engine/Scheduler.

- AI/Memory uses Core/Errno.
- AI/Relationships uses Core/Errno.
- AI/Needs uses Core/Errno.
- AI/Schedule uses Core/Errno.
- AI/Utility uses Core/Errno and AI/Needs, AI/Decision.
- AI/Group uses Core/Errno.
- AI/Navigation2D uses Core/Errno.
- AI/WorldSimulation uses Core/Errno.
- AI/Communication uses Core/Errno and AI/Memory.

- Game/Interaction uses Core/Errno.
- Game/Consequences uses Core/Errno.
- Game/Faction uses Core/Errno.
- Game/WorldEvent uses Core/Errno.
- Game/Spawn uses Core/Errno.
- Game/Survival uses Core/Errno and AI/Needs.
- Game/Ability uses Core/Errno.
- Game/Discovery uses Core/Errno.
- Game/SaveMigration uses Core/Errno.

- Engine/ResourceStreaming uses Core/Errno and Engine/Resource.
- Engine/LOD uses Core/Errno.

- Graphics/Culling uses Core/Errno and Graphics/Renderer.
- Graphics/Batching uses Core/Errno and Graphics/Culling, Graphics/Render2D.
- Graphics/Lighting2D uses Core/Errno and Graphics/Renderer.
- Graphics/Animation2D uses Core/Errno.
- Graphics/Particle2D uses Core/Errno and Graphics/Renderer.
- Graphics/DebugDraw uses Core/Errno and Graphics/Renderer.

- Physics/ContinuousCollision uses Core/Errno and Physics/TileCollision.
- Physics/PlatformNavigation uses Core/Errno and Physics/TileCollision.
- Physics/Rope uses Core/Errno.
- Physics/Fluid uses Core/Errno and Physics/TileCollision.
- Physics/Destruction uses Core/Errno.
- Physics/Material uses Core/Errno.

- Engine/Environment uses Core/Errno.

- Graphics/Weather uses Core/Errno and Engine/Environment, Graphics/Particle2D.

- Audio/Occlusion uses Core/Errno.
- Audio/Ambience uses Core/Errno.
- Audio/AdaptiveMusic uses Core/Errno.
- Audio/Streaming uses Core/Errno and Audio/Music.
- Audio/Surface uses Core/Errno.

GPGR uses Graphics/Mesh, Graphics/Render3D, Graphics/Lighting and Graphics/Shadow for retained 3D surfaces.

- Development/HotReload uses Core/Errno and Engine/Resource.
- Development/WorldInspector uses Core/Errno and Engine/EntityStreaming.
- Development/PerformanceBudget uses Core/Errno.
- Development/ScenarioBuilder uses Core/Errno and Development/Scenario.
- Development/Headless uses Core/Errno and Engine/Simulation.
- Development/Regression uses Core/Errno.
- Development/AssetValidation uses Core/Errno and Development/Validation.

## Direct dependencies

| Module | Direct dependencies |
| --- | --- |
| `AI` | `Basic`, `CMA`, `Errno`, `PThread`, `Physics`, `Printf`, `System_utils`, `Template` |
| `API` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Compression`, `Encryption`, `Errno`, `JSon`, `Logger`, `Networking`, `Observability`, `PThread`, `Printf`, `System_utils`, `Template`, `Threading`, `Time`, `URI` |
| `Advanced` | `Basic`, `CMA`, `CPP_class`, `Errno`, `PThread`, `System_utils`, `Template` |
| `Analytics` | `Basic`, `CMA`, `CPP_class`, `Errno`, `Template` |
| `Application` | `Basic`, `CMA`, `CPP_class`, `Encoding`, `Encryption`, `Errno`, `File`, `Filesystem`, `PThread`, `Printf`, `Storage`, `System_utils`, `Template`, `Time` |
| `Audio` | `DUMB`, `Errno` |
| `BMP` | `Basic`, `Errno`, `PThread`, `System_utils` |
| `Basic` | `Errno` |
| `Buffer` | `Basic`, `CMA`, `Errno`, `PThread` |
| `CLI` | `Basic`, `CPP_class`, `Errno`, `File`, `PThread` |
| `CMA` | `Analytics`, `Basic`, `Compatebility`, `Errno`, `PThread`, `Sink`, `System_utils` |
| `CPP_class` | `Advanced`, `Basic`, `CMA`, `Errno`, `PThread`, `Printf`, `System_utils`, `Template` |
| `CSV` | `Basic`, `CPP_class`, `Errno`, `File`, `PThread`, `Parser`, `Template` |
| `CardGame` | `Basic`, `Buffer`, `CMA`, `CPP_class`, `Crypto`, `Encoding`, `Errno`, `File`, `Scripting` |
| `Command` | `Basic`, `Errno` |
| `Compatebility` | `Basic`, `CMA`, `CrossProcess`, `DUMB`, `Errno`, `File`, `PThread`, `Printf`, `System_utils`, `Time` |
| `Compression` | `Basic`, `CPP_class`, `Errno`, `PThread`, `Printf`, `System_utils`, `Template` |
| `Config` | `Advanced`, `Basic`, `CMA`, `Compatebility`, `Errno`, `File`, `JSon`, `PThread`, `Printf`, `Template` |
| `CrossProcess` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno` |
| `Crypto` | `Basic`, `Errno`, `RNG`, `Template` |
| `DUMB` | `Basic`, `CMA`, `Compatebility`, `Errno`, `GetNextLine`, `PThread` |
| `Debug` | `Basic`, `Compatebility`, `Errno` |
| `Development` | `Engine`, `Errno`, `Graphics` |
| `Encoding` | `Basic`, `CMA`, `Errno` |
| `Encryption` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `Networking`, `PThread`, `RNG`, `System_utils`, `Template` |
| `Engine` | `Basic`, `CMA`, `Errno` |
| `Errno` | `Basic`, `Compatebility` |
| `File` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Encryption`, `Errno`, `Observability`, `PThread`, `RNG`, `Template`, `Threading` |
| `Filesystem` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `File`, `PThread`, `Time` |
| `GPGR` | `Basic`, `Compatebility`, `Errno`, `Graphics`, `Printf` |
| `Game` | `AI`, `Basic`, `Buffer`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `File`, `Geometry`, `Graphics`, `JSon`, `Networking`, `Observability`, `PThread`, `Physics`, `Printf`, `Scripting`, `Storage`, `System_utils`, `Template`, `Time` |
| `Geometry` | `Errno`, `Math`, `PThread` |
| `GetNextLine` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `File`, `PThread`, `System_utils`, `Template` |
| `Graphics` | `Basic`, `CMA`, `Engine`, `Errno` |
| `HTML` | `Advanced`, `Basic`, `CMA`, `Errno`, `PThread`, `System_utils`, `Template` |
| `Input` | `Engine`, `Graphics` |
| `JSon` | `Advanced`, `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `PThread`, `Parser`, `System_utils`, `Template` |
| `Logger` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `Networking`, `PThread`, `Printf`, `Sink`, `System_utils`, `Template`, `Time` |
| `Math` | `Basic`, `CMA`, `CPP_class`, `Errno`, `PThread`, `Printf`, `RNG`, `Template` |
| `Multiplayer` | `Engine`, `Errno` |
| `Networking` | `Basic`, `Buffer`, `CMA`, `CPP_class`, `Compatebility`, `Compression`, `Crypto`, `Encryption`, `Errno`, `Observability`, `PThread`, `Printf`, `RNG`, `System_utils`, `Template`, `Threading`, `Time` |
| `Observability` | `Basic`, `CMA`, `Errno`, `PThread`, `Template`, `Threading`, `Time` |
| `PThread` | `Analytics`, `Basic`, `Compatebility`, `Errno`, `System_utils`, `Template`, `Time` |
| `Parser` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `Networking`, `Observability`, `PThread`, `Printf`, `System_utils`, `Template` |
| `Physics` | `Errno`, `Geometry` |
| `Printf` | `Basic`, `CMA`, `CPP_class`, `Errno`, `PThread`, `System_utils` |
| `RNG` | `Advanced`, `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `Math`, `PThread`, `Printf`, `Template` |
| `ReadLine` | `Advanced`, `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `GetNextLine`, `JSon`, `PThread`, `Printf`, `System_utils`, `Template` |
| `Regex` | `Basic`, `CPP_class`, `Errno` |
| `SCMA` | `Basic`, `Compatebility`, `Errno`, `PThread`, `System_utils` |
| `Scripting` | `Basic`, `Errno` |
| `Sink` | `Basic`, `Errno`, `PThread` |
| `Storage` | `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Compression`, `Encryption`, `Errno`, `File`, `JSon`, `PThread`, `Parser`, `Template`, `Threading`, `Time` |
| `System_utils` | `API`, `Basic`, `CMA`, `CPP_class`, `Compatebility`, `Errno`, `File`, `GetNextLine`, `Logger`, `Networking`, `Observability`, `PThread`, `Printf`, `SCMA`, `Sink`, `Template`, `Threading` |
| `Template` | `Basic`, `CMA`, `CPP_class`, `Errno`, `JSon`, `PThread`, `Printf`, `RNG`, `YAML` |
| `Threading` | `Basic`, `CMA`, `Compatebility`, `Errno`, `PThread`, `System_utils`, `Template`, `Time` |
| `Time` | `Basic`, `CPP_class`, `Compatebility`, `Errno`, `PThread` |
| `UI` | `Basic`, `Graphics` |
| `URI` | `Basic`, `CMA`, `Errno` |
| `Voxel` | `Basic`, `Buffer`, `CPP_class`, `Compatebility`, `Errno`, `File`, `Game`, `Geometry`, `Math`, `PThread`, `RNG`, `System_utils`, `Template` |
| `XML` | `Advanced`, `Basic`, `CMA`, `Compatebility`, `Errno`, `PThread`, `Parser`, `Template` |
| `YAML` | `Basic`, `CMA`, `CPP_class`, `Errno`, `PThread`, `Parser`, `System_utils`, `Template` |

## Visual summary
This is a simplified renderable view of the dependency flow.

```mermaid
graph TD
    AI --> Basic
    AI --> CMA
    AI --> Errno
    AI --> PThread
    AI --> Physics
    AI --> Printf
    AI --> System_utils
    AI --> Template
    API --> Basic
    API --> CMA
    API --> CPP_class
    API --> Compatebility
    API --> Compression
    API --> Encryption
    API --> Errno
    API --> JSon
    API --> Logger
    API --> Networking
    API --> Observability
    API --> PThread
    API --> Printf
    API --> System_utils
    API --> Template
    API --> Threading
    API --> Time
    API --> URI
    Advanced --> Basic
    Advanced --> CMA
    Advanced --> CPP_class
    Advanced --> Errno
    Advanced --> PThread
    Advanced --> System_utils
    Advanced --> Template
    Analytics --> Basic
    Analytics --> CMA
    Analytics --> CPP_class
    Analytics --> Errno
    Analytics --> Template
    Application --> Basic
    Application --> CMA
    Application --> CPP_class
    Application --> Encoding
    Application --> Encryption
    Application --> Errno
    Application --> File
    Application --> Filesystem
    Application --> PThread
    Application --> Printf
    Application --> Storage
    Application --> System_utils
    Application --> Template
    Application --> Time
    Audio --> DUMB
    Audio --> Errno
    BMP --> Basic
    BMP --> Errno
    BMP --> PThread
    BMP --> System_utils
    Basic --> Errno
    Buffer --> Basic
    Buffer --> CMA
    Buffer --> Errno
    Buffer --> PThread
    CLI --> Basic
    CLI --> CPP_class
    CLI --> Errno
    CLI --> File
    CLI --> PThread
    CMA --> Analytics
    CMA --> Basic
    CMA --> Compatebility
    CMA --> Errno
    CMA --> PThread
    CMA --> Sink
    CMA --> System_utils
    CPP_class --> Advanced
    CPP_class --> Basic
    CPP_class --> CMA
    CPP_class --> Errno
    CPP_class --> PThread
    CPP_class --> Printf
    CPP_class --> System_utils
    CPP_class --> Template
    CSV --> Basic
    CSV --> CPP_class
    CSV --> Errno
    CSV --> File
    CSV --> PThread
    CSV --> Parser
    CSV --> Template
    CardGame --> Basic
    CardGame --> Buffer
    CardGame --> CMA
    CardGame --> CPP_class
    CardGame --> Crypto
    CardGame --> Encoding
    CardGame --> Errno
    CardGame --> File
    CardGame --> Scripting
    Command --> Basic
    Command --> Errno
    Compatebility --> Basic
    Compatebility --> CMA
    Compatebility --> CrossProcess
    Compatebility --> DUMB
    Compatebility --> Errno
    Compatebility --> File
    Compatebility --> PThread
    Compatebility --> Printf
    Compatebility --> System_utils
    Compatebility --> Time
    Compression --> Basic
    Compression --> CPP_class
    Compression --> Errno
    Compression --> PThread
    Compression --> Printf
    Compression --> System_utils
    Compression --> Template
    Config --> Advanced
    Config --> Basic
    Config --> CMA
    Config --> Compatebility
    Config --> Errno
    Config --> File
    Config --> JSon
    Config --> PThread
    Config --> Printf
    Config --> Template
    CrossProcess --> Basic
    CrossProcess --> CMA
    CrossProcess --> CPP_class
    CrossProcess --> Compatebility
    CrossProcess --> Errno
    Crypto --> Basic
    Crypto --> Errno
    Crypto --> RNG
    Crypto --> Template
    DUMB --> Basic
    DUMB --> CMA
    DUMB --> Compatebility
    DUMB --> Errno
    DUMB --> GetNextLine
    DUMB --> PThread
    Debug --> Basic
    Debug --> Compatebility
    Debug --> Errno
    Development --> Engine
    Development --> Errno
    Development --> Graphics
    Encoding --> Basic
    Encoding --> CMA
    Encoding --> Errno
    Encryption --> Basic
    Encryption --> CMA
    Encryption --> CPP_class
    Encryption --> Compatebility
    Encryption --> Errno
    Encryption --> Networking
    Encryption --> PThread
    Encryption --> RNG
    Encryption --> System_utils
    Encryption --> Template
    Engine --> Basic
    Engine --> CMA
    Engine --> Errno
    Errno --> Basic
    Errno --> Compatebility
    File --> Basic
    File --> CMA
    File --> CPP_class
    File --> Compatebility
    File --> Encryption
    File --> Errno
    File --> Observability
    File --> PThread
    File --> RNG
    File --> Template
    File --> Threading
    Filesystem --> Basic
    Filesystem --> CMA
    Filesystem --> CPP_class
    Filesystem --> Compatebility
    Filesystem --> Errno
    Filesystem --> File
    Filesystem --> PThread
    Filesystem --> Time
    GPGR --> Basic
    GPGR --> Compatebility
    GPGR --> Errno
    GPGR --> Graphics
    GPGR --> Printf
    Game --> AI
    Game --> Basic
    Game --> Buffer
    Game --> CMA
    Game --> CPP_class
    Game --> Compatebility
    Game --> Errno
    Game --> File
    Game --> Geometry
    Game --> Graphics
    Game --> JSon
    Game --> Networking
    Game --> Observability
    Game --> PThread
    Game --> Physics
    Game --> Printf
    Game --> Scripting
    Game --> Storage
    Game --> System_utils
    Game --> Template
    Game --> Time
    Geometry --> Errno
    Geometry --> Math
    Geometry --> PThread
    GetNextLine --> Basic
    GetNextLine --> CMA
    GetNextLine --> CPP_class
    GetNextLine --> Compatebility
    GetNextLine --> Errno
    GetNextLine --> File
    GetNextLine --> PThread
    GetNextLine --> System_utils
    GetNextLine --> Template
    Graphics --> Basic
    Graphics --> CMA
    Graphics --> Engine
    Graphics --> Errno
    HTML --> Advanced
    HTML --> Basic
    HTML --> CMA
    HTML --> Errno
    HTML --> PThread
    HTML --> System_utils
    HTML --> Template
    Input --> Engine
    Input --> Graphics
    JSon --> Advanced
    JSon --> Basic
    JSon --> CMA
    JSon --> CPP_class
    JSon --> Compatebility
    JSon --> Errno
    JSon --> PThread
    JSon --> Parser
    JSon --> System_utils
    JSon --> Template
    Logger --> Basic
    Logger --> CMA
    Logger --> CPP_class
    Logger --> Compatebility
    Logger --> Errno
    Logger --> Networking
    Logger --> PThread
    Logger --> Printf
    Logger --> Sink
    Logger --> System_utils
    Logger --> Template
    Logger --> Time
    Math --> Basic
    Math --> CMA
    Math --> CPP_class
    Math --> Errno
    Math --> PThread
    Math --> Printf
    Math --> RNG
    Math --> Template
    Multiplayer --> Engine
    Multiplayer --> Errno
    Networking --> Basic
    Networking --> Buffer
    Networking --> CMA
    Networking --> CPP_class
    Networking --> Compatebility
    Networking --> Compression
    Networking --> Crypto
    Networking --> Encryption
    Networking --> Errno
    Networking --> Observability
    Networking --> PThread
    Networking --> Printf
    Networking --> RNG
    Networking --> System_utils
    Networking --> Template
    Networking --> Threading
    Networking --> Time
    Observability --> Basic
    Observability --> CMA
    Observability --> Errno
    Observability --> PThread
    Observability --> Template
    Observability --> Threading
    Observability --> Time
    PThread --> Analytics
    PThread --> Basic
    PThread --> Compatebility
    PThread --> Errno
    PThread --> System_utils
    PThread --> Template
    PThread --> Time
    Parser --> Basic
    Parser --> CMA
    Parser --> CPP_class
    Parser --> Compatebility
    Parser --> Errno
    Parser --> Networking
    Parser --> Observability
    Parser --> PThread
    Parser --> Printf
    Parser --> System_utils
    Parser --> Template
    Physics --> Errno
    Physics --> Geometry
    Printf --> Basic
    Printf --> CMA
    Printf --> CPP_class
    Printf --> Errno
    Printf --> PThread
    Printf --> System_utils
    RNG --> Advanced
    RNG --> Basic
    RNG --> CMA
    RNG --> CPP_class
    RNG --> Compatebility
    RNG --> Errno
    RNG --> Math
    RNG --> PThread
    RNG --> Printf
    RNG --> Template
    ReadLine --> Advanced
    ReadLine --> Basic
    ReadLine --> CMA
    ReadLine --> CPP_class
    ReadLine --> Compatebility
    ReadLine --> Errno
    ReadLine --> GetNextLine
    ReadLine --> JSon
    ReadLine --> PThread
    ReadLine --> Printf
    ReadLine --> System_utils
    ReadLine --> Template
    Regex --> Basic
    Regex --> CPP_class
    Regex --> Errno
    SCMA --> Basic
    SCMA --> Compatebility
    SCMA --> Errno
    SCMA --> PThread
    SCMA --> System_utils
    Scripting --> Basic
    Scripting --> Errno
    Sink --> Basic
    Sink --> Errno
    Sink --> PThread
    Storage --> Basic
    Storage --> CMA
    Storage --> CPP_class
    Storage --> Compatebility
    Storage --> Compression
    Storage --> Encryption
    Storage --> Errno
    Storage --> File
    Storage --> JSon
    Storage --> PThread
    Storage --> Parser
    Storage --> Template
    Storage --> Threading
    Storage --> Time
    System_utils --> API
    System_utils --> Basic
    System_utils --> CMA
    System_utils --> CPP_class
    System_utils --> Compatebility
    System_utils --> Errno
    System_utils --> File
    System_utils --> GetNextLine
    System_utils --> Logger
    System_utils --> Networking
    System_utils --> Observability
    System_utils --> PThread
    System_utils --> Printf
    System_utils --> SCMA
    System_utils --> Sink
    System_utils --> Template
    System_utils --> Threading
    Template --> Basic
    Template --> CMA
    Template --> CPP_class
    Template --> Errno
    Template --> JSon
    Template --> PThread
    Template --> Printf
    Template --> RNG
    Template --> YAML
    Threading --> Basic
    Threading --> CMA
    Threading --> Compatebility
    Threading --> Errno
    Threading --> PThread
    Threading --> System_utils
    Threading --> Template
    Threading --> Time
    Time --> Basic
    Time --> CPP_class
    Time --> Compatebility
    Time --> Errno
    Time --> PThread
    UI --> Basic
    UI --> Graphics
    URI --> Basic
    URI --> CMA
    URI --> Errno
    Voxel --> Basic
    Voxel --> Buffer
    Voxel --> CPP_class
    Voxel --> Compatebility
    Voxel --> Errno
    Voxel --> File
    Voxel --> Game
    Voxel --> Geometry
    Voxel --> Math
    Voxel --> PThread
    Voxel --> RNG
    Voxel --> System_utils
    Voxel --> Template
    XML --> Advanced
    XML --> Basic
    XML --> CMA
    XML --> Compatebility
    XML --> Errno
    XML --> PThread
    XML --> Parser
    XML --> Template
    YAML --> Basic
    YAML --> CMA
    YAML --> CPP_class
    YAML --> Errno
    YAML --> PThread
    YAML --> Parser
    YAML --> System_utils
    YAML --> Template
```

## Maintenance rule
If a new module is added or existing includes change module-to-module dependencies, regenerate this document from the source tree in the same change set.

Generated from 775 source file(s) and 487 header file(s).