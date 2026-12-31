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
| Windows default | `./Test/visual_tester.exe` |
| Windows high performance | `./Test/visual_tester_discrete.exe` |
| Linux | `./Test/visual_tester` |

The program shows 40 frames in a 960 by 540 window, 40 in fullscreen,
then 40 back at 960 by 540. Each stage reports its renderer. Windows
selects the GPU according to driver and OS settings. The tester never
requests a display mode change. Closing the window stops the run.

The [fox scene](../../Examples/gpu_canvas/scene.hpp) compares every GPU
canvas pixel with an independent software render. The direct path checks
nine back buffer samples before each swap. On Windows this path resizes
one window while checking the OpenGL context identity each frame.

## Intel presentation diagnostics

The default Windows build writes `Test/build_logs/visual_tester.exe.log`
relative to the project root when installed in `Test`. The log directory
is resolved beside the executable and each run replaces the previous log.

On Intel, the default tester keeps a fixed hidden OpenGL drawable and
uses GPGR to scale the GPU capture into a Windows bitmap. GPGR
submits the complete image and new window bounds
together using UpdateLayeredWindow. The first and last stages use a
borderless window. Escape exits early. This workaround bypasses direct
OpenGL swaps and does not measure native swap performance.

Exit status 0 means all three stages completed. Status 3 means early exit,
4 indicates a draw or reference failure and 5 indicates a presentation
failure. Physical display flicker still requires visual observation.

For unattended direct GPU testing, use the separate
[hidden readback program](../../Docs/gpu_canvas_validation.md).
