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
