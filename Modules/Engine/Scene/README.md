# Engine/Scene

[scene.hpp](scene.hpp) provides a single-threaded `ft_scene_manager` that
owns one active scene and holds one pending scene ID. The game decides
when a replacement can become visible. The [example](../../../Examples/engine_scene/main.cpp)
starts in a menu, enters a level on a button press and handles a missing scene.

```sh
make -j1 Engine/Scene
g++ -std=c++17 Examples/engine_scene/main.cpp build/features/Engine/Scene.a -pthread -o build/scenes
./build/scenes
make -j1 test-Engine-Scene
```

## Ownership and callbacks

Call `initialize(callbacks, context)` and check its result. The manager
copies `ft_scene_callbacks`. Keep the borrowed context alive through the
last release, including after a move. All callbacks run synchronously
and must be `noexcept`.

- `create(context, scene_id, scene)` receives a null output. On success
  supply a fully initialized, uniquely owned scene. On failure leave
  the output null or return partial state safe for release. The manager
  rejects null success and aliases of the active scene. Never share an
  owned scene between managers.
- `release(context, scene)` cleans up the scene and all local objects.
  The game chooses the matching deallocator and handles cleanup diagnostics.
- `update(context, scene, tick, requested_id)` receives a Simulation tick
  and a zero request. Set a nonzero ID to request a change after the
  callback succeeds. An update error discards its request. The game owns
  rollback of any changes it made inside the scene.
- Optional `present(context, scene)` receives a read-only view. A headless
  manager skips this callback. Both `update` and `present` require an
  active scene and propagate callback failures.

## Transition boundary

1. Call `request(id)` with a nonzero ID. Identical pending requests coalesce.
   A different request returns `FT_ERR_ALREADY_EXISTS` and keeps the first.
   Use `cancel()` to discard the request. Requesting the active ID restarts it.
2. Call `commit()` at startup and at the desired update boundary. An empty
   request is a successful no-op. Creation sees the old active scene. On
   failure, the manager releases partial state and retains the old scene
   and pending ID for retry or cancellation.
3. On success the new scene becomes active, the request clears and the
   manager releases the previous scene. `active_id()` and `pending_id()`
   report the current IDs throughout dispatch. Zero means absent.

During callbacks, mutations and nested dispatch return `FT_ERR_INVALID_STATE`.
Never delete the manager during a callback. As with other Engine owners,
initializing a live manager or using a fresh or destroyed manager for an
ordinary operation triggers the lifecycle guard.

`destroy()` discards pending work and releases active state exactly once.
`move(source)` replaces the destination, transfers callback bindings,
active ownership and pending ID, and leaves the source destroyed. A
destroyed source propagates its state and a fresh source aborts.

Connect `update` and `commit` to the corresponding [Simulation](../Simulation/README.md)
phases so hashes see the committed scene. Returning a failed commit to
Simulation stops that clock. Handle recoverable errors in the game callback
when the current scene should continue running. Persist scene IDs and local
state alongside the game's own snapshots.
