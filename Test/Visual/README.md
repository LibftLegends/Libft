# Visual tester

This is a standalone release executable with its own main function. Building
it never opens a window. The regular regression executable does not include
this directory or launch this program. No test archive or test-only hooks
are required.

From the Libft root, run `make visual-tester`. On Windows you can also run
`make visual-tester-discrete` for a second executable that requests the
high-performance GPU. Start either program explicitly when ready.

| Platform | Command |
| --- | --- |
| Windows default | `./build/visual_tester.exe` |
| Windows high performance | `./build/visual_tester_discrete.exe` |
| Linux | `./build/visual_tester` |

The program shows 40 frames in a 960 by 540 window, 40 in fullscreen,
then 40 back at 960 by 540. On Windows the tester changes the existing
window style and dimensions in place. It keeps the OpenGL context and
checks its identity every frame. No display mode change is requested. Closing the window stops the
run early. Each stage reports its actual renderer. Adapter selection
depends on the operating system and driver.

The [fox scene](../../Examples/gpu_canvas/scene.hpp) compares all canvas
pixels with an independent software render. The tester checks nine back
buffer samples per presented frame before swapping. Look for flicker,
unexpected letterboxing or display artifacts during the transitions.
A successful exit verifies rendering up to the back buffer. Physical scanout
still needs observation.

For unattended GPU testing, use the separate
[hidden readback program](../../Docs/gpu_canvas_validation.md).

## Intel presentation diagnostics

The default Windows build writes `visual_tester.exe.log` next to the executable
when that directory is writable. Each run replaces the previous log. Exit
status 0 means the three stages completed. Status 3 means the user closed
the window. Status 4 is a canvas or reference failure. Status 5 means the
presentation check failed. The preceding log entries give the tick, dimensions
and any mismatched pixel.

On Intel WGL, the tester requests synchronized swaps when available and
refreshes the back buffer selection at each mode change. A pixel mismatch
triggers at most three redraws of the same canvas, spaced 16 ms apart.
Only a verified frame is swapped. A persistent mismatch stops the test.
These changes are specific to the visual tester. The hidden probe exercises
the recovery path with deliberate black buffers before checking all 120 frames.
