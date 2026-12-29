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
The inventory templates currently require the internal header build flag.
The example uses the public inventory, physics, simulation and rendering APIs.

```bash
nice -n 15 make -j1 global-all
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 -DLIBFT_INTERNAL_HEADERS \
    Examples/beacon_vault/{window,view,vault,save}.cpp Examples/graphics_renderer/window/present.cpp \
    Modules/Backends/DUMB/backends_dumb_{controls,render}.cpp \
    build/archives/Full_Libft.a -lz -ldl -pthread -lX11 -lXext -o build/vault-window
./build/vault-window
```

## Verification

The headless pilot plays both routes through the level at 60 ticks per
second. The save test replaces its scratch file with malformed records.
The view test checks all menu selections, the central wall and inventory.
The last test requires Xvfb, xauth and Python Xlib. It runs in its own
virtual display and compares the frame before saving and after loading.

```bash
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 -DLIBFT_INTERNAL_HEADERS \
    Examples/beacon_vault/{vault,main}.cpp \
    build/archives/Full_Libft.a -pthread -ldl -lz -o build/vault
nice -n 15 ./build/vault
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 -DLIBFT_INTERNAL_HEADERS \
    Examples/beacon_vault/{vault,save}.cpp Test/Reference/test_beacon_vault.cpp \
    build/archives/Full_Libft.a -pthread -ldl -lz -o build/vault-save
nice -n 15 ./build/vault-save build/vault-test.tmp
nice -n 15 g++ -std=c++17 -Wall -Wextra -Werror -O2 -DLIBFT_INTERNAL_HEADERS \
    Examples/beacon_vault/{vault,view}.cpp Test/Reference/test_beacon_vault_view.cpp \
    build/archives/Full_Libft.a -pthread -ldl -lz -o build/vault-view
nice -n 15 ./build/vault-view
python3 Test/Reference/test_beacon_vault_window.py
```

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
