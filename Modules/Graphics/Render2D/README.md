# Graphics/Render2D

Use [render2d.hpp](render2d.hpp) to draw sprites from an in-memory image
or atlas into an open [Renderer](../Renderer/README.md) frame. This feature
builds with Renderer and needs no window, asset cache or image decoder.

## Draw a sprite

Pass an initialized renderer between `begin` and `finish`. The following
draws the second 16 by 16 icon of a 32 by 16 image at double size.

```cpp
const ft_sprite_view atlas = {pixels, 512U, {32, 16}, 32U};
const int32_t status = render2d_sprite(renderer, atlas,
    {16, 0, 16, 16}, {10, 20, 32, 32});
```

Check the returned status before finishing the frame. The
[play and pause example](../../../Examples/graphics_render2d/main.cpp)
shows the complete loop for two frames.

- `ft_sprite_view` borrows a top-left, row-major array of straight-alpha
  `0xAARRGGBB` pixels. Supply the actual accessible pixel count, image
  dimensions and row stride in pixels. Padding after the last row is optional.
  Keep the array readable during the call. A previous capture is valid input.
- `render2d_sprite(renderer, image, source, destination)` selects a positive
  source rectangle inside the image. Destination coordinates are canvas
  units. A zero destination extent draws nothing. Clipping preserves the
  original scale and leaves the viewport bars untouched.
- Each physical pixel maps to the same canvas cell used by pointer queries.
  Each axis samples the source at the floor of the cell offset multiplied
  by the source extent and divided by the destination extent.
- Draws run in call order. Source-over blending uses straight alpha on both
  inputs and rounds each output channel to the nearest byte, rounding ties
  up. Transparent texels preserve all background bits. Opaque texels replace
  them. Use opaque background colors for a solid backdrop.
- The function allocates nothing and retains no references. Access the
  renderer on one thread. A draw outside an open frame, including during
  presentation, returns `FT_ERR_INVALID_STATE`. Fresh or destroyed renderers
  trigger the usual lifecycle abort.
- Null pixels, invalid dimensions, short stride and negative destination
  extents return `FT_ERR_INVALID_ARGUMENT`. A truncated or unaddressable
  image or an out-of-bounds source returns `FT_ERR_OUT_OF_RANGE`. Validation
  applies even to invisible draws. Errors leave the pending frame unchanged.

## Draw many sprites

`ft_sprite_instance` pairs a source rectangle with its destination.
`render2d_batch(renderer, image, instances, count)` draws an array from
one atlas in caller order. It accepts mixed sizes and clipping. Use
separate calls for different atlases and preserve ordering where images
overlap. The renderer never sorts items or retains references.

The renderer must have an open frame even for an empty batch. Zero count
succeeds without inspecting the image or array. A nonempty batch requires
a readable array of the stated length. A null array returns
`FT_ERR_INVALID_ARGUMENT`. Unaddressable counts return
`FT_ERR_OUT_OF_RANGE`. Keep source data and commands stable throughout the
call. All commands are validated before drawing, including offscreen
entries. A failed batch leaves earlier work in the frame intact.

For batches of at least 16 draws, the renderer tracks up to four tiles
at native scale with widths of 16 through 128 and heights up to 128.
On the third visible use, it scans each row once to locate transparent
margins and the first opaque run. Repeated draws skip those margins, copy
the opaque run and blend the remaining pixels in order. The cache uses
bounded stack storage and expires when the call returns. Other sizes,
scales and tiles use the ordinary sampler.

The [crowd example](../../../Examples/sprite_crowd/README.md) submits
10,000 actors with individual stats using one preallocated command array.
The simulation can run independently.

## Linux checks

```sh
make -j1 Graphics/Render2D
g++ -std=c++17 Examples/graphics_render2d/main.cpp build/features/Graphics/Render2D.a -pthread -o build/icons
./build/icons
g++ -std=c++17 Test/Reference/test_graphics_render2d_pixels.cpp build/features/Graphics/Render2D.a -pthread -o build/sprite-reference
./build/sprite-reference
make -j1 test-Graphics-Render2D
make -j1 test-Graphics
```

The [pixel reference](../../../Test/Reference/test_graphics_render2d_pixels.cpp)
checks five destinations at every size from 1 by 1 through 64 by 64.
The registered tests include all 65,536 pairs of alpha bytes, padded
rows, invalid views, frame cancellation, presentation failure, moves
and asset replacement between draws.
