# Beacon Vault

Walk around the central wall, collect both floating gems, and return to
the arch at the north end. The two colored squares show your inventory.
The arch changes from red to green when you have both keys.

Move with the arrow keys or WASD. Escape toggles the pause menu. Use Up,
Down and Enter to play, save, load, restart or quit. Saving replaces the
selected file. Pass a path as the first argument to choose a slot.
The default is `beacon-vault.sav` in the working directory.

## Build from the repository root on Linux

Run these commands in Bash with X11 and Xext development headers installed.
Compile the two backend implementations separately. Only those library
sources need the internal header flag. The game and its tests use the
public headers. Run `python3 -B Test/Reference/test_engine_public_headers.py`
to check that boundary without opening a display.

```bash
nice -n 15 make -j1 global-all
for part in controls render; do
    nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 -DLIBFT_INTERNAL_HEADERS \
        -c "Modules/Backends/DUMB/backends_dumb_${part}.cpp" -o "build/vault-${part}.o"
done
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 \
    Examples/beacon_vault/{window,view,vault,save}.cpp Examples/graphics_renderer/window/present.cpp \
    build/vault-{controls,render}.o \
    build/archives/Full_Libft.a -lz -ldl -pthread -lX11 -lXext -o build/vault-window
./build/vault-window
```

## Public package check

Stage a temporary kit containing only the listed public headers, the game
sources and selected archives. The test compiles the save and view sources
and plays both headless routes without a display. It intentionally retains
the relative `Modules` and `Examples` layout. This checks one consumer and
does not install a system-wide SDK.

```sh
make -j1 Graphics/Render3D Physics/Character Game/Inventory Engine/Input UI/Font File RNG Observability
python3 -B Test/Reference/test_engine_package.py
```

Pass `--suffix` to match a nondefault `LIBFT_ARCHIVE_SUFFIX`.

## Verification

The headless pilot plays both routes through the level at 60 ticks per
second. The save test replaces its scratch file with malformed records.
The view test checks all menu selections, the central wall and inventory.
The last test requires Xvfb, xauth and Python Xlib. It runs in its own
virtual display and compares the frame before saving and after loading.

```bash
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 \
    Examples/beacon_vault/{vault,main}.cpp \
    build/archives/Full_Libft.a -pthread -ldl -lz -o build/vault
nice -n 15 ./build/vault
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 \
    Examples/beacon_vault/{vault,save}.cpp Test/Reference/test_beacon_vault.cpp \
    build/archives/Full_Libft.a -pthread -ldl -lz -o build/vault-save
nice -n 15 ./build/vault-save build/vault-test.tmp
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 \
    Examples/beacon_vault/{vault,view}.cpp Test/Reference/test_beacon_vault_view.cpp \
    build/archives/Full_Libft.a -pthread -ldl -lz -o build/vault-view
nice -n 15 ./build/vault-view
python3 Test/Reference/test_beacon_vault_window.py
```

For a smaller headless build, follow the [selected feature commands](../../Docs/code_first_game_engine_pilots.md#build-a-selected-consumer).
That check includes both routes, saved progress and simulation replay at seven boundaries.

## State

The level uses centimeter coordinates on the XZ plane and one shared
table of walls for collision and drawing. The camera looks down at the
room using orthographic projection. The renderer draws the menu and HUD
over the depth-tested triangles.

The fixed level has no time-dependent puzzles. A BV1 checkpoint stores
the player coordinates offset by 1000, the two inventory bits and a
decimal check digit. The loader validates the version, exact length,
coordinates, wall intersections and pickups before replacing the
inventory and position. The check digit detects single-digit changes.
It provides no protection against deliberate edits. The simulation clock,
held inputs and menu selection belong to the running session.
