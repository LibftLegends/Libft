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

## GPU sprites

[gpu_material.hpp](gpu_material.hpp) defines a borrowed `ft_gpu_material`
with a required resident GPGR texture, optional shader, AARRGGBB tint,
mode and cutoff. `gpu_material_validate` checks the descriptor. Initialize
the resources before calling `canvas.draw_material(material, sprites, count)`.
The default shader samples nearest texels and implements opaque, mask and
straight-alpha blend modes. Mask accepts alpha equal to the cutoff. The
canvas owns the built-in shader and creates it on first use.

For a custom fragment stage, link it with `gpu_canvas_vertex_source()`.
The vertex stage uses `outputSize`, `destinations[64]` and `sources[64]`,
and exposes flat integer rectangles `region` and `bounds`. The fragment
stage may use `sampler2D sheet`, `vec4 tint` in RGBA order and integer
`cutoff` (-1 for blend, 0 for opaque, otherwise the mask threshold).
A custom program owns its final color and alpha calculations. See the
[GPU comparison](../../../Test/Reference/test_gpgr_material.hpp).
