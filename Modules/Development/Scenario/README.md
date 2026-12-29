# Development/Scenario

[scenario.hpp](scenario.hpp) drives a fresh fixed-step simulation from a
borrowed, versioned C++ fixture. The [example](../../../Examples/development_scenario/main.cpp)
uses [Physics/Character](../../Physics/README.md) to check movement and
collision with a thin wall. Only the example depends on Physics. Run these commands from the checkout root.

```sh
make -j1 Development/Scenario Physics/Character
mkdir -p build/bin
g++ -std=c++17 Examples/development_scenario/main.cpp build/features/Development/Scenario.a build/features/Physics/Character.a -pthread -o build/bin/libft
./build/bin/libft scenario run player_cannot_walk_through_wall --seed 42 --json
make -j1 test-Development-Scenario
python3 Test/Reference/test_development_scenario_cli.py
```

Append `--no-motion` or `--no-wall` to reproduce a deliberate failure.
The example supports this one scenario. The seed is passed to Simulation.
This fixture needs no random draws. Exit 0 indicates success, 1 indicates
a gameplay or runtime failure and 2 indicates incorrect usage. JSON schema
version 1 includes a replay command on range failure.

## Running a fixture

Call `development_run_scenario(scenario, game, result)` on the simulation
thread. Keep fixture storage immutable throughout execution. The runner
allocates no fixture storage and leaves cleanup of game state to the caller.

- Set `ft_scenario.version` to `FT_SCENARIO_VERSION`. Provide nonempty name
  and scene strings, a simulation configuration and a positive tick count.
  Supply actions and checks in separate arrays ordered by nondecreasing
  zero-based tick index. Empty arrays may use null pointers.
- `ft_scenario_game` binds a borrowed game context, setup function, Simulation
  callbacks, Inspector source and a mask of supported action IDs. Setup
  resets the game for the requested scene and validates game-specific
  configuration. Bind the reader only when checks are present. Structural
  errors are rejected before setup. Callback failures stop the run and
  propagate unchanged. The runner does not roll back game mutations.
- `ft_scenario_action` changes the held state of one action ID from 0 to 63
  before the named tick. All start released. Repeated states generate no edges.
  Same-tick transitions apply in array order. A tap can set both edge bits.
- `ft_scenario_check` reads a named property after the named tick commits.
  Bounds are inclusive, finite and of the same Inspector kind. Integers
  retain full precision. A type or range mismatch returns `FT_ERR_INVALID_STATE`.
- `ft_scenario_result` records completed ticks and passed checks. The first
  failed check points into the caller's fixture. Keep that storage alive
  while reading the diagnostic. The actual value is unset on a reader error.
  Failure at check tick 0 means one tick completed.

Unsupported versions and unbound actions return `FT_ERR_CONFIGURATION`.
Malformed arrays, names, bounds and ticks return `FT_ERR_INVALID_ARGUMENT`.
This API runs in-memory fixtures. Persist stable IDs and data separately
and rebind functions locally when loading.
