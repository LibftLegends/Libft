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

- [Development/HotReload](HotReload/README.md) — Start ft_live_asset with a provider, nonzero ID, null payload and zero revision.
- [Development/WorldInspector](WorldInspector/README.md) — Call inspect_world from the owner thread to snapshot counts in ft_world_report without touching in-flight payloads.
- [Development/PerformanceBudget](PerformanceBudget/README.md) — check_budget compares ft_frame_cost measurements with inclusive limits.
- [Development/ScenarioBuilder](ScenarioBuilder/README.md) — Start an ft_scenario_builder with empty action storage and a fixed duration.
- [Development/Headless](Headless/README.md) — headless_advance turns held-action masks into fixed simulation ticks without a display or clock.
- [Development/Regression](Regression/README.md) — compare_frame compares game digests and packed pixels.
- [Development/AssetValidation](AssetValidation/README.md) — validate_asset_content validates IDs, paths and dependencies before opening assets.

## 2D platformers

[AssetPipeline](AssetPipeline/README.md)
