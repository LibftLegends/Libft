# Physics

[Collision](Collision/collision.hpp) sweeps a moving axis-aligned box against
static [Geometry](../Numerics/Geometry/README.md) boxes. [Character](Character/character.hpp)
resolves the remaining motion along walls, floors and ceilings. Games can
use either feature without a renderer or a simulation clock. For planar
motion keep one component fixed and give the bodies overlapping thickness
along that axis.

- [Physics/ContinuousCollision](ContinuousCollision/README.md) — sweep_tiles returns the earliest ft_sweep_hit for a moving box against solid rectangles and translating platforms.
- [Physics/PlatformNavigation](PlatformNavigation/README.md) — platform_connections builds candidate ft_platform_connection edges from top surfaces, ladder rectangles and ft_platform_limits in positive-down coordinates.
- [Physics/Rope](Rope/README.md) — rope_step advances a chain of ft_rope_node positions one fixed tick with Verlet integration.
- [Physics/Fluid](Fluid/README.md) — fluid_step computes submerged area against an ft_fluid rectangle, blends velocity toward the current by drag and applies upward lift per fixed tick.
- [Physics/Destruction](Destruction/README.md) — damage_terrain reduces durability of an ft_breakable.
- [Physics/Material](Material/README.md) — material_response takes normal and tangential contact velocities.

## Moving a character

```cpp
geometry_aabb3 wall;
ft_physics_body player = {{0.0, 0.0, 0.0}, {0.5, 1.0, 0.5}};
ft_character_motion motion = {};

if (wall.minimum.initialize(-10.0, -2.0, 5.0) != FT_ERR_SUCCESS
    || wall.maximum.initialize(10.0, 2.0, 5.1) != FT_ERR_SUCCESS)
    return (1);
if (physics_move_character(player, {1.0, 0.0, 12.0}, &wall, 1U, motion) != FT_ERR_SUCCESS)
    return (1);
player.center = motion.center;
```

The player reaches X = 1 and stops at Z = 4.5. Pass the displacement for
one tick, in the same units as the geometry. The game controls acceleration,
gravity and time. The [scenario CLI](../../Examples/development_scenario/main.cpp)
uses the physics callback of a 60 Hz simulation.

- `ft_physics_vector` holds three doubles. `ft_physics_body` contains a center
  and positive half extents. Initialize both vectors of each
  `geometry_aabb3` and keep the obstacle list stable for the entire call.
- `physics_sweep_box(body, displacement, obstacles, count, contact)` returns
  the first contact along the segment. `ft_physics_contact.fraction` ranges
  from zero through one. Its `center` is the body's center there. Each
  blocked axis in `normal` has the outward face sign, including simultaneous
  hits. This mask can have multiple nonzero components. A clear path returns
  the endpoint with fraction one and all signs zero.
- `physics_move_character(body, displacement, obstacles, count, motion)`
  writes the final `center` and accumulated face signs to `ft_character_motion`.
  Each collision stops movement along the blocked axes for the rest of the
  tick. It can take up to three sweeps. It does not bounce or climb steps.

Touching a wall allows movement parallel to or away from it. Moving into
the wall blocks at fraction zero. An instantaneous edge graze is clear.
Starting strictly inside an expanded obstacle returns `FT_ERR_INVALID_STATE`.
Place or restore the body outside solids before stepping.

Nonfinite inputs, nonpositive extents, unordered or flat boxes and a null
array with a nonzero count return `FT_ERR_INVALID_ARGUMENT`. Unaddressable
counts, nonfinite endpoints and overflowing expanded bounds return
`FT_ERR_OUT_OF_RANGE`. Vector read errors propagate. Failure preserves the
output. An empty list accepts a null pointer. Each sweep reads the list
linearly and allocates nothing. Supply a nearby subset for large worlds.

## Linux checks

```sh
make -j1 Physics/Collision Physics/Character
make -j1 test-Physics-Collision test-Physics-Character
g++ -std=c++17 -O2 Test/Reference/test_physics_motion.cpp build/features/Physics/Character.a -pthread -o build/physics-motion
./build/physics-motion
```

The [independent reference](../../Test/Reference/test_physics_motion.cpp)
compares 100,000 sweeps against integer interval samples and 100,000
successive movements against exact room bounds. The registered tests
cover high speed, thin walls, corner ties, near-simultaneous impacts,
sliding, sustained contact, validation, vector lock failures and allocation
limits. The [replay check](../../Test/Test/test_physics_character_replay.cpp)
compares all 121 ticks with the wall present. With the wall removed the
first mismatch occurs at tick 90, when the center reaches 455 cm instead
of 450 cm.

## Selection and dynamics

[Raycast](Raycast/README.md) queries the closest box or checks a sight line.
[RigidBody](RigidBody/README.md) integrates gravity, forces and impulses,
then sweeps against static geometry. Its pair response accepts a contact
normal from the caller.

```sh
make Physics/Raycast Physics/RigidBody
g++ -std=c++17 Test/Reference/test_physics_queries.cpp build/features/Physics/Raycast.a build/features/Physics/RigidBody.a -pthread -lz -ldl -o build/physics-queries
./build/physics-queries
```

## Simulating a scene

[World](World/README.md) applies [Constraint](Constraint/README.md) springs,
joints and ropes while advancing moving bodies against other bodies and
static geometry. Use [SpatialPartition](SpatialPartition/README.md) to
search a snapshot or enumerate overlapping pairs. [Trigger](Trigger/README.md)
compares snapshot membership with the previous sample.

The [scene reference](../../Test/Reference/test_physics_triggers.cpp)
combines all four features. Run from the repository root on Linux.

```sh
make Physics/World Physics/Trigger
g++ -std=c++17 Test/Reference/test_physics_triggers.cpp build/features/Physics/World.a build/features/Physics/Trigger.a -pthread -lz -ldl -o build/physics-triggers
./build/physics-triggers
```

For custom loops, `physics_body_valid` checks a rigid body without changing
it. `physics_integrate_velocity` updates velocity and consumes pending force
without moving the center. `physics_sweep_pair` takes the first body's
displacement minus the second's. Its hit center is in the reference frame
where the second body stays at its starting point. The normal points
outward from the second body. Use the fraction to advance both bodies.

## 2D platformers

[TileCollision](TileCollision/README.md), [Platformer](Platformer/README.md)
