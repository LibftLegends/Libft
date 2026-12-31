# Graphics/Texture

Use [texture.hpp](texture.hpp) with the same borrowed straight-alpha AARRGGBB
pixels as [Render2D](../Render2D/README.md). Stride and count are in pixels.
The last row can omit trailing padding. No window or GPU is needed to sample.

```cpp
const uint32_t colors[] = {0xffff0000U, 0xff0000ffU};
const ft_sprite_view image = {colors, 2U, {2, 1}, 2U};
uint32_t pixel = 0U;
if (texture_sample(image, {FT_TEXTURE_REPEAT, FT_TEXTURE_LINEAR},
        0.5, 0.5, pixel) != FT_ERR_SUCCESS)
    return (1);
```

This returns opaque purple (0xff800080). Coordinates start at the upper
left. Pixel centers are at (index + 0.5) / dimension. Nearest selects the
cell containing the coordinate. Linear blends four neighbors weighted by
alpha, rounds to the nearest byte and returns transparent black when alpha
rounds to zero. Repeat wraps across edges. Clamp extends the edge colors.
A failed sample preserves the output.

`texture_upload` validates the view and calls a supplied backend writer
once. The writer copies or uploads synchronously and returns its status.
The backend owns any GPU handle and handles rollback. Neither function
retains a pointer. Keep source storage alive through the call.

Run `make Graphics/Texture` and `make test-Graphics-Texture`.
