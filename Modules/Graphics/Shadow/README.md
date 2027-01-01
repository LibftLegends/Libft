# Graphics/Shadow

[GPU support](depth_pass.hpp) — shadow_depth_parameters converts a camera to ft_shadow_depth coefficients. Multiply normalized depth by scale and add offset. Take the reciprocal for perspective.

[shadow_visibility](shadow.hpp) compares a point projected from a light
camera against its Render3D depth buffer. Render the occluders from the
light first. Project the receiving point with the same camera and canvas
using `camera_project`. Multiply the light intensity by the returned fraction.

```cpp
double visibility = 0;
if (shadow_visibility(depth, canvas, sample, 0.001, 1U, visibility) != FT_ERR_SUCCESS)
    return (1);
```

Radius zero tests the containing cell. Radius one averages a 3 by 3
neighborhood. Clipping drops cells outside the map from both counts.
An empty cell (zero) passes. A receiver up to the nonnegative bias behind
the nearest depth also passes. Depth and bias use camera-space units.
A receiver outside the canvas returns a range error. Invalid sampled depths
leave the result untouched. The caller retains the buffer.

Run `make Graphics/Shadow` and `make test-Graphics-Shadow`.

## GPU shadows

The [GPU lighting pass](../Lighting/README.md#gpu-lighting) accepts a
source-sized, aligned depth texture in `pass.shadow`. Encode occluder
depths from 1 to 255 in red. Zero marks empty space. Set receiver_depth
in the same range and bias in depth bytes. A sample is lit if empty or
at least receiver_depth minus bias. Radius 0 is a single comparison.
Radii up to 4 average the valid neighborhood, clipping at the image
edges. This mode uses a constant receiver depth.

## Projected shadows

For per-pixel receivers, generate a depth map from the light camera with
[render3d_depth](../Render3D/render3d.hpp). Reuse it until the light or
occluders move. Use the scene depth from Render3D and its matching camera.
Projection and filtering run on the CPU. Upload the resulting grayscale
mask to apply it to direct illumination on the GPU.

```cpp
if (render3d_depth(sun.camera, sun.size, sun.depth, faces, face_count))
    return (1);
if (shadow_project(sun, scene, 0.001, 1U, mask, capacity))
    return (2);
if (texture.refresh({mask, capacity, scene.size,
        static_cast<ft_size_t>(scene.size.width)}))
    return (3);
ft_gpu_lighting pass = {lights, light_count, ambient};
pass.visibility = &texture;
return (destination.illuminate(source, pass));
```

Both views borrow tightly packed depth arrays. The mask must be disjoint
from both arrays. Invalid input leaves it unchanged. The two cameras may
use different sizes and projections. A zero scene depth or a point outside
the light frustum produces white. Otherwise, project the scene cell center
into the light camera and compare its depth against the clipped neighborhood.
Bias is measured in light camera units. A black mask removes direct light
while retaining ambient and the original alpha. Recompute the mask when
either view changes. Use separate passes for lights with different masks.
