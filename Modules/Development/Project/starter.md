# First game

Run `python -B project.py check` for a display-free check. The headless template runs four simulation ticks and needs no GPU. Import rectangular tile maps with `python -B project.py tiles layer.csv --name ground` or PCM16 audio with `python -B project.py pcm effect.wav --name step`. Include the generated headers from `assets` in your code.

Edit `main.cpp` directly. Use a C++17 compiler compatible with the supplied
archives. Python 3.10 or later drives these commands from this directory.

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
