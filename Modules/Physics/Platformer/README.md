# Physics/Platformer

Call `platformer_step` once per fixed tick. Set the initial body,
zero the remaining state and pass -1, 0 or 1 for each input axis.
Units are pixels and ticks by default. Horizontal input accelerates toward
the target speed. Vertical input grabs a ladder. Jump is a press edge.
Grace allows a jump after walking off a ledge. Buffer retains an early press
until a grounded tick. Set either tick count to zero to disable it.
Collision errors leave both outputs unchanged. Advance moving tile positions
only after stepping the actors.

Build with `make Physics/Platformer` and run `make test-Physics-Platformer`.

## Checking a planned move

Use `platformer_probe_transfer` to test a specific sequence of fixed-tick
inputs against static terrain. Provide a player supported by the source
tile, the settings used during gameplay, one input per tick, and distinct
source and destination indices in the collision tile array. Keep the
landing output separate from the input player.

The function runs `platformer_step` on a copy until it reaches the
destination or the plan fails. A grounded approach on the source is
allowed. A wall or ceiling contact, a landing elsewhere after departure,
or running out of inputs returns `FT_ERR_NOT_FOUND`. The result applies
only to the proposed inputs. Other starting positions or inputs may work.
The probe stops at the first successful landing and ignores later inputs.

On success, `landing.ticks` is the elapsed tick count and `landing.player`
is the resulting controller state. Failures preserve the output. An
unsupported start returns `FT_ERR_INVALID_STATE`. Nonzero tile displacement
returns `FT_ERR_INVALID_OPERATION`. For moving terrain, use the timeline
check below.

The [routing example](../../../Test/Reference/test_platform_navigation.cpp)
uses the measured ticks as AI edge costs. Its surface indices match the
first two collision tiles. Map those indices explicitly if your game keeps
surfaces and collision tiles in different orders.

## Moving platforms

Use `platformer_probe_timeline` when an actor waits for a platform, rides it
or jumps to a moving destination. Supply one `ft_platformer_frame` per tick.
Each frame holds the input and a pointer to that tick's collision tiles.
Keep all arrays alive, with the same tile count and order. The source and
destination are distinct tile indices. Start on a single unambiguous support.

For each platform, record its box at the start of the tick and its `dx` and
`dy` for that tick. Build the next position by adding those displacements
to the previous coordinates. The check compares positions exactly. A
platform can stop or reverse direction. Changes to type or dimensions,
missing arrays and discontinuous positions return `FT_ERR_INVALID_ARGUMENT`.
Identical static frames may share an array.

The same landing rules apply as for static transfers. Only frames up to the
first landing or failure are consumed. A successful result gives the arrival
tick and controller state for a subsequent plan. Keep the output separate
from the player and frame storage. The function allocates no heap storage.

See the [moving destination example](../../../Test/Reference/test_platformer_timeline.cpp)
for waiting, launching and comparing the prediction with gameplay.
