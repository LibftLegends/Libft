# Game/Combat2D

Give each swing a unique nonzero ID. `combat2d_hit` checks the active
hitbox against a fighter's hurtbox and returns actual damage and defeat.
A miss, immunity, a dead target or a repeat of the last accepted attack
returns zero damage. For simultaneous multi-hit attacks, track targets
per swing in the game. Knockback replaces velocity. Tick immunity once
after each active simulation step with `combat2d_tick`. Malformed inputs
preserve the target and result.

Build with `make Game/Combat2D` and run `make test-Game-Combat2D`.
