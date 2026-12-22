# Geometry 3D Query Snapshot Failure Follow-up

## Scope and method

This inventory isolates failures returned by the per-input snapshots used by `geometry_3d.cpp`. Each proposed case is one standalone native Windows `FT_TEST` fixture that enables thread safety on exactly one input vector (or sphere), forces `pt_recursive_mutex_lock_override_error_code` to a non-success error for one query invocation, restores the hook, and asserts exactly one query outcome: `FT_FALSE`. It must not combine multiple query registrations while the hook is active. The fixture should use ordinary finite coordinates and a geometric hit/overlap setup so only the selected snapshot causes failure. This is static source/test inventory only; no source changes, tests, or builds were performed.

Reviewed `Libft/AGENTS.md`, `Modules/Geometry/geometry_3d.cpp`, `Modules/Geometry/geometry_3d.hpp`, `Test/Test/test_geometry_3d.cpp`, and `Docs/missing_test_cases/geometry.md`. Math vector behavior and numeric/spatial cases are excluded. Holder methods (`sphere::snapshot`) are not audited as standalone methods here; a sphere input is considered only as a 3D query argument.

## Independently runnable registrations

For each row, assert the selected query's `FT_FALSE` result, any relevant unchanged scalar or output lifecycle state, and successful retry with the hook cleared. These assertions prove one failure outcome. Use a valid hit fixture: plane ray aimed at its plane; triangle ray aimed through its interior; ray aimed through the AABB; sphere overlapping the box; sweep sphere outside the box with velocity aimed through it; point inside frustum; and AABB inside frustum. For sweep velocity, ensure the initial sphere does not overlap the box so execution reaches the velocity snapshot. Enable only the selected object's thread safety, so the global lock override deterministically rejects its `get_components` snapshot without making unrelated inputs fail.

| ID | Query argument / snapshot position | Standalone outcome | Existing assertion/body checked |
|---|---|---|---|
| GEO-SNAP-01 | `geometry_ray_intersect_plane`: `ray.direction` (1st snapshot) | Assert `FT_FALSE`. | `test_geometry_ray_snapshot_failure_does_not_publish_a_hit` enables `ray.origin`, not direction; its two query assertions share one override window. |
| GEO-SNAP-02 | `geometry_ray_intersect_plane`: `plane.normal` (2nd snapshot) | Assert `FT_FALSE`. | No plane-normal hook failure assertion found. |
| GEO-SNAP-03 | `geometry_ray_intersect_plane`: `ray.origin` (3rd snapshot) | Assert `FT_FALSE`. | Existing body exercises this argument, but combines plane and AABB queries under one override and has multiple outcome assertions. The per-registration outcome is not isolated. |
| GEO-SNAP-04 | `geometry_ray_intersect_triangle`: `ray.direction` (1st snapshot) | Assert `FT_FALSE`. | No triangle snapshot-failure assertion found. |
| GEO-SNAP-05 | `geometry_ray_intersect_triangle`: `vertex_a` (2nd snapshot) | Assert `FT_FALSE`. | No vertex snapshot-failure assertion found. |
| GEO-SNAP-06 | `geometry_ray_intersect_triangle`: `vertex_b` (3rd snapshot) | Assert `FT_FALSE`. | No vertex snapshot-failure assertion found. |
| GEO-SNAP-07 | `geometry_ray_intersect_triangle`: `vertex_c` (4th snapshot) | Assert `FT_FALSE`. | No vertex snapshot-failure assertion found. |
| GEO-SNAP-08 | `geometry_ray_intersect_triangle`: `ray.origin` (5th snapshot, after determinant check) | Assert `FT_FALSE`. | No triangle origin snapshot-failure assertion found. |
| GEO-SNAP-09 | `geometry_ray_intersect_aabb3`: `ray.origin` (1st snapshot) | Assert `FT_FALSE`. | Existing `test_geometry_ray_snapshot_failure_does_not_publish_a_hit` covers this input for the AABB query, but batches it with the plane query. It does not isolate a single registered outcome. |
| GEO-SNAP-10 | `geometry_ray_intersect_aabb3`: `ray.direction` (2nd snapshot) | Assert `FT_FALSE`. | No direction failure assertion found. |
| GEO-SNAP-11 | `geometry_ray_intersect_aabb3`: `box.minimum` (3rd snapshot) | Assert `FT_FALSE`. | No box-minimum failure assertion found. |
| GEO-SNAP-12 | `geometry_ray_intersect_aabb3`: `box.maximum` (4th snapshot) | Assert `FT_FALSE`. | No box-maximum failure assertion found. |
| GEO-SNAP-13 | `geometry_sphere_intersect_aabb3`: sphere snapshot | Assert `FT_FALSE`. | `test_geometry_sphere_queries_detect_snapshot_failure` covers sphere snapshot failure, but batches overlap and sweep queries in one hook window and has multiple query outcome assertions. |
| GEO-SNAP-14 | `geometry_sphere_intersect_aabb3`: `box.minimum` (after sphere snapshot) | Assert `FT_FALSE`. | No box-minimum snapshot failure assertion found. |
| GEO-SNAP-15 | `geometry_sphere_intersect_aabb3`: `box.maximum` (after sphere snapshot and min) | Assert `FT_FALSE`. | No box-maximum snapshot failure assertion found. |
| GEO-SNAP-16 | `geometry_swept_sphere_intersect_aabb3`: sphere snapshot | Assert `FT_FALSE`. | Existing sphere-query failure body does exercise sweep through the same enabled sphere, but combines it with sphere/AABB overlap. Give this registration one query assertion. |
| GEO-SNAP-17 | `geometry_swept_sphere_intersect_aabb3`: `box.minimum` (after sphere snapshot) | Assert `FT_FALSE`. | No sweep minimum failure assertion found. |
| GEO-SNAP-18 | `geometry_swept_sphere_intersect_aabb3`: `box.maximum` (after sphere snapshot and min) | Assert `FT_FALSE`. | No sweep maximum failure assertion found. |
| GEO-SNAP-19 | `geometry_swept_sphere_intersect_aabb3`: `velocity` (only when initial overlap is false) | Assert `FT_FALSE`. | No velocity snapshot-failure assertion found. Keep the fixture geometrically sweepable absent the injected failure. |
| GEO-SNAP-20 | `geometry_frustum_contains_point`: `point` (1st snapshot) | Assert `FT_FALSE`. | No point snapshot failure found; current frustum failure body fails later at a plane normal. |
| GEO-SNAP-21 | `geometry_frustum_contains_point`: `frustum.planes[0].normal` | Assert `FT_FALSE`. | Existing `test_geometry_frustum_propagates_snapshot_failure` enables plane 1, not plane 0; it batches contains-point and AABB-frustum queries. |
| GEO-SNAP-22 | `geometry_frustum_contains_point`: each `frustum.planes[1..5].normal` independently | For each plane index, enable that normal only and assert `FT_FALSE` in its own registration. | Existing body only targets plane 1 and shares the override window across both query functions. No independent registrations for planes 2–5. |
| GEO-SNAP-23 | `geometry_frustum_intersect_aabb3`: `box.minimum` (1st snapshot) | Assert `FT_FALSE`. | No box snapshot failure found for this query. |
| GEO-SNAP-24 | `geometry_frustum_intersect_aabb3`: `box.maximum` (2nd snapshot) | Assert `FT_FALSE`. | No box maximum failure assertion found. |
| GEO-SNAP-25 | `geometry_frustum_intersect_aabb3`: each `frustum.planes[0..5].normal` independently | For each plane index, enable that normal only and assert `FT_FALSE` in its own registration. | Existing body exercises plane 1 but batches the other frustum query; planes 0 and 2–5 have no isolated assertion. |

