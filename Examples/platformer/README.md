# Headless platformer integration check

This independent example uses [all 13 optional features](../../Docs/platformer_library.md).
It imports a floor layer, slices a sheet, resolves a projectile hit, changes
rooms and respawns, then updates a character and scrolls the scene. The
example checks sky, floor and character pixels on every frame. Run from
the repository root on Ubuntu with the ordinary archive suffix.

```sh
make -j4 OPT_LEVEL=3 Graphics/Camera2D Graphics/Parallax Graphics/Tilemap Graphics/Sprite Graphics/AnimationController Physics/TileCollision Physics/Platformer Game/Combat2D Game/Projectile Game/Feedback Development/AssetPipeline Game/Level Game/Checkpoint
g++ -std=c++17 -O3 -Wall -Wextra -Werror Examples/platformer/main.cpp -Wl,--start-group build/features/Graphics/Camera2D.a build/features/Graphics/Parallax.a build/features/Graphics/Tilemap.a build/features/Graphics/Sprite.a build/features/Graphics/AnimationController.a build/features/Physics/TileCollision.a build/features/Physics/Platformer.a build/features/Game/Combat2D.a build/features/Game/Projectile.a build/features/Game/Feedback.a build/features/Development/AssetPipeline.a build/features/Game/Level.a build/features/Game/Checkpoint.a -Wl,--end-group -pthread -lz -ldl -o build/platformer-headless
./build/platformer-headless
```

The program exits nonzero on an unexpected result. It reports wall time
per simulated and drawn frame after 100 warm-up frames. It does not open
a display. On Windows with MinGW, replace `-ldl` with
`-lws2_32 -lgdi32 -lwinmm -ldbghelp -lopengl32` and use an .exe suffix.
