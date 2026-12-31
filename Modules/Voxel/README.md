# Voxel public headers

## World chunk coordinates

Initialize the coordinate before reading its axes or hash. A call to
`set_chunk_coordinates` validates and stages both decimal axes before
replacing the stored pair. Invalid input or an allocation failure leaves
both previous values and their cached hash unchanged.

## Configuration JSON persistence

Voxel JSON serializers build a complete document in staging storage and only
replace the caller's `ft_string` after serialization succeeds. Unsigned fields
are emitted as unsigned decimal JSON numbers, including the full `uint32_t`
range. File saves support `VOXEL_JSON_FILE_CREATE_ONLY` and
`VOXEL_JSON_FILE_REPLACE`; create-only never changes an existing target.
Replace truncates the destination before writing, so a failed write can leave a
partial file. Both modes return mapped open/write/close errors and close the
descriptor on every path.

The Voxel module exposes focused headers so callers can include only the API
they need:

- `voxel_types.hpp` contains shared constants, enums, callbacks, and plain
  data structures.
- `voxel_config.hpp` contains biome, feature, ore, fluid, layer, and terrain
  generation configuration classes.
- `voxel_generation.hpp` contains generation contexts and world chunk
  coordinate classes.
- `voxel_api.hpp` contains module-level generation, biome, block registry,
  tree-template, and chunk-generation functions.
- `voxel_mesh.hpp` contains chunk mesh types and mesh functions.

Chunk mesh generation bounds use half-open chunk-local coordinates:
`[minimum, maximum)`. `chunk_mesh_generate_from_chunk_in_bounds(...)` and its
light-aware/neighbor-aware variants create a bounded replacement mesh; they do
not merge it into an existing mesh. Use
`chunk_mesh_replace_in_bounds(existing, replacement, bounds)` to transactionally
replace generated quads whose face anchor lies in `bounds` while preserving
unaffected quads. Both meshes must be canonical Libft-generated meshes with
four vertices and six indices per quad, and their vectors must not have
thread-safety enabled. The bounds must be expanded so no old greedy quad
straddles the boundary; such a mesh is rejected with
`FT_ERR_INVALID_ARGUMENT` rather than being partially discarded. Replacement
quads must likewise have anchors and geometry inside the supplied bounds.
- `voxel_lighting.hpp` contains packed sky/block light, deterministic light
  builds, and `voxel_light_build_operation`. The operation API allows a
  worker to pause and resume scanning, propagation, and finalization according
  to `voxel_light_update_config` without blocking the caller for one monolithic
  solve.
- `voxel_shadow.hpp` contains the renderer-independent blob-shadow helpers:
  `voxel_shadow_find_receiver(...)` searches downward through solid voxel
  space for an entity's receiver surface, while
  `voxel_shadow_height_fade(...)` computes the bounded alpha fade from the
  entity height above that surface. Both APIs use a caller-provided lookup
  callback and do not access world storage directly, so renderers can use them
  with an immutable snapshot or another application-owned query source.
- `voxel_scripting_bridge.hpp` contains the terrain scripting bridge API.
  Terrain configuration scripts are normalized and executed by Libft's custom
  Scripting runtime; the bridge no longer routes terrain execution through Lua.

Runtime block assets are loaded only after path validation and are capped at
`VOXEL_RUNTIME_MAX_ASSET_SIZE`, currently 4 MiB per face asset, to bound
filesystem reads and memory use.

Runtime block registry entries can be acquired through
`voxel_acquire_block(...)` into a `voxel_runtime_block_handle`. The handle
keeps the block and its loaded asset bytes alive while a registry entry is
unregistered. Legacy raw-pointer accessors remain borrowed views and must not
outlive the registry entry.

## Built-in biomes

The default generation config (`voxel_default_generation_config`) enables ten
biomes (`VOXEL_BIOME_DEFAULT_COUNT`). Each has its own height profile, block
palette, ground cover and tree set:

| Biome | Character |
|---|---|
| `VOXEL_BIOME_PLAINS` | Gentle grassland, flowers and shrubs, small oaks. |
| `VOXEL_BIOME_HILLS` | Rolling ridges, oaks. |
| `VOXEL_BIOME_DESERT` | Sand dunes over canyon rock, cacti and dead bushes. |
| `VOXEL_BIOME_SNOW` | Snow and permafrost, pines, sea ice. |
| `VOXEL_BIOME_MOUNTAINS` | High slate peaks with snow caps. |
| `VOXEL_BIOME_CANYON` | Stepped red-rock mesas cut by narrow, winding gorges. |
| `VOXEL_BIOME_SWAMP` | Mud flats at sea level that flood into shallow pools, broad trees, mushrooms and ferns. |
| `VOXEL_BIOME_SEQUOIA_FOREST` | Podzol floor, dense tall redwoods, ferns and mushrooms. |
| `VOXEL_BIOME_SAVANNA` | Flat dry grassland, coarse soil, flat-topped acacias. |
| `VOXEL_BIOME_ISLAND` | A drowned basin with islands, beaches and palms. |

With the default ten biomes and no custom selector or per-biome size overrides,
`voxel_select_biome` chooses the biome from four smooth noise fields:
continentalness (low values become `VOXEL_BIOME_ISLAND`), temperature,
humidity and relief. Neighbouring regions are therefore plausible (cold next to
cold, deserts away from snow) and each biome covers roughly 6 to 18 percent of
the world for any seed. Around the world origin the climate is pulled smoothly
towards temperate flat land (a weight that is 1 within 250 blocks and fades to 0
by 700 blocks), so spawn is always plains or hills, never sea, snow or desert.
Configs with another `biome_count`, a custom `biome_selector`, or a per-biome
size override keep the earlier site-based selection.

