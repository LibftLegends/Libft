# Geometry — detailed test-case audit

## Scope and counting rule

This audit maps the public Geometry declarations to current `FT_TEST` bodies. It counts only independently runnable cases for a distinct, contract-backed behavior. Assertions that check the result and its associated output/state for one behavior stay together. Geometry query fixtures use `vector3`; Math vector lifecycle and numeric behavior are not recounted here. Game world/chunk coverage is outside this module slice.

Sources inspected: `Libft/AGENTS.md` lifecycle contract; `Modules/Geometry/README.md`; `geometry.hpp`, `aabb.hpp`, `circle.hpp`, `sphere.hpp`, `geometry_3d.hpp`; implementations in `geometry_aabb.cpp`, `geometry_circle.cpp`, `geometry_sphere.cpp`, `geometry_collision.cpp`, `geometry_3d.cpp`; all four Geometry test files, with expression/body-level review of the focused 3D query tests.

## Public declarations and body evidence

| Public surface | Current body evidence | Audit result |
|---|---|---|
| `aabb`: default/parameter/copy/move initialize, destroy, move, bounds setters, coordinate setters/getters, thread-safety controls, `intersect_aabb` | `test_geometry_aabb.cpp` contains value/setter/getter, invalid-bound preservation, reinitialize, copy/move, self-move, destroyed/uninitialized source/destination, individual uninitialized/destroyed guards, repeated destroy, destructor, thread-safety, allocation-failure/recovery, overlap/separation/touch, and parallel/high-load bodies. | No newly accepted lifecycle gap from the former grouped GEOM-01/04/07 rows. Existing guards asserting abort may need reconciliation with AGENTS (see Contract discrepancy). |
| `circle`: lifecycle and thread-safety methods, center/radius setters/getters, `intersect_circle` | `test_geometry_circle.cpp` has analogous lifecycle, setter/getter, invalid/negative radius, copy/move and source/destination state, guard, repeated-destroy, destructor, overlap/separation/touch, lock/allocation failure and parallel/high-load coverage. | Former GEOM-02/05/07 rows are covered; no new lifecycle row accepted. |
| `sphere`: lifecycle and thread-safety methods, center/radius setters/getters, `intersect_sphere` | `test_geometry_sphere.cpp` has analogous lifecycle, setters/getters, radius/finite-range boundaries, copy/move and state transitions, guard, repeated-destroy, destructor, overlap/separation/touch, lock/allocation failure and contention coverage. | Former GEOM-03/06/07 rows are covered; no new lifecycle row accepted. |
| `geometry_ray_intersect_plane` | `test_geometry_ray_intersect_plane` checks an ordinary positive hit and distance. `test_geometry_ray_snapshot_failure_does_not_publish_a_hit` checks snapshot failure and unchanged distance output. | Hit and snapshot-failure paths covered; listed geometric rejection branches missing. |
| `geometry_ray_intersect_triangle` | `test_geometry_ray_intersect_triangle` checks an interior hit and hit point/distance; `test_geometry_triangle_reports_reverse_winding_normal` checks opposite winding and normal. | Ordinary hit orientations covered; listed geometric rejection branches missing. |
| `geometry_ray_intersect_aabb3` | `test_geometry_ray_intersect_aabb3` checks hit distance/point/normal; ray snapshot-failure test checks failure and that output distance is not published. | Hit and snapshot-failure paths covered; ray miss is missing. |
| `geometry_sphere_intersect_aabb3` | `test_geometry_sphere_intersect_aabb3` checks tangency; `test_geometry_sphere_box_overlap_handles_extreme_radii` checks extreme values and a separated result; sphere snapshot-failure test checks lock failure. | Covered for those behaviors. Do not duplicate Math vector coverage. |
| `geometry_swept_sphere_intersect_aabb3` | `test_geometry_swept_sphere_intersect_aabb3`, `..._initial_overlap`, `test_geometry_sweep_honors_the_time_limit`, and `test_geometry_sphere_queries_detect_snapshot_failure` check hit, initial overlap/time zero, limit miss/output preservation, and snapshot failure. | Former GEOM-11/12 portions are covered. |
| `geometry_frustum_contains_point`, `geometry_frustum_intersect_aabb3` | `test_geometry_frustum_checks` checks point and box inside plus box outside; `test_geometry_frustum_propagates_snapshot_failure` checks both query paths and recovery. | Former GEOM-12 covered. Exact boundary convention is not documented, so boundary cases remain provisional. |

## Stable missing cases

