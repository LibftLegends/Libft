# Graphics/Render3D

[GPU support](projection.hpp) — render3d_projection converts a validated camera to a column-major ft_clip_matrix for the GPGR hardware path. Use the same dimensions for the render target.

[Render3D](render3d.hpp) adds opaque triangles to an open
[Renderer](../Renderer/README.md) frame. It shares the canvas, viewport,
resize handling, frame capture and presenter with sprites and UI.
The [rotating cube](../../../Examples/graphics_render3d/scene.cpp) uses
the shared transform tree and reads back the world position under a
crosshair. Its camera can switch between perspective and orthographic.

## Drawing a scene

1. Set up an [ft_camera](../Camera/README.md) and supply world-space
   triangles. Each `ft_render_triangle` contains three `ft_render_position`
   vertices and one opaque `0xFFRRGGBB` color. Both windings are visible.
2. Reserve one double per logical canvas cell in a separate game-owned
   array. Pass an `ft_depth_buffer` with its address and element count.
   Recheck capacity if the logical canvas changes.
3. Call `renderer.begin(background)`, then `render3d_clear(renderer, depth)`
   to zero the active depth cells. The clear leaves color untouched.
4. Call `render3d_batch(renderer, camera, depth, triangles, count)` for
   each batch. Keep the camera and canvas fixed between clears. The
   nearest positive depth wins. Equal depths keep the first draw.
5. Draw a HUD with ordinary fills, sprites or text, then call
   `renderer.finish()`. Check all statuses. Cancel an open frame after
   a failed draw. A failed finish closes the frame and leaves the previous
   color capture published.

The renderer borrows all arrays during the call. Keep inputs stable and
disjoint from writable arrays. Neither operation allocates memory. Depth
storage is optional for games using only the ordinary renderer. It stays
under caller control through a cancel, move or presentation failure.
Clear it before retrying. To keep picking the last successfully presented
frame while drawing another, alternate two depth buffers and publish the
matching camera and depth buffer only after a successful finish.

## Clipping and picking

Triangles are clipped against near, far, left, right, top and bottom
planes before the perspective divide. Degenerate and invisible triangles
draw nothing. Coverage uses cell centers, a top-left edge rule and eight
fractional bits. Depth uses unrounded projected positions. Perspective
interpolates reciprocal depth and orthographic interpolates depth directly.

Use `renderer.window_to_canvas` to obtain a cell. Its forward distance is
`depth.values[cell.y * canvas.width + cell.x]` with the product computed
in a sufficiently wide type. Zero means no geometry. Pass the cell center
and distance to `camera_unproject` to find the world point. A HUD drawn
after the geometry leaves depth unchanged. At reduced resolutions only
canvas cells sampled by the framebuffer receive depths.

## Failures

Both calls require an initialized renderer with an open frame. A closed
frame or presentation callback returns `FT_ERR_INVALID_STATE`. A fresh
or destroyed renderer triggers the normal lifecycle guard. Null depth
storage, null nonempty triangle arrays, nonfinite vertices and nonopaque
colors return `FT_ERR_INVALID_ARGUMENT`. The camera must also be valid.
A zero count checks the frame and depth storage and ignores the camera
and triangle pointer.

Short or unaddressable buffers, unaddressable triangle counts, arithmetic
overflow and canvas dimensions above 4,194,303 return `FT_ERR_OUT_OF_RANGE`.
The dimension bound keeps edge arithmetic within signed 64-bit range.
The renderer preflights every triangle before altering color or depth.
A failed batch preserves earlier draws. The current path provides flat
color, with no textures, lighting or translucent mesh sorting.

## Linux checks

Run from the repository root. The standalone feature includes Camera,
Renderer and Engine/Transform. The headless example checks 360 frames.

```sh
make -j1 Graphics/Render3D
g++ -std=c++17 Examples/graphics_render3d/scene.cpp Examples/graphics_render3d/main.cpp build/features/Graphics/Render3D.a -pthread -o build/cube
./build/cube
g++ -std=c++17 Test/Reference/test_graphics_render3d.cpp build/features/Graphics/Render3D.a -pthread -o build/check3d
./build/check3d
make -j1 test-Graphics-Render3D test-Graphics test-UI
```

The [independent reference](../../../Test/Reference/test_graphics_render3d.cpp)
solves the ray intersection with a sloped plane, then compares color
and depth across 640 frames with both projection modes, varying winding,
clipping, scaling and letterboxing. Registered cases also cover shared
edges, depth ties, preflight errors, lifecycle and presentation failures.

## Interactive window

With X11 and Xext installed, run the following commands. Space changes
projection, a primary click prints the world hit and Escape closes the
window. Resize the window to check the viewport bars and crosshair.

```sh
g++ -std=c++17 -O2 -DLIBFT_INTERNAL_HEADERS Examples/graphics_render3d/window.cpp \
    Examples/graphics_render3d/scene.cpp Examples/graphics_renderer/window/present.cpp \
    Modules/Backends/DUMB/backends_dumb_controls.cpp Modules/Backends/DUMB/backends_dumb_render.cpp \
    build/features/Graphics/Render3D.a -pthread -lX11 -lXext -o build/cube-window
./build/cube-window
```

With Xvfb, xauth, stdbuf and Python Xlib available, run
`python3 Test/Reference/test_graphics_render3d_window.py` for the
isolated window check.

## Depth-only rendering

Call `render3d_depth(camera, size, depth, triangles, count)` to rebuild a
depth map without initializing a color renderer. It uses the same clipping,
pixel centers and nearest-depth rules as render3d_batch. A valid empty
batch clears the active cells to zero. Invalid geometry, cameras, capacity
or overlapping triangles and output leave the previous map intact.
The caller owns the buffers. See [projected shadows](../Shadow/README.md#projected-shadows).