Per-biome terrain shaping (canyon terraces and gorges, the island basin) is
applied to the built-in ten-biome set only, before biomes are blended, so
borders stay continuous.

## Procedural trees

In the built-in world every tree is generated from parameters drawn from its
own seed instead of copied from a fixed template: height, trunk girth, crown
size and shape, leaf density, lean and branching all vary. Species follow the
biome: oak, birch and the occasional thick-trunked big oak on plains and hills;
conical pines (snow, mountains); tall redwoods up to 34 blocks, some with a
two-by-two trunk (sequoia forest); flat-topped acacias with a bent trunk
(savanna); low swamp trees with flared roots and hanging leaf strands; palms
with a leaning trunk and drooping fronds (islands); and cacti with arms. Trees
are positioned with a one-block jitter off the four-block grid so forests do not
look planted in rows. Blocks are written only where the world is replaceable, so
crowns settle around hills and neighbouring trunks instead of the whole tree
being rejected; blocks that fall in a neighbouring chunk use the cross-chunk
writer, and without one a tree that does not fit is skipped rather than
clipped. Configs with another `biome_count` keep the fixed templates.

## Wormhole caves and entrances

In the built-in world, tunnels are carved in addition to the cave rooms and
ravines. Each tunnel system is the meeting of two independent smooth 3D noise
fields: every field is close to zero on a thin sheet, the sheets cross in a
curve, and the blocks within a few blocks of that curve form a round, winding
tunnel. Fields are stretched horizontally, so tunnels run mostly sideways and
climb or drop gently. Two systems at different scales cross and branch, giving
one large connected network (about 5 percent of the underground is air).

Tunnels normally stay five blocks under the surface. Inside sparse "entrance
zones" (a broad noise field above a threshold, never under water or near sea
level) they may reach the surface, which opens natural cave mouths on hillsides
and meadows. Trees, plants and snow caps skip any column whose ground was
carved open.

## Rivers and lakes

In the built-in world, rivers and lakes are carved into the terrain and the sea
fill then floods them. Rivers follow the zero contour of a domain-warped noise
field, so they meander and run on as continuous channels; the noise value is
divided by its local gradient to estimate the distance to the contour, which
keeps river width even (main rivers about 14 blocks wide, branches about 7)
instead of ballooning where the field is flat. Lakes are round bowls cut where a
broad noise field is high. Both fade out in the highlands (full strength up to
height 88, none from 112), so rivers rise in valleys rather than cutting ravines
through mountains. Within 48 blocks of the origin terrain is lifted to at least
three blocks above sea level and waterways are absent (easing back to natural by
128 blocks), so the spawn point is always dry.

## Biome borders

Where biomes meet, ground heights are blended by distance to the surrounding
biome sites, so terrain is continuous across borders. The block types at a
border (surface and subsurface) are chosen from smooth noise, mapped to a
uniform value through the noise's own quantiles, so each biome keeps exactly
its blend weight but appears as wavy patches (snow breaking up into grass)
instead of a salt-and-pepper mix of single blocks.

## Sea

Every column whose terrain is below `sea_level` holds water up to
`sea_level`; there is no depth limit for this sea. Seabeds and shores use the
layer palette: columns below sea level, and dry columns up to one block above
it, get beach sand (swamps keep their mud). This replaces the earlier
behaviour where terrain under sea level stayed dry unless a river or lake
candidate covered it.

## Fluid generation contract

`voxel_fluid_config` exposes `surface_river_depth` and
`surface_lake_depth`. Both values are validated in the range `1..16` and
default to `1`, so surface water is shallow unless a caller explicitly opts
into deeper depressions with `set_surface_water_depths(...)`. The existing
two-argument river and lake settings remain source-compatible.

Surface fluids never reshape the heightfield. The generated terrain and caves
are completed first; a valid river, lake, or legacy water candidate may only
fill a natural depression whose water depth is nonzero and within the
kind-specific configured maximum. A candidate must have a same-feature
cardinal neighbor, and every cardinal neighbor must either be the same valid
feature or provide a natural terrain bank at or above the water level. Border
decisions use world coordinates and do not recurse into generation.

Generation stages are ordered as:

```text
base terrain and caves
surface and underground fluids
snow, aquatic features, shrubs, trees, and other decoration
```

The fluid stage requires both `VOXEL_STAGE_BASE_TERRAIN` and
`VOXEL_STAGE_CAVES`. Underground `underground_lake_depth` means the number of
water layers. Exactly one air headroom layer is retained above those layers;
the configured maximum Y bounds the final water layer, while the floor, walls,
headroom, roof, and chunk-height checks must all fit before a lake is written.

## Selectable features

Run `make Voxel` for the module archive and `make test-Voxel` for focused tests.

| Feature | Responsibility |
| --- | --- |
| [Block](Block/README.md) | Register block types and configure the world. |
| [Chunk](Chunk/README.md) | Manage chunk data and map world coordinates. |
| [Generation](Generation/README.md) | Generate terrain from world configuration and seeds. |
| [Lighting](Lighting/README.md) | Update light propagation and shadows. |
| [Mesh](Mesh/README.md) | Create renderable geometry from chunk faces. |
| [Storage](Storage/README.md) | Save and restore chunks in binary and JSON formats. |
| [Scripting](Scripting/README.md) | Expose voxel operations to scripts. |
| [Streaming](Streaming/README.md) | Unload and load the difference between chunk windows with a tick budget. |
