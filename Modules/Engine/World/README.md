# Engine/World

ft_world_runtime borrows one region pool, journal, actor set, task queue and clock. Set updating false. On the owner thread call world_step with a position, velocity, tick delta and separate region and task budgets. It validates the target, retires outgoing actors, streams terrain, reconstructs arrivals and runs due actions. Complete means the region window has settled. Simulation continues while loading.

On failure the clock stays put. Already successful transfers and tasks remain committed. Retry with the same delta. Do not reenter from callbacks. Stop scheduling and join workers, then call world_drain until complete to retire actors and save dirty regions. Persist the journal with world_snapshot. Tasks, time and the journal remain available for reuse.

See [world.hpp](world.hpp) for signatures. Build with `make Engine/World` and run `make test-Engine-World`.
