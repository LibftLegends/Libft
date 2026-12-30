# Physics/World

[world.hpp](world.hpp) coordinates a caller-owned array of moving boxes,
optional static walls and an ordered joint list. Keep the arrays stable
through the step. Use a separate scratch array of at least one rigid body
per moving box. No dynamic allocation is required by the solver.

```cpp
ft_rigid_body bodies[2];
ft_rigid_body scratch[2];
ft_physics_world world = {bodies, 2U};

bodies[1].shape.center.x = 5;
bodies[0].velocity.x = 8;
world.gravity.y = -9.81;
if (physics_world_step(world, 1.0 / 60.0, scratch, 2U) != FT_ERR_SUCCESS)
    return (1);
```

Advance by a finite positive interval on the application's fixed tick.
Initialize both vectors of every static wall before the first call.
Joint endpoints are array indices. Set the second index to `SIZE_MAX` for
a fixed anchor. Rebuild the joint list when changing body order.

1. Copy the bodies into scratch, add spring forces and integrate velocity.
2. Sweep all bodies against walls and all moving pairs using relative
   motion. Resolve the earliest impact, then spend the remaining time.
   Ties follow array order. Simultaneous corner faces act independently.
3. Project ropes and distance joints once in list order and reject final
   penetration. Copy back, clear consumed forces and increment the tick.

Failures leave the tick, positions, velocities and pending forces unchanged.
Discard scratch on failure. Initial overlap returns `FT_ERR_INVALID_STATE`.
The solver permits 16 impacts per moving body across the step. If the
budget runs out, retry with a smaller interval. Dense stacks, rotation and
friction are outside this linear model. Joint projection checks the final
position only and may cross a thin wall. Keep per-tick corrections small.
Each collision search checks all pairs. Use compact active sets.

Build with `make Physics/World` and run `make test-Physics-World`.
The [reference](../../../Test/Reference/test_physics_world.cpp) compares
impact speeds and final positions to closed-form results.
