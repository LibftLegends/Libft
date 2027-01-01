# Graphics/DebugDraw

Append colored ft_debug_line segments to an ft_debug_lines buffer with debug_path for routes or debug_bounds for collision and streaming boxes. Submit the segments to the host overlay, then reset count. Each command either fits completely or writes nothing.

See [debug_draw.hpp](debug_draw.hpp) for signatures. Build with `make Graphics/DebugDraw` and run `make test-Graphics-DebugDraw`.
