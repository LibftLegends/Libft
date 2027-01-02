# Engine/Streaming

Build with `make Engine/Streaming` and run `make test-Engine-Streaming`.
Include [streaming.hpp](streaming.hpp). The library manages a bounded set
of regions. The host chooses how to read, generate, store and discard each
payload. A side-scroller can keep Z at zero. A 3D world can use all axes.

## Region and prefetch

- `ft_region_key` is a signed XYZ address. `stream_region_at` divides by
  positive cell extents with floor rounding, including negative positions.
- `stream_predict` converts signed velocity per tick and a lookahead in
  ticks to a capped signed lead in cells, rounding outward on each axis.
- `ft_region_window` combines center, nonnegative radius and signed lead.
  The lead extends one end per axis. The original window remains covered.

## Streaming and ownership

Give an `ft_region_pool` a fixed zero-initialized array of `ft_region_slot`
and an `ft_region_provider` containing a borrowed context, load, optional
save, unload and optional wake callbacks. `ft_region_transfer` receives
the payload slot and its key. Keep all storage and callbacks alive and
stationary until draining finishes and workers have joined. Each slot
has an atomic `ft_region_phase`. Do not modify its fields directly.

```cpp
ft_region_slot slots[15]{};
ft_region_pool pool{slots, 15, {context, load, save, unload, nullptr}};
ft_region_window window{{0, 0, 0}, {1, 1, 0}, {2, 0, 0}};
ft_bool complete = FT_FALSE;
int32_t status = stream_step(pool, &window, 3, complete);
```

Use `stream_validate_target` to check a window and pool without changing
any slot. A null target here only validates the pool. To start draining,
pass a null target to `stream_step`.

Call `stream_step` on one owner thread each update. It reconciles the
latest target, drops obsolete requests, evicts excess regions, then requests
the center, core and predicted fringe in that order. Overlap stays resident.
A budget unit permits one load request, save or unload. Polling, scanning
the slot table and cancelling unclaimed work cost no units. A zero budget
can publish finished work. The budget limits transfers, not CPU time.
Keep the table proportional to the working set. Membership checks use
linear scans and filling a cold window can take quadratic work.

A null wake callback loads synchronously. For background loading, supply
a nonblocking wake signal for a host worker that drains
`while (stream_work_one(pool)) {}` each time it wakes. Use a latched
signal or a job queue to avoid missed wakes. Only this worker entry point
is safe alongside owner operations. Keep the provider immutable. The
load callback must touch only its assigned payload or synchronized data.
The worker owns the slot until publishing its result. A new target can
cancel queued jobs but cannot steal an in-flight slot. The next step
collects the result and releases stale payloads. Treat a missing region as
unavailable until `stream_find` returns success. Never retain a payload
reference across owner steps. Pass a null target until complete to release
everything. Stop and join workers before destroying the table.

Several workers may call `stream_work_one` concurrently. Each call scans
from the first slot and atomically claims at most one queued load. A false
result means this call claimed nothing. Other workers can still be loading.
Use the owner's `complete` output to check whether a drain has finished.
The [lifetime test](../../../Test/Reference/test_region_lifetime.cpp) shows
a condition variable with a pending count so a wake arriving while workers
are busy stays available when they next wait.

## Persistence

Use `stream_mark_dirty` after editing a resident payload. `stream_flush`
writes dirty slots without unloading them. Check the return status before
reading `complete`. A successful flush with `complete` set means all resident
edits are saved. Loads can still be queued or running at that point.

Eviction saves first. An
unsuccessful save leaves the slot dirty and resident. A failed unload
leaves it resident and a successful save is never repeated without a new
edit. Callbacks return exact Libft statuses and must leave the previous
payload intact on failure. A failed load must clean up partial work. Retry
with another step. If no save callback exists, marking dirty fails. Games
with an authoritative world journal can instead stream immutable data and
apply the journal on use.

## Simulation

`ft_region_policy` sets full and near distance thresholds in cells, then
nondecreasing near, far and dormant intervals in ticks. Full detail runs
each tick. `stream_simulation_due` uses maximum axis distance and logical
residency to select an `ft_region_detail`. An unloaded actor is dormant.
The `ft_region_update` result gives zero ticks when deferred, otherwise all
elapsed ticks since the last committed update. Advance the saved timestamp
only after successful work. Keep distant progress in game state independent
of streamed geometry. Use logical residency for deterministic replays.
