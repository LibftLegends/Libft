# GPGR

`GPGR` is the OpenGL-backed window and shader module used by the renderer demo path. It provides a small window abstraction plus a shader wrapper and the platform-specific GL function loader behind them.

## Public Types

- `ft_gpu_window` - Abstract window interface for creating a GL-capable window, polling events, swapping buffers, and reading input state.
- `ft_gpu_shader` - Lifecycle shader wrapper for compiling, binding, querying uniforms, moving ownership, and releasing a linked GL program.

## Retained 3D rendering

Use [gpu_scene.hpp](gpu_scene.hpp) on the current GL context. Start with zeroed ft_gpu_geometry and ft_gpu_surface records. Keep one owner and never copy live handles. Initialize two ft_gpu_shader objects with gpgr_geometry_source and gpgr_deferred_source. Call gpgr_upload_geometry once per indexed mesh revision. World coordinates should be local to the camera origin. gpgr_resize_surface allocates color and depth together. Refresh and resize preserve old resources on failure. Unbind resources before replacement.

Call gpgr_clear_surface and gpgr_draw_geometry for opaque geometry, once from the scene camera and again from the light camera into a separate shadow surface. Submit the same light camera to gpgr_illuminate with an independent output surface. It reconstructs positions and visible face normals from fragment depth and filters the light depth texture on the GPU. Use a bias in world units and a filter radius of zero through eight texels. Use gpgr_illuminate_many with one to eight ft_gpu_scene_light entries for a single draw with independent depth maps, projections, biases and filter radii. Each entry borrows a shadow surface and light camera through the call. Only the first pass supplies scene ambient. Direct light contributions accumulate before output clamping. Invalid light parameters fail before drawing. The output must be separate from every input. The original gpgr_illuminate uses the same path with one entry. Use gpgr_deferred_source for the updated array uniforms. Read target.color using OpenGL bottom-left coordinates. The host owns compositing between passes.

The API restores viewport, depth test and write masks, blend, culling, scissor, framebuffer, vertex array, program and texture bindings it changes. Use default depth range and polygon fill. Release surfaces and geometry with gpgr_release_surface and gpgr_release_geometry before destroying the GL context. Both accept empty records. See the [hidden integration test](../../../Test/Reference/test_gpgr_scene.cpp).

## Public API

- `ft_gpu_window::create()` - Allocates the platform-specific window implementation.
- `ft_gpu_window::initialize(...)` - Creates a window and initializes the GL context.
- `ft_gpu_window::destroy()` - Releases the window, context, and platform resources and returns `FT_ERR_*`.
- `ft_gpu_window::move(...)` - Transfers the platform window state from another window implementation.
- `ft_gpu_window::poll_events()` - Pumps native events and updates input state.
- `ft_gpu_window::swap_buffers()` - Presents the current frame.
- `ft_gpu_window::should_close()` - Reports a close request. On Windows the native window and GL context stay available for cleanup until `destroy()`.
- `ft_gpu_window::get_width()` / `get_height()` - Return the current drawable size.
- `ft_gpu_window::get_mouse_x()` / `get_mouse_y()` - Return the latest mouse coordinates.
- `ft_gpu_window::was_mouse_clicked()` - Reports whether the primary mouse button was clicked since the last poll.
- `ft_gpu_window::set_cursor_visible(...)` - Toggles cursor visibility; aborts
  when called before initialization or after destruction.
- `ft_gpu_window::was_settings_key_pressed()` - Reports whether the module-specific settings key was pressed.

- `ft_gpu_shader::initialize(...)` - Compiles and links a vertex/fragment shader pair.
- `ft_gpu_shader::destroy()` - Deletes the linked program and returns `FT_ERR_*`.
- `ft_gpu_shader::move(...)` - Transfers a linked program from another shader wrapper.
- `ft_gpu_shader::use()` - Makes the program current.
- `ft_gpu_shader::uniform(...)` - Returns a uniform location.
- `ft_gpu_shader::ready()` - Reports whether a linked program exists.

## Loader

- `gpgr_load_gl_functions()` - Loads the GL entry points required by the backend platform implementations.

On Windows and Linux, load the entry points with the intended GL context
current. If loading fails, the function pointers are cleared and loading can
be retried.

## GPU canvas

[ft_gpu_canvas](ft_gpu_canvas.hpp) draws 2D sprites on an opaque OpenGL
target. It uses the same `ft_sprite_view` and `ft_sprite_instance` inputs as
[Render2D](../../Graphics/Render2D/README.md). See the
[fox demo](../../../Examples/gpu_canvas/README.md) for a complete application.

