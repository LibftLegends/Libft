# AI/Perception

[perception.hpp](perception.hpp) finds the nearest visible point target.
Supply a finite origin, nonzero forward vector, nonnegative range and the
cosine of the view half-angle. Use 0 for a forward hemisphere and -1 for
all directions. A coincident point passes the angular check. Boundary
comparisons allow four double epsilons for direction normalization.

```cpp
ft_ai_sensor eye = {{}, {1, 0, 0}, 10, 0};
ft_ai_target target = {42U, {3, 4, 0}, 1U};
ft_ai_observation seen = {};
if (ai_perceive(eye, 1U, &target, 1U, nullptr, 0U, seen) != FT_ERR_SUCCESS)
    return (1);
```

Only targets sharing a mask bit participate. Equal distances favor the
lower ID. [Physics/Raycast](../../Physics/Raycast/README.md) tests the closed
sight line, so exclude the observer and target from blockers. Initialize
wall vectors before use. All inputs are borrowed. A miss returns
`FT_ERR_NOT_FOUND`. Any failure preserves the previous observation.

Build with `make AI/Perception` and run `make test-AI-Perception`.
The [reference](../../../Test/Reference/test_ai_perception.cpp) compares
cone membership against exact integer arithmetic.
