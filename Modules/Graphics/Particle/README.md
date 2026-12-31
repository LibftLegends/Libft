# Graphics/Particle

[particle.hpp](particle.hpp) advances a caller-owned array of particles under
constant acceleration. Time and remaining lifetime are in seconds. Position
uses world units. Project live positions with `camera_project` to draw them.

```cpp
ft_particle slots[32] = {};
ft_particles sparks = {slots, 32U, 0U};
if (particle_emit(sparks, {{}, {1, 3, 0}, 0.5, 0xffffaa00U}) != FT_ERR_SUCCESS)
    return (1);
if (particle_step(sparks, 0.02, {0, -9.81, 0}) != FT_ERR_SUCCESS)
    return (1);
```

Only the first count entries are live. Expiry at or before the end of a
step removes an entry. Survivors retain order and color. The unused tail
is unspecified. Reuse slots by emitting again or clear by setting count
to zero. Full storage, invalid input and overflow leave the array and
count unchanged. Keep the storage alive until the last use of the view.

Run `make Graphics/Particle` and `make test-Graphics-Particle`.
