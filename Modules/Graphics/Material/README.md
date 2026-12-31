# Graphics/Material

[material.hpp](material.hpp) combines a straight-alpha AARRGGBB tint with an
optional borrowed texture. Multiply each byte and round to the nearest byte.
`material_sample` returns the color and a discard flag. Skip both color and
depth writes for discarded samples.

| Mode | Result |
| --- | --- |
| FT_MATERIAL_OPAQUE | Always opaque, including for a transparent tint |
| FT_MATERIAL_MASK | Discard below the cutoff, otherwise opaque |
| FT_MATERIAL_BLEND | Discard zero alpha, otherwise retain straight alpha for compositing |

```cpp
ft_material leaf;
leaf.texture = &image;
leaf.mode = FT_MATERIAL_MASK;
ft_material_sample sample = {};
if (material_sample(leaf, 0.25, 0.75, sample) != FT_ERR_SUCCESS)
    return (1);
```

The caller keeps the image view and pixels alive. Reset the material with
`leaf = {};` to use opaque white. Without a texture the sampler and coordinates
are ignored. Invalid modes and texture errors leave the output unchanged.

Run `make Graphics/Material` and `make test-Graphics-Material`.
