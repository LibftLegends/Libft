# Graphics/Lighting

[GPU support](deferred.hpp) — lighting_validate_pass checks ft_deferred_light direction, ambient fraction, intensity, bias and shadow filter radius before GPU submission.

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

## GPU lighting

Use [ft_gpu_lighting](gpu_lighting.hpp) with
`destination.illuminate(source, pass)` on distinct GPGR canvases.
`gpu_lighting_validate` checks the parameters. Supply up to eight
directional lights with intensities from 0 to 65535. Ambient RGB also
works without lights. The shader normalizes each direction. The default
normal points along positive Z. An optional source-sized texture stores
XYZ normals in RGB bytes centered on 128. A zero vector selects the
default normal. A [shadow texture](../Shadow/README.md#gpu-shadows)
attenuates the direct contribution. The shader preserves source alpha.
For a [projected mask](../Shadow/README.md#projected-shadows), set
`visibility` to a source-sized texture. Its red channel scales all direct
light from zero to one. Leave shadow, bias and radius unset in this mode.
All resources and light arrays are borrowed for one call.
