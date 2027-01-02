# Beacon Vault

Walk around the central wall, collect both floating gems, and return to
the arch at the north end. The two colored squares show your inventory.
The arch changes from red to green when you have both keys.

Move with the arrow keys or WASD. Escape toggles the pause menu. Use Up,
Down and Enter to play, save, load, restart or quit. Saving replaces the
selected file. Pass a path as the first argument to choose a slot.
The default is `beacon-vault.sav` in the working directory.

[Menu navigation](menu.hpp) sends pressed actions through UI/Accessibility
and UI/Menu. The window uses the default keyboard mapping. The
[headless check](../../Test/Reference/test_beacon_vault_menu.cpp) also
feeds controller events through Engine/Input and checks the highlighted row.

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

Build the headless Vault dependencies and install them in a new directory.
The save source includes the file utilities directly, so request that
header along with the additional foundation archives.

```sh
make -j1 Graphics/Render3D Physics/Character Game/Inventory Engine/Input UI/Font UI/Accessibility File RNG Observability
python3 -B tools/install_engine_kit.py build/vault-kit \
    Graphics/Render3D Physics/Character Game/Inventory Engine/Input UI/Font \
    --library File --library RNG --library Observability --header Modules/IO/File/file_utils.hpp
```

The installer puts foundation archives first, then feature archives in request
order. It preserves the first occurrence of each target. Pass `--suffix` to
match a nondefault `LIBFT_ARCHIVE_SUFFIX` for both installation and testing.

The independent package test builds consumers in four relocated kits.
It plays both Vault routes, checks the five menu highlights, verifies 120
fox animation frames and checks the corrected 3-3 multiplayer draw.
Run this block from the repository root in Bash. It builds all required
archives and does not need the manual installation above. Use `python`
in place of `python3` on Windows if needed.

```sh
make -j4 Graphics/Animation Graphics/Render3D Physics/Character Game/Inventory Engine/Input \
    UI/Font UI/Accessibility File RNG Observability Multiplayer/Session Multiplayer/Matchmaking \
    Multiplayer/Prediction Multiplayer/Synchronisation
python3 -B Test/Reference/test_install_engine_kit.py
python3 -B Test/Reference/test_engine_package.py
```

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

## Persistent replay

Build the headless driver with [Development/Replay](../../Modules/Development/Replay/README.md)
and run its tests from the Libft root in Bash
on Linux. The recovery test requires an unused scratch filename.

```bash
make -j4 Development/Replay Game/Inventory Physics/Character
vault=(Examples/beacon_vault/{replay,vault}.cpp)
archives=(build/features/{Physics/Character,Game/Inventory,Development/Replay}.a)
flags=(-std=c++17 -Wall -Wextra -Werror -O2)
g++ "${flags[@]}" Examples/beacon_vault/replay_main.cpp "${vault[@]}" \
    "${archives[@]}" -pthread -lz -ldl -o build/vault-replay
g++ "${flags[@]}" Test/Reference/test_beacon_vault_bundle.cpp "${vault[@]}" \
    "${archives[@]}" -pthread -lz -ldl -o build/vault-recovery
build/vault-recovery build/vault-recovery.bvr
python3 -B Test/Reference/test_beacon_vault_bundle.py build/vault-replay
```

For MinGW, use the [Windows build settings](../../Docs/code_first_game_engine_pilots.md#build-a-selected-consumer).
Append the platform suffix to each archive basename and replace `-ldl` with
the listed Windows link flags. Use an `.exe` extension for both programs.

```bash
build/vault-replay record room.bvr west 432
build/vault-replay replay room.bvr
build/vault-replay replay Test/Fixtures/beacon_vault/first_key.bvr
printf 'I 4\nI 4\nI 8\nI 0\n' | build/vault-replay record custom.bvr stdin 2 4
build/vault-replay replay custom.bvr
```

The west and east routes run 1,332 ticks. The checkpoint argument is
the number completed before recording the remaining ticks. It can be
zero or the final tick. The route driver queues a press and 5 ms of
fractional time there to exercise snapshot restoration. For `stdin`,
supply the total tick count last and send exactly one decimal held mask
per tick. Combine north (1), south (2), west (4) and east (8) by addition.
The custom example starts replay after two westward ticks. It finishes
at horizontal -5 and depth 350.

Use a new filename. Recording refuses replacement and removes partial
output on handled errors. Playback uses only the file and a fresh room.
Exit 0 means success, 1 means recording or verification failed, and 2
means bad arguments or an open failure. Tick numbers start at zero.
To keep a regression, copy the failing file to the fixture directory
and verify the original expected behavior after fixing the game. Keep
the fixture unchanged. The [first-key test](../../Test/Reference/test_beacon_vault_bundle.py)
expects a five-unit eastward step at tick 432. A six-unit step reports
`tick=432 entity=player field=horizontal expected=-620 actual=-619`.

### Recording your own ticks

Include [replay.hpp](replay.hpp) and link `vault.cpp` and `replay.cpp`.
Call `vault_replay_begin` on an initialised room and a newly opened binary
stream. Call `vault_replay_step` once per fixed tick with the held mask.
It submits edges and advances the game itself. Finish with
`vault_replay_finish` and check the close result. Discard a failed recording.
A stream error can happen after the game has already advanced. Open the
bundle in binary read mode for `vault_replay_verify`. The caller owns both
streams. The verifier publishes its result only after validating the footer.

Version 1 records fixed simulation steps. Keep external clock changes,
loads, teleports and menu transitions outside a recording. Begin another
bundle after any such change. A BV1 progress save remains independent.

### Bundle version 1

Rows use unsigned decimal integers, one space between columns and LF
terminators. The maximum completed tick is 1,000,000. The file contains
one V row, one S row, zero or more T rows and one E row.

| Row | Fields in order |
| --- | --- |
| V | Format version, engine simulation version, Vault rules revision, content version, movement binding ID, tick rate, seed, random stream count |
| S | Next tick, held, pressed, released, pending ticks, fractional numerator, paused, horizontal + 775, depth + 475, key mask, fingerprint |
| T | Tick, held, pressed, released, resulting horizontal + 775, depth + 475, key mask, fingerprint |
| E | Completed ticks, final fingerprint |

The game uses no mutable random streams. A nonzero count is incompatible.
The room initializer binds movement ID 1 to the local walk callback.
Bump the rules revision for incompatible gameplay changes and the content
version when replacing the room. The fingerprint folds ordered numerical
fields, including actions and timing state. It detects accidental changes
and does not authenticate a file. Never store pointers or raw structs.
Reproduce with matching versions and build settings. The two tested
Windows and Linux builds exchanged fixtures successfully. This does
not guarantee identical floating-point behavior on all targets.
