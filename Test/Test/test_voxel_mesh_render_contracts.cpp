#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_mesh.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"

static int32_t mesh_lookup_error(void *data, int32_t, int32_t, int32_t,
    uint32_t *) noexcept
{
    (*static_cast<uint32_t *>(data))++;
    return (FT_ERR_IO);
}

static int32_t mesh_light_error(void *data, int32_t, int32_t, int32_t,
    uint8_t *) noexcept
{
    (*static_cast<uint32_t *>(data))++;
    return (FT_ERR_IO);
}

static int32_t mesh_lookup_open(void *, int32_t, int32_t, int32_t,
    uint32_t *output) noexcept
{
    *output = VOXEL_GENERATOR_AIR_BLOCK;
    return (FT_ERR_SUCCESS);
}

// VMR-O01
FT_TEST(test_voxel_mesh_reject_minimum_y)
{
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    bounds.minimum_y = -1;
    FT_ASSERT_EQ(FT_FALSE, chunk_mesh_bounds_is_valid(bounds));
    return (1);
}

// VMR-O02
FT_TEST(test_voxel_mesh_reject_maximum_x)
{
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    bounds.maximum_x++;
    FT_ASSERT_EQ(FT_FALSE, chunk_mesh_bounds_is_valid(bounds));
    return (1);
}

// VMR-O03
FT_TEST(test_voxel_mesh_reject_minimum_z)
{
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    bounds.minimum_z = -1;
    FT_ASSERT_EQ(FT_FALSE, chunk_mesh_bounds_is_valid(bounds));
    return (1);
}

// VMR-O30
FT_TEST(test_voxel_mesh_reject_maximum_y)
{
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    bounds.maximum_y++;
    FT_ASSERT_EQ(FT_FALSE, chunk_mesh_bounds_is_valid(bounds));
    return (1);
}

// VMR-O31
FT_TEST(test_voxel_mesh_reject_maximum_z)
{
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    bounds.maximum_z++;
    FT_ASSERT_EQ(FT_FALSE, chunk_mesh_bounds_is_valid(bounds));
    return (1);
}

// VMR-O04
FT_TEST(test_voxel_mesh_replacement_alias)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    const auto *vertices = mesh.vertices.begin();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, chunk_mesh_replace_in_bounds(mesh, mesh, bounds));
    FT_ASSERT(vertices == mesh.vertices.begin());
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    FT_ASSERT_EQ(36U, mesh.indices.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-O05
FT_TEST(test_voxel_mesh_interior_light_samples)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize(0x56U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_apply_light(mesh, light));
    ft_size_t index = 0U;
    while (index < mesh.vertices.size())
    {
        FT_ASSERT_EQ(0x56U, mesh.vertices[index].packed_light);
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-O06
FT_TEST(test_voxel_mesh_preserve_halo_light)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    mesh.vertices[0].coordinate_x = 0U;
    mesh.vertices[0].face = CHUNK_MESH_FACE_WEST;
    mesh.vertices[0].packed_light = 0x92U;
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize(0x56U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_apply_light(mesh, light));
    FT_ASSERT_EQ(0x92U, mesh.vertices[0].packed_light);
    FT_ASSERT_EQ(0x56U, mesh.vertices[1].packed_light);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-O07
FT_TEST(test_voxel_mesh_null_neighbor_keeps_geometry)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(0, 4, 5, VOXEL_GENERATOR_STONE_BLOCK));
    const auto *vertices = mesh.vertices.begin();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, chunk_mesh_generate_from_chunk_with_neighbors(
        mesh, chunk, 0, 0, ft_nullptr, ft_nullptr));
    FT_ASSERT(vertices == mesh.vertices.begin());
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    FT_ASSERT_EQ(36U, mesh.indices.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-O08
FT_TEST(test_voxel_mesh_callback_error_with_neighbors)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(0, 4, 5, VOXEL_GENERATOR_STONE_BLOCK));
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_IO, chunk_mesh_generate_from_chunk_with_neighbors(
        mesh, chunk, 0, 0, mesh_lookup_error, &calls));
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-O09
FT_TEST(test_voxel_mesh_callback_error_with_neighbors_and_light_lookup)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    FT_ASSERT_EQ(24U, mesh.vertices.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(0, 4, 5, VOXEL_GENERATOR_STONE_BLOCK));
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_IO, chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup(
        mesh, chunk, 0, 0, mesh_lookup_open, ft_nullptr, ft_nullptr, mesh_light_error, &calls));
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

#endif
