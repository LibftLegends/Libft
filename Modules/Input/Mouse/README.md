# Input/Mouse

Use `input_mouse_sample(input, instance, sample)` for captured input.
An `ft_mouse_sample` carries a window position, 32 buttons and signed
horizontal and vertical wheel deltas. Bind bit indices 0 through 31 and
FT_MOUSE_LEFT_SCROLL, FT_MOUSE_RIGHT_SCROLL, FT_MOUSE_DOWN_SCROLL or
FT_MOUSE_UP_SCROLL. Positive deltas mean right and up. Directions stay
held until the next sample with a different direction or zero delta.
Use the original deltas for precise scrolling.

For menus, call `input_mouse_canvas(input, instance, sample, renderer, pointer)`.
The initialized renderer maps the window point using the current framebuffer
and viewport. Outside the canvas this releases the instance and clears
`ft_mouse_pointer`. Inside, check `pointer.inside` before using `pointer.canvas`.
A mapping failure preserves both actions and pointer. The caller owns all
objects and checks return codes. See the [parent guide](../README.md).

Build with `make Input/Mouse` and run `make test-Input-Mouse`.
