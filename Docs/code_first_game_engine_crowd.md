# Crowd rendering measurements

[Reproduce with the crowd example](../Examples/sprite_crowd/README.md).
This is a focused part of the [engine performance review](code_first_game_engine_performance.md).
The full release review remains open.

## What changed

- The batch validates the atlas once and checks every instance before any
  writes. Each visible instance keeps its position in draw order. A native
  tile uses direct row indexing. Small scaled draws reuse source columns.
  An opaque backdrop permits a fixed denominator for straight-alpha blending.
- The software renderer composites magnified scenes at logical resolution
  in the existing back buffer. It expands the result in place from the
  bottom up, preserving fractional nearest-neighbor mapping and borders.
  Both sprites and text use the same canvas. Downscaling visits only the
  visible output pixels.
- The window adapter submits a borrowed pixel buffer synchronously. X11
  uses a temporary image descriptor to avoid an extra full-frame copy.
  Xlib still transfers pixels to the server.

## Scope

Linux on a shared Core i5-6500, GCC 10.5, C++17, single-threaded, nice 15.
The timing executables compiled the example, Simulation, Renderer and
Render2D translation units directly with `-O3` and linked common support
from the feature archives. The CPU implementation uses a 1920 by 1080
logical canvas at all sizes. 4K measures scaling and writing a full 4K
output. It does not simulate a larger world or add native 4K detail.

In 30-frame exploratory runs with the same population code and final
checksums, the original individual sprite loop at 1080p took median
21.24 ms for 10,000 small sprites and 71.47 ms for large sprites.
The first optimization reduced those to 3.79 and 9.89 ms. A resize check
then exposed a slow fractional-scale path. With large sprites, 20-frame
comparisons went from 27.85 to 5.50 ms at 720p and from 109.56 to 11.71 ms
at 1440p. Final image and stat checksums matched across those comparisons.
These improvements include changes to the common renderer and sampler.
Batching alone cannot account for them.

## Original CPU run before the repeated tile cache

Each row includes 500 measured frames after ten warmup frames. Times are
milliseconds. Update, draw and total are individual medians. Draw includes
preparing the sprite array. The percentiles and maximum refer to total
elapsed time per frame.

| Actors | Tile | Output | Update | Draw | Total | p95 | p99 | Worst |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1,000 | 8 | 1080p | 0.007 | 0.899 | 0.906 | 1.257 | 1.387 | 1.558 |
| 5,000 | 8 | 1080p | 0.032 | 1.840 | 1.872 | 2.197 | 2.487 | 2.955 |
| 10,000 | 8 | 720p | 0.063 | 2.705 | 2.769 | 3.168 | 3.572 | 3.676 |
| 10,000 | 16 | 720p | 0.063 | 5.150 | 5.212 | 5.600 | 5.849 | 6.247 |
| 10,000 | 8 | 1080p | 0.063 | 3.135 | 3.202 | 3.555 | 3.738 | 4.383 |
| 10,000 | 16 | 1080p | 0.065 | 8.421 | 8.485 | 8.946 | 9.377 | 10.036 |
| 10,000 | 8 | 1440p | 0.066 | 5.711 | 5.777 | 6.241 | 6.581 | 7.180 |
| 10,000 | 16 | 1440p | 0.067 | 11.052 | 11.124 | 11.635 | 12.264 | 12.720 |
| 10,000 | 8 | 2160p | 0.068 | 6.173 | 6.244 | 6.816 | 7.396 | 7.770 |
| 10,000 | 16 | 2160p | 0.067 | 11.482 | 11.549 | 12.239 | 13.585 | 14.698 |

None of these 5,000 frames exceeded 16.67 ms. An earlier 4K run had one
16.91 ms frame in 500. Background load varies, and the fixture uses only
two atlas tiles. These samples do not establish a guaranteed frame rate.

## Larger sprites and repeated tiles

