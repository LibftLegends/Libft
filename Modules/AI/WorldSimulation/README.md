# AI/WorldSimulation

ai_population_step applies signed growth to each distant ft_population over a coarse interval. It then applies each ft_population_flow in order, limiting migration by available individuals and destination capacity. Use a fixed interval for reproducibility. A group can receive and send migrants in the same interval. Invalid routes leave all populations unchanged.

See [world_simulation.hpp](world_simulation.hpp) for signatures. Build with `make AI/WorldSimulation` and run `make test-AI-WorldSimulation`.

## Catching up an unloaded region

Use `ai_population_catch_up` when a region should reach the same population
after sleeping as it would with one update per tick. The function applies
growth and ordered migration for each pending tick. With no migration
routes, it combines the growth calculation into one operation.

For example, start with five residents at capacity, add one per tick and
move two per tick into an empty region with room for twenty. After four
ticks, eight residents have migrated because each departure makes room
for more growth. A single coarse `ai_population_step` over four ticks
moves only the initial five.

Keep a single `uint64_t last_tick` alongside each network of connected
regions. Initialize it to the tick represented by the population data.
Store it separately from both arrays. Pass an absolute target tick and
the maximum number of ticks to replay this call.

```cpp
int32_t status = ai_population_catch_up(groups, group_count, flows,
    flow_count, world_tick, 7, last_tick);
```

On success, `last_tick == world_tick` means the network is ready. Otherwise
keep the updated populations and cursor and resume on the next work slice.
A zero budget only validates. A backwards target or invalid route leaves
the cursor and populations unchanged. Keep growth, capacity and routes
fixed across the replay. If an event changes them, catch up to the event
boundary before applying it.

Use `stream_simulation_due` to decide when to wake the network. Finish any
pending slices before handing it back to full simulation. The
[reference check](../../../Test/Reference/test_ai_population_catch_up.cpp)
compares all four region detail levels against a per-tick simulation.
