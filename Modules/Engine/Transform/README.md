# Engine/Transform

Use [transform.hpp](transform.hpp) to attach a sprite, camera or prop to a
moving object in 2D. An ordinary game class can store a handle. The game owns
one `ft_transform_tree` per hierarchy and serializes access to it. No entity
registry, renderer, clock or game loop is required.

The [lantern example](../../../Examples/engine_transform/main.cpp) mirrors a
player and reads the attached lantern's new position. Run from the Libft root.

```sh
make Engine/Transform
g++ -std=c++17 Examples/engine_transform/main.cpp build/features/Engine/Transform.a -pthread -o build/lantern
./build/lantern
make test-Engine-Transform
make test-Engine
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

`set_local` accepts finite position, rotation in radians and independent
scales. Negative scale reflects an axis and zero collapses it. Invalid numbers
return `FT_ERR_INVALID_ARGUMENT`. Use `get_local` to read the stored values.

`set_parent(child, parent)` keeps local values. Use `{}` as the parent to
detach. `get_parent` returns the same empty handle for roots. A self-link or
cycle returns `FT_ERR_INVALID_ARGUMENT` and preserves the old parent.

`get_world` applies scale, counterclockwise rotation in Y-up coordinates and
translation, then repeats for each ancestor. It returns an affine matrix so
nonuniform scales and rotations can produce shear. A point maps to
`(xx*x + xy*y + position_x, yx*x + yy*y + position_y)`. A nonfinite
intermediate result returns `FT_ERR_OUT_OF_RANGE`. Failed operations leave
outputs and links unchanged. World values are computed on demand. Allow for
platform rounding when comparing floating-point results.

Creation, lookup by ID and removal scan the slots. Parenting and world queries
walk the ancestor chain iteratively. Other handle operations take constant
time. No operation after setup needs additional slot storage.

## Regression coverage

The 56 named cases cover lifecycle, moves, handles, hierarchy, world matrices
and a real Core update and presentation loop. The
[public reference](../../../Test/Reference/test_engine_transform_points.cpp)
checks 64 frames at 64 depths using four points per matrix. It independently
applies local operations to each point and reports the first failing frame
and node. Compile it in place of the lantern example using the same command.