Each row is one standalone `FT_TEST` body, with setup local to the row. `MISSING` means no equivalent assertion was found in the focused Geometry bodies and the expected outcome follows the public ray/intersection query semantics plus the implementation's explicit result branch. Do not combine rows merely because they share an API.

| ID | Status | Standalone case and expected assertion | Existing body checked |
|---|---|---|---|
| GEOM-Q01 | MISSING | Plane ray parallel to plane: return false and leave the caller's distance sentinel unchanged. | `test_geometry_ray_intersect_plane`; `test_geometry_ray_snapshot_failure_does_not_publish_a_hit` only exercises lock/snapshot failure. |
| GEOM-Q02 | MISSING | Plane intersection lies behind the ray origin: return false and leave the distance sentinel unchanged. | Same bodies; existing successful plane ray points toward the plane. |
| GEOM-Q03 | MISSING | Ray is outside a nondegenerate triangle's barycentric region: return false and leave hit output sentinel unchanged. | `test_geometry_ray_intersect_triangle` and reverse-winding hit cover interior hits only. |
| GEOM-Q04 | MISSING | Nondegenerate triangle lies behind the ray origin: return false and leave hit output sentinel unchanged. | Same bodies; no negative-distance ray case found. |
| GEOM-Q05 | MISSING | Ray's forward path misses an AABB on a nonparallel axis: return false and leave hit output sentinel unchanged. | `test_geometry_ray_intersect_aabb3` checks only a hit; snapshot failure is a different failure cause. |
| GEOM-Q06 | MISSING | Degenerate triangle (collinear vertices) with a ray: return false and leave hit output sentinel unchanged. | Triangle hit bodies use nondegenerate vertices; source has a distinct determinant-under-epsilon rejection. This replaces old grouped GEOM-09. |

## Provisional, covered, and retired lineage

| ID / prior row | Status | Reason |
|---|---|---|
| GEOM-Q07 (old GEOM-10) | PROVISIONAL | Zero-direction ray/AABB behavior is implemented as a slab containment check, but public docs do not state whether a zero vector is a valid ray direction. Do not count as stable missing until that contract is decided. |
| GEOM-Q08 (old GEOM-13) | PROVISIONAL | Exact frustum point/box boundary inclusion is source-readable, but the README does not define the boundary convention. Sphere/AABB tangency is already covered. Do not request extra tangent coverage until documented. |
| old GEOM-01, GEOM-02, GEOM-03 | COVERED / retired | Explicit `test_aabb_destroy_twice_succeeds`, `test_circle_destroy_twice_succeeds`, and `test_sphere_destroy_twice_succeeds` are present. |
| old GEOM-04, GEOM-05, GEOM-06 | COVERED / retired | Explicit self-move-initialized tests exist for all three lifecycle primitives. |
| old GEOM-07 | COVERED / retired | Each primitive has allocation-failure and recovery/value-state test bodies; do not aggregate those as one new case. |
| old GEOM-11 | COVERED / retired | Initial overlap and time interval limit have direct tests. |
| old GEOM-12 | COVERED / retired | Ray, frustum and sphere query snapshot-failure bodies exercise failure/no-publication and recovery. |
| old GEOM-08 and old GEOM-09 | Retired as grouped parents; replaced by GEOM-Q01–Q06 | The former rows combined distinct ray rejection behaviors and omitted negative-distance/outside-triangle cases. New stable rows separate the behaviors and keep the degenerate determinant branch independent. |

## Lifecycle contract reconciliation

The inspected lifecycle tests generally match the authoritative AGENTS requirements: `destroy()` on an uninitialized or destroyed object is a no-op returning success; misuse of stateful setters/getters, thread-safety operations, repeated initialization, and uninitialized copy/move sources uses abort expectations. The free collision helpers return a boolean result and are not lifecycle methods; their false result for unavailable snapshots is exercised separately. No AGENTS-vs-implementation discrepancy was confirmed in this focused pass. Per-method assertions outside the listed tests remain outside audited scope.

## Totals

- **6 stable MISSING standalone cases:** GEOM-Q01–Q06.
- **2 PROVISIONAL cases:** GEOM-Q07–Q08.
- **Covered former grouped rows:** 9 (GEOM-01–07, GEOM-11–12; the old GEOM-08/09 are retired as grouped parents, not covered).
- **Unresolved scope:** whether zero direction is a valid ray; documented frustum boundary convention; any Geometry declarations outside the reviewed headers/test files. Math vector fixture lifecycle/numerics remain assigned to Math and are excluded.

No production files, tests, builds, or test runs were changed or performed.


