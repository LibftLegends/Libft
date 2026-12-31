# AI/Pathfinding

Find routes across a three-dimensional map.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [map3d.hpp](map3d.hpp), [pathfinding.hpp](pathfinding.hpp) |
| Direct gameplay dependencies | None |
| Build | `make AI/Pathfinding` |
| Default archive | `build/features/AI/Pathfinding.a` |
| Focused tests | `make test-AI-Pathfinding` |

See the [AI overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

A* and Dijkstra return the search status and record it in the finder's
`get_error()`. Read it before the next operation. A rejected grid endpoint
leaves the previous route intact. A search that starts and finds no route
returns `FT_ERR_GAME_INVALID_MOVE` with an empty output.

`toggle_obstacle` commits the map edit and advances its revision before
notifying an optional listener. If notification fails, the map reports the
listener's error. Recalculate against the updated map. Repeating the toggle
would undo the edit.
