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

## Deferred lighting

Run `python -B tools/check_gpu_canvas.py --scene` against the full test archive. Use `--discrete` for the high-performance adapter on Windows. Set `--frames 65536` for sustained checks. The hidden scene draws geometry to separate depth targets, compares 126 results with shadow_visibility over seven light angles, two projection types and nine filter widths, then exercises eight simultaneous lights. The remaining frames resolve both a single light and two lights with distinct maps. The Linux probe hides archive symbols so the OpenGL driver retains its own allocator. The canvas-only `--trace` option measures presentation separately.

### Million-frame Windows runs

Both adapters completed 1,000,000 hidden 128 × 128 frames each. The Windows
builds used GCC 13.2 with -O2, the current Libft scene and graphics sources,
and a prebuilt Full_Libft_test.a from a separate Libft checkout for
dependencies. Use the scene command above with `--frames 1000000`.

| Adapter | Scene time (s) | Samples after 15 s | Peak private bytes | Peak dedicated bytes | Peak shared bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| Intel Raptor Lake | 124.58 | 54 | 63,434,752 | 0 | 39,739,392 |
| NVIDIA RTX 4080 Laptop | 136.35 | 58 | 153,432,064 | 8,409,088 | 26,877,952 |

About every two seconds the observer recorded process private bytes and
summed Windows GPU Process Memory counters for that process. The table
excludes the first 15 seconds. Comparing the medians of the first and last
ten retained samples, Intel private memory went from 63,365,120 to
63,320,064 bytes and NVIDIA from 146,345,984 to 153,432,064 bytes.
Shared usage stayed constant on both. NVIDIA dedicated usage fluctuated
between 7,307,264 and 8,409,088 bytes. The counters include driver activity.
A longer allocation trace would help identify the cause of the NVIDIA
private memory increase. These hidden runs cannot verify visible transitions.

### NVIDIA resource replacement

The same hidden RTX 4080 Laptop scene passed 3,000,000 frames in 375.55 s.
With the sampling method above, the first and last ten private byte medians
were 142,675,968 and 175,943,680 across 174 retained samples. Dedicated
usage peaked at 8,421,376 bytes and shared usage at 26,877,952 bytes.
The increase in private memory recurred over this longer interval.

Use `--scene --discrete --frames 3000000` for the extended run. By default
the test replaces the scene surface and uploads geometry every 64 frames.
The same block checks invalid requests and preservation of existing data.
Use `--frames 65536` with the intervals below to compare performing that
block only on the first frame with performing it on every frame.

| Option | Scene time (s) | Peak private bytes | Peak dedicated bytes | Peak shared bytes |
| --- | ---: | ---: | ---: | ---: |
| `--resource-interval 65536` | 7.63 | 133,115,904 | 7,131,136 | 16,408,576 |
| `--resource-interval 1` | 132.29 | 138,391,552 | 9,297,920 | 17,440,768 |

Both runs passed. The observer waited 250 ms between samples and excluded
the first second. Repeating the block every frame increased total scene
time roughly 17-fold. Private memory rose in both runs. These short
checks differ in duration and cannot attribute the longer run's growth to
a specific allocation or establish whether it eventually levels off.

### Repeated hidden contexts

