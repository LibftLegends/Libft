# Physics/Collision

Use [physics_sweep_box](collision.hpp) to find the earliest blocking
contact of an axis-aligned body over one displacement. For example,
a projectile can stop at `contact.center` and use the nonzero components
of `contact.normal` to decide which velocity components to reflect.
A zero normal means the full segment was clear.

Build with `make -j1 Physics/Collision` and run
`make -j1 test-Physics-Collision`. See [Physics](../README.md) for box
initialization, errors, boundary semantics and the reference checks.
