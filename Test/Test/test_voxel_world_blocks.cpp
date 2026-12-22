#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND

#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_mesh.hpp"

static uint32_t world_blocks_count_vertices_of(const chunk_mesh &mesh,
    uint32_t block_id)
{
    uint32_t count;
    ft_size_t index;

    count = 0U;
    index = 0U;
    while (index < mesh.vertices.size())
    {
        if (mesh.vertices[index].block_id == block_id)
            count += 1U;
        index += 1U;
    }
    return (count);
}

FT_TEST(test_voxel_world_blocks_have_names_and_metadata)
{
    uint32_t block_id;

    block_id = VOXEL_GENERATOR_OAK_PLANKS_BLOCK;
    while (block_id < VOXEL_BUILTIN_BLOCK_COUNT)
    {
        FT_ASSERT(voxel_block_is_known(block_id) == FT_TRUE);
        block_id += 1U;
    }
    FT_ASSERT_EQ(99U, static_cast<uint32_t>(VOXEL_BUILTIN_BLOCK_COUNT));
    FT_ASSERT(voxel_block_is_solid(VOXEL_GENERATOR_OAK_PLANKS_BLOCK) == FT_TRUE);
    FT_ASSERT(voxel_block_is_solid(VOXEL_GENERATOR_COBBLESTONE_BLOCK) == FT_TRUE);
    FT_ASSERT(voxel_block_is_solid(VOXEL_GENERATOR_BOOKSHELF_BLOCK) == FT_TRUE);
    FT_ASSERT(voxel_block_is_solid(VOXEL_GENERATOR_GLASS_BLOCK) == FT_TRUE);
    FT_ASSERT(voxel_block_occludes_faces(VOXEL_GENERATOR_GLASS_BLOCK) == FT_FALSE);
    FT_ASSERT(voxel_block_is_solid(VOXEL_GENERATOR_TORCH_BLOCK) == FT_FALSE);
    FT_ASSERT(voxel_block_emits_light(VOXEL_GENERATOR_TORCH_BLOCK) == FT_TRUE);
    FT_ASSERT_EQ(14U, static_cast<uint32_t>(
            voxel_block_emitted_light_level(VOXEL_GENERATOR_TORCH_BLOCK)));
    FT_ASSERT(voxel_block_is_solid(VOXEL_GENERATOR_SAPLING_OAK_BLOCK) == FT_FALSE);
    FT_ASSERT(voxel_block_is_replaceable(VOXEL_GENERATOR_SAPLING_PINE_BLOCK)
        == FT_TRUE);
    return (1);
}

FT_TEST(test_voxel_fluid_levels_round_trip)
{
    uint32_t level;

    FT_ASSERT_EQ(8U, voxel_fluid_level(VOXEL_GENERATOR_WATER_BLOCK));
    FT_ASSERT_EQ(7U, voxel_fluid_level(VOXEL_GENERATOR_FLOWING_WATER_BLOCK));
    FT_ASSERT_EQ(1U, voxel_fluid_level(VOXEL_GENERATOR_FLOWING_WATER_1_BLOCK));
    FT_ASSERT_EQ(4U, voxel_fluid_level(VOXEL_GENERATOR_LAVA_BLOCK));
    FT_ASSERT_EQ(3U, voxel_fluid_level(VOXEL_GENERATOR_FLOWING_LAVA_BLOCK));
    FT_ASSERT_EQ(0U, voxel_fluid_level(VOXEL_GENERATOR_STONE_BLOCK));
    level = 1U;
    while (level <= 7U)
    {
        const uint32_t water = voxel_flowing_water_for_level(level);

        FT_ASSERT(voxel_block_is_flowing_water(water) == FT_TRUE);
        FT_ASSERT(voxel_block_is_water_fluid(water) == FT_TRUE);
        FT_ASSERT(voxel_block_is_liquid(water) == FT_TRUE);
        FT_ASSERT_EQ(level, voxel_fluid_level(water));
        level += 1U;
    }
    level = 1U;
    while (level <= 3U)
    {
        const uint32_t lava = voxel_flowing_lava_for_level(level);

        FT_ASSERT(voxel_block_is_flowing_lava(lava) == FT_TRUE);
        FT_ASSERT(voxel_block_is_lava_fluid(lava) == FT_TRUE);
        FT_ASSERT_EQ(level, voxel_fluid_level(lava));
        level += 1U;
    }
    FT_ASSERT_EQ(static_cast<uint32_t>(GAME_VOXEL_AIR_BLOCK),
        voxel_flowing_water_for_level(0U));
    FT_ASSERT(voxel_block_is_water_fluid(VOXEL_GENERATOR_LAVA_BLOCK) == FT_FALSE);
    FT_ASSERT(voxel_block_is_lava_fluid(VOXEL_GENERATOR_WATER_BLOCK) == FT_FALSE);
    return (1);
}

