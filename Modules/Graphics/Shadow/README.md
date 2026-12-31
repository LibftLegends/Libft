# Graphics/Shadow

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
