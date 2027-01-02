# Development/Project

Set `CXX` to a C++17 compiler compatible with the kit archives. It defaults
to `g++`. Use the same setting when creating, checking and replaying a project.
You can supply an executable path or a command with target flags. When
including flags, quote paths containing spaces and use forward slashes on
Windows. For example, in PowerShell with a MinGW toolchain at `C:/mingw64`,

```powershell
$env:CXX = '"C:/Program Files/LLVM/bin/clang++.exe" --target=x86_64-w64-windows-gnu --sysroot=C:/mingw64'
```

Build `make Development/Headless` and use `python -B Modules/Development/Project/project.py new path --headless` for a deterministic four-tick starter. Run `python -B project.py check` inside it. The default starter still uses the GPU canvas.

Both starters support `python -B project.py tiles layer.csv --name ground` for a rectangular grid of unsigned 16-bit tile IDs and `python -B project.py pcm effect.wav --name step` for PCM16 audio. The resulting headers contain dimensions or frame count and rate. Mono is expanded to stereo. Input limits are 8 MiB and 1,048,576 cells or frames. Existing assets are preserved.

Create a standalone C++17 game from the Libft checkout. Build the public
kit archives for the target platform first. On Windows use MinGW and GNU
Make in a shell with the project's Unix tools available.

```sh
make -j4 visual-tester Graphics/RenderTarget Development/Headless Engine/WorldTime Audio/Streaming Audio/Device
python -B Modules/Development/Project/project.py new "build/My Game"
cd "build/My Game"
python -B project.py check
python -B project.py import hero.png
python -B project.py build
```

Use `--suffix _review` with `new` when the selected archives were built
with `LIBFT_ARCHIVE_SUFFIX=_review`. No visual program is started by these
commands. The generated [game](main.cpp.in) uses GPGR canvas presentation,
a resident texture and a material. [Starter instructions](starter.md)
are copied into the game. Move the entire game directory to work offline.

The CLI requires Python 3.10 or later. Only image import needs Pillow.
Supply a single PNG, BMP or PPM of up to 1,048,576 pixels and 16,384
pixels per side. The importer creates a straight-alpha AARRGGBB header
in top-down order. Use lowercase names of up to 63 letters, digits and
underscores starting with a letter. Existing projects and assets are
preserved. Import uses a same-directory hard link for exclusive publication
and requires a filesystem supporting hard links. Build replaces the
previous program only after a successful compile and link.
Run `python -B Test/Reference/test_development_project.py` from Libft for
the CLI tests. Set `LIBFT_ARCHIVE_SUFFIX` for suffixed releases.

## Include gameplay features

Both starters accept repeated `--feature DOMAIN/NAME` options. Build each
selected target for the same platform, suffix and compiler as the starter.
The generated kit contains the requested archives once each, their public
headers and the headers those include. Existing starters keep their
original dependencies when the option is omitted.

Selecting `--feature Audio/Device` includes the interface for custom sound
backends. The generated build links WinMM on Windows, AudioToolbox on macOS
and ALSA on Linux. Install the ALSA development package on Linux even for
a headless game that uses a custom backend.

```sh
make -j4 Development/Headless Engine/WorldTime Audio/Streaming
python -B Modules/Development/Project/project.py new "build/Day Shift" --headless --feature Engine/WorldTime --feature Audio/Streaming
cd "build/Day Shift"
python -B project.py check
```

Include `Modules/Engine/WorldTime/world_time.hpp` in `main.cpp` to call
`world_calendar` from the simulation callback. For an imported AU file
include `Modules/Audio/Streaming/streaming.hpp` and the generated asset
header. The [project test](../../../Test/Reference/test_development_project.py)
moves the kit, changes the scoring rule, decodes a sample without playing
it and checks the first changed tick against a recording.

Use `python -B tools/build_signature_catalog.py --engine Engine/WorldTime`
from Libft to find other public declarations and examples. Feature
archives can still require platform libraries. Add any extra system link
options required by your chosen modules to the local `project.py` build.
To add features later, create another starter and transfer your game
sources and assets. The generator never replaces an existing directory.

## Record and replay

Save `{"seed":42,"inputs":[1,1,0,3]}` as `case.json` in the generated game. Run the following commands in that directory.

```sh
python -B project.py scenario case.json --record baseline.json
python -B project.py replay baseline.json
python -B project.py au effect.au --name step
```

Both simulation commands rebuild and run without a display. Recording creates a new file without overwriting existing results. Replay compares every tick and stops at the first differing zero-based tick. Use 1 to 100,000 unsigned 64-bit held masks, one per tick. The optional unsigned seed defaults to 42. The headless starter counts presses of bit zero. The graphical starter moves the sprite when bit zero is set, with canvas x in bits 1–9 and y in bits 10–17. Its digest packs x and y into the low and high 16 bits. Extend the callback in main.cpp to cover the game state you care about. The CLI sends seed, tick count and held masks on stdin to `--scenario`. Return one unsigned 64-bit state digest per tick on stdout. Send diagnostics to stderr.

The AU importer preserves encoded samples for Audio/Streaming. Include `assets/au_step.hpp` to access au_step, au_step_frames and au_step_rate. Pass the array and sizeof(au_step) to audio_open_au in a build with Audio/Streaming. It accepts mono or stereo µ-law, A-law and signed 16/24-bit AU files up to 8 MiB.

## Indexed geometry

Run `python -B project.py mesh rock.obj --name rock` in a graphical starter. Include `assets/mesh_rock.hpp` to use `mesh_rock` as a read-only ft_mesh_view. Export triangulated position-only OBJ up to 8 MiB. Declare vertices before faces. Positive one-based and negative relative indices preserve winding. Object names, groups and smoothing directives are ignored. Materials, normals, texture coordinates and polygons other than triangles are rejected. The generated view owns no resources. Link the corresponding Graphics/Mesh or GPGR implementation in your game when expanding or uploading the geometry.
