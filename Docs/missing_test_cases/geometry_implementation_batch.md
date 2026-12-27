# Geometry regression batch

[Geometry lock tracker draft registrations](geometry_tracker_drafts.md) are awaiting compilation and execution. The original audit follows.

147 new FT_TEST registrations across six files. Counts include strengthened coverage, separate hook windows for previously grouped assertions and additional numeric regressions.

| File | Count | Inventory |
|---|---:|---|
| [Pair boundaries](../../Test/Test/test_geometry_pair_boundaries.cpp) | 27 | [GEOM-SI01–07](geometry_shapes_followup.md), [GQB-11–14](geometry_query_behavior_followup.md), extreme tangency, overlap, diagonal misses and overflowing radius sums |
| [Query boundaries](../../Test/Test/test_geometry_query_boundaries.cpp) | 17 | [GEOM-Q01–06](geometry.md), [GQB-01–10](geometry_query_behavior_followup.md), [GEO-POINT-01](geometry_coordinates_followup.md) |
| [Snapshot failures](../../Test/Test/test_geometry_query_snapshot_failures.cpp) | 34 | [GEO-SNAP-01–25](geometry_query_snapshot_followup.md), including each frustum plane separately for each query |
| [Primitive lock failures](../../Test/Test/test_geometry_primitive_lock_failures.cpp) | 27 | [GPA-A01–11, C01–07, S01–09](geometry_primitive_atomic_cases.md) |
| [Primitive transitions](../../Test/Test/test_geometry_primitive_transitions.cpp) | 32 | [GPL-A01–09, C01–08, S01–08](geometry_primitive_atomic_cases.md), reversed X after destruction and six independent destroyed-source propagation checks |
| [Pair locking](../../Test/Test/test_geometry_pair_locking.cpp) | 10 | [GPL-07, 08a/b, 11, 12a/b, 13, 14a/b, 15](geometry_lock_atomic_cases.md) |

## Collision regression

The original circle and sphere comparisons treat two infinite squares or two underflowed zeros as equal. Both report overlap for separated finite shapes. The [pair implementation](../../Modules/Geometry/geometry_collision.cpp) keeps the squared comparison for normal squared radius sums, uses the shared scaled vector length for extreme values and halves finite inputs before subtracting centers when the radius sum overflows. Tangency remains inclusive.

## Windows verification

The original code passed 490/500 with the expanded tests. The ten failures were X-axis and diagonal separations at both scales and the overflowing-sum separation for each shape. The corrected checkout passed 500/500 including 352 pre-existing Geometry tests and one CMA failure-controller test. The combined Advanced, Math and Geometry runner passed 874/874.

MinGW C++17 used warnings as errors, current Geometry sources, recursive mutex, linear algebra, CMA and runner objects and the cached Windows test archive for remaining dependencies. The changed collision source also compiled separately with optimization and without LIBFT_TEST_BUILD. Full Libft and other platforms remain unverified.

GPL-09 and GPL-10 remain open for isolated tracker initialization and wait-record injection. Concurrent destination replacement and repeated hit-output reuse retain their existing contract questions.
