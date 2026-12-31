# GPGR fox demo

This example uses the [original fox animation](../graphics_animation/)
and draws each frame through [ft_gpu_canvas](../../Modules/Backends/GPGR/README.md#gpu-canvas).
The host owns the GPU window. The canvas and animation are destroyed before
the context. Close the window to exit.

Build from the Libft root with GNU Make and GCC. GPGR uses DUMB's platform
input registration, so the example links the controls archive as well.

```sh
make -j4 GPGR DUMB Graphics/Animation
```

On Linux, keep archive symbols private so graphics drivers use their own
allocation functions.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Werror Examples/gpu_canvas/main.cpp \
    -Wl,--start-group Modules/GPGR/GPGR.a build/features/Graphics/Animation.a \
    Modules/DUMB/dumb.a -Wl,--end-group -Wl,--exclude-libs,ALL \
    -pthread -lz -lX11 -lGL -ldl -o build/fox-gpu
./build/fox-gpu
```

On Windows, use a MinGW shell.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Werror Examples/gpu_canvas/main.cpp \
    -Wl,--start-group Modules/GPGR/GPGR.a build/features/Graphics/Animation.a \
    Modules/DUMB/dumb.a -Wl,--end-group -pthread -lz -lws2_32 -lgdi32 \
    -lwinmm -ldbghelp -lopengl32 -o build/fox-gpu.exe
./build/fox-gpu.exe
```

This demo uses a 320 by 180 canvas stretched to the window. It intentionally
recreates the changing backdrop and submits two sheet uploads per frame.
For a stable atlas, upload once and draw multiple sprites per call. The
[hidden check](../../Docs/gpu_canvas_validation.md) compares every canvas
pixel against the software renderer for the complete 120-tick loop.