Use the following commands after building the host test archive.

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --frames 1000000 --scene-cycles 3
python -B tools/check_gpu_canvas.py --scene --require-renderer Intel --frames 128 --resource-interval 1 --scene-cycles 64
```

By default each cycle creates a window and context in the same process,
draws the requested frames, releases the scene and destroys the window.
The probe checks each replaced surface's textures, framebuffer and vertex
array and each replaced mesh's buffers and vertex array before another
allocation can reuse the old names. It binds each surface array once to
make the name observable, restoring the previous binding. It checks that
same-size resizes preserve object names and that rejected resizes and
uploads preserve the previous live resources. It also checks final object
and shader program deletion and that no context remains current.

With replacement every iteration, full drawing, setup alone and drawing
without readback each passed these hidden checks on three backends.

| Backend | Cycles per mode | Iterations per cycle |
| --- | ---: | ---: |
| NVIDIA RTX 4080 Laptop GPU | 3 | 2,048 |
| Intel UHD Graphics | 3 | 128 |
| Ubuntu llvmpipe via WSLg | 4 | 128 |

All Windows cycles ended with zero Libft live bytes. A temporary Windows
test build that omitted one deletion at a time failed as expected for an
index buffer (exit 36), framebuffer (29) and surface vertex array (29).
The same build passed with all deletions enabled. These queries check
object names. They do not measure when a driver returns backing memory.

On Windows each `Memory` line lists the phase, process private bytes, handle
count, GDI count and USER count. The probe samples before and after window
initialization, every 100,000 frames, after drawing, after resource release
and after window destruction. These process counters include driver memory.
They cannot identify the allocator or measure dedicated GPU memory.

The RTX 4080 Laptop passed three consecutive million-frame cycles. Each
cycle used the default 64-frame replacement interval. Windows builds used
the checkout's scene and graphics sources with prebuilt Libft
archive dependencies. Other checks ran concurrently during part of the test.

| Cycle | Draw time (s) | Private bytes after release | Private bytes after destruction | Handles after destruction |
| --- | ---: | ---: | ---: | ---: |
| 1 | 96.44 | 112,943,104 | 112,091,136 | 333 |
| 2 | 81.77 | 127,737,856 | 126,885,888 | 331 |
| 3 | 81.17 | 146,911,232 | 146,059,264 | 331 |

After destruction GDI and USER counts stayed at 7 and 12. Private memory
rose by 32.4 MiB between the first and third teardown. The object checks
passed, but the origin of that growth remains unresolved.

Intel passed 64 cycles of 128 frames with replacement every frame. After
destruction handle counts ranged from 247 to 248, GDI and USER counts
stayed at 1 and 7, and private bytes ranged from 108,613,632 to 133,591,040.
Ubuntu llvmpipe passed four cycles of the same workload with the freshly
built Ubuntu archive. All three tests ran without visible presentation.

### Idle control and allocation balance

With `--scene-cycles` on Windows, each process sample now includes a
`CMA` line giving Libft allocation count, free count, current bytes and
peak bytes. The checker compares outstanding allocations and current bytes
before window creation and after destruction. Use `--idle-seconds` to hold
the completed scene without issuing draws. The probe samples every ten
seconds and at the end of the hold.

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --scene-cycles 3 --frames 128 --idle-seconds 60
python -B tools/check_gpu_canvas.py --scene --discrete --scene-cycles 3 --frames 600000
```

The two hidden NVIDIA processes overlapped. Each cycle used one tracked
80-byte allocation and returned to zero live bytes. Private process memory
after each teardown was as follows.

| Workload | Cycle 1 | Cycle 2 | Cycle 3 |
| --- | ---: | ---: | ---: |
| Idle after 128 frames | 102,461,440 | 105,086,976 | 104,644,608 |
| 600,000 frames | 123,666,432 | 137,347,072 | 132,485,120 |

Rendering took 44.5 to 47.9 seconds per cycle. The different durations and
overlapping runs limit comparisons. The private byte increases persisted
outside Libft's tracked live allocations. These samples cannot attribute
the increases to a specific allocator or establish a driver leak.

### Default heap and context control

On Windows, add `--heap-summary` to a scene cycle test. Each `Heap` line
lists allocated, committed and reserved bytes on the Windows default heap,
followed by committed private bytes, the subset with exactly PAGE_READWRITE
protection, committed mapped bytes and private committed bytes marked
PAGE_WRITECOMBINE. Older reports omit that final field. The page counts come from a
VirtualQuery walk. These process measurements overlap and should never be
added together. The walk is sequential, so allocations can change during
sampling. Other heaps and direct virtual allocations can contribute to
private memory.

With a Windows test archive, compare separate hidden processes using

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 64 --context-only
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 64 --frames 128
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 4 --frames 200000
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 4 --frames 200000 --resource-interval 200000
```

Local RTX 4080 Laptop runs compiled the scene and graphics sources directly
with staged Windows RenderTarget and DUMB dependencies. All returned to
zero tracked live bytes after each teardown. For 64 cycles, the median
process private bytes after destruction changed as follows.

| Workload | First eight cycles | Last eight cycles |
| --- | ---: | ---: |
| Window and context only | 56,299,520 | 56,102,912 |
| 128 frames per cycle | 107,077,632 | 119,529,472 |

The Windows default heap's allocated byte count was unchanged between
the first and last teardown in both runs. The empty control skips scene
setup, drawing and scene release together. It cannot distinguish those
three stages.

For four cycles of 200,000 frames each, these are changes in bytes from
the first teardown to the fourth.

| Resource replacement | Process private | Default heap allocated | Committed private | Private PAGE_READWRITE |
| --- | ---: | ---: | ---: | ---: |
| Every 64 frames | 13,119,488 | 12,030 | 13,090,816 | 13,078,528 |
| Initial setup only | 9,023,488 | 12,030 | 9,003,008 | 8,466,432 |

Growth occurred even without repeated resource replacement. The observed
default heap change explains little of the total. These single runs cannot
establish a leak or identify an owner. The next comparison isolates scene setup
and release from draw submission.

### Scene setup and pixel readback

Use the same frame count and replacement interval for each control. On
Windows, run the following commands separately with the Windows archive.

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 128 --frames 128 --setup-only
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 128 --frames 128
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 128 --frames 128 --no-readback
```

