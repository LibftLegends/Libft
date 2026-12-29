# Graphics/Renderer

[renderer.hpp](renderer.hpp) provides a single-threaded software renderer.
The game owns the loop. It can inspect committed frames without opening a
window or supply a synchronous presentation callback.

## Try it

Run from the Libft root on Linux. The [menu](../../../Examples/graphics_renderer/main.cpp)
uses a 320 by 180 canvas and exercises 720p, 1080p, 4K, a high-DPI window
and the original window size. The example returns zero on success.

```sh
make Graphics/Renderer
g++ -std=c++17 Examples/graphics_renderer/main.cpp Examples/graphics_renderer/menu.cpp build/features/Graphics/Renderer.a -pthread -o build/menu
./build/menu
make test-Graphics-Renderer
```

The optional [DUMB smoke test](../../../Examples/graphics_renderer/window/main.cpp)
submits each completed frame with `present_pixels`. For example,
from a Windows MinGW shell with the standard archive suffix, run the following.

```sh
g++ -std=c++17 -DLIBFT_INTERNAL_HEADERS Examples/graphics_renderer/menu.cpp Examples/graphics_renderer/window/main.cpp Examples/graphics_renderer/window/present.cpp Modules/Backends/DUMB/backends_dumb_render.cpp build/features/Graphics/Renderer.a -lws2_32 -lgdi32 -lwinmm -ldbghelp -lz -o build/menu-window.exe
./build/menu-window.exe --fullscreen
```

The smoke test switches back to windowed mode and exits. DUMB on Windows
stretches its own framebuffer to the client area. The example uses DUMB
framebuffer coordinates. In a game, supply actual client dimensions for
window-space input and the actual buffer dimensions for the pixel target.

The software renderer composites magnified scenes at canvas resolution,
then expands them into the viewport before presentation. The working
pixels share the back buffer. Captures and callbacks always see the full
framebuffer, including borders.

## Coordinate contract

Pass an `ft_render_surface` to `initialize`. Its three `ft_render_size`
members describe the game canvas, window input coordinates and physical
framebuffer. Use `resize` after size, DPI or fullscreen changes, before
starting a frame. Use `layout()` to get an `ft_render_layout` containing
the dimensions and the fitted pixel viewport.

- The canvas must be positive. The window and framebuffer must each be
  positive or exactly zero by zero. A zero pair suspends drawing and
  releases the buffers. Restore using `resize` with positive dimensions.
- The viewport fits the canvas aspect ratio, rounds the shorter fitted
  dimension down to at least one pixel and centers it. An odd extra
  border pixel goes on the right or bottom. Coordinates start at the top
  left. Rectangles include their left and top edges and exclude the others.
- `window_to_canvas(point, output)` maps an integer `ft_render_point`
  through the framebuffer into the canvas. It rounds down at each step.
  Border and outside points return `FT_ERR_OUT_OF_RANGE` without changing
  the output. Use this same conversion for hit testing.
- An unchanged resize preserves the published frame. A successful change
  discards old pixel storage. Failed validation or allocation preserves
  both the old layout and pixels. A resize during a frame is rejected.

## Frame contract

1. Call `begin(background, border)` to clear the viewport and bars.
2. Use `fill(rectangle, color)` with an `ft_render_rect` in canvas units.
   Rectangles are clipped. Zero extent is a no-op and negative extent
   is invalid. The renderer copies packed 32-bit values without blending.
   The example uses 0xAARRGGBB.
3. Call `finish()` to offer the candidate to the optional `ft_render_present`
   callback and publish on success. A failure closes the frame and returns
   the callback status. The previous publication stays readable, and the
   next attempt reuses the uncommitted frame number. `cancel()` discards
   pending work without calling the presenter.
4. `capture(output)` returns a borrowed `ft_render_frame` containing the
   layout, a one-based sequence number and contiguous row-major pixels.
   It returns `FT_ERR_INVALID_STATE` before the first successful publication.
   The view expires on the next successful finish, changed resize, destruction
   or replacement of the owning renderer. Copy pixels to retain them longer.

The callback receives a candidate valid only until it returns. Keep its
context alive across moves. During presentation, queries see the previous
committed frame and the current layout. Mutating operations return
`FT_ERR_INVALID_STATE`. Do not delete the renderer from a callback.

`capabilities()` advertises `FT_RENDER_FILL` and `FT_RENDER_READBACK`.
A configured callback also enables `FT_RENDER_PRESENT`. Check a mask
with `require` before drawing. Missing bits return `FT_ERR_UNSUPPORTED_TYPE`.

Two pixel buffers require eight bytes per framebuffer pixel. Frames allocate
nothing after configuration. `destroy()` discards pending work and is
repeatable. `move(source)` transfers the buffers, pending work, sequence
and presenter. A moved source becomes destroyed. A destroyed source
propagates that state and a fresh source aborts. Use one thread or serialize
all access, including borrowed views.

## Independent pixel check

The [reference](../../../Test/Reference/test_graphics_renderer_pixels.cpp)
draws 35 adjacent tiles and independently checks the color and hit at every
pixel of all 4,096 framebuffer sizes from 1 by 1 through 64 by 64.

```sh
g++ -std=c++17 Test/Reference/test_graphics_renderer_pixels.cpp build/features/Graphics/Renderer.a -pthread -o build/pixel-test
./build/pixel-test
```