FT_TEST(test_chunk_mesh_draws_a_plant_as_two_crossed_quads)
{
    game_voxel_chunk chunk;
    chunk_mesh mesh;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 60, 4,
        VOXEL_GENERATOR_SAPLING_OAK_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    /* Two diagonals, each drawn from both sides: four quads. */
    FT_ASSERT_EQ(16U, static_cast<uint32_t>(mesh.vertices.size()));
    FT_ASSERT_EQ(24U, static_cast<uint32_t>(mesh.solid_indices.size()));
    FT_ASSERT_EQ(0U, static_cast<uint32_t>(mesh.water_indices.size()));
    FT_ASSERT_EQ(16U, world_blocks_count_vertices_of(mesh,
            VOXEL_GENERATOR_SAPLING_OAK_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

FT_TEST(test_chunk_mesh_plants_do_not_hide_their_neighbours)
{
    game_voxel_chunk chunk;
    chunk_mesh with_plant;
    chunk_mesh without_plant;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 60, 4,
        VOXEL_GENERATOR_STONE_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(without_plant));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(without_plant,
            chunk));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 61, 4,
        VOXEL_GENERATOR_TORCH_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(with_plant));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(with_plant,
            chunk));
    /* The stone keeps all six faces (the top is not covered) and the torch
     * adds its own sixteen vertices. */
    FT_ASSERT_EQ(24U, static_cast<uint32_t>(without_plant.vertices.size()));
    FT_ASSERT_EQ(24U + 16U, static_cast<uint32_t>(with_plant.vertices.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(without_plant));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(with_plant));
    return (1);
}

FT_TEST(test_chunk_mesh_flowing_water_is_water_and_shows_its_sides)
{
    game_voxel_chunk chunk;
    chunk_mesh mesh;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 60, 4,
        VOXEL_GENERATOR_FLOWING_WATER_3_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    /* Water goes to the translucent partition; open air on all sides shows
     * the top and four sides but never the bottom. */
    FT_ASSERT_EQ(0U, static_cast<uint32_t>(mesh.solid_indices.size()));
    FT_ASSERT_EQ(30U, static_cast<uint32_t>(mesh.water_indices.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

FT_TEST(test_chunk_mesh_water_beside_water_has_no_wall_between)
{
    game_voxel_chunk chunk;
    chunk_mesh mesh;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(4, 60, 4,
        VOXEL_GENERATOR_WATER_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(5, 60, 4,
        VOXEL_GENERATOR_FLOWING_WATER_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_initialize(mesh));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_generate_from_chunk(mesh, chunk));
    /* Two blocks side by side: 2 tops + 2 x 3 outer sides, no shared wall. */
    FT_ASSERT_EQ(8U * 6U, static_cast<uint32_t>(mesh.water_indices.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk_mesh_destroy(mesh));
    return (1);
}

FT_TEST(test_voxel_grow_tree_builds_a_tree_of_the_saplings_species)
{
    voxel_tree_template_block first[VOXEL_GROWN_TREE_CAPACITY];
    voxel_tree_template_block second[VOXEL_GROWN_TREE_CAPACITY];
    uint32_t first_count;
    uint32_t second_count;
    uint32_t logs;
    uint32_t index;
    ft_bool differs;

    first_count = 0U;
    second_count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_grow_tree(VOXEL_GENERATOR_SAPLING_BIRCH_BLOCK,
            7U, first, VOXEL_GROWN_TREE_CAPACITY, &first_count));
    FT_ASSERT(first_count > 10U);
    logs = 0U;
    index = 0U;
    while (index < first_count)
    {
        FT_ASSERT(first[index].block_id == VOXEL_GENERATOR_BIRCH_LOG_BLOCK
            || first[index].block_id == VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK);
        if (first[index].block_id == VOXEL_GENERATOR_BIRCH_LOG_BLOCK)
            logs += 1U;
        index += 1U;
    }
    FT_ASSERT(logs >= 3U);
    /* The trunk starts in the sapling's own cell. */
    FT_ASSERT(first[0].offset_x == 0 && first[0].offset_y == 0 && first[0].offset_z == 0);
    /* The same seed gives the same tree, another seed another one. */
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_grow_tree(VOXEL_GENERATOR_SAPLING_BIRCH_BLOCK,
            7U, second, VOXEL_GROWN_TREE_CAPACITY, &second_count));
    FT_ASSERT_EQ(first_count, second_count);
    index = 0U;
    while (index < first_count)
    {
        FT_ASSERT(first[index].offset_x == second[index].offset_x
            && first[index].offset_y == second[index].offset_y
            && first[index].offset_z == second[index].offset_z);
        index += 1U;
    }
    differs = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_grow_tree(VOXEL_GENERATOR_SAPLING_BIRCH_BLOCK,
            8U, second, VOXEL_GROWN_TREE_CAPACITY, &second_count));
    if (second_count != first_count)
        differs = FT_TRUE;
    index = 0U;
    while (index < first_count && index < second_count)
    {
        if (first[index].offset_x != second[index].offset_x
            || first[index].offset_y != second[index].offset_y
            || first[index].offset_z != second[index].offset_z)
            differs = FT_TRUE;
        index += 1U;
    }
    FT_ASSERT(differs == FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_grow_tree(VOXEL_GENERATOR_STONE_BLOCK,
            1U, first, VOXEL_GROWN_TREE_CAPACITY, &first_count));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_grow_tree(VOXEL_GENERATOR_SAPLING_PINE_BLOCK,
            1U, first, 2U, &first_count));
    return (1);
}

#endif