Setup retains shader creation, surface updates, mesh uploads, invalid-input
checks and object teardown. It skips clears, draws, lighting and pixel
reads. The current probe binds surface vertex arrays for the
lifetime checks even during setup. The earlier measurements below
predate that change.
The no-readback run keeps drawing and lighting but skips pixel sampling
and value checks. Use the default mode for image correctness.

The same Windows executable ran each workload in a separate process on
the RTX 4080 Laptop with staged RenderTarget and DUMB dependencies.
These values are medians after teardown in the first and last 16 cycles,
in bytes. Each cycle used 128 iterations with a replacement interval of 64.

| Workload | Private first | Private last | Write-combined first | Write-combined last |
| --- | ---: | ---: | ---: | ---: |
| Setup | 65,069,056 | 65,331,200 | 8,011,776 | 8,536,064 |
| Full scene | 69,193,728 | 87,007,232 | 11,747,328 | 28,508,160 |
| Draw without readback | 69,111,808 | 85,893,120 | 11,665,408 | 26,345,472 |

The default heap's allocated byte median was unchanged for each workload.
Libft tracked zero live bytes after each teardown. Earlier paired runs in
both orders also showed growth during drawing with and without readback.
Both controls and the full scene passed four hidden Ubuntu llvmpipe cycles
with replacement every iteration.

A separate full run of 1,000 cycles of 128 frames passed all pixel and
object checks. The first and last 100 teardown samples had private byte
medians of 117,358,592 and 128,499,712. The peak was 128,610,304.
This run predates the write-combined counter. Growth slowed and fluctuated.
It remains unclear whether it eventually stops.

The short repeated-context workload concentrated growth in write-combined
pages. The earlier 200,000-frame cycles showed growth in ordinary read/write
pages. Page protections do not establish ownership. The following long
runs track both categories.

### Memory after context destruction

