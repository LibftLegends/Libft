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
visible run was unavailable. The default executable now logs diagnostics
and uses the [Intel retry policy](../Test/Visual/README.md#intel-presentation-diagnostics).
The hidden Intel probe recovered from one, two and three consecutive
black buffers. Four consecutive mismatches failed as expected. The
120-frame hidden transition sequence also passed. Visible confirmation
of this change remains open.
