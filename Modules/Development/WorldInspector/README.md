# Development/WorldInspector

Call inspect_world from the owner thread to snapshot counts in ft_world_report without touching in-flight payloads. Detached actors are still active despite lacking a resident region. Use this after a streaming update to find missed retirements.

See [world_inspector.hpp](world_inspector.hpp) for signatures. Build with `make Development/WorldInspector` and run `make test-Development-WorldInspector`.
