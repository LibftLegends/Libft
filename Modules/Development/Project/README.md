# Development/Project

Build `make Development/Headless` and use `python -B Modules/Development/Project/project.py new path --headless` for a deterministic four-tick starter. Run `python -B project.py check` inside it. The default starter still uses the GPU canvas.

Both starters support `python -B project.py tiles layer.csv --name ground` for a rectangular grid of unsigned 16-bit tile IDs and `python -B project.py pcm effect.wav --name step` for PCM16 audio. The resulting headers contain dimensions or frame count and rate. Mono is expanded to stereo. Input limits are 8 MiB and 1,048,576 cells or frames. Existing assets are preserved.

Create a standalone C++17 game from the Libft checkout. Build the public
kit archives for the target platform first. On Windows use MinGW and GNU
Make in a shell with the project's Unix tools available.

```sh
make -j4 visual-tester Graphics/RenderTarget Development/Headless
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
