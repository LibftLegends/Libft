# Physics/Character

Use [physics_move_character](character.hpp) to slide an axis-aligned
body against static level geometry. Set the desired displacement in
the game update. Resolve it in the physics phase and commit the
returned center after success. A positive Y sign in `motion.normal`
indicates blocked downward motion in a Y-up world.

Build with `make -j1 Physics/Character` and run
`make -j1 test-Physics-Character`. See [Physics](../README.md) for a
complete motion query and the [scenario](../../Development/Scenario/README.md)
for fixed-step integration.
