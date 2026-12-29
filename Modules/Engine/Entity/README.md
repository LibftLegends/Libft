# Engine/Entity

Use [ft_entity_registry](entity_registry.hpp) when game objects need to
refer to each other across updates. It works with ordinary game classes,
arrays or a mix of both. It has no renderer, spatial or simulation dependency.
The [example](../../../Examples/engine_entity/main.cpp) keeps movement and
health in a game-owned array and replaces a defeated actor after an update.

## Identity and lifetime

Call `initialize(capacity)` once per scene or world. The registry allocates
one table up front. Zero capacity returns `FT_ERR_INVALID_ARGUMENT`. The
capacity must be below UINT32_MAX and the allocation must fit PTRDIFF_MAX
bytes. Larger requests return `FT_ERR_OUT_OF_RANGE`. An allocation failure
returns `FT_ERR_NO_MEMORY`. After any of these failures, retry initialization
or destroy the registry.

- `create(stable_id, handle)` registers a nonzero game-assigned 64-bit ID.
  Duplicate IDs return `FT_ERR_ALREADY_EXISTS`, even at capacity. Otherwise
  a full registry returns `FT_ERR_FULL`. Generation exhaustion returns
  `FT_ERR_OUT_OF_RANGE`. Generations never wrap.
- Save stable IDs. After loading, use `find(stable_id, handle)` to rebuild
  references. Both create and find reject zero with `FT_ERR_INVALID_ARGUMENT`.
  Missing IDs return `FT_ERR_NOT_FOUND`.
- Use `resolve(handle, stable_id)` before indexing game storage with a cached
  handle. A stale, foreign or empty handle returns `FT_ERR_NOT_FOUND`.
  Failed calls leave output arguments untouched. A live index stays fixed
  until removal. Initialize game data each time an index is reused.
- `size()` counts live entities, including pending removals. The registry
  never frees game-owned data. `destroy()` invalidates all handles and is
  safe to repeat. `move(source)` replaces the destination and transfers
  live handles and pending removals. A destroyed source propagates its state.
  Ordinary queries and updates require an initialized registry.

## Updating a world

Use the registry on one thread. Keep it alive throughout each synchronous
`visit(callback, context)`. The callback receives the borrowed context,
stable ID and current handle once per live actor. A null callback returns
`FT_ERR_INVALID_ARGUMENT`. Iterate in a game-defined order if ordering affects
your rules. A removal fills the gap in the visit list with the last actor.

Call `defer_remove(handle)` during or outside a visit. Repeated requests
coalesce. Invalid handles return `FT_ERR_NOT_FOUND`. A callback error stops
the visit, returns that error and cancels only requests added by this visit.
Changes to game data remain the caller's responsibility. During a visit,
queries and removal requests are allowed. Creation, nested visits, commit,
cancel, destruction and moves between registries return `FT_ERR_INVALID_STATE`.

With [Simulation](../Simulation/README.md), visit in update and call
`commit()` after events. Pending actors remain visible until commit.
Create replacements after commit. Use `cancel()` to discard all pending
removals if abandoning the tick.

After initialization the registry performs no further allocations.
Resolution takes constant time. Visits scale with live count. Creation,
lookup and removal use chained hash buckets and can take linear time
when many IDs collide. Commit walks only the pending list and the bucket
chains needed to unlink those entries.

## Verification on Linux

Run from the repository root. The independent reference checks 100,000
seeded operations against a flat table, including moves and slot reuse.

```sh
make -j1 Engine/Entity
g++ -std=c++17 Examples/engine_entity/main.cpp build/features/Engine/Entity.a -pthread -o build/entity-example
./build/entity-example
g++ -std=c++17 Test/Reference/test_engine_entity_registry.cpp build/features/Engine/Entity.a -pthread -o build/entity-reference
./build/entity-reference
make -j1 test-Engine-Entity
```
