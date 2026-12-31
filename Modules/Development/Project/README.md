# Development/Project

Create a standalone C++17 game from the Libft checkout. Build the public
kit archives for the target platform first. On Windows use MinGW and GNU
Make in a shell with the project's Unix tools available.

```sh
make -j4 visual-tester Graphics/RenderTarget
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
