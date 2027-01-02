# Voxel/Block

Register block types and configure the world.

Build the library and consuming translation units with
`GAME_USE_VOXEL_REGION_BACKEND` defined to use the block registry.
When the backend is disabled, the registry header can still be included
alongside the other public headers. Its backend-specific declarations
are omitted.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [block_registry.hpp](block_registry.hpp), [config.hpp](config.hpp), [types.hpp](types.hpp) |
| Direct gameplay dependencies | [Game/Terrain](../../Game/Terrain/README.md) |
| Build | `make Voxel/Block` |
| Default archive | `build/features/Voxel/Block.a` |
| Focused tests | `make test-Voxel-Block` |

See the [Voxel overview](../README.md) and [lifecycle rules](../../../AGENTS.md).