For the frustum, use one registration for each of the following plane pairs. The loop is shared, but each row selects a different argument position. Plane 1 in each query already has an assertion.

| Case ID | Independent input failure |
|---|---|
| GEO-SNAP-22a | Point query, plane 2 normal. |
| GEO-SNAP-22b | Point query, plane 3 normal. |
| GEO-SNAP-22c | Point query, plane 4 normal. |
| GEO-SNAP-22d | Point query, plane 5 normal. |
| GEO-SNAP-25a | AABB query, plane 0 normal. |
| GEO-SNAP-25b | AABB query, plane 2 normal. |
| GEO-SNAP-25c | AABB query, plane 3 normal. |
| GEO-SNAP-25d | AABB query, plane 4 normal. |
| GEO-SNAP-25e | AABB query, plane 5 normal. |

GEO-SNAP-22 and GEO-SNAP-25 are family labels. GEO-SNAP-03, 09, 13, and 16 and both plane-1 failures already have exact assertions. Credit these six outcomes as covered even though the current bodies group them into three registrations. When reorganizing those bodies, retain the original independent assertions and post-failure retry. The other 28 cases add coverage.

## Corrections, holds, and exclusions

- **Correction to prior coverage wording:** `geometry.md` says the ray and frustum snapshot-failure bodies exercise failure/no-publication and recovery. That is accurate at the aggregate query-family level, but not per argument/API registration: current bodies batch two queries under one forced lock error. Credit the exact inputs already selected by those bodies. The split into single-case registrations is existing fixture work.
- **Retain existing output-preservation evidence:** the ray snapshot body confirms the distance sentinel and hit distance are unchanged for the selected ray-origin failures. This is one aggregate assertion grouping and does not substitute for each omitted argument registration. The sphere snapshot-failure body confirms sweep hit time sentinel is retained; no additional output assertion is proposed here.
- **Hook-reset discipline:** ensure the override returns to `FT_ERR_SUCCESS` before making assertions that could early-return the test, following current test convention. Use initialized objects and finite ordinary fixture values; do not use invalid/uninitialized vectors as failure injectors.
- **HOLD — output point/normal initialization failures:** `geometry_store_ray_hit` and the sweep output writes can fail after input snapshots, but they are output lifecycle sub-object failures, not per-input snapshot failures. The component overload of vector3::initialize checks lifecycle and sets fields directly, with no fallible allocation or lock. Reusing an initialized hit object reaches its duplicate-init abort. Review the intended lifetime of reusable hit output separately.
- **HOLD — `sphere::snapshot` internals:** this note tests the sphere as a query input; the sphere holder's center/lock internals remain assigned to the holder audit.
- **EXCLUDED — geometric misses, edge/tangent conventions, extremes, and spatial/numeric branches:** retain GEOM-Q01–Q08 and other Geometry follow-ups. No overlap, coordinate, or Math vector case is added here.

**Count.** 28 ordinary cases and three existing-body corrections to split the six covered failures. No production files or tests changed, and no builds or tests ran.
