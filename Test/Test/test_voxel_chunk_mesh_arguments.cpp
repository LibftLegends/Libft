#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_mesh.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"

static int32_t count_neighbor_block(void *data, int32_t, int32_t,
    int32_t, uint32_t *output) noexcept
{
    (*static_cast<uint32_t *>(data))++;
    *output = VOXEL_GENERATOR_AIR_BLOCK;
    return (FT_ERR_SUCCESS);
}

static int32_t count_neighbor_light(void *data, int32_t, int32_t,
    int32_t, uint8_t *output) noexcept
{
    (*static_cast<uint32_t *>(data))++;
    *output = 0xffU;
    return (FT_ERR_SUCCESS);
}

struct voxel_mesh_argument_fixture
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    voxel_light_chunk light;
    chunk_mesh_bounds bounds;
    uint32_t calls = 0U;
    ft_size_t capacity = 0U;

    int32_t prepare(ft_bool active_chunk, ft_bool active_light)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
        chunk_mesh_bounds_set_full(bounds);
        if (active_chunk)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_generated_block(
                4, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
        }
        if (active_light)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize(0xabU));
        chunk_mesh_vertex sentinel = {};
        sentinel.coordinate_x = 4U;
        sentinel.coordinate_y = 5U;
        sentinel.coordinate_z = 6U;
        sentinel.face = CHUNK_MESH_FACE_UP;
        sentinel.packed_light = 0x5aU;
        sentinel.block_id = VOXEL_GENERATOR_STONE_BLOCK;
        mesh.vertices.push_back(sentinel);
        FT_ASSERT_EQ(1U, mesh.vertices.size());
        capacity = mesh.vertices.capacity();
        return (1);
    }

    int32_t verify() const
    {
        FT_ASSERT_EQ(0U, calls);
        FT_ASSERT_EQ(1U, mesh.vertices.size());
        FT_ASSERT_EQ(capacity, mesh.vertices.capacity());
        FT_ASSERT_EQ(0x5aU, mesh.vertices[0].packed_light);
        FT_ASSERT_EQ(0U, mesh.indices.size());
        return (1);
    }

    ~voxel_mesh_argument_fixture()
    {
        (void)chunk_mesh_destroy(mesh);
    }
};

// VML-L01
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk(
            fixture.mesh, fixture.chunk);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L02
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk(
            fixture.mesh, fixture.chunk);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L03
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_in_bounds_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_in_bounds(
            fixture.mesh, fixture.chunk, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L04
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_in_bounds_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_in_bounds(
            fixture.mesh, fixture.chunk, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L05
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light(
            fixture.mesh, fixture.chunk, fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L06
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light(
            fixture.mesh, fixture.chunk, fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L07
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_in_bounds_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light_in_bounds(
            fixture.mesh, fixture.chunk, fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L08
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_in_bounds_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light_in_bounds(
            fixture.mesh, fixture.chunk, fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L09
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L10
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L11
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_in_bounds_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L12
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_in_bounds_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L13
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L14
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L15
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds_fresh_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_FALSE, FT_TRUE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L16
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds_destroyed_chunk)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L17
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_fresh_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light(
            fixture.mesh, fixture.chunk, fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L18
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_destroyed_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.light.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light(
            fixture.mesh, fixture.chunk, fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L19
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_in_bounds_fresh_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light_in_bounds(
            fixture.mesh, fixture.chunk, fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L20
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_in_bounds_destroyed_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.light.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light_in_bounds(
            fixture.mesh, fixture.chunk, fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L21
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_fresh_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L22
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_destroyed_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.light.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L23
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_in_bounds_fresh_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L24
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_in_bounds_destroyed_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.light.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L25
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_fresh_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L26
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_destroyed_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.light.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L27
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds_fresh_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L28
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds_destroyed_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.light.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds(
            fixture.mesh, fixture.chunk,
            0, 0, count_neighbor_block, &fixture.calls, &fixture.light,
            count_neighbor_light, &fixture.calls, fixture.bounds);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L29
FT_TEST(test_voxel_chunk_mesh_apply_light_fresh_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_FALSE));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_apply_light(
            fixture.mesh, fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-L30
FT_TEST(test_voxel_chunk_mesh_apply_light_destroyed_light)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.light.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_apply_light(
            fixture.mesh, fixture.light);
        return ;
    }));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

// VML-R08
FT_TEST(test_voxel_bounded_neighbor_mesh_rejects_missing_block_lookup)
{
    voxel_mesh_argument_fixture fixture;
    FT_ASSERT_EQ(1, fixture.prepare(FT_TRUE, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.chunk.write_generated_block(
        0, 5, 6, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds(
            fixture.mesh, fixture.chunk, 0, 0, ft_nullptr, &fixture.calls,
            &fixture.light, count_neighbor_light, &fixture.calls, fixture.bounds));
    FT_ASSERT_EQ(1, fixture.verify());
    return (1);
}

#endif
