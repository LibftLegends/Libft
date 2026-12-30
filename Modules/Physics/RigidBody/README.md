# Physics/RigidBody

[rigid_body.hpp](rigid_body.hpp) models linear motion of an axis-aligned box.
A default body is a stationary unit cube with mass one and no bounce.
Assign `{}` to reset the entire value. Use positive mass and half extents,
finite state and restitution from zero to one.

`physics_apply_force` accumulates force for the next successful step.
`physics_apply_impulse` immediately changes velocity by impulse divided by mass.
For example, advance one tick with downward gravity using
`physics_step_body(body, 1.0 / 60.0, {0, -9.81, 0}, walls, count)`.

The step integrates velocity before position, sweeps against static boxes,
and spends the remaining time sliding or bouncing. Tangential velocity is
preserved. Initial penetration fails. If sixteen sweeps cannot finish a tick,
the call returns `FT_ERR_OUT_OF_RANGE`. Retry with smaller steps. Failure
preserves the whole body including pending force. Reapply continuous forces
before each successful tick.

For a known contact between two moving bodies, pass a nonzero normal from
first to second to `physics_resolve_contact`. It changes only approaching
velocities using the lower restitution. The caller detects the pair and
handles separation. This model omits rotation, friction and stacking.

Build with `make Physics/RigidBody` and run `make test-Physics-RigidBody`.
