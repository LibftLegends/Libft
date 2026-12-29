# Engine/Transform

Use [transform.hpp](transform.hpp) to attach a sprite, camera or prop to a
moving object in 2D or 3D. An ordinary game class can store a handle. The game owns
one `ft_transform_tree` per hierarchy and serializes access to it. No entity
registry, renderer, clock or game loop is required.

The [lantern example](../../../Examples/engine_transform/main.cpp) mirrors a
player, tilts it around X and reads the attached lantern's position in each
pose. Run from the Libft root.

```sh
make -j1 Engine/Transform
g++ -std=c++17 Examples/engine_transform/main.cpp build/features/Engine/Transform.a -pthread -o build/lantern
./build/lantern
make -j1 test-Engine-Transform
make -j1 test-Engine
```

With MinGW append `-lws2_32` to the link command for the Libft runtime.

## Ownership and identity

1. Call `initialize(capacity)` and check its result. The tree allocates its
   slots once with CMA. Zero capacity returns `FT_ERR_INVALID_ARGUMENT`,
   byte-count overflow returns `FT_ERR_OUT_OF_RANGE` and allocation failure
   returns `FT_ERR_NO_MEMORY`. Failed setup leaves the tree destroyed and
   ready for another attempt.
2. Call `create(stable_id, handle)` for each object. IDs are nonzero and
   unique within the tree. Duplicate IDs return `FT_ERR_ALREADY_EXISTS`
   even when the tree is full. A new ID at capacity returns `FT_ERR_FULL`.
   Each object starts at the origin with zero rotation, unit scale and no parent.
3. Save your IDs, local values and parent IDs. On load, create the objects
   first and resolve IDs with `find` before connecting parents. Zero is
   invalid for both creation and lookup. Missing IDs return `FT_ERR_NOT_FOUND`.
   Live handles contain a slot and a generation. Generations are shared across
   trees in the same runtime and never wrap. Exhaustion returns
   `FT_ERR_OUT_OF_RANGE`. Keep handles out of saves and replay hashes.
4. `remove` invalidates the handle and detaches its direct children. Their
   local values and descendants survive. Foreign, removed and stale handles
   return `FT_ERR_NOT_FOUND`, including after slot or ID reuse.
5. `destination.move(source)` replaces the destination, transferring its
   source's handles and links intact. A destroyed source propagates destruction.
   Self-move succeeds on live or destroyed trees. A fresh source aborts.
   `destroy()` can be repeated and the destructor releases storage. Ordinary
   calls on fresh or destroyed trees and double initialization abort.

## Coordinates and hierarchy

`ft_transform_local` stores position, rotation in radians and independent
scales. All axes default to zero translation, zero rotation and unit scale.
`set_local` replaces the entire local pose. Negative scale reflects an axis
and zero collapses it. Nonfinite numbers return `FT_ERR_INVALID_ARGUMENT`.
Use `get_local` to read the stored values.

The original five fields are `position_x`, `position_y`, `radians` (about Z),
`scale_x` and `scale_y`. Planar initializers keep their meaning. The additional
fields are `position_z`, `radians_x`, `radians_y` and `scale_z`. The two
transform structs and tree have changed size. Recompile clients with the
new header and archive. Serialize named values and supply the defaults for
older planar saves.

```cpp
ft_transform_local pose;

pose.position_z = 4.0;
pose.radians_y = 1.5707963267948966;
const int32_t status = tree.set_local(player, pose);
```

`set_parent(child, parent)` keeps local values. Use `{}` as the parent to
detach. `get_parent` returns the same empty handle for roots. A self-link or
cycle returns `FT_ERR_INVALID_ARGUMENT` and preserves the old parent.

`get_world` first scales a point, rotates around X, then Y, then Z using
right-handed axes, and finally translates it. It repeats these operations
for each ancestor. Planar and spatial nodes can parent one another. The
resulting `ft_transform_world` preserves shear from nonuniform scales and
rotations. For column vectors, read its fields as follows.

```text
| xx  xy  xz  position_x |
| yx  yy  yz  position_y |
| zx  zy  zz  position_z |
|  0   0   0       1     |
```

The first six fields keep their original planar order in memory. Access
matrix elements by name. World values are computed on demand. A nonfinite
intermediate matrix returns `FT_ERR_OUT_OF_RANGE`. Failed operations leave
outputs and links unchanged. Allow for platform rounding in comparisons.

The tree keeps a free list, an ID hash table and links between direct
siblings in its initial allocation. Creation and ID lookup take constant
time on average. ID collisions can require a linear search within one
bucket. Removal also visits each direct child. Parenting and world queries
walk the ancestor chain iteratively. No operation after setup allocates.

## Regression coverage

The 63 registered cases cover lifecycle, moves, handles, hierarchy,
spatial and planar matrices, slot reuse and a Core update and presentation
loop. Run these independent checks against the public feature archive.

```sh
g++ -std=c++17 Test/Reference/test_engine_transform_points.cpp build/features/Engine/Transform.a -pthread -o build/transform-points
./build/transform-points
g++ -std=c++17 Test/Reference/test_engine_transform_links.cpp build/features/Engine/Transform.a -pthread -o build/transform-links
./build/transform-links
```

The [point reference](../../../Test/Reference/test_engine_transform_points.cpp)
applies rotations directly to five points at each depth across 64 planar
and 64 mixed frames with 64 nodes. The
[link reference](../../../Test/Reference/test_engine_transform_links.cpp)
checks 100,000 seeded changes against an independent table of parent IDs.

## Population timing

The [population benchmark](../../../Test/Reference/test_engine_transform_population.cpp)
creates 1,000 chains of ten nodes, looks up every ID in reverse order,
computes all world matrices and removes parents before their children.
Run from the root after building the feature. Compile the implementation
directly at the optimization level used for timing.

```sh
nice -n 15 g++ -std=c++17 -O3 -DLIBFT_INTERNAL_HEADERS Test/Reference/test_engine_transform_population.cpp Modules/Engine/Transform/engine_transform.cpp build/features/Engine/Transform.a -pthread -o build/transform-population
nice -n 15 ./build/transform-population
```

Median milliseconds per 10,000 nodes over seven runs on a shared Linux
Core i5-6500 with GCC 10.5, one thread at low priority. Both versions use
the same spatial calculations and returned the same sum of Z positions.

| Version | Create, pose and parent | Find | World matrices | Remove |
| --- | ---: | ---: | ---: | ---: |
| Full table scans, first run | 164.181 | 71.206 | 3.655 | 152.400 |
| Indexed | 0.611 | 0.275 | 3.288 | 0.273 |
| Full table scans, repeat | 131.313 | 60.318 | 3.095 | 125.473 |

The extra links cost five pointers per slot. The index speeds up structural
changes. Computing a world matrix still depends on hierarchy depth. These
measurements exclude rendering and game logic.
