# Graphics/RenderTarget

Scale one image into another and apply a color matrix in a single pass.
Use `make Graphics/RenderTarget` and `make test-Graphics-RenderTarget`.
The CPU entry point is [render_target_resolve](render_target.hpp).

```cpp
ft_color_matrix swap = {{{0, 0, 1, 0}, {0, 1, 0, 0}, {1, 0, 0, 0}}};
return (render_target_resolve(source, {output, capacity, size, stride}, swap));
```

Source and output are borrowed top-down AARRGGBB arrays. Use nonoverlapping
storage. Counts and strides are in pixels. Nearest sampling uses the left
and top edges of each output texel. Padding and alpha are preserved.
The default transform is identity. Invalid views, overlap and invalid
matrices fail before any writes. `render_target_validate_matrix` rejects
nonfinite values and magnitudes above the float maximum divided by 1024.

On GPU, initialize two separate GPGR canvases and call
`destination.resolve(source, swap)` in the same context. The destination
size determines the scale. The pass reads the source texture directly.
Alternate canvases for multiple passes. In-place feedback is invalid.
GPU calculations use single precision and CPU calculations use double
precision. Halfway rounding can differ for fractional coefficients.
The canvas owns its shader and releases it on destroy.
