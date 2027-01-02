# Engine/World

ft_world_runtime borrows one region pool, journal, actor set, task queue and clock. Set updating false. On the owner thread call world_step with a position, velocity, tick delta and separate region and task budgets. It validates the target, retires outgoing actors, streams terrain, reconstructs arrivals and runs due actions. Complete means the region window has settled. Simulation continues while loading.

## Recovery and shutdown

Check the status before using `complete`. Success commits the scaled time
even when the region window is incomplete. A settled window can still
have background tasks waiting to run or results waiting for collection.

On failure, both the tick count and fractional remainder stay unchanged.
Successful transfers, journal edits and tasks stay committed. Fix the
cause and retry the failed call with the same delta. A worker error can
arrive on a later step, even with a zero job budget. Retry the delta of
the step that reported the error. Replaying an earlier successful step
would advance time twice. Callbacks that return errors must tolerate retry.

The [recovery test](../../../Test/Reference/test_world_traversal.cpp)
dispatches a job at tick one and collects its failure after travelling.
The next attempt reuses the loaded region and the saved actor record.

Before shutdown, stop dispatching and join workers. Collect completed
tasks with `schedule_run(world.tasks, world.clock.ticks, 0)`. Handle any
reported failures and cancel unwanted task IDs before releasing their
contexts. Call `world_drain` until it succeeds with `complete` set. It
retires actors and saves dirty regions while preserving the task queue,
clock and journal. Save the journal with `world_snapshot` and retain the
clock separately. Do not reenter the runtime from callbacks.

See [world.hpp](world.hpp) for signatures. Build with `make Engine/World` and run `make test-Engine-World`.

## Indexed worlds

For many actors, attach both indexes before stepping. In this example the caller supplies one link per actor and one per journal slot. The world borrows these arrays until detachment. Recompile all consumers when upgrading because ft_actor_set and ft_world_journal grew.

```cpp
int32_t index_world(ft_world_runtime &world, ft_actor_link *actors, ft_edit_link *edits)
{
    int32_t status = actor_index(world.actors, actors, world.actors.count);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = world_index(world.journal, edits, world.journal.capacity);
    if (status != FT_ERR_SUCCESS)
        (void)actor_index(world.actors, nullptr, 0);
    return (status);
}
```

Use actor_relocate to move indexed actors. Keep callback effects independent of roster order. For a fixed snapshot sequence, the [traversal check](../../../Test/Reference/test_world_traversal.cpp) compares every live actor against the expected window each tick and every saved value between indexed and linear runs. Use [the population check](../../../Test/Reference/test_world_population.cpp) to exercise a much larger roster.
