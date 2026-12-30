# Physics/SpatialPartition

[spatial_partition.hpp](spatial_partition.hpp) builds a balanced bounding
volume hierarchy over a snapshot of axis-aligned bodies. Provide one
`ft_spatial_node` per object. Keep the node array alive and unchanged until
the last reader finishes. Use separate input and output arrays.

```cpp
ft_physics_body boxes[2] = {{{0, 0, 0}, {1, 1, 1}}, {{4, 0, 0}, {1, 1, 1}}};
ft_spatial_node nodes[2];
ft_spatial_partition scene;
ft_size_t hits[2];
ft_size_t count = 0U;

if (physics_partition_build(boxes, 2U, nodes, 2U, scene) != FT_ERR_SUCCESS
    || physics_partition_near(scene, {}, 2.0, hits, 2U, count) != FT_ERR_SUCCESS)
    return (1);
```

Only box 0 is within two units. Radius measures distance to the nearest
point of a box. A zero radius is a point test. Box queries and pair queries
include touching faces. Results are ordered by source index. Each pair
appears once, smaller index first. Pass null and zero capacity to measure.
`FT_ERR_FULL` reports the required count and leaves result storage unchanged.

Rebuild after movement, insertion or removal. Failed rebuilds preserve an
existing tree in the same buffer. Reusing the buffer successfully invalidates
earlier views. Use an empty view to reset. All bounds must be finite with
representable positive width. Broad queries and dense overlap can still
visit every node and produce quadratic pair counts.

Run `make Physics/SpatialPartition` and `make test-Physics-SpatialPartition`.
The [reference](../../../Test/Reference/test_physics_partition.cpp) compares
box, sphere and pair queries with exhaustive scans after each rebuild.
