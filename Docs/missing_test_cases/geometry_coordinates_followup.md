# Geometry vector, point, and coordinate follow-up

## Scope

This follow-up is limited to Geometry APIs whose inputs or outputs are vectors, points, or 3D coordinates. It reuses the inventory and conventions in `geometry.md`; Math `vector2`/`vector3`/`vector4` lifecycle, arithmetic, and coordinate accessor coverage are out of scope. Geometry query fixtures use `vector3` as a fixture only. No existing `geometry.md` missing row is counted again.

Sources checked: `Libft/AGENTS.md`, `Libft/full_libft_manifest.txt` (Math vector declarations at entries 148–150), `Libft/mk/modules/Geometry.mk`, `Libft/Modules/Geometry/README.md`, `geometry_3d.hpp`, `geometry_3d.cpp`, `test_geometry_3d.cpp`, and `Docs/missing_test_cases/geometry.md`.

## Independently runnable case

| ID | Status | Standalone case and expected assertion | Existing body checked |
|---|---|---|---|
| GEO-POINT-01 | MISSING | Initialize the documented unit-cube frustum and a point at `(2, 0, 0)`; assert `geometry_frustum_contains_point` returns `FT_FALSE`. The point is strictly beyond the positive-X plane, so this avoids any unspecified boundary convention. | `test_geometry_frustum_checks` checks only an interior point; `test_geometry_frustum_propagates_snapshot_failure` checks lock failure and recovery, not a geometrically outside point. |

This is independently runnable with the existing `initialize_unit_cube_frustum_or_fail` and `initialize_vector_or_fail` fixture helpers. The public README describes the function as testing whether a point is inside the frustum, and the implementation rejects when a plane's signed distance is negative. The existing outside-box assertion is for `geometry_frustum_intersect_aabb3` and does not exercise the point-query API.

## Aliases and holds

- Do not duplicate GEOM-Q05: the proposed off-axis ray/AABB miss is already the stable ray-miss case, and its coordinate fixture can use any single out-of-range axis.
- Do not duplicate GEOM-Q08: exact frustum boundary inclusion remains provisional because the README does not define the boundary convention. GEO-POINT-01 uses a strict exterior point instead.
- Ray hit coordinates are already checked by `test_geometry_ray_intersect_triangle` across x, y, and z. AABB and sweep hit bodies verify their current hit coordinate/normal; this pass did not identify a separate contract-backed coordinate case beyond the existing ray rejection rows.
- 2D primitive center/bounds coordinate setters and getters are already inventoried as covered in `geometry.md`; Math vector coordinate accessors belong to Math and are excluded.
- No separate public Geometry point class or coordinate conversion routine is declared in the Geometry module manifest.

No production files, tests, builds, or test runs were changed or performed.
