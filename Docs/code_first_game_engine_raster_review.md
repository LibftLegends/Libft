# CPU raster timing investigation

This is an early measurement for the [performance review](code_first_game_engine_performance.md).
It covers headless CPU drawing on one shared Linux workstation with a
Core i5-6500 and GCC 10.5.0. It excludes presentation, window events,
simulation, startup, GPU work and input latency. Treat the results as
diagnostics. The longer release review remains open.

## Method

The [fixture](../Test/Reference/test_graphics_frame_times.cpp) uses a
160 by 90 logical canvas. Each workload runs three untimed frames and
then 200 frames at native scale, 30 at 720p, 30 at 1366 by 768, 20 at
1080p and eight at 4K. Time each frame from before beginning work through
`finish` with a monotonic clock. Capture and checksum the final frame
outside the timer. Identical frames make it possible to isolate rendering
from game logic. They also favor warm caches.

| Workload | Draws after clearing |
| --- | --- |
| clear | None |
| menu | Measure, place and draw PLAY and EXIT |
| opaque | One full-screen 8 by 8 opaque image |
| mixed | One full-screen image with alpha bytes 0, 127 and 254 |
| sprites | 120 mixed 8 by 8 sprites with gaps and clipped edges |

The baseline sampled each output pixel separately. Each sample mapped
from framebuffer to canvas and from canvas to atlas using integer division.
A nonmatching aspect ratio also caused one full clear before the viewport
clear. The candidate paints only the exposed borders. For draws spanning
at least four visible horizontal pixels per source column on average, it
rounds up through the two mappings to find the next texel boundary.
Transparent runs skip writes, opaque runs fill directly and partially
transparent runs reuse the result while the background stays identical.
Downscales and small draws retain the per-pixel sampler.

## Repeating the comparison

Use the same fixture for both builds. Save the baseline executable before
editing the renderer. Compile the timed translation units directly with
optimization so a cached unoptimized archive cannot supply the hot path.
The archive below provides common support code. Work from the checkout root.

```sh
make -j1 UI/Font
mkdir -p build/pairs
variant=before
nice -n 15 g++ -O3 -std=c++17 -Wall -Wextra -Werror -DLIBFT_INTERNAL_HEADERS \
    Test/Reference/test_graphics_frame_times.cpp Examples/ui_layout/menu.cpp \
    Modules/Graphics/Renderer/graphics_renderer.cpp \
    Modules/Graphics/Render2D/graphics_render2d.cpp \
    Modules/UI/Font/ui_font.cpp Modules/UI/Layout/ui_layout.cpp \
    build/features/UI/Font.a -pthread -o "build/$variant"
```

Repeat the compile with `variant=candidate` after the change. Alternate
which build runs first. Run the following in a POSIX shell.

```sh
set -e
for pair in 1 2 3 4 5
do
    set -- before candidate
    if [ "$((pair % 2))" = 0 ]
    then
        set -- candidate before
    fi
    for variant in "$@"
    do
        nice -n 15 "build/$variant" > "build/pairs/$variant-$pair.csv" 2> "build/pairs/$variant-$pair.hash"
    done
done
python3 Test/Reference/test_graphics_frame_times.py build/pairs
```

The [analysis script](../Test/Reference/test_graphics_frame_times.py)
checks frame counts, sequence numbers and checksums before summarizing.
It reports the median of run medians and the median and range of paired
speedups. Tail and maximum times pool all candidate samples. Counts above
16.67 ms represent elapsed CPU drawing intervals longer than one refresh
at 60 Hz. No display deadlines were observed directly.

## Initial results

Five alternating pairs produced 7,200 timed frames per build. All 25
workload and size checksums matched across runs. The table gives elapsed
milliseconds. The range is the smallest to largest speedup across pairs.

| Size and workload | Before | After | Speedup range | After p95 | After max | Over 16.67 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 720p menu | 0.60 | 0.49 | 1.06–1.83× | 1.11 | 6.80 | 0/150 |
| 720p sprites | 18.09 | 4.50 | 1.92–4.60× | 62.39 | 336.14 | 14/150 |
| 1366 by 768 clear | 1.00 | 0.47 | 1.89–2.68× | 1.62 | 6.98 | 0/150 |
| 1080p clear | 0.98 | 1.00 | 0.91–1.03× | 2.26 | 11.39 | 0/100 |
| 1080p menu | 1.41 | 1.21 | 0.92–1.50× | 3.98 | 57.99 | 1/100 |
| 1080p opaque | 47.20 | 1.97 | 19.72–27.93× | 10.22 | 123.75 | 3/100 |
| 1080p mixed | 76.61 | 2.71 | 21.33–29.78× | 8.27 | 41.25 | 3/100 |
| 1080p sprites | 42.36 | 8.81 | 3.82–5.74× | 103.71 | 242.14 | 12/100 |
| 4K opaque | 210.40 | 8.43 | 21.74–33.93× | 90.31 | 250.78 | 4/40 |
| 4K mixed | 328.81 | 10.12 | 18.70–75.21× | 23.71 | 140.69 | 3/40 |
| 4K sprites | 175.01 | 18.80 | 6.94–18.54× | 59.38 | 226.43 | 39/40 |

**Follow-up.** The [crowd review](code_first_game_engine_crowd.md) measures
a later revision with in-place canvas expansion, batch draws and direct
window submission. The results here describe the earlier revision.

**Still open.** The 4K sprite workload alone exceeded one 60 Hz interval
in 39 of 40 frames. Even 1080p showed long stalls. These low-priority
runs shared a busy desktop. Elapsed time includes any scheduling delays,
and this fixture cannot attribute individual stalls. The 160 by 90 sprite
case stayed on the small-draw path and increased from 0.254 to 0.262 ms
(0.96–1.00×). Repeat with CPU time, scheduling traces, high-entropy
backgrounds and representative overlapping scenes before deciding whether
to specialize further. Check tiny draws and clears for regressions.
Use the full warmup, sample sizes and latency measurements from the
review protocol before making a frame-rate commitment.
