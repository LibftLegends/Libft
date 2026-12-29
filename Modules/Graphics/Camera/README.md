# Graphics/Camera

[Camera](camera.hpp) maps world points to the same logical canvas as
sprites, text and mouse input. Use the canvas size from
`renderer.layout().surface.canvas`. Resizing the window or changing DPI
leaves this mapping intact when the canvas size stays the same.

## Setup

`ft_camera camera;` defaults to an identity pose looking down negative Z,
with positive Y up, a 90 degree vertical field of view and depths from
0.1 to 1000. Supply a camera-to-world matrix via
`tree.get_world(handle, camera.pose)` and check its result. The pose is
a snapshot. Refresh it when the camera or its parents move. The basis
must be orthonormal and right-handed within 1e-10. Keep scale, reflections
and shear off the camera's ancestry.

- `FT_CAMERA_PERSPECTIVE` uses `vertical_fov` in radians between zero and
  pi, exclusive. The horizontal field follows the canvas aspect ratio.
- `FT_CAMERA_ORTHOGRAPHIC` uses a positive `vertical_span` in world units.
  The default is two. Only the selected lens parameter is read.
- `near_plane` must be positive and `far_plane` greater than it. Depth
  measures forward distance along the camera axis. Both limits are inclusive.

## Projection and picking

- `camera_project(camera, canvas, point, sample)` takes an
  `ft_render_position` and writes an `ft_camera_sample` containing continuous
  X and Y coordinates from the top left plus depth. Coordinates may extend
  beyond the canvas. Check the bounds before converting them to integers.
- `camera_unproject(camera, canvas, sample, point)` reverses the mapping
  at the supplied depth. It also accepts offscreen coordinates.
- `camera_pick(camera, canvas, cell, ray)` accepts an integer cell returned
  by `window_to_canvas`. The `ft_camera_ray` starts on the near plane at the
  cell center and has a unit direction. Orthographic rays are parallel.
  Apply the far limit when selecting visible hits.

All three calls allocate nothing. Nonfinite inputs, invalid camera settings
or nonpositive canvas dimensions return `FT_ERR_INVALID_ARGUMENT`. Depth
outside the viewing interval, an invalid pick cell or arithmetic overflow
returns `FT_ERR_OUT_OF_RANGE`. Outputs are unchanged on failure.

## Linux checks

```sh
make -j1 Graphics/Camera
g++ -std=c++17 Examples/graphics_camera/main.cpp build/features/Graphics/Camera.a -pthread -o build/camera-example
./build/camera-example
g++ -std=c++17 Test/Reference/test_graphics_camera.cpp build/features/Graphics/Camera.a -pthread -o build/camera-check
./build/camera-check
make -j1 test-Graphics-Camera
```

The [example](../../../Examples/graphics_camera/main.cpp) picks a projected
marker through a high-DPI window with side bars. The
[reference](../../../Test/Reference/test_graphics_camera.cpp) checks every
cell of six canvas shapes under 16 orientations and both projection modes
using independent point rotations.
