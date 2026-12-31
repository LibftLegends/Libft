# GPGR canvas validation

Use the [standalone visual tester](../Test/Visual/README.md) for a visible
windowed and fullscreen run. It is separate from the ordinary regression
tester and from the hidden command below.

Run the [hidden integration program](../Test/Reference/test_gpgr_canvas.cpp)
after building the current full test archive. The command uses the real
[GPGR window and canvas](../Modules/Backends/GPGR/README.md#gpu-canvas).
On Windows the test hook suppresses ShowWindow. Linux wraps XMapWindow
and uses a private, unmapped GLX drawable. A working DISPLAY is required.

```sh
python -B tools/check_gpu_canvas.py
python -B tools/check_gpu_canvas.py --discrete --require-renderer NVIDIA
```

The second command is Windows specific. The switch requests a high-performance
adapter for this executable. Driver policy decides which adapter runs.
Use `--require-renderer` to check the actual GL renderer string. Build and
link the probe with the same test configuration as the archive. For a
nonstandard archive location pass `--archive path/to/Full_Libft_test.a`.

## What is exercised

- The full tester runs 35 lifecycle cases without a display. They cover
  construction, failed initialization, move sources, self moves, repeated
  destruction and invalid calls on fresh, destroyed and failed objects.
- Each live run repeats 32 allocation, draw, blend, readback and destruction
  cycles. It checks stale texture names, replacement, clipping, zero and
  oversized extents, padded source rows, invalid lists and failure recovery.
  Another 42 source and destination pairs cover resource transfers.
- A 513-sprite draw crosses eight batch boundaries. An invalid final sprite
  must leave the entire target unchanged. Another 315 odd and even target
  rectangles check clipped sampling against an independent integer formula.
- Six window sizes exercise real native resize events and buffer swaps.
  Win32 can cap an oversized window. The probe checks the reported dimensions
  against GetClientRect. Each size checks orientation and boundary pixels.
  A separate 2560 by 1600 offscreen target checks all 4,096,000 pixels.
- The [fox example](../Examples/gpu_canvas/README.md) compares 120 complete
  animation frames with the software renderer. This covers 6,912,000 pixels.
  A separate 600-frame workload submits 512 sprites at 1280 by 720 and checks
  the complete final image. Its elapsed time includes a final GPU wait and
  excludes window presentation.
- On Windows, destroy the window, reopen hidden fullscreen, check dimensions
  and a corner pixel, swap and return to a new 320 by 180 window.

## Driver observations

| Platform | Reported OpenGL renderer | Outcome |
| --- | --- | --- |
| Windows | Intel RaptorLake-S Mobile Graphics Controller, 4.6 build 32.0.101.6129 | Passed, including hidden 1920 by 1200 fullscreen |
| Windows | NVIDIA GeForce RTX 4080 Laptop GPU, 4.6 driver 617.42 | Passed, including hidden 1920 by 1200 fullscreen |
| Ubuntu under WSL | Mesa 25.2.8 llvmpipe, OpenGL 4.5 | Passed on software rendering |

The Windows session capped the largest window request at 1924 by 1181.
Mesa returned black pixels after a GLX resize until the current drawable
was detached and rebound. The Linux backend does this once after processing
a group of size changes and only for its own current drawable. The Linux
probe also keeps archive symbols private. With globally exported allocation
overloads the first run failed inside LLVM.

## Optional Windows trace

```sh
python -B tools/check_gpu_canvas.py --trace build/integrated.csv --require-renderer Intel
python -B tools/check_gpu_canvas.py --discrete --trace build/discrete.csv --require-renderer NVIDIA
```

Use a new CSV path. Each run first executes the correctness checks. The
trace warms up for 30 seconds, then records 10,000 frames with 512 sprites
and back buffer swaps at 1280 by 720. A ring of 128 GL_TIME_ELAPSED queries
measures drawing and presentation to the back buffer. The query ends before
the swap. CPU submission and swap durations use a monotonic clock. The
interval between successive swap returns includes event handling, query
collection and periodic memory sampling. The last 128 queries drain after
a final wait. Rows with ready equal to zero required a blocking query read.
Private bytes measure process memory. They do not measure graphics memory.

Hidden windows cannot establish actual scanout, tearing, focus changes,
user-visible latency or monitor refresh deadlines. A single diagnostic
trace cannot establish a performance improvement. Follow the
[performance review](code_first_game_engine_performance.md) for controlled
comparisons. A physical presentation run and macOS verification remain open.

## Local diagnostic run, 2026-12-31

Both Windows devices completed 10,000 hidden frames after a 30-second
warmup. These are individual observations under different swap pacing.
The timing runs used the original hidden workload. The visible transition
code was tested separately.

| Adapter | Measurement (ms) | p50 | p90 | p95 | p99 | p99.9 | Max |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Intel | Submission | 0.0475 | 0.1235 | 0.1757 | 0.3215 | 0.4842 | 1.9803 |
| Intel | Swap | 0.0693 | 0.1658 | 0.2459 | 0.4436 | 0.8317 | 1.2712 |
| Intel | Interval | 0.3004 | 0.5161 | 0.7234 | 1.4980 | 2.3797 | 2.9856 |
| Intel | GPU | 0.2956 | 0.4235 | 0.4250 | 0.4914 | 1.1924 | 2.1577 |
| NVIDIA | Submission | 0.1411 | 0.1830 | 0.2033 | 0.2805 | 0.4136 | 0.5948 |
| NVIDIA | Swap | 16.5170 | 16.6702 | 16.7178 | 16.8418 | 17.0778 | 17.9800 |
| NVIDIA | Interval | 16.6678 | 16.8113 | 16.8562 | 16.9732 | 17.2297 | 18.1008 |
| NVIDIA | GPU | 0.1055 | 0.1249 | 0.1290 | 0.1352 | 0.1485 | 2.2374 |

Intel had 8,733 pending queries when read, so its intervals include query
waits. Private bytes began at 49,053,696, reached 85,917,696 by frame 1,000
and finished at the observed peak of 86,347,776. NVIDIA had no pending
queries and went from 189,882,368 private bytes to 185,331,712. The short
workloads do not rule out a long-session leak.

### Visible transition regression

The first Windows visual tester recreated the window for every stage.
The user observed repeated black frames. The Intel run reported a black
sample at (960, 0) on tick 48 with a correct canvas and no GL error.
The NVIDIA run passed the sampled checks. Those observations do not
establish a cause. The Windows tester now keeps its window and context
alive, checks their identity and changes the window style in place. The
hidden harness runs this same transition code at 960 by 540, 1920 by 1200
and 960 by 540. Both adapters passed all 120 frames. Repeating the visible
check is reserved for the user.

### Follow-up on the Intel tester

The user confirmed that the NVIDIA executable ran correctly. The Intel
version still flickered and closed early. The exact exit status of that
visible run was unavailable. The later visible run completed with four
fullscreen back buffer mismatches at ticks 55, 56, 59 and 62. Redrawing
recovered each sample but the user still observed flicker.

The [default Intel tester](../Test/Visual/README.md#intel-presentation-diagnostics)
now submits the verified GPU capture through a separate layered window.
A hidden run passed all 120 canvas comparisons, scaled sample checks and
window bounds checks at 960 by 540, 1920 by 1200 and 960 by 540.
Visible confirmation remains open. The discrete tester and direct GPU
probe still exercise native buffer swaps.

### Engine presentation

The default visual tester and the game example now share
[GPGR canvas windows](../Modules/Backends/GPGR/README.md#canvas-windows).
The hidden Intel run exercised composed and direct presentation. The
NVIDIA RTX 4080 Laptop GPU used direct presentation. Both passed move,
input routing and teardown. The Intel probe checked all four corner colors
at even and odd output sizes, injected bitmap, scale and submit failures,
then recovered and ran the 120-frame sequence. Visible feedback applies
to the earlier tester implementation. The integrated version has only
been retested hidden.

### Hidden pipeline performance on Windows

Run these commands from the library root with a matching full test archive.
The [benchmark](../tools/check_gpu_pipeline.py) recompiles the GPGR path
at `-O3` with hidden-window hooks and stores unique CSV files under
`Test/build_logs`. Neither command opens a visible window.

```powershell
python -B tools/check_gpu_pipeline.py --require-renderer Intel
python -B tools/check_gpu_pipeline.py --discrete --require-renderer NVIDIA
```

The [workload](../Test/Efficiency/Standalone/check_gpu_pipeline.cpp) warms
up for 30 seconds and records 10,000 frames. It polls events, prepares 512
sprites, draws a resident atlas, applies one directional light with a 3 by 3
shadow filter and resolves color at 320 by 180. Output is 1280 by 720.
The program verifies final pixel colors and checks that the window stayed
hidden at both endpoints. It samples private bytes and GDI handles 101 times.

The CPU clock measures time inside the calls. Rendering includes command
submission and presentation can include waiting for prior GPU work. Intel
composition also reports time inside StretchDIBits and UpdateLayeredWindow.
The native swap and composition paths have different pacing. Counts over
nominal 60 Hz periods describe elapsed time, not observed display misses.
The trace cannot establish visible smoothness, physical input latency or GPU
execution time. Run the separate visible tester manually for display checks.

### Projected shadow checks

The [hidden lighting test](../Test/Reference/test_gpgr_lighting.hpp)
rasterizes a light-space triangle without a color buffer, projects four
scene depths into its map, uploads visibility and checks direct and ambient
channels. It then changes a mask byte to exercise fractional visibility.
This passed on Intel Raptor Lake and NVIDIA RTX 4080 Laptop on Windows and
Mesa llvmpipe on Ubuntu. The same probe checks wrong-sized masks and
preservation of the last successful image.

The [CPU reference](../Test/Reference/test_graphics_shadow.cpp) verifies
13,824 single-point comparisons and 262,144 projected pixels across 64
camera positions and five filter radii. It passed against the optimized
Windows Shadow archive and under Ubuntu ASan and UBSan. The registered
sanitizer runs passed 19 Render3D and 50 Shadow tests. The performance
document records [projection timings](code_first_game_engine_performance.md#cpu-shadow-projection).
