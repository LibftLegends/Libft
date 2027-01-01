# Engine

[Core](Core/README.md) runs callbacks in a fixed order. The caller chooses
the services, owns their lifetime and may supply the outer loop. The engine
does not create threads, open a window or load a gameplay module.

Start with [the headless example](../../Examples/engine_core/main.cpp).
Run `make Engine/Core` to build the feature with its Libft dependencies.
`make Engine` builds the parent module archive. `make test-Engine` selects
the engine tests in the shared runner.

- [Engine/WorldTime](WorldTime/README.md) — Advance a caller-owned ft_world_clock with world_advance.
- [Engine/Origin](Origin/README.md) — Store absolute positions in ft_world_point in integer subunits.
- [Engine/WorldPartition](WorldPartition/README.md) — ft_partition defines cell size, load radius, lookahead ticks and maximum lead.
- [Engine/Persistence](Persistence/README.md) — Give ft_world_journal a caller-owned ft_world_edit array and count zero.
- [Engine/Scheduler](Scheduler/README.md) — Give ft_task_queue zero-initialized ft_scheduled_task slots.
- [Engine/EntityStreaming](EntityStreaming/README.md) — Give ft_actor_set a fixed roster of ft_world_actor records with unique nonzero IDs and game callbacks.
- [Engine/World](World/README.md) — ft_world_runtime borrows one region pool, journal, actor set, task queue and clock.

- [Engine/ResourceStreaming](ResourceStreaming/README.md) — Use one stationary ft_asset_request per in-flight asset.
- [Engine/LOD](LOD/README.md) — Pass a near-to-far array of ft_detail_band and a per-object level initially SIZE_MAX.

- [Engine/Environment](Environment/README.md) — climate_transition interpolates two ft_climate samples.

## World streaming

[Engine/Streaming](Streaming/README.md) manages 2D and 3D region windows. Games supply storage and callbacks, choose synchronous or background loading and decide what distant actors simulate. Build with `make Engine/Streaming` and run `make test-Engine-Streaming`.

## Game objects

[Entity](Entity/README.md) lets a game refer to actors by stable ID or
checked handle while retaining ownership of stats and spatial data.
The [example](../../Examples/engine_entity/main.cpp) reuses an actor slot
at the end of an update. Run `make test-Engine-Entity` to check the registry.

## Spawning from defaults

[Prefab](Prefab/README.md) combines versioned fields and explicit overrides
with an entity handle and an optional cached asset. Run the
[patrol example](../../Examples/engine_prefab/main.cpp) with `make Engine/Prefab`
and check the feature with `make test-Engine-Prefab`.

## Gameplay events

[Event](Event/README.md) delivers queued gameplay events in subscription
order. Try the [door and HUD example](../../Examples/engine_event/main.cpp)
and run `make test-Engine-Event`.

## Scene transitions

[Engine/Scene](Scene/README.md) commits scene changes at a game-defined
boundary. Try the [menu to level example](../../Examples/engine_scene/main.cpp)
with `make Engine/Scene` and run `make test-Engine-Scene`.

## Asset ownership

[Resource](Resource/README.md) owns cached assets and checks live handles.
The [menu atlas](../../Examples/engine_resource/main.cpp) shows how to bind
one asset to another. Use `make Engine/Resource` and `make test-Engine-Resource`.

## Action input

[Input](Input/README.md) maps keyboard, mouse, controller and touch buttons
to actions. Feed events or sample held controls, then submit to Simulation
before advancing time. Build with `make Engine/Input` and check with
`make test-Engine-Input`. See the [menu example](../../Examples/engine_input/main.cpp).

## Shared 2D and 3D hierarchies

[Transform](Transform/README.md) stores position, rotation and scale on
three axes. Planar and spatial objects share handles and parent links.
Use `make Engine/Transform` and `make test-Engine-Transform`. The
[lantern example](../../Examples/engine_transform/main.cpp) uses the
standalone feature without Core or Simulation.

## Fixed-time updates

[Simulation](Simulation/README.md) runs zero or more game ticks per frame
using integer nanoseconds. Use `make Engine/Simulation` to build it and
`make test-Engine-Simulation` for its tests. See [the combined example](../../Examples/engine_simulation/main.cpp).

[simulation.hpp](Simulation/simulation.hpp) defines the clock and its data.

- `ft_simulation` accepts `initialize`, `move` and `destroy`. Use `submit`,
  `advance`, `step`, `set_paused` and `completed_ticks` for live play.
  Use `capture`, `restore` and `replay` at tick boundaries.
- `ft_simulation_config` defines rate, seed and content version.
  `ft_simulation_callbacks` connects `ft_simulation_phase` functions,
  optional state hashing and a recorder.
- `ft_simulation_tick` supplies an index, settings and `ft_simulation_actions`.
  `ft_simulation_snapshot` preserves the schedule and pending input.
  `ft_simulation_record` stores one tick and optional hash.
  `ft_simulation_difference` reports a replay mismatch.

## Core API

[engine.hpp](Core/engine.hpp) defines the following types.

- `ft_engine_callback` receives the engine, the borrowed context and the
  zero-based tick. Return an explicit status. Callbacks must be `noexcept`.
- `ft_engine_callbacks` holds optional `poll`, required `update` and optional
  `present` callbacks. Value-initialize this table before assigning fields.
- `ft_engine` copies the callback table on `initialize`. Use `step` for one
  tick, `run(limit)` for a bounded batch or `run()` until a stop or error.
  `completed_steps` counts committed updates and `is_stopped` reports whether
  dispatch has ended. `request_stop` ends the loop at the next safe point.
  `move` transfers the runner between calls. `destroy` detaches callbacks
  and releases the borrow.

See [Core](Core/README.md) for stop points and failure behavior.

## Regression checks before adding another engine feature

Use named `FT_TEST` cases in focused files under `Test/Test`. Follow
[AGENTS.md](../../AGENTS.md) for lifecycle rules and the shared abort helper.
Start from the public contract and cover each applicable row below. Record
the behavior and the resulting state, including which callbacks ran.

| Area | Evidence to collect |
| --- | --- |
| Lifecycle | Check every ordinary operation on fresh and destroyed receivers, failed setup and retry, double initialization, repeated destruction and automatic cleanup. |
| Ownership | Exercise each source and destination state, self-move, reuse after transfer, borrowed targets and cleanup after partial failure. |
| Dispatch | Force failure at each callback, reject reentry and teardown during dispatch, check exact order, early stop, first failure and successful restart. |
| Boundaries | Check zero, exact limits, adjacent inputs, overflow and whether invalid operations preserve state. Include allocation failures when the feature allocates. |
| Determinism | Compare manual and scheduled runs, uneven frame sizes, long runs, checkpoint restoration, corrupt records and the first divergent tick. |
| Integration | Use real neighboring features and public headers. Check that the standalone archive excludes unrelated features. |

Run the feature target, `make test-Engine` and the existing full tester.
Compare counts with the previous baseline and note platform exclusions.
Use `FT_TEST_HIDE_SUCCESSFUL=1` for direct tester invocations. Keep a
minimal reproducer for fixes and report any intermittent failures.

The Core and Simulation move tests distinguish fresh, destroyed, failed
initialization, running, stopped or paused, and failed dispatch. The
[frame tests](../../Test/Test/test_engine_simulation_frames.cpp) check
the interaction between frame completion and committed simulation ticks.
The separate [clock reference](Simulation/README.md#checking-the-clock)
checks the public release build against exact arithmetic.
