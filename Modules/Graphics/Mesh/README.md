# Graphics/Mesh

[GPU support](upload.hpp) — mesh_validate_upload checks triangle grouping, indices and float conversion bounds before GPGR changes any retained buffers.

[mesh_expand](mesh.hpp) transforms indexed geometry into the triangles
accepted by [render3d_batch](../Render3D/render3d.hpp). Pass the world
matrix from the transform tree and one color. Every three indices produce
one triangle, preserving winding and repeated vertices.

```cpp
const ft_render_position points[] = {{0, 0, 4}, {1, 0, 4}, {0, 1, 4}};
const uint32_t indices[] = {0U, 1U, 2U};
ft_render_triangle triangle;
if (mesh_expand({points, 3U, indices, 3U}, {1, 0, 0, 0, 1, 0},
        0xff2288aaU, &triangle, 1U) != FT_ERR_SUCCESS)
    return (1);
```

The game owns all buffers. Keep inputs stable and separate from the output
during the call. Capacity counts triangles. Only referenced vertices are
read. An empty index list needs no storage. Invalid indices, nonfinite
positions, insufficient space or nonfinite transformed results leave all
triangles unchanged.

Run `make Graphics/Mesh` and `make test-Graphics-Mesh`.
