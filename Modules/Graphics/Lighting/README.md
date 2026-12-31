# Graphics/Lighting

[lighting_diffuse](lighting.hpp) applies ambient RGB and directional
Lambert lighting to a straight-alpha color. Supply a nonzero surface normal
and directions pointing from the surface toward each source in the same
coordinate system. Directions are normalized internally. Intensities are
finite and nonnegative. An empty list gives ambient only.

```cpp
const ft_directional_light sun = {{0, 1, 0}, 0xffffffU, 0.5};
uint32_t color = 0xff804020U;
if (lighting_diffuse(color, {0, 1, 0}, 0U, &sun, 1U, color) != FT_ERR_SUCCESS)
    return (1);
```

This produces 0xff402010. Each light adds its RGB times intensity and
positive cosine to ambient. The total is capped at white before modulation
in byte space. Lighting ignores light alpha and retains surface alpha.
Errors leave the destination unchanged. No input is retained.

Run `make Graphics/Lighting` and `make test-Graphics-Lighting`.
