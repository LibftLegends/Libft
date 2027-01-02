# First game

Run `python -B project.py check` for a display-free check. The headless template runs four simulation ticks and needs no GPU. Import rectangular tile maps with `python -B project.py tiles layer.csv --name ground` or PCM16 audio with `python -B project.py pcm effect.wav --name step`. Include the generated headers from `assets` in your code.

Edit `main.cpp` directly. Run the commands here with Python 3.10 or later.

Set `CXX` to a C++17 compiler compatible with the kit archives. It defaults
to `g++`. Use the same setting when creating, checking and replaying a project.
You can supply an executable path or a command with target flags. When
including flags, quote paths containing spaces and use forward slashes on
Windows. For example, in PowerShell with a MinGW toolchain at `C:/mingw64`,

```powershell
$env:CXX = '"C:/Program Files/LLVM/bin/clang++.exe" --target=x86_64-w64-windows-gnu --sysroot=C:/mingw64'
```

The graphical template supports the following commands.

- `python -B project.py check` builds and runs a headless sprite check.
- `python -B project.py build` builds only. Launch `build/game.exe` on
  Windows or `./build/game` on Linux. Click to move the sprite.
- `python -B project.py import hero.png` creates the optional player header
  and replaces the built-in sprite on the next build. Requires Pillow.
  To add another asset use `--name coin`, include `assets/sprite_coin.hpp`
  and use `sprite_coin` in your code. Existing assets are never overwritten.

The local kit contains the headers and archives for the original build
platform. Keep it with the game. Neither a Libft checkout nor a network
connection is needed to compile. Use the same compiler ABI and system
graphics libraries as the kit.

## Kit contents

See `kit/kit.json` for the installed headers and archives. Include public
headers by their paths starting at `Modules/`. The local build uses the
kit's voxel backend flag when required. For Audio/Device it links WinMM
on Windows, AudioToolbox on macOS or ALSA on Linux. Linux builds with
Audio/Device require the ALSA development package. For more features, build those
targets in Libft and create a fresh starter with one `--feature DOMAIN/NAME`
option per target. Copy your game sources and assets into it.

## Record and replay

Save `{"seed":42,"inputs":[1,1,0,3]}` as `case.json` in the generated game. Run the following commands in that directory.

```sh
python -B project.py scenario case.json --record baseline.json
python -B project.py replay baseline.json
python -B project.py au effect.au --name step
```

Both simulation commands rebuild and run without a display. Recording creates a new file without overwriting existing results. Replay compares every tick and stops at the first differing zero-based tick. Use 1 to 100,000 unsigned 64-bit held masks, one per tick. The optional unsigned seed defaults to 42. The headless starter counts presses of bit zero. The graphical starter moves the sprite when bit zero is set, with canvas x in bits 1–9 and y in bits 10–17. Its digest packs x and y into the low and high 16 bits. Extend the callback in main.cpp to cover the game state you care about. The CLI sends seed, tick count and held masks on stdin to `--scenario`. Return one unsigned 64-bit state digest per tick on stdout. Send diagnostics to stderr.

To check another platform, copy the recording into the matching game project built with that platform's kit and run `python -B project.py replay baseline.json`. Format 1 recordings contain the integer version, seed, inputs and digests in ASCII JSON with a single LF terminator. Earlier CRLF recordings remain readable.

The AU importer preserves encoded samples for Audio/Streaming. Include `assets/au_step.hpp` to access au_step, au_step_frames and au_step_rate. Pass the array and sizeof(au_step) to audio_open_au in a build with Audio/Streaming. It accepts mono or stereo µ-law, A-law and signed 16/24-bit AU files up to 8 MiB.

## Indexed geometry

Run `python -B project.py mesh rock.obj --name rock` in a graphical starter. Include `assets/mesh_rock.hpp` to use `mesh_rock` as a read-only ft_mesh_view. Export triangulated position-only OBJ up to 8 MiB. Declare vertices before faces. Positive one-based and negative relative indices preserve winding. Object names, groups and smoothing directives are ignored. Materials, normals, texture coordinates and polygons other than triangles are rejected. The generated view owns no resources. Link the corresponding Graphics/Mesh or GPGR implementation in your game when expanding or uploading the geometry.
