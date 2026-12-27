#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_mesh.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"

static int32_t mesh_air(void *, int32_t, int32_t, int32_t,
    uint32_t *output) noexcept
{
    *output = VOXEL_GENERATOR_AIR_BLOCK;
    return (FT_ERR_SUCCESS);
}

static int32_t mesh_sun(void *, int32_t, int32_t, int32_t,
    uint8_t *output) noexcept
{
    *output = 15U;
    return (FT_ERR_SUCCESS);
}

// VMR-L01
FT_TEST(test_voxel_chunk_mesh_destroy_fresh)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, mesh.vertices.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, mesh.indices.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, mesh.solid_indices.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, mesh.water_indices.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-L02
FT_TEST(test_voxel_chunk_mesh_destroy_destroyed)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, mesh.vertices.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, mesh.indices.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, mesh.solid_indices.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, mesh.water_indices.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-L03
FT_TEST(test_voxel_chunk_mesh_duplicate_initialize)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_initialize(mesh);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-L04
FT_TEST(test_voxel_chunk_mesh_initialize_after_destroy)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(1, 2, 3, VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    FT_ASSERT(mesh.has_occupied_bounds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT(!mesh.has_occupied_bounds);
    FT_ASSERT(chunk_mesh_bounds_is_valid(mesh.bounds));
    FT_ASSERT_EQ(0U, mesh.vertices.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, mesh.vertices.is_initialised());
    FT_ASSERT_EQ(0U, mesh.indices.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, mesh.indices.is_initialised());
    FT_ASSERT_EQ(0U, mesh.solid_indices.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, mesh.solid_indices.is_initialised());
    FT_ASSERT_EQ(0U, mesh.water_indices.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, mesh.water_indices.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

// VMR-L05
FT_TEST(test_voxel_chunk_mesh_clear_fresh_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_clear(mesh);
        return ;
    }));
    return (1);
}

// VMR-L06
FT_TEST(test_voxel_chunk_mesh_clear_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_clear(mesh);
        return ;
    }));
    return (1);
}

// VMR-L07
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk(mesh, chunk);
        return ;
    }));
    return (1);
}

// VMR-L08
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk(mesh, chunk);
        return ;
    }));
    return (1);
}

// VMR-L09
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light(mesh, chunk, light);
        return ;
    }));
    return (1);
}

// VMR-L10
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light(mesh, chunk, light);
        return ;
    }));
    return (1);
}

// VMR-L11
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_in_bounds_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_in_bounds(mesh, chunk, bounds);
        return ;
    }));
    return (1);
}

// VMR-L12
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_in_bounds_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_in_bounds(mesh, chunk, bounds);
        return ;
    }));
    return (1);
}

// VMR-L13
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_in_bounds_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light_in_bounds(mesh, chunk, light, bounds);
        return ;
    }));
    return (1);
}

// VMR-L14
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_light_in_bounds_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_light_in_bounds(mesh, chunk, light, bounds);
        return ;
    }));
    return (1);
}

// VMR-L15
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light);
        return ;
    }));
    return (1);
}

// VMR-L16
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light);
        return ;
    }));
    return (1);
}

// VMR-L17
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_in_bounds_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_in_bounds(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light, bounds);
        return ;
    }));
    return (1);
}

// VMR-L18
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_in_bounds_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_in_bounds(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light, bounds);
        return ;
    }));
    return (1);
}

// VMR-L19
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light, mesh_sun, ft_nullptr);
        return ;
    }));
    return (1);
}

// VMR-L20
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light, mesh_sun, ft_nullptr);
        return ;
    }));
    return (1);
}

// VMR-L21
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds_fresh_receiver)
{
    chunk_mesh mesh;
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light, mesh_sun, ft_nullptr, bounds);
        return ;
    }));
    return (1);
}

// VMR-L22
FT_TEST(test_voxel_chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_generate_from_chunk_with_neighbors_and_light_lookup_in_bounds(mesh, chunk, 0, 0, mesh_air, ft_nullptr, &light, mesh_sun, ft_nullptr, bounds);
        return ;
    }));
    return (1);
}

// VMR-L23
FT_TEST(test_voxel_chunk_mesh_apply_light_fresh_receiver)
{
    chunk_mesh mesh;
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_apply_light(mesh, light);
        return ;
    }));
    return (1);
}

// VMR-L24
FT_TEST(test_voxel_chunk_mesh_apply_light_destroyed_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    voxel_light_chunk light;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, light.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_apply_light(mesh, light);
        return ;
    }));
    return (1);
}

// VMR-L25
FT_TEST(test_voxel_chunk_mesh_replace_in_bounds_fresh_destination_receiver)
{
    chunk_mesh mesh;
    chunk_mesh other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(other));
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_replace_in_bounds(mesh, other, bounds);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(other));
    return (1);
}

// VMR-L26
FT_TEST(test_voxel_chunk_mesh_replace_in_bounds_destroyed_destination_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    chunk_mesh other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(other));
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_replace_in_bounds(mesh, other, bounds);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(other));
    return (1);
}

// VMR-L27
FT_TEST(test_voxel_chunk_mesh_replace_in_bounds_fresh_replacement_receiver)
{
    chunk_mesh mesh;
    chunk_mesh other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(other));
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_replace_in_bounds(other, mesh, bounds);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(other));
    return (1);
}

// VMR-L28
FT_TEST(test_voxel_chunk_mesh_replace_in_bounds_destroyed_replacement_receiver)
{
    chunk_mesh mesh;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    chunk_mesh other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(other));
    chunk_mesh_bounds bounds;
    chunk_mesh_bounds_set_full(bounds);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)chunk_mesh_replace_in_bounds(other, mesh, bounds);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(other));
    return (1);
}

#endif
