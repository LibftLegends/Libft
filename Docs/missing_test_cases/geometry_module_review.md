# Geometry broader review

[Geometry lock tracker draft registrations](geometry_tracker_drafts.md) are awaiting compilation and execution. The original audit follows.

The broader source and registered-test review is complete for the six compiled sources in the [Geometry manifest](../../mk/modules/Geometry.mk). The [previous inventory](geometry.md), [shape intersections](geometry_shapes_followup.md), and [point queries](geometry_coordinates_followup.md) account for 14 accepted cases.

| Follow-up | Additional cases |
|---|---:|
| [Primitive lifecycles and access failures](geometry_primitive_atomic_cases.md) | 52 |
| [Per-input query snapshot failures](geometry_query_snapshot_followup.md) | 28 |
| [Query and collision behavior](geometry_query_behavior_followup.md) | 14 |
| [Pair-lock and tracker operation cases](geometry_lock_atomic_cases.md) | 12 |

This pass adds **106 independently specified cases**, including **25 lifecycle cases**, and six existing-body corrections. Geometry now has **120 accepted missing cases** and a net increase of **115** over its historical representation. Existing assertions for six snapshot failures count as coverage; the test registration split is existing-body work.

The circle and sphere pair queries need a scaled or otherwise range-safe distance comparison for finite coordinates. The ray and sweep result lifecycle needs a decision about reuse. Primitive move cleanup must reconcile the repository lifecycle rule with the Geometry module's documented concurrent mutex retention. The tracker wait-record case requires a narrowly scoped test-build fault seam or native evidence that the denied allocation came from that stage. [Query behavior](geometry_query_behavior_followup.md) · [Primitive contract notes](geometry_primitives_lifecycle_followup.md) · [Tracker cases](geometry_lock_atomic_cases.md).

Source fixes, new tests, and native Windows runtime verification remain pending.
