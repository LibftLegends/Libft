# Voxel/Chunk

Configure terrain, query block properties and map world coordinates.
[Game/Terrain](../../Game/Terrain/README.md) owns the actual chunk data.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [Shared voxel API](../Generation/api.hpp), [configuration](../Block/config.hpp), [context and coordinates](../Generation/generation.hpp) |
| Direct gameplay dependencies | [Voxel/Block](../../Voxel/Block/README.md) |
| Build | `make Voxel/Chunk` |
| Default archive | `build/features/Voxel/Chunk.a` |
| Focused tests | `make test-Voxel-Chunk` |

See the [Voxel overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Preparing a generator

1. Call `voxel_default_generation_config` on a fresh configuration. This
   initializes it. Check the returned status before changing settings.
2. Keep any borrowed templates, selectors and callback data alive through
   use. Check `voxel_generation_config_is_valid` after applying the settings.
3. Initialize a generation context once and reuse it across calls to
   [Voxel/Generation](../Generation/README.md). Rebuild it after changing
   the source configuration to refresh its cached signatures.

The configuration classes also expose [JSON methods](../Storage/README.md)
implemented by Voxel/Storage. Enable `GAME_USE_VOXEL_REGION_BACKEND` when
compiling a consumer of these declarations.
