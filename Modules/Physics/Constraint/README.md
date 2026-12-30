# Physics/Constraint

[constraint.hpp](constraint.hpp) acts on body centers. Call
`physics_constrain_pair` for two distinct bodies or `physics_constrain_anchor`
for one body and a fixed point. Use a finite nonnegative target distance.

- `FT_DISTANCE_JOINT` projects centers to the requested distance, sharing
  displacement by inverse mass. It removes relative radial speed while
  retaining tangential motion. Zero length locks all relative motion.
- `FT_ROPE` only limits separation. Slack leaves both bodies free, and a
  taut rope allows inward motion.
- `FT_SPRING` adds a force proportional to extension plus radial damping.
  Apply it before integration each tick. Tune stiffness and damping to the
  masses and timestep. Coincident centers use the positive X axis.
- `physics_limit_motion` clamps a center to inclusive per-axis limits and
  removes speed pointing out of bounds. Equal limits lock that axis.

Hard constraints are projections. Apply them after movement. Failed calls
preserve both bodies. See [World](../World/README.md) for step ordering.

Build with `make Physics/Constraint` and run `make test-Physics-Constraint`.
The [reference](../../../Test/Reference/test_physics_constraints.cpp) checks
distance, center of mass, momentum and relative radial speed.