The [large workload](../Examples/sprite_crowd/README.md#measure) draws
10,000 actors at 1080p. Actor positions stay fixed relative to the small
workload, so many actors are hidden by later draws. The two atlas entries
have an opaque center, translucent rim and transparent corners. The renderer
now remembers transparent margins and opaque runs for repeated native tiles
within one batch. The optimized path handles clipped draws as well.

Each short run measured 50 frames after ten warmups. The three versions
produced identical final pixel and actor checksums at each size. Numbers
are median milliseconds for one simulation step and one headless draw.

| Tile | Baseline | Cache for whole tiles | Cache including clipped tiles |
| ---: | ---: | ---: | ---: |
| 32 | 34.215 | 10.770 | 10.305 |
| 64 | 116.685 | 26.459 | 22.458 |
| 128 | 415.433 | 88.491 | 53.438 |

A longer run of the last version measured 500 frames per size. The
machine was shared and the benchmark ran at low priority. System load
rose during the 128-pixel case. Elapsed times include scheduling delays.
The test did not isolate their contribution to the worst frames.

| Tile | Update median | Draw median | Total median | p95 | p99 | Worst | Above 16.67 ms |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 32 | 0.073 | 9.929 | 10.011 | 10.839 | 11.231 | 11.815 | 0/500 |
| 64 | 0.073 | 21.881 | 21.960 | 23.097 | 24.057 | 25.640 | 500/500 |
| 128 | 0.079 | 63.943 | 64.024 | 529.699 | 955.233 | 1786.624 | 500/500 |

The larger two cases exceeded the 60 Hz frame budget even in the short
runs. These results apply to the two repeated discs. A varied atlas or
a mostly translucent sprite may offer far fewer opportunities to copy
opaque spans. Repeat on an idle machine before attributing stalls to a
specific part of the engine.

The original ten workloads were also rerun for 500 frames each after
the large run. All final checksums matched the original run. Timing
varied substantially, including for 8-pixel sprites which bypass the
row cache. The totals below include update and draw in milliseconds.

| Actors | Tile | Output | Total median | p95 | p99 | Worst | Above 16.67 ms |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1,000 | 8 | 1080p | 1.246 | 7.508 | 62.625 | 127.499 | 20/500 |
| 5,000 | 8 | 1080p | 2.516 | 9.415 | 126.259 | 200.741 | 19/500 |
| 10,000 | 8 | 1080p | 4.042 | 11.268 | 104.653 | 119.894 | 19/500 |
| 10,000 | 16 | 1080p | 6.285 | 24.603 | 154.918 | 342.306 | 33/500 |
| 10,000 | 8 | 2160p | 9.071 | 38.993 | 205.140 | 395.303 | 41/500 |
| 10,000 | 16 | 2160p | 9.758 | 14.775 | 24.168 | 98.573 | 14/500 |
| 10,000 | 8 | 720p | 3.130 | 4.055 | 5.767 | 8.959 | 0/500 |
| 10,000 | 16 | 720p | 5.780 | 6.419 | 7.135 | 8.963 | 0/500 |
| 10,000 | 8 | 1440p | 6.614 | 7.348 | 8.346 | 11.045 | 0/500 |
| 10,000 | 16 | 1440p | 8.768 | 9.580 | 10.787 | 12.940 | 0/500 |

## Linux virtual window

Xvfb with a 1920 by 1080 client, 10,000 actors, 200 samples per tile
size after 20 warmups. Each frame includes event polling and one tick.
Presentation includes the X11 submission. The display has no physical
scanout. Times exclude the pacing sleep.

| Tile | Old presentation median | New presentation median | New total median | p95 | p99 | Worst |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 8 | 3.002 | 2.304 | 5.823 | 6.368 | 6.995 | 7.386 |
| 16 | 2.984 | 2.244 | 11.140 | 11.617 | 12.252 | 12.486 |

The largest remaining measured cost is drawing the larger blended tiles.
Evaluate realistic atlases, overlap, camera culling, more complex actor
behavior and spatial queries separately. Measure physical display pacing,
4K window submission, other operating systems and long sessions before
setting release budgets.
