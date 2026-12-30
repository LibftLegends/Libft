# Physics/Raycast

[raycast.hpp](raycast.hpp) queries an array of axis-aligned boxes. Initialize
each minimum and maximum vector before the call. Use finite coordinates and
strictly positive size along every axis. A null array is valid at count zero.

`physics_raycast(origin, direction, range, boxes, count, hit)` normalizes
the nonzero direction, so the nonnegative range and hit distance are in
world units. Contact at the range limit counts. The closest box wins and
equal distances retain the first index. A ray starting inside hits at zero.
Each entering face contributes its outward axis sign to the normal. From
the interior there is no entering face. A miss returns `FT_ERR_NOT_FOUND`.
All failures leave the output alone.

`physics_visible(origin, target, boxes, count, visible)` checks the closed
segment including both endpoints. Pass only potential blockers. A zero-length
segment tests one point. Both functions scan the supplied boxes linearly.

Build with `make Physics/Raycast` and run `make test-Physics-Raycast`.