On Windows, `--settle-seconds` samples the process after the scene has
released its objects, destroyed its window and verified that WGL has no
current context or device context. Each cycle waits before creating the
next window. Samples appear every ten seconds and at the end of the wait.
`--idle-seconds` holds the scene before release. Both waits together can
total up to 300 seconds across all cycles. The checker verifies Libft
allocation balance at teardown and again at every post-destruction sample.

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 4 --frames 200000 --settle-seconds 20
```

The first comparison used three separate RTX 4080 Laptop processes without
waits. Each ran four cycles of 200,000 iterations with the default 64-frame
replacement interval. Changes below are in bytes from the first teardown
to the fourth.

| Workload | Process private | Ordinary PAGE_READWRITE | Write-combined | Default heap allocated |
| --- | ---: | ---: | ---: | ---: |
| Setup | 1,183,744 | 1,179,648 | 0 | 0 |
| Full scene | 4,775,936 | 4,755,456 | 0 | 12,030 |
| Draw without readback | 15,351,808 | 15,306,752 | 0 | 12,030 |

The full scene repeated with 20 seconds of observation after each
destruction. All samples below are bytes. The local measurements used
the checkout's scene and graphics sources with staged Windows RenderTarget
and DUMB dependencies.

| Cycle | Private at teardown | Private at 10 s | Private at 20 s | Ordinary PAGE_READWRITE at 20 s | Write-combined at teardown |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1 | 122,208,256 | 115,412,992 | 115,462,144 | 87,347,200 | 25,378,816 |
| 2 | 128,446,464 | 117,960,704 | 117,850,112 | 89,776,128 | 29,069,312 |
| 3 | 132,141,056 | 121,655,296 | 121,655,296 | 93,577,216 | 29,069,312 |
| 4 | 137,392,128 | 126,775,296 | 126,705,664 | 98,652,160 | 29,200,384 |

Write-combined bytes fell to 18,595,840 at every 10- and 20-second
sample. At 20 seconds, ordinary read/write pages rose by 11,304,960 bytes
between cycles one and four. The default heap's allocated bytes fell by
45,424 over those same samples. Libft tracked zero live bytes throughout
each post-destruction wait. The wait separates one transient component
from memory still present after 20 seconds. The trace below investigates allocation ownership. These runs cannot establish a leak or predict the
outcome of a longer wait.

### Allocation ownership on Windows

A process-local debugger trace used the RTX 4080 Laptop, the same staged
archives and four full 200,000-frame cycles with a 20-second wait after
each teardown. The diagnostic build grouped committed private pages
with exactly PAGE_READWRITE protection by VirtualQuery allocation base.
The sum matched the ordinary read/write counter at all 20 snapshots.

The debugger recorded NtAllocateVirtualMemory requests of at least
64 KiB with a specified base address. It matched their requested addresses
against reservations in that process. All 121 observed requests inside
the growing 1 GiB reservation had nvoglv64.dll, the NVIDIA OpenGL module,
as the caller above the Windows allocation functions. The second 1 GiB
reservation had two such requests from nvgpucomp64.dll. Its ordinary
read/write pages remained at 262,144 bytes throughout the settled samples.
The reservation sizes describe address space. The committed amounts below
are much smaller.

| Cycle | Private bytes at 20 s | Ordinary read/write at 20 s | In the growing reservation | Outside it |
| --- | ---: | ---: | ---: | ---: |
| 1 | 122,982,400 | 94,834,688 | 51,773,440 | 43,061,248 |
| 2 | 125,939,712 | 97,783,808 | 54,722,560 | 43,061,248 |
| 3 | 129,417,216 | 101,257,216 | 58,195,968 | 43,061,248 |
| 4 | 134,012,928 | 105,844,736 | 62,783,488 | 43,061,248 |

The increase in the reservation accounted for all 11,010,048 additional
ordinary read/write bytes. The stack samples identify the module requesting
memory in that range. They cannot distinguish caching, fragmentation or
a leak. The trace observed requests at entry, so individual request sizes
are not a measure of bytes retained. A prior attempt using return
breakpoints stopped during initialization and is excluded. The entry-only
trace exited normally and passed the full scene report checks.

### Thirty context lifetimes

The hidden Windows run used an NVIDIA GeForce RTX 4080 Laptop GPU with
driver 32.0.16.1742. It built the current GPGR sources with the test hook
and linked local Windows dependency archives. The following command runs
the same workload against a Windows test archive.

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --memory-summary --scene-cycles 30 --frames 100000 --settle-seconds 10
```

All 30 fresh contexts passed drawing, readback and object deletion checks
with resource replacement every 64 frames. The table shows selected
samples ten seconds after each teardown, in bytes.

| Cycle | Process private | Ordinary read/write |
| ---: | ---: | ---: |
| 1 | 114,376,704 | 86,261,760 |
| 5 | 125,153,280 | 97,050,624 |
| 11 | 132,739,072 | 104,660,992 |
| 16 | 144,359,424 | 116,264,960 |
| 24 | 162,295,808 | 134,156,288 |
| 30 | 162,287,616 | 134,156,288 |

Private bytes increased by 47,910,912 between the first and last samples.
The ordinary read/write subset grew by 47,894,528 bytes. Write-combined
pages stayed at 18,595,840 bytes and default heap allocations decreased
by 50,154 bytes. Libft reported zero live bytes after every teardown.
This run recorded process counters without allocation stacks. It cannot
identify the owner of the increase, establish a leak or prove a ceiling.

Use `--memory-summary` with Windows scene cycles to print the first,
minimum, maximum, first peak cycle, last and signed change for each
counter on standard error. Standard output retains the raw report.
The summary uses the last settled sample per cycle, or the destruction
sample when no wait was requested. Peaks exclude in-frame measurements.
The checker also compares outstanding Libft allocations and live bytes
at every cycle start against the first baseline.

### 120 context lifetimes

