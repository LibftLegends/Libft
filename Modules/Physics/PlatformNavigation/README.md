# Physics/PlatformNavigation

platform_connections builds candidate ft_platform_connection edges from top surfaces, ladder rectangles and ft_platform_limits in positive-down coordinates. Actions 1, 2, 4 and 8 match AI/Navigation2D walk, jump, climb and drop. Use local one-way platforms. Check obstructions and assign travel ticks for the game's movement model before routing. A full buffer remains unchanged.

See [platform_navigation.hpp](platform_navigation.hpp) for signatures. Build with `make Physics/PlatformNavigation` and run `make test-Physics-PlatformNavigation`.

## Choosing between actions

`platform_connections` keeps one candidate per directed platform pair.
It prefers walking, then climbing, dropping and jumping in that order.
Use `platform_connection_options` when actors have different abilities or
when travel time matters. A ladder can then coexist with a jump up or a
drop down. Each returned edge has one action. Multiple ladders connecting
the same two platforms produce just one climb per direction.

Pass `nullptr` as output and zero capacity to `platform_connection_options`
to get the required edge count in `written`. Then provide that many slots
and call again with the same geometry. Insufficient capacity leaves both
the output and `written` unchanged. Keep both separate from the input arrays
and from each other.

The [routing example](../../../Test/Reference/test_platform_navigation.cpp)
assigns travel ticks, then asks AI/Navigation2D for a route in each direction
using every ability mask. The lower platform is too short to reach the final
ledge directly, so actors must first reach the upper platform. These are
geometric candidates. Check clearance and jump trajectories against the
game's collision model before routing. The same example uses
[platformer_probe_transfer](../Platformer/README.md#checking-a-planned-move)
to compare a jump and a climb under different ceiling heights.

Build the standalone example from the repository root with a C++17 compiler.

```sh
mkdir -p build
g++ -std=c++17 -O2 Test/Reference/test_platform_navigation.cpp \
    Modules/AI/Navigation2D/ai_navigation2d.cpp \
    Modules/Physics/PlatformNavigation/physics_platform_navigation.cpp \
    Modules/Physics/Platformer/physics_platformer.cpp \
    Modules/Physics/TileCollision/physics_tile_collision.cpp -o build/platform-routes
./build/platform-routes
```
