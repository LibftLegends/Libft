# Geometry query behavior and result lifecycle

The [3D query implementation](../../Modules/Geometry/geometry_3d.cpp), [primitive collision implementation](../../Modules/Geometry/geometry_collision.cpp), and [3D test bodies](../../Test/Test/test_geometry_3d.cpp) define the evidence for these cases. The [baseline](geometry.md) retains the earlier rejection, tangency, and snapshot assertions. For every miss with an output argument, seed the scalar and inspect the output vector states before and after the call. Use new fixtures for each registration.

| ID | Independent case and oracle |
|---|---|
| GQB-01 | Cast from `(2, 0.25, 0)` in direction `(0, 0, 1)` at triangle `(0,0,5), (1,0,5), (0,1,5)`. Require false and unchanged output. This selects `u > 1`. The original GEOM-Q03 uses `x = -0.25` for `u < 0`. |
| GQB-02 | Cast from `(0.25, -0.25, 0)` at the same triangle. Require false and unchanged output. This selects `v < 0` after the `u` guard succeeds. |
| GQB-03 | Cast from `(0.75, 0.75, 0)` at the same triangle. Require false and unchanged output. This selects `u + v > 1` with each coordinate separately inside range. |
| GQB-04 | Cast through a box from its positive-X side, with negative-X direction and origin centered along the other axes. Require the entry distance and positive-X outward normal. The existing box hit enters through the negative-X face. |
| GQB-05 | Sweep a stationary sphere initially outside a box. Require a miss and unchanged time and hit vector states. The current short-duration rejection uses nonzero motion. The existing initial-overlap case checks the separate time-zero result. |
| GQB-06 | Call the plane query on an ordinary hit with no distance output. Require true through its explicit null-output branch. |
| GQB-07 | Call the triangle query on an ordinary interior hit with no hit output. Require true. |
| GQB-08 | Call the ray/AABB query on an ordinary hit with no hit output. Require true. |
| GQB-09 | Sweep from outside a box with a hit before time one and no hit output. Require true through the path that calculates an entry time. |
| GQB-10 | Sweep an initially overlapping sphere with no hit output. Require true through its separate initial-overlap path. |
| GQB-11 | Intersect two circles of radius `1e200` with centers separated along X by `3e200`. Require a miss. Currently both squared quantities overflow, which yields an erroneous overlap. |
| GQB-12 | Intersect two circles of radius `1e-200` with centers separated along X by `3e-200`. Require a miss. Their squared quantities currently underflow to zero. |
| GQB-13 | Intersect two spheres of radius `1e200` with centers separated along X by `3e200`. Require a miss through the distinct sphere pair entry point. |
| GQB-14 | Intersect two spheres of radius `1e-200` with centers separated along X by `3e-200`. Require a miss through the distinct sphere pair entry point. |

Use the [README's bounds on sweep time](../../Modules/Geometry/README.md#3d-queries) for moving and stationary fixtures. The 3D query code explicitly handles absent outputs, and those fixtures preserve that behavior. The extreme pair fixtures use finite geometry and fit in the coordinate type. The existing sphere/AABB extreme tests exercise a different helper with a scaled-length fallback.

## Result reuse and numeric contracts

- Both ray hit writers and the sweep hit writer call `initialize(double, double, double)` on the caller's result vectors for every success. A second hit with the same result object reaches a duplicate-initialize abort. Geometry documents the output as a result and gives no fresh-object requirement. Decide and document whether callers may reuse hit objects before registering per-query repeated-hit assertions. If reuse is supported, stage the new point and normal and keep earlier output intact on a miss. The [Math initializer](../../Modules/Math/math_linear_algebra_constructors.cpp) has no lock or allocation fixture for this overload.
- The ray/AABB query limits the interval to `1e30` independently of the caller's ray scale. Keep the range expectation visible as a contract question. Existing small finite queries cannot settle whether this cap is intentional.
- Exact frustum boundary and zero direction conventions remain held in the main ledger. Existing sphere/box tangency belongs to the sphere/box helper and remains covered.

**Count.** 14 ordinary cases, no historical retirements.
