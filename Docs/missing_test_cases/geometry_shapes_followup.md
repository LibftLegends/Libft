# Geometry Shapes and Intersection Follow-up

## Scope and evidence

This follow-up audits shape primitive intersections and the shape-facing parts of 3D intersection helpers. It excludes vector, point, and coordinate API behavior. The manifest lists `aabb.hpp`, `circle.hpp`, `sphere.hpp`, `geometry.hpp`, and `geometry_3d.hpp`; `Geometry.mk` includes the corresponding implementation sources. Public declarations in those headers expose three pairwise primitive intersections and the 3D ray, sphere/box, sweep, and frustum queries. No transform type or transform function is declared in the Geometry headers, so there is no transform test surface to add in this pass.

Reviewed `Libft/AGENTS.md`, `Libft/full_libft_manifest.txt`, `Libft/mk/modules/Geometry.mk`, `Libft/Modules/Geometry/README.md`, the Geometry public headers and implementations, and the actual `FT_TEST` bodies in `test_geometry_aabb.cpp`, `test_geometry_circle.cpp`, `test_geometry_sphere.cpp`, and `test_geometry_3d.cpp`. Existing query ledger: `geometry.md`.

## Existing shape/intersection coverage

| Surface | Bodies verified | Covered behaviors |
|---|---|---|
| `intersect_aabb` | `test_intersect_aabb_overlap`, `..._separated`, `..._touching_edge` | overlap, separated on X, inclusive edge contact; each checks both argument orders |
| `intersect_circle` | `test_intersect_circle_overlap`, `..._separated`, `..._touching` | overlap, diagonal separation, inclusive tangency; each checks both argument orders |
| `intersect_sphere` | `test_intersect_sphere_overlap`, `..._separated`, `..._touching` | overlap, diagonal separation, inclusive tangency; each checks both argument orders |
| 3D ray / sphere / frustum helpers | Focused cases listed in `geometry.md` | Retain that ledger's GEOM-Q01–Q08 statuses; this document does not duplicate its query rows. |

Lifecycle-state pair intersection bodies are present for all three classes (uninitialized/destroyed operands). Parallel and high-load bodies also exist. Coordinate setters/getters, numeric round trips, and vector fixture lifecycle are excluded here.

## Stable missing standalone cases

Each row is suitable for one independently runnable `FT_TEST`, with local initialization and cleanup. Suggested names follow the existing test naming style. These expectations follow the public meaning of overlap and the inclusive separation comparisons in `geometry_collision.cpp`.

| ID | Status | Standalone case and expected assertion | Existing body checked |
|---|---|---|---|
| GEOM-SI01 | MISSING | `intersect_aabb` with valid boxes separated only along Y returns false when the first box is below the second. | Existing AABB separation fixture separates along X. This selects the first Y comparison. |
| GEOM-SI02 | MISSING | `intersect_circle` with equal finite radii and centers separated only along X by more than their radius sum returns false in both argument orders. | Existing circle separation uses offsets on both axes; current tangent case demonstrates only the exact X-axis boundary, not a strict X-axis miss. |
| GEOM-SI03 | MISSING | `intersect_sphere` with equal finite radii and centers separated only along X by more than their radius sum returns false in both argument orders. | Existing sphere separation uses offsets on all three axes; tangent case is inclusive contact. |
| GEOM-SI04 | MISSING | An initialized finite `aabb` with thread safety enabled, passed as both arguments to `intersect_aabb(shape, shape)`, returns true. | Existing overlap tests use two distinct objects. This exercises the pair-lock same nonnull mutex path. |
| GEOM-SI05 | MISSING | An initialized finite nonnegative-radius `circle` with thread safety enabled, passed as both arguments, returns true. | Existing overlap tests use two distinct objects. |
| GEOM-SI06 | MISSING | An initialized finite nonnegative-radius `sphere` with thread safety enabled, passed as both arguments, returns true. | Existing overlap tests use two distinct objects. |
| GEOM-SI07 | MISSING | `intersect_aabb` with valid boxes separated only along Y returns false when the first box is above the second. | This selects the second Y comparison after the first has evaluated false. |

Use small finite values (for example bounds `[0,1]`, or radius `1` and center separation `3`) so no overflow, underflow, or floating-point edge behavior is involved. Keep each row as a standalone body; do not combine the different intersection functions into one case.

## Holds and exclusions

| Candidate | Status | Reason |
|---|---|---|
| Intersections involving negative radii or malformed AABB bounds | HOLD | Setters reject invalid AABB bounds and primitive tests exercise negative-radius storage, but the public intersection contract does not define whether such shapes are valid query inputs. Do not prescribe expected overlap results from implementation arithmetic alone. |
| NaN/infinite intersection operands or overflow-scale distances | HOLD | Existing numeric setter round-trip coverage does not establish robust intersection semantics for non-finite arithmetic. Avoid promoting implementation accident into a contract. |
| Optional null output pointers for ray/sweep helpers | HOLD | Source has null-output branches, but the README/header do not state whether a null output pointer is an intentional supported query form. This belongs with the 3D query ledger if the API contract is clarified. |
| Transform behavior | NO API | The reviewed Geometry manifest, headers, and module README expose no transforms. No test recommendation is applicable. |
| Vector/point/coordinate API | EXCLUDED | Explicitly out of scope; do not count vector fixture or coordinate accessors as Geometry shape cases. |

## Reconciliation

The seven cases add to `geometry.md`. The previous GEOM-Q cases and ordinary overlap and tangency evidence retain their roles.

No production files, test files, builds, or test runs were changed or performed.
