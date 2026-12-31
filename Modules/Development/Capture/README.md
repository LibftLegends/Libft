# Development/Capture

[development_capture](capture.hpp) copies the last completed frame, including
the border, into a caller-owned buffer of AARRGGBB pixels. Supply a separate
writable buffer with capacity in pixels. The returned frame points into that
buffer and retains the original layout and frame number. It survives later
draws, resize and renderer teardown. Reusing the buffer replaces its pixels.

Initialize the renderer and finish a frame first. During a new draw the
previous frame remains available. Errors leave the pixels and descriptor
untouched. This API never opens a window. The [example](../../../Test/Reference/test_development_capture.cpp)
checks headless captures across framebuffer sizes.

Run `make Development/Capture` and `make test-Development-Capture`.
