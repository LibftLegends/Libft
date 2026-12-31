# Code-first engine performance review

**Review in progress.** Run the [two playable workloads](code_first_game_engine_pilots.md)
for repeatable headless 2D and 3D checks. Release budgets and hardware
acceptance results are still open. Repeat the review when shipping a new
backend or changing the target hardware.
Track coverage alongside the [architecture milestones](code_first_game_engine_architecture.md#9-migration-and-acceptance).

The [GPU canvas checks](gpu_canvas_validation.md) exercise Intel, NVIDIA and
software OpenGL. The optional hidden trace records CPU submission, swaps,
GPU query durations and sampled private bytes separately.

Early [CPU raster measurements](code_first_game_engine_raster_review.md) cover
software draws on one Linux host. The [crowd review](code_first_game_engine_crowd.md)
adds independent stats, scaling, batching and virtual window timing.
The [transform population timing](../Modules/Engine/Transform/README.md#population-timing)
covers 10,000 spatial nodes. The full review remains pending.

## What counts as smooth

Choose the supported device profiles, resolutions, refresh rates, tick
rates, memory limits and input latency targets before comparing revisions.
Set separate targets for steady play, startup and streaming transitions.
At 60 Hz one refresh takes 16.67 ms, at 120 Hz 8.33 ms and at 144 Hz 6.94 ms.
Use the actual refresh period for each run. A 60 Hz simulation can present
at a different rate. Measure tick deadlines and display deadlines separately.

For each profile publish the following limits and observations side by side.

| Question | Required evidence |
| --- | --- |
| Do frames arrive on time? | Present intervals, CPU work and GPU execution in ms at p50, p90, p95, p99, p99.9 and maximum. Show the frame-time plot, missed deadlines per minute, longest consecutive miss streak and frames over two and three refresh periods. |
| Does input feel immediate? | Per-event times from sampling to action submission, tick consumption, first affected render and presentation. Report lost, duplicated, reordered and late edges. Separate software latency from measured input-to-photon latency. |
| Can simulation recover? | Tick durations by phase, queued and executed ticks per frame, peak backlog, catch-up time, time spent at the step cap and any discarded input or simulation time. |
| Can the game sustain play? | Peak and steady resident and committed memory, live and reserved allocator bytes, allocation count and bytes per tick and frame, GPU memory, handles, threads, cache size and growth per hour. |
| Are disruptions bounded? | Cold and warm launch to first usable frame, asset load and reload, scene commit, save/load, resize, focus recovery and fullscreen transition latency. Include the longest frame before and after each event. |
| What does it cost at rest? | CPU time, wakeups, GPU activity and power where available while paused, idle, minimized or waiting for input. Verify prompt wake-up and bounded catch-up. |

## Reproducible runs

1. Record revision and dirty diff, compiler and standard library, optimization
   and link flags, selected features, OS and driver versions, CPU and GPU,
   RAM, power mode, storage, display refresh, DPI, backend, scaling, vsync,
   frame limiter, window mode and background load. Distinguish software GPU
   emulation from hardware. Use the same hardware and settings for both builds.
2. Build serially with `make -j1`. Record the explicit `OPT_LEVEL` because
   the default is unoptimized. Benchmark the intended shipping configuration
   with debug checks and tracing disabled. Use a matching symbolized build for
   attribution and measure the overhead of tracing separately. Keep release,
   debug, sanitizer and benchmark outputs in distinct build directories.
3. Save a versioned fixture with initial game and simulation snapshots, seed,
   stream positions, asset revisions, action IDs, tick-stamped input,
   expected state hashes and reference images. Include the workload size and
   replay command. Compare at intermediate ticks and at the end. Reject
   comparisons that change work counts, state, image quality or input delivery.
4. Separate cold launches from warm runs. Record cache state honestly. Warm
   up steady workloads for at least 30 seconds, then collect at least 10,000
   presented frames per run. Alternate baseline and candidate order over at
   least five paired runs. Repeat noisy comparisons and retain all samples.
   Measure loading and transition distributions over repeated fresh sessions.
5. Use monotonic timestamps and sequence numbers for input, ticks, render
   submission, completion and presentation. Record raw intervals including
   stalls. Keep measurement buffers bounded and write traces outside timed
   sections. Count dropped samples. Use asynchronous GPU timing when available
   and record clock alignment uncertainty. Avoid forcing a GPU wait per frame.
6. Run on a quiet machine. Do not mix builds, unrelated tests, profiling and
   timing in the same interval. Keep shared CI timing informational until a
   stable runner has an established noise floor.

## Workload matrix

Run typical play, a high but supported load and an overload case. Increase one
dimension at a time until the first sustained budget miss, then test realistic
combinations around that limit. Keep a small deterministic regression case
for every bottleneck found.

| Area | Work to exercise | What to isolate |
| --- | --- | --- |
| Core and Simulation | Empty callback, representative game, manual steps and uneven frames. Inject 50, 100 and 500 ms stalls, pause/resume and slow presenters. | Scheduler versus gameplay cost, drift, backlog recovery, fixed-step cap and idle spin. |
| Input | Keyboard, mouse, controller and touch. Tap between ticks, burst events, hold through catch-up, disconnect, change focus and resize during input. | Poll cost, queue depth, binding lookup, event age, stale or repeated actions and visible response. |
| Transform and game state | Shallow and deep trees, wide fan-out, static and moving parents, frequent reparenting, spawn and removal. Sweep object counts and fraction changed. | Update versus query cost, repeated traversal, cache behavior, dirty propagation and allocations. |
| Resource and Scene | Cold load, cache hit, dependency chain, churn, repeated replacement, failed load/retry and old and new scenes live together. | I/O, decode, upload, lock waits, commit, release, peak overlap memory and retained handles. |
| Renderer and Render2D | Empty clear, small and full-screen fills, padded atlases, transparent and opaque sprites, clipping, heavy overlap, scaling, capture and presentation. | Pixels touched, bytes copied, overdraw, draw count, upload traffic, blend cost, CPU raster time, GPU time, frame queue and present waits. |
| Font and Layout | Static and changing UTF-8 labels, small and large glyph tables, long lines, dense controls, repeated hit tests and row/column changes. | Decode, lookup, validation, measurement, placement and redraw time. Compare unchanged and invalidated frames. |
| Window and display | 720p, 1080p, 4K, non-16:9, high DPI and odd sizes. Repeat resize, suspend, restore, fullscreen and monitor transitions. | Buffer recreation, frame loss, flicker, scaling, text clarity, clipping, target alignment and recovery. |
| Persistence and tooling | Record, replay, checkpoint restore, inspect, capture, logging off/on and slow storage. | Serialization, file latency, instrumentation overhead, stalls and identical gameplay with tools disabled. |
| Camera and Render3D | Run the cube and clipped plane fixtures, then vary triangle count, screen coverage, depth rejection and projection. | Projection, clipping, batch validation, depth clearing, interpolation and overlay cost. |
| Physics | Sweep one character across sparse and dense rooms, thin walls and corners. Repeat with many moving actors. | Obstacle count, candidate selection, geometry reads and number of slide passes per tick. |
| Future systems | Repeat for 3D culling, lighting, mesh updates, audio mixing, job queues and network jitter as those features land. | CPU/GPU overlap, contention, synchronization, dropped audio buffers, streaming and worst-case interaction between systems. |

Use the [menu comparison](../Test/Reference/test_ui_layout_menu.cpp),
[font reference](../Test/Reference/test_ui_font_pixels.cpp) and
[sprite reference](../Test/Reference/test_graphics_render2d_pixels.cpp)
as correctness checks. Keep their per-pixel verification outside timed
rendering. Reuse the [standalone fixtures](../Test/Efficiency/Standalone/README.md)
for backend, allocation, time, storage and threading diagnostics.

## Long sessions and failure recovery

Use the [mixed-session driver](code_first_game_engine_pilots.md#mixed-sessions)
for the repeatable software path. Record process counters alongside it.
Run real input and window transitions separately on the target hardware.

- Run a two-hour mixed workload with repeated menu, play, reload, pause,
  resize and return-to-menu cycles. Run an overnight soak on release
  candidates. Track temperature, clock speeds, throttling and memory
  plateaus. Compare equivalent points after every cycle and after teardown.
- Distinguish reusable allocator capacity and OS caching from unreleased
  objects. Compare allocation sites, surviving resource IDs and live handles.
  Run leak, address, undefined-behavior and race checks separately from timing.
- Force allocation failure, missing assets, invalid data, a slow or failed
  presenter and interrupted loads. Verify retry latency, stable published
  frames, continued input, recovery of prior state and bounded memory.
- Use a real display for pacing, fullscreen and input-to-photon claims.
  Record unsupported instrumentation and unavailable platforms as unmeasured.

## Analysis and release evidence

Compute percentiles per run, retain the slowest frames and correlate them
with tick, input, scene, allocation and I/O events. Compare paired changes
and report their spread and a confidence interval. Compare first to the
agreed budget, then to the baseline. A faster median cannot offset a missed
tail-latency target. Investigate sustained memory growth, lost input,
deadline bursts and regressions beyond measured noise even when averages pass.

Profile the failing interval with CPU samples, allocation call sites,
lock and scheduler waits, GPU passes and transfer timings as applicable.
Separate blocked time from actual work. Change one cause at a time and
rerun the same fixture, stress cases and full correctness suite. Check for
cost shifted to another thread, frame, platform or memory pool.

Archive the run manifest, raw frame and event samples, summary table,
profiling traces, replay fixture, hashes, screenshots and image diffs.
Include clean and incremental single-job build times, archive member lists,
linked executable sizes and development-tool exclusion. Record each issue's
reproducer, measured cost, affected profiles, fix, before/after evidence and
remaining risk. Mark each profile passed, failed or unmeasured. Keep the
review open until required profiles have results and unresolved regressions
have been addressed or explicitly accepted.
