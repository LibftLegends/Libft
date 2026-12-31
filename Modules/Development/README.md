# Development

Development tools are optional. Link a selected feature archive from a
development executable. The default release aggregate excludes these tools.
Debug and test aggregates include them. Use the feature headers directly.

[Inspector](Inspector/README.md) reads named gameplay properties at tick
boundaries. Run `make -j1 Development/Inspector` to build it and
`make -j1 test-Development` to run the registered development checks.

[Replay](Replay/README.md) records and verifies persistent simulation checkpoints
using a game-owned state schema. Build with `make Development/Replay`.

[Scenario](Scenario/README.md) runs ordered inputs and typed checks on a
fresh simulation from C++ arrays or a bounded version 1 scenario file. Build with `make -j1 Development/Scenario`.

[Profiler](Profiler/README.md) collects integer durations and missed budgets by phase.

[Capture](Capture/README.md) copies completed frames for headless comparisons and export.

[Validation](Validation/README.md) checks versioned asset records, paths and dependencies before host file checks.

[Documentation](Documentation/README.md) exposes indexed and named feature lookup from the build manifests.

[Project](Project/README.md) creates standalone games and imports sprites
with an optional Python CLI. It adds no runtime dependency.

## 2D platformers

[AssetPipeline](AssetPipeline/README.md)