The hidden RTX 4080 Laptop probe completed three million frames in 120
fresh contexts. The run linked current graphics sources with staged Windows
RenderTarget and DUMB dependencies. With a Windows test archive, repeat with

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --memory-summary --scene-cycles 120 --frames 25000 --settle-seconds 1
```

These samples in bytes were taken one second after destruction. The shorter
wait and different frame count per context limit comparisons with the
30-cycle run.

| Cycle | Process private | Ordinary read/write | Write-combined |
| ---: | ---: | ---: | ---: |
| 1 | 75,350,016 | 48,685,056 | 17,252,352 |
| 20 | 97,255,424 | 62,210,048 | 25,640,960 |
| 40 | 88,518,656 | 53,551,104 | 25,640,960 |
| 60 | 96,948,224 | 61,960,192 | 25,628,672 |
| 80 | 106,721,280 | 73,887,744 | 23,449,600 |
| 100 | 126,943,232 | 91,975,680 | 25,546,752 |
| 120 | 99,696,640 | 66,875,392 | 23,449,600 |

Private bytes first peaked at cycle 97 and fell by 27,246,592 bytes
before the last sample. They ended 24,346,624 bytes above the first sample.
Allocated bytes on the default heap fell by 49,546. Handles fell from
326 to 323. Libft tracked zero live bytes after each teardown. The process
released some memory during the run, but ownership and the long-term
upper bound remain unresolved.

The checker now compares Libft live bytes and outstanding allocation count
at scene release against the initialized context, even for fresh contexts.
The long run above started before this additional check. It passed the
teardown checks. The new check passed three further hidden 128-frame cycles
and 3,281 cycles replayed from 30 earlier NVIDIA reports. Five instrumented
reports had separate page histograms appended. Only the scene records
were replayed. Two negative cases detected a changed byte count or
allocation count at release despite a clean final teardown.

### Thirty scenes in one context

Use `--reuse-context` on Windows with at least two scene cycles. The
window and graphics context remain open while the test releases and
recreates each scene's programs, meshes and surfaces. The test checks
the released objects before starting another scene.

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --memory-summary --scene-cycles 30 --frames 100000 --settle-seconds 10 --reuse-context
```

With this option, the summary takes its sample after each scene release
while the context is still open. When a wait is configured it uses the
last `retained` observation. The final `destroyed` sample checks the
original allocation balance separately. It occurs immediately after the
last wait and context destruction.

The RTX 4080 Laptop GPU completed all three million frames with the
same replacement interval and waits as the fresh-context run above.
Selected measurements after ten seconds, in bytes, were as follows.

| Cycle | Process private | Ordinary read/write |
| ---: | ---: | ---: |
| 1 | 79,572,992 | 49,405,952 |
| 5 | 90,464,256 | 60,268,544 |
| 11 | 86,147,072 | 57,200,640 |
| 16 | 99,966,976 | 69,783,552 |
| 24 | 96,735,232 | 66,617,344 |
| 30 | 98,570,240 | 68,337,664 |

Process private memory increased by 18,997,248 bytes, peaking at
100,327,424 bytes in cycle 19. Ordinary read/write pages accounted for
18,931,712 bytes of the endpoint difference. Libft tracked one 80-byte
allocation throughout the retained samples and zero after destruction.
Process private memory immediately after destruction was 97,718,272 bytes.

Growth occurred even when the context was reused. The two separate
processes had different starting footprints and sampled different
context states. Their difference cannot quantify the cost of recreating
a context or identify the owner of the retained pages.

### Three million frames without a debugger

A separate instrumented process repeated three cycles of one million
frames each with the same 64-frame replacement interval, adding a 20-second
wait between cycles. Each scene passed the drawing and deletion checks.
Libft tracked zero live bytes after each teardown. The region totals agreed
with the ordinary read/write counter at all 15 snapshots.

| Cycle | Private bytes at teardown | Private at 20 s | Ordinary read/write at 20 s | Largest 1 GiB reservation by read/write bytes at 20 s |
| --- | ---: | ---: | ---: | ---: |
| 1 | 136,171,520 | 129,114,112 | 100,986,880 | 63,111,168 |
| 2 | 151,642,112 | 140,959,744 | 112,857,088 | 75,038,720 |
| 3 | 142,925,824 | 132,206,592 | 104,095,744 | 66,256,896 |

The largest reservation released 8,781,824 ordinary read/write bytes
between cycles two and three. The second 1 GiB reservation stayed at
262,144 bytes of that type. Write-combined pages returned to 18,595,840
bytes at every 10- and 20-second sample. This process did not reproduce
the original 32.4 MiB increase. The pattern is consistent with the traced
run, but only the debugger run captured caller information. The original
run had no allocation stacks, so its exact byte attribution is unknown.

To repeat the workload with the standard counters, use

```sh
python -B tools/check_gpu_canvas.py --scene --discrete --require-renderer NVIDIA --heap-summary --scene-cycles 3 --frames 1000000 --settle-seconds 20
```

The standard checker emits process totals. The extra region and caller
observations above used temporary local instrumentation. The probe grouped
private committed PAGE_READWRITE sizes by AllocationBase in the existing
VirtualQuery walk. It summed all regions with each base for the reservation
size. Match addresses only within the same process, and check the grouped
totals against the Heap lines before comparing cycles.
