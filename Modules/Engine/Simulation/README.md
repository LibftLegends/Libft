# Engine/Simulation

[simulation.hpp](simulation.hpp) provides a fixed-rate clock that advances
only when the caller asks. It does not read the wall clock or allocate a
history buffer. Use it alone or drive it from an [Engine/Core](../Core/README.md)
update. The [example](../../../Examples/engine_simulation/main.cpp) feeds
three frames of 5, 35 and 10 ms into a 100 Hz simulation, then replays
the five resulting ticks and verifies the player position.

From the Libft root on Linux, run the following commands.

```sh
make Engine/Simulation Engine/Core
g++ -std=c++17 Examples/engine_simulation/main.cpp build/features/Engine/Simulation.a build/features/Engine/Core.a -pthread -o build/simulation-example
./build/simulation-example
make test-Engine-Simulation
```

## Starting a simulation

Value-initialize `ft_simulation_callbacks` with `{}`. Set `update` and any
optional callbacks. Pass `ft_simulation_config{tick_rate, seed, content_version}`,
the callbacks and a borrowed context to `ft_simulation::initialize`.
The rate is an integer from 1 through 1,000,000,000 ticks per second.
The game assigns a content version for its rules, assets and action IDs.
The seed is data for the game. Keep the actual random streams in game state.

```cpp
ft_simulation simulation;
ft_simulation_callbacks callbacks = {};

callbacks.update = move_player;
int32_t status = simulation.initialize({60U, 42U, 1U}, callbacks, &player);
if (status != FT_ERR_SUCCESS)
    return (status);
status = simulation.advance(elapsed_nanoseconds, 8U);
```

Keep the simulation alive between frames. Handle each returned status and
call `destroy()` before releasing the context. See the example for teardown.

## Clock and actions

- `advance(elapsed_nanoseconds, maximum_ticks)` adds elapsed time and
  executes at most the specified number of ticks. A zero budget queues
  the time. Pass zero elapsed time to drain existing work.
- `ft_simulation_snapshot::fraction` is the fractional part of a tick in
  billionths, always less than `FT_SIMULATION_SECOND`. For interpolation
  divide it by 1,000,000,000 after catching up. Keep visual calculations
  out of the game rules. `pending_ticks` counts whole ticks still waiting to run.
- `set_paused(FT_TRUE)` freezes both elapsed time and backlog processing.
  Paused frame time is discarded. `step()` still runs one tick and consumes
  one queued tick if available. `completed_ticks()` returns the next tick
  index. Tick zero is the first update.
- `submit` accepts an `ft_simulation_actions` value with 64 bit positions
  assigned by the game. The last held mask wins. Press and release masks
  accumulate until the next successful tick, then clear. Multiple edges
  for the same bit in one tick coalesce. A press and a release can both
  be present. Submitting during a pause queues input for the next tick.
  Newly submitted input applies to the next tick even if it is overdue.
  For tick-specific input use single steps or recorded actions.

Every `ft_simulation_phase` receives the same immutable `ft_simulation_tick`
with the index, configuration and actions. One tick runs input, update,
physics, events and commit in that order, skipping absent phases. A game
can stage structural edits until commit. After commit the optional
`state_hash` callback observes game state. The clock then advances and
the optional `record` callback receives a borrowed `ft_simulation_record`.
Copy the record before the callback returns. Presentation belongs outside
this sequence and can run once after several ticks.

## Checkpoints and replay

1. Call `capture` between ticks and save the resulting `ft_simulation_snapshot`
   alongside your game data and random stream states. The snapshot holds the
   clock, pending actions, settings, format version and pause state.
2. Keep the ordered records. Each includes its version, tick and optional
   game-provided state hash. Hash canonical values in stable order. Exclude
   addresses, padding, wall time and presentation.
3. Restore your own game data, then call `restore` with a compatible snapshot.
   A fresh instance must first be initialized with matching settings and
   the desired callback bindings. No callback or host pointers are stored
   in the record or snapshot. For files encode fields explicitly.
4. Call `replay` once per record in tick order. It uses recorded actions,
   consumes a pending tick when available and skips the recording callback.
   It does not reproduce original frame timing. The runner copies the record
   before dispatch so callbacks can reuse the original storage. A missing hash callback
   for a checked record is a configuration error. On a hash mismatch,
   `ft_simulation_difference` receives the first divergent tick and expected
   and actual hashes. Other outcomes leave the difference unchanged.

Exact results require the same game logic, initial state, action assignments
and deterministic callbacks. The clock cannot guarantee matching floating
point behavior across platforms. The game owns snapshot storage, revision
metadata, field-level diagnostics and any action payloads beyond bit masks.

## Failures and lifetime

Invalid configuration, incompatible records, out-of-order ticks, malformed
snapshots and overflow are rejected before dispatch. Invalid restore leaves
the prior state intact. An error in a phase stops that tick and all later
ticks. Earlier successful ticks remain committed. Callback writes to the
borrowed context cannot be rolled back by the clock. After a phase failure
or replay mismatch, restore both game and simulation from a known checkpoint,
or destroy and initialize again. Capture is disabled while failed.

Use one thread per instance. During a callback only `completed_ticks` is
intended for observation. Reentrant dispatch, capture, restore, input changes,
pause changes, destruction and moves between objects are rejected.
Do not delete the instance from a callback. `move` transfers the clock,
callbacks, borrowed context and failure status. The source becomes destroyed.
Repeated destruction is safe. Fresh or destroyed instances abort on ordinary
operations. See [AGENTS.md](../../../AGENTS.md) for the lifecycle rules.

## Checking the clock

Run `make test-Engine-Simulation` for the registered regression tests.
The Linux CI job also runs an independent reference check. To repeat it,
build `Engine/Simulation` and run these commands from the Libft root.

```sh
g++ -std=c++17 -Wall -Wextra -Werror Test/Reference/test_engine_simulation_clock.cpp build/features/Engine/Simulation.a -pthread -o build/simulation-clock
python3 Test/Reference/test_engine_simulation_clock.py | ./build/simulation-clock
```

The Python generator uses a fixed seed and arbitrary-precision integers.
It calculates elapsed nanoseconds multiplied by the rate before division.
The C++ checker compares 500 advances at each of 116 rates, including
zero work budgets and inputs close to the 64-bit limit. It compares
return status, callback count, completed ticks, backlog and fractional
time, and fails on an incomplete stream. These 58,000 comparisons are
separate from the registered test count.
