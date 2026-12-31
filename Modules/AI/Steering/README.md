# AI/Steering

[steering.hpp](steering.hpp) computes a velocity for the next tick.
The caller owns the actor and chooses the movement system. Pass speed in
world units per second, acceleration in units per second squared and a
positive tick duration. No persistent state or allocation is required.

```cpp
ft_physics_vector velocity = {};
const ft_steering limits = {8, 24, 4};
if (ai_steer(limits, FT_STEER_ARRIVE, {}, velocity, {4, 0, 0}, 0.125, velocity)
    != FT_ERR_SUCCESS)
    return (1);
```

Seek aims at the target. Flee reverses the direction. At coincident
positions both brake toward rest. Arrival tapers the requested speed
linearly within a positive slow radius. The acceleration limit applies
even when slowing an overspeed actor, so allow braking distance.
Zero acceleration preserves the input velocity.

Use `ai_steer_avoid` after acceleration to remove motion blocked before
the prediction horizon. It uses [swept boxes](../../Physics/README.md)
and checks redirected motion again. End contact is allowed. The safety
override can brake faster than the acceleration limit. A head-on wall
may stop the actor completely. Use [Navigation](../Navigation/README.md)
for detours. Initialize all wall vectors before use. Errors preserve output.

Build with `make AI/Steering` and run `make test-AI-Steering`.
See the [public comparison](../../../Test/Reference/test_ai_steering.cpp).
