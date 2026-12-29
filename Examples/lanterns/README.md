# Lanterns

Collect three gold lanterns with the mint ship. Each trip starts in the
middle of a 160 by 90 field. The seed picks the first corner. The three
lights above the field track progress. Collect the third lantern to win
and return to the menu.

Click PLAY or EXIT, or use Up and Down to select PLAY or EXIT and Enter to confirm. Fly with
the arrow keys or WASD. Escape returns to the menu or quits from the
menu. Space toggles fullscreen on a supported window manager.

## Replay a short menu tap

The [six-tick trace](menu_tap.yaml) presses and releases PLAY before tick
zero, holds Right for two ticks, taps Back, waits one tick and taps EXIT.
The [reference](../../Test/Reference/test_lanterns_scenario.cpp) compares
all three input masks with the game's hit tests and keyboard bindings.
It also compares the active scene and rendered pixels after each tick.
The fixture has 16 checks. A deliberate loss of short presses must fail
the first one. A new playthrough then reuses the same parsed fixture.

Build this check separately from the game. It requires Development/Scenario
and the four selected archives in the Linux build below.

```sh
make -j1 Engine/Input Engine/Scene UI/Layout UI/Font Development/Scenario
g++ -std=c++17 -O2 Test/Reference/test_lanterns_scenario.cpp Examples/lanterns/game.cpp Examples/ui_layout/menu.cpp build/features/UI/Font.a build/features/UI/Layout.a build/features/Engine/Input.a build/features/Engine/Scene.a build/features/Development/Scenario.a -pthread -o build/lanterns-scenario
./build/lanterns-scenario Examples/lanterns/menu_tap.yaml
python3 -B Test/Reference/test_lanterns_scenario.py build/lanterns-scenario
```

The check expects this particular six-tick sequence. Exit 1 indicates a
gameplay difference. Exit 2 indicates bad arguments, file input or fixture
shape. This trace exercises software input and scene transitions without a
window or system clock.

## Build and play on Linux

Run from the checkout root. The game uses public Engine, UI, Graphics
and DUMB headers. The headless executable needs no display or development
tools. The optional window build needs X11 and Xext development libraries.

```sh
make -j1 Engine/Input Engine/Scene UI/Layout UI/Font
sources="Examples/lanterns/game.cpp Examples/ui_layout/menu.cpp"
archives="build/features/UI/Font.a build/features/UI/Layout.a build/features/Engine/Input.a build/features/Engine/Scene.a"
g++ -std=c++17 -O2 $sources Examples/lanterns/main.cpp $archives -pthread -o build/lanterns
./build/lanterns run --headless --ticks 10000 --seed 42 --json
```

The headless pilot steers toward the current target through the same
input bindings as the window. It renders once per fixed tick and starts
a new trip after a win. The defaults above produce 55 wins. JSON schema
version 1 reports the seed, completed ticks, wins, scene ID and player
position. Scene 1 is the menu and scene 2 is the field. Exit codes are
0 for success, 1 for runtime failure and 2 for usage errors.

```sh
g++ -std=c++17 -O2 -DLIBFT_INTERNAL_HEADERS $sources Examples/lanterns/window.cpp \
    Modules/Backends/DUMB/backends_dumb_controls.cpp Examples/graphics_renderer/window/present.cpp Modules/Backends/DUMB/backends_dumb_render.cpp \
    $archives -pthread -lX11 -lXext -o build/lanterns-window
./build/lanterns-window
```

The window uses seed 42. The loop polls controls, advances a 60 Hz
simulation by at most five ticks per frame and presents the active
scene. Simulation retains any backlog. The game maps a primary press through [Layout](../../Modules/UI/Layout/README.md)
using the visible button bounds. A click queues a press and release for
the next tick. Pointer presses during play, on the border or in the gap
between buttons have no effect.

## Verification

```sh
g++ -std=c++17 -O2 $sources Test/Reference/test_lanterns.cpp $archives -pthread -o build/lanterns-check
./build/lanterns-check
python3 Test/Reference/test_lanterns_cli.py
```

The gameplay check exercises opposite directions, edge clamping, return
and re-entry, collision boundaries, progress, victory, selection and exit.
The CLI checks seed boundaries, repeatability and invalid arguments.

The optional Linux window check requires Xvfb, xauth, JWM and Python Xlib.
It starts a dedicated virtual X server and window manager, sends keyboard and pointer
events there and compares captured RGB pixels against independent menu
images with zero tolerance. Use a little-endian 24-bit Xvfb display as
configured by the script. It tests 720p, 1080p, 4K, 1280 by 800, fullscreen
at 4096 by 2304 and restoration, followed by movement and menu navigation.
On pixel mismatch, look for `build/lanterns-actual.bgrx` and
`build/lanterns-diff.bgrx` at the reported dimensions. Real monitor
transitions, hardware presentation latency and physical DPI changes need
separate testing.

```sh
python3 Test/Reference/test_lanterns_window.py
```
