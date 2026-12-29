# Development/Scenario

[scenario.hpp](scenario.hpp) drives a fresh fixed-step simulation from a
borrowed, versioned C++ fixture. Load the same fixture from a file with
[scenario_file.hpp](scenario_file.hpp). The [example](../../../Examples/development_scenario/main.cpp)
uses [Physics/Character](../../Physics/README.md) to check movement and
collision with a thin wall. Only the example depends on Physics. Run these commands from the checkout root.

```sh
make -j1 Development/Scenario Physics/Character
mkdir -p build/bin
g++ -std=c++17 Examples/development_scenario/main.cpp build/features/Development/Scenario.a build/features/Physics/Character.a -pthread -o build/bin/libft
./build/bin/libft scenario run player_cannot_walk_through_wall --seed 42 --json
./build/bin/libft scenario run --file Examples/development_scenario/player_cannot_walk_through_wall.yaml --json
make -j1 test-Development-Scenario
python3 Test/Reference/test_development_scenario_cli.py
```

Append `--no-motion` or `--no-wall` to reproduce a deliberate failure.
The example binds the collision_test scene. A file supplies the seed unless
explicitly overridden with `--seed`. The seed is passed to Simulation.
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

## Loading a scenario file

Use the [wall fixture](../../../Examples/development_scenario/player_cannot_walk_through_wall.yaml)
as a template. The host reads a counted byte span and calls
`development_parse_scenario(text, length, schema, storage, output, error_line)`.
Parsing invokes no gameplay callbacks. Run the fixture only on success.

1. Supply an `ft_scenario_schema` for one scene, tick rate and content
   version. Bind each action name to a distinct ID from 0 through 63.
   Bind each entity and property pair to its Inspector kind.
2. Keep the schema strings and `ft_scenario_storage` alive and unchanged
   through the run and any diagnostics. The fixture borrows these objects.
   Reusing the storage after a successful parse invalidates the old fixture.
3. On failure the previous storage and output remain unchanged. Read
   `error_line` for the one-based input line. Zero indicates an error
   without a source line. For a failed gameplay check use the corresponding
   index in `storage.check_lines`.

Version 1 accepts a restricted YAML layout. Supply all nine root keys shown
in the example exactly once. Use one inline map per list item with two
leading spaces and a dash, or an explicit `[]` for an empty list. Use plain
ASCII identifiers of up to 63 characters. Start with a letter or underscore.
Digits, dots and hyphens are also allowed after the first character.
Use `pressed` and `released` for actions. Bounds must match the property
kind. Keep actions and checks in tick order within each list.

Files can contain up to 65,536 bytes, 512 actions and 256 checks over
1 to 1,000,000 ticks. Use unsigned decimal seeds from 0 to 18446744073709551615.
The example reports a source line and a shell replay command on a failed
range check. Prefix a path beginning with two dashes with `./`.
