# AI/Navigation

[navigation.hpp](navigation.hpp) moves a box along world-space waypoints.
Use hand-authored points or convert the cells from [Pathfinding](../Pathfinding/README.md)
to their world centers. The [route tests](../../../Test/Test/test_ai_navigation_route.cpp)
show both methods. This feature depends on [Physics/Collision](../../Physics/README.md).

```cpp
ft_navigation agent = {{{}, {0.25, 0.5, 0.25}}};
const ft_physics_vector route[] = {{2, 0, 0}, {2, 0, 4}};
if (ai_navigation_step(agent, route, 2U, 3.0, nullptr, 0U) != FT_ERR_SUCCESS)
    return (1);
```

The example ends at (2, 0, 1). Pass a finite nonnegative distance such as
speed times the tick duration. The step consumes repeated points and spends
the remaining distance across corners. A wall stops motion at first contact.
Check `blocked` to decide when to replan. Set `next` to zero when replacing
the route. A cursor equal to the route size means arrival.

Call `ai_navigation_shortcut` before stepping to skip to the farthest
remaining waypoint reachable in a straight line with the full body.
A reachable endpoint may touch a face. Both operations borrow arrays only
during the call. Initialize wall vectors first. Errors leave the agent
unchanged. Unvisited waypoints are checked when considered.

Build with `make AI/Navigation` and test with `make test-AI-Navigation`.
Run the [wall detour](../../../Examples/ai_navigation/main.cpp) on Linux with

```sh
g++ -std=c++17 Examples/ai_navigation/main.cpp build/features/AI/Navigation.a -pthread -lz -ldl -o build/navigate
./build/navigate
```
