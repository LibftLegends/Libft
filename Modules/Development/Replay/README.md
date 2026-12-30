# Development/Replay

Build with `make Development/Replay`. Include [replay.hpp](replay.hpp)
and link `build/features/Development/Replay.a`. Its only feature dependency
is Engine/Simulation. Run `make test-Development-Replay` for the
[registered checks](../../../Test/Test/test_development_replay_bundle.cpp).
The release aggregate remains independent of Development.

## Adding a game

Use [Lanterns](../../../Test/Reference/test_lanterns_replay.cpp) for a
complete example with scene changes. The [Vault adapter](../../../Examples/beacon_vault/replay.cpp)
also supports existing files and custom input from the command line.

1. Choose a stable nonzero binding ID for the game's callback set and a
   nonzero rules revision. Change the revision when the action mapping,
   field order, encoding or rules become incompatible. Never reuse a
   binding ID for another game. The simulation provides the tick rate,
   content version and seed. The seed alone cannot restore a random stream.
2. Describe 1 to 32 ordered fields. Give each a stable entity and field
   name for diagnostics. Store unsigned values up to the inclusive maximum.
   For signed 32-bit coordinates use a nonzero origin and store the value
   plus that origin. The encoded range must fit in 32 bits. For example,
   encode [-775, 775] with origin 775 and maximum 1550.
3. Put mutable random stream state in the final fields and set `streams`
   to the number of these words. Include every word needed to resume the
   generator. The host owns the layout and restores the stream before the
   first tick. Neither callback addresses nor raw object bytes belong here.
4. Bind a context, a read-only capture callback that fills exactly `count`
   words and a restore callback that validates game invariants before use.
   Keep the schema stable for the whole run. The caller owns the stream,
   context, simulation and bindings. Access them from one thread.

## Recording and verifying

Initialise the game and clock and check their return values. Open a new
binary file. Check for `FT_ERR_SUCCESS` after every operation.

- Call `development_replay_begin` once at a tick boundary.
- Call `development_replay_step` once per fixed tick. It submits the
  supplied actions, captures accumulated edges, advances one tick and
  records the resulting state. Do not separately advance the clock.
- Call `development_replay_finish` to write the footer and flush. Check
  the close result. Discard failed files. A write or capture failure
  can occur after a successful tick, so blindly retrying can double-step.
- Open the recording for binary reading. Initialise a fresh game with the
  same simulation configuration and pass it to `development_replay_verify`.
  Verify rebinds through the supplied game callbacks, restores the initial
  snapshot and compares every recorded tick. On failure discard that game.
  It may already have advanced. Use another fresh game for a retry.

The implementation has fixed storage and allocates no per-tick containers.
Game callbacks and C streams can allocate. Unsupported action masks are
rejected before dispatch. Callback errors propagate. On a mismatch
`ft_replay_difference` identifies the absolute zero-based tick, borrowed
field descriptor and encoded expected and actual values. Subtract the
origin for signed display. A null descriptor means no value comparison
failed. Diagnostics remain valid while the schema and names are alive.

## Format and limits

The [version 1 format](../../../Examples/beacon_vault/README.md#bundle-version-1)
uses the same V, S, T and E rows for every binding. Replace the three Vault
values in S and T with the binding's ordered words. V ends with the number
of random stream words. The reader limits rows to 1,023 bytes before LF,
requires canonical unsigned decimal values, contiguous ticks, an exact
footer and EOF, and caps the completed tick count at 1,000,000.

The fingerprint folds clock fields, ordered values and effective input.
Fields with an origin contribute the low 32 bits after subtracting the
origin. Other values contribute all 64 bits. It detects accidental changes
and does not authenticate the file. Replay covers fixed simulation steps.
Start a new recording after external state changes, including pause changes,
loads or teleports. Rendering, device input sampling and wall time remain
outside the format.
