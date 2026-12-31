# GPGR

`GPGR` is the OpenGL-backed window and shader module used by the renderer demo path. It provides a small window abstraction plus a shader wrapper and the platform-specific GL function loader behind them.

## Public Types

- `ft_gpu_window` - Abstract window interface for creating a GL-capable window, polling events, swapping buffers, and reading input state.
- `ft_gpu_shader` - Lifecycle shader wrapper for compiling, binding, querying uniforms, moving ownership, and releasing a linked GL program.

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
