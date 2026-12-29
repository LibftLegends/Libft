# Ten thousand actors

Each actor has its own ID, position, velocity, health, energy, cooldown and
attack count. The [population](population.cpp) runs on the 60 Hz simulation
clock and links without Graphics. The [view](crowd.cpp) reads the population,
selects a tile by health and cooldown, and submits a single ordered batch.
The simulation has no sprite or camera references. Another view could use the
same positions on a ground plane, with the same stats and gameplay rules.

Two contiguous arrays separate simulation state from draw commands. The
example reserves storage for 10,000 actors once. IDs stay stable for the
whole run. There is no deletion or slot reuse. The fixed grid gives every
actor room to move, which keeps all 10,000 small sprites visible at once.
The larger sprites overlap and exercise source-over blending. The movement
bounds and stat rules take constant time per actor. No collision search,
navigation, animation system or AI decision tree is included.

## See the crowd on Linux

Run from the checkout root. The optional window needs X11 and Xext.
Use the same optimization level for the library and examples. Prefer a
separate build directory or checkout for benchmarks.

```sh
make -j1 OPT_LEVEL=3 Engine/Simulation Graphics/Render2D
sources="Examples/sprite_crowd/population.cpp Examples/sprite_crowd/crowd.cpp"
archives="build/features/Graphics/Render2D.a build/features/Engine/Simulation.a"
g++ -std=c++17 -O3 -DLIBFT_INTERNAL_HEADERS $sources Examples/sprite_crowd/window.cpp \
    Examples/graphics_renderer/window/present.cpp \
    Modules/Backends/DUMB/backends_dumb_controls.cpp Modules/Backends/DUMB/backends_dumb_render.cpp \
    $archives -pthread -lX11 -lXext -o build/crowd-window
./build/crowd-window
```

Space switches between 8 by 8 and 16 by 16 sprites. Click a visible
actor to print its stats in the terminal. The hit test checks the last
displayed commands in reverse order and skips fully transparent pixels.
Escape exits. The interactive loop caps simulation catch-up at five ticks
per frame. The batch renderer retains no per-actor resources.

## Measure

```sh
g++ -std=c++17 -O3 $sources Examples/sprite_crowd/main.cpp $archives -pthread -o build/crowd
nice -n 15 ./build/crowd 500 > build/crowd.csv 2> build/crowd.hash
python3 Test/Reference/test_crowd_frames.py build/crowd.csv --frames 500
nice -n 15 ./build/crowd 500 --large > build/large.csv 2> build/large.hash
python3 Test/Reference/test_crowd_frames.py build/large.csv --large --frames 500
nice -n 15 ./build/crowd-window --benchmark > build/crowd-window.csv
python3 Test/Reference/test_crowd_frames.py build/crowd-window.csv --window
```

The default workload uses 8 and 16 pixel squares. Pass a frame count
followed by `--large` to measure 10,000 actors at 1080p with 32, 64 and
128 pixel squares. The same actors keep their original positions. Larger
tiles overlap heavily and extend beyond the right and bottom edges.
The atlas contains two colored discs with transparent corners and a
partially transparent rim. Each sprite is submitted even when a later
sprite covers it.

Headless timing includes one simulation tick, conversion to draw commands,
clearing, drawing, blending and scaling. It excludes CSV output, frame
capture and checksums. The argument sets measured frames per workload
after ten warmups. The default is 100. Recompile with
`-DCROWD_INDIVIDUAL_DRAWS` to exercise the same renderer using individual
calls. Compare the two hash files with `cmp` using equal frame counts.
Both paths share the optimized sampler. See the [timing report](../../Docs/code_first_game_engine_crowd.md)
for the earlier implementation comparison.

The window benchmark requests a 1920 by 1080 window and runs 220 frames
at each sprite extent with one tick per frame. It skips 20 warmups per
extent. Leave the window size unchanged during measurement. Each row
reports polling, simulation and drawing separately from the synchronous
presentation callback. The 60 Hz pacing sleep and terminal output are
outside these intervals. These are elapsed times through submission.

## Verify simulation independence

```sh
g++ -std=c++17 -O3 Test/Reference/test_crowd_population.cpp Examples/sprite_crowd/population.cpp \
    build/features/Engine/Simulation.a -pthread -o build/pop-check
./build/pop-check
g++ -std=c++17 -O3 Test/Reference/test_crowd_pixels.cpp $sources $archives -pthread -o build/crowd-pixels
./build/crowd-pixels
make -j1 test-Graphics-Render2D
```

The population reference advances two worlds for 600 ticks, comparing
single steps against groups of six. It changes one actor and verifies
every other actor independently. It also checks the position and stat
bounds, energy spending, cooldown and attack progress.

The pixel reference constructs an independent image directly from the
population and checks every framebuffer pixel for all five sprite sizes at
720p, 1366 by 768, 1080p, 1440p, 4K and 1080p again. It checks overlap
and clipping of translucent edges without reading the sprite commands or atlas.

On Linux with Xvfb, xauth, stdbuf and Python Xlib, run
`python3 Test/Reference/test_crowd_window.py` to check the window on
a temporary virtual display. It reads actor 1 and actor 10,000, switches
sprite size, checks actor 10,000 again and exits.