- Create and initialize the window first. Keep its OpenGL 3.2 or newer
  context current on the owning thread during all canvas calls, moves and
  destruction. The canvas uses the context's draw state exclusively.
  Do not interleave other GL state changes. Destroy all canvases before
  closing the window. An initialized canvas owns its shader, vertex array,
  texture, framebuffer and optional sprite sheet.
- `initialize(size)` and `resize(size)` allocate a black target. Repeating
  the same size preserves it. A failed replacement leaves the old target
  usable. Sizes must be positive, at most 65535 on either axis and within
  GL_MAX_TEXTURE_SIZE. Check every return code.
- `upload(image)` copies a borrowed top-down straight-alpha AARRGGBB sheet.
  Strides are in pixels and must fit a signed 32-bit integer. The caller
  may release the source after the call. A failed upload preserves the
  previous sheet.
- `clear(rgb)` ignores the high byte. `draw(sprites, count)` validates the
  entire list before drawing, then submits up to 64 sprites per draw call
  in order. Source rectangles must lie within the sheet. Destination
  rectangles are clipped and use positive extents up to 65535. Scaling
  uses integer nearest sampling and blending uses hardware source alpha.
  Validation errors leave pixels untouched. A GL execution error may leave
  a partially drawn frame. Redraw it before presenting.
- `capture(pixels, count)` synchronously reads the target in top-down
  AARRGGBB order. Count is the number of writable pixels. `present(size)`
  stretches the target onto the default framebuffer. Use its real drawable
  dimensions, skip zero-sized windows and call `swap_buffers()` afterwards.
- `move(source)` replaces the destination, transferring its resources and
  leaving the source destroyed. A destroyed source destroys the destination.
  `destroy()` is repeatable. A fresh move source or an inactive canvas used
  for rendering is a lifecycle error.

The [hardware checks](../../../Docs/gpu_canvas_validation.md) separate
hidden WGL and GLX readback from visible display tests.

## Canvas windows

Use `ft_gpu_window::create_for_canvas()` for a game drawing through an
`ft_gpu_canvas`. Initialize the window before GPU resources and destroy
those resources while its context is still current. See the
[fox example](../../../Examples/gpu_canvas/main.cpp).

- `canvas.size()` returns the current offscreen pixel dimensions.
- `window.uses_composition()` reports the selected presentation path after
  initialization. Windows selects composition for an Intel OpenGL vendor.
  The original `create()` factory always keeps the direct path.
- `window.present_canvas(canvas)` renders and submits one complete frame.
  Skip minimized windows. Do not separately call `swap_buffers()`. On direct
  windows this wraps canvas presentation and the existing buffer swap.
- `window.present_canvas(canvas, width, height)` can change the centered
  borderless output size on a composed window. Use the monitor dimensions
  for fullscreen. On direct windows explicit sizes must match the drawable.
  Two zeroes select the current size. One zero or a negative dimension is
  invalid. The maximum supported dimension is 65535.

Composition keeps the GL drawable hidden and transfers a top-down GPU
capture to a separate window. It costs a synchronous readback. The first
successful frame shows that window. Scaling and submission failures return
an error without committing a new output size. Mouse and close events
belong to the output, including after a move. Keep all calls on the
window thread. The hidden integration probe checks both paths.

The `ft_gpu_shader::initialize(source, diagnostic)` overload compiles and
links a [Graphics/Shader program](../../Graphics/Shader/README.md#gpu-programs)
without printing. The two-string overload keeps its stderr diagnostics.
Use the same lifecycle and current-context rules for both.

Use [ft_gpu_texture](../../Graphics/Texture/README.md#gpu-texture-reuse)
and `canvas.draw(texture, sprites, count)` to draw from multiple resident
sheets. This overload leaves the canvas's own uploaded sheet unchanged.

`draw_material` borrows a [GPU material](../../Graphics/Material/README.md#gpu-sprites).
`gpu_canvas_vertex_source()` returns static GLSL for compatible fragment
programs. Material programs are separate from the direct presentation shader.

Use [destination.resolve(source, matrix)](../../Graphics/RenderTarget/README.md) for GPU-to-GPU image passes. The source and destination must be different initialized canvases.

`destination.illuminate(source, pass)` applies [directional lighting](../../Graphics/Lighting/README.md#gpu-lighting)
and optional normal and shadow textures between distinct canvases. Texture
units 0 through 2 are used. Unit 0 is active on return.
