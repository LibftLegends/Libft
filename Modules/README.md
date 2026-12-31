# Libft module families

The [Make map](../mk/module_families.mk) assigns every module ID one source
directory. Family names organise related capabilities. Each leaf retains its
own public API, dependencies, tests, manifest and archive. Use the
[direct dependency graph](../Docs/module_dependency_graph.md) for link planning.

| Family | Modules |
| --- | --- |
| [Core](Core/README.md) | Basic, Errno, Advanced, CPP_class, Template |
| [Memory](Memory/README.md) | CMA, SCMA, Buffer |
| [System](System/README.md) | Compatebility, System_utils, Time |
| [Concurrency](Concurrency/README.md) | PThread, Threading, CrossProcess |
| [Numerics](Numerics/README.md) | Math, Geometry, RNG |
| [IO](IO/README.md) | File, Filesystem, GetNextLine, Printf, ReadLine |
| [Text](Text/README.md) | Parser, Regex, Encoding |
| [Formats](Formats/README.md) | BMP, CSV, HTML, JSon, XML, YAML |
| [Data](Data/README.md) | Compression, Storage, Config |
| [Network](Network/README.md) | Networking, API, URI |
| [Security](Security/README.md) | Crypto, Encryption |
| [Diagnostics](Diagnostics/README.md) | Debug, Logger, Sink, Observability, Analytics |
| [Services](Services/README.md) | Application, CLI, Command, Scripting |
| [Backends](Backends/README.md) | DUMB, GPGR |

[Engine](Engine/README.md), [Input](Input/README.md), [Development](Development/README.md), [Audio](Audio/README.md), [Graphics](Graphics/README.md), [Physics](Physics/README.md), [UI](UI/README.md),
[AI](AI/README.md), [Game](Game/README.md), [Multiplayer](Multiplayer/README.md), [CardGame](CardGame/README.md) and [Voxel](Voxel/README.md)
are independent parent modules. Their indexes list selectable features and test targets.

## Build and compatibility

Run these examples from the Libft root. Selecting a leaf builds its archive.
Linking an application still requires that leaf's dependencies.

```sh
make Formats/BMP
make BMP
make Formats
make -C Modules/Formats/BMP
make -C Modules/BMP
python tools/module_families.py
python tools/module_families.py --test-files Formats
```

All BMP commands share the same object and archive rules. Only the family
target also selects the other format modules. The old leaf directories hold
forwarding includes, standalone Make entry points and archive outputs. Edit
the grouped sources directly. Do not copy implementation files back to old paths.

The test listing follows local test fixtures to their first module includes.
Use it to find relevant test files. It does not evaluate preprocessor conditions
or change the full runner's registration list.

## Adding a module

1. Choose an existing family by responsibility. For example, an image decoder
   belongs in Formats and a drawing backend belongs in Backends. A game rule
   belongs in its domain. Avoid deeper directory levels.
2. Add the leaf ID to the family map and the ordered module list in
   [global_graph.mk](../mk/global_graph.mk). Provide a matching source manifest
   in [mk/modules](../mk/modules), a README and a standalone Make entry point.
   Follow [AGENTS.md](../AGENTS.md) for naming, lifecycle and test rules.
3. Include public headers directly. List new public APIs in the root and module
   documentation. Refresh the umbrella manifest if its supported surface changes.
4. Add focused tests and check the full runner. Refresh family indexes with
   `python tools/module_families.py --write-indexes` and the dependency graph
   with `python tools/audit_direct_includes.py --write-module-dependency-graph`.
   Confirm flat and grouped selectors produce identical archive members and
   unrelated modules stay out of focused builds.
