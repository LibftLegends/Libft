#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"

// VXB-P01
FT_TEST(test_voxel_can_place_tree_template_uninitialised_chunk_aborts)
{
    game_voxel_chunk chunk;
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_can_place_tree_template(chunk, 1, 2, 3, tree);
        return ;
    }));
    return (1);
}

// VXB-P02
FT_TEST(test_voxel_can_place_tree_template_destroyed_chunk_aborts)
{
    game_voxel_chunk chunk;
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_can_place_tree_template(chunk, 1, 2, 3, tree);
        return ;
    }));
    return (1);
}

// VXB-P03
FT_TEST(test_voxel_place_tree_template_uninitialised_chunk_aborts)
{
    game_voxel_chunk chunk;
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_place_tree_template(chunk, 1, 2, 3, tree);
        return ;
    }));
    return (1);
}

// VXB-P04
FT_TEST(test_voxel_place_tree_template_destroyed_chunk_aborts)
{
    game_voxel_chunk chunk;
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)voxel_place_tree_template(chunk, 1, 2, 3, tree);
        return ;
    }));
    return (1);
}

// VXB-P05
FT_TEST(test_voxel_place_tree_template_last_valid_x_succeeds)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_TRUE, voxel_can_place_tree_template(chunk, GAME_VOXEL_CHUNK_WIDTH - 1, 2, 3, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_place_tree_template(chunk, GAME_VOXEL_CHUNK_WIDTH - 1, 2, 3, tree));
    FT_ASSERT_EQ(1U, chunk.get_revision());
    FT_ASSERT_EQ(1U, chunk.get_player_override_count());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(GAME_VOXEL_CHUNK_WIDTH - 1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_OAK_LOG_BLOCK, block_id);
    return (1);
}

// VXB-P08
FT_TEST(test_voxel_place_tree_template_x_minus_one_preflights)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block blocks[] = {
        {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
        {-1 - 1, 0, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
    };
    const voxel_tree_template tree = {blocks, 2U};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P14
FT_TEST(test_voxel_can_place_tree_template_x_minus_one_returns_false)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_FALSE, voxel_can_place_tree_template(chunk, -1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    return (1);
}

// VXB-P09
FT_TEST(test_voxel_place_tree_template_x_width_preflights)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block blocks[] = {
        {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
        {GAME_VOXEL_CHUNK_WIDTH - 1, 0, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
    };
    const voxel_tree_template tree = {blocks, 2U};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P15
FT_TEST(test_voxel_can_place_tree_template_x_width_returns_false)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_FALSE, voxel_can_place_tree_template(chunk, GAME_VOXEL_CHUNK_WIDTH, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    return (1);
}

// VXB-P06
FT_TEST(test_voxel_place_tree_template_last_valid_y_succeeds)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_TRUE, voxel_can_place_tree_template(chunk, 1, GAME_VOXEL_CHUNK_HEIGHT - 1, 3, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_place_tree_template(chunk, 1, GAME_VOXEL_CHUNK_HEIGHT - 1, 3, tree));
    FT_ASSERT_EQ(1U, chunk.get_revision());
    FT_ASSERT_EQ(1U, chunk.get_player_override_count());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, GAME_VOXEL_CHUNK_HEIGHT - 1, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_OAK_LOG_BLOCK, block_id);
    return (1);
}

// VXB-P10
FT_TEST(test_voxel_place_tree_template_y_minus_one_preflights)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block blocks[] = {
        {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
        {0, -1 - 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
    };
    const voxel_tree_template tree = {blocks, 2U};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P16
FT_TEST(test_voxel_can_place_tree_template_y_minus_one_returns_false)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_FALSE, voxel_can_place_tree_template(chunk, 1, -1, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    return (1);
}

// VXB-P11
FT_TEST(test_voxel_place_tree_template_y_height_preflights)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block blocks[] = {
        {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
        {0, GAME_VOXEL_CHUNK_HEIGHT - 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
    };
    const voxel_tree_template tree = {blocks, 2U};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P17
FT_TEST(test_voxel_can_place_tree_template_y_height_returns_false)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_FALSE, voxel_can_place_tree_template(chunk, 1, GAME_VOXEL_CHUNK_HEIGHT, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    return (1);
}

// VXB-P07
FT_TEST(test_voxel_place_tree_template_last_valid_z_succeeds)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_TRUE, voxel_can_place_tree_template(chunk, 1, 2, GAME_VOXEL_CHUNK_DEPTH - 1, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_place_tree_template(chunk, 1, 2, GAME_VOXEL_CHUNK_DEPTH - 1, tree));
    FT_ASSERT_EQ(1U, chunk.get_revision());
    FT_ASSERT_EQ(1U, chunk.get_player_override_count());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, GAME_VOXEL_CHUNK_DEPTH - 1, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_OAK_LOG_BLOCK, block_id);
    return (1);
}

// VXB-P12
FT_TEST(test_voxel_place_tree_template_z_minus_one_preflights)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block blocks[] = {
        {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
        {0, 0, -1 - 3, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
    };
    const voxel_tree_template tree = {blocks, 2U};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P18
FT_TEST(test_voxel_can_place_tree_template_z_minus_one_returns_false)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_FALSE, voxel_can_place_tree_template(chunk, 1, 2, -1, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    return (1);
}

// VXB-P13
FT_TEST(test_voxel_place_tree_template_z_depth_preflights)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block blocks[] = {
        {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
        {0, 0, GAME_VOXEL_CHUNK_DEPTH - 3, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
    };
    const voxel_tree_template tree = {blocks, 2U};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P19
FT_TEST(test_voxel_can_place_tree_template_z_depth_returns_false)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 1U};
    FT_ASSERT_EQ(FT_FALSE, voxel_can_place_tree_template(chunk, 1, 2, GAME_VOXEL_CHUNK_DEPTH, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    return (1);
}

// VXB-P20
FT_TEST(test_voxel_place_tree_template_large_template_late_revision_failure_is_partial)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    constexpr uint32_t COUNT = VOXEL_MAX_TREE_TEMPLATE_BLOCKS + 1U;
    static_assert(COUNT <= GAME_VOXEL_CHUNK_HEIGHT);
    voxel_tree_template_block blocks[COUNT];
    uint32_t index = 0U;
    while (index < COUNT)
    {
        blocks[index] = {0, static_cast<int32_t>(index), 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
        index++;
    }
    const voxel_tree_template tree = {blocks, COUNT};
    chunk._revision = UINT64_MAX - 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_place_tree_template(chunk, 1, 0, 3, tree));
    FT_ASSERT_EQ(UINT64_MAX, chunk.get_revision());
    FT_ASSERT_EQ(1U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_TRUE, chunk.is_dirty());
    index = 0U;
    while (index < COUNT)
    {
        uint32_t block_id = UINT32_MAX;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, static_cast<int32_t>(index), 3, &block_id));
        uint32_t expected = VOXEL_GENERATOR_AIR_BLOCK;
        if (index == 0U)
            expected = VOXEL_GENERATOR_OAK_LOG_BLOCK;
        FT_ASSERT_EQ(expected, block_id);
        index++;
    }
    return (1);
}

// VXB-P21
FT_TEST(test_voxel_place_tree_template_large_template_collision_is_atomic)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    constexpr uint32_t COUNT = VOXEL_MAX_TREE_TEMPLATE_BLOCKS + 1U;
    static_assert(COUNT <= GAME_VOXEL_CHUNK_HEIGHT);
    voxel_tree_template_block blocks[COUNT];
    uint32_t index = 0U;
    while (index < COUNT)
    {
        blocks[index] = {0, static_cast<int32_t>(index), 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
        index++;
    }
    const voxel_tree_template tree = {blocks, COUNT};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_generated_block(1,
        static_cast<int32_t>(COUNT - 1U), 3, VOXEL_GENERATOR_STONE_BLOCK));
    chunk.clear_dirty();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 0, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    index = 0U;
    while (index < COUNT)
    {
        uint32_t block_id = UINT32_MAX;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, static_cast<int32_t>(index), 3, &block_id));
        uint32_t expected = VOXEL_GENERATOR_AIR_BLOCK;
        if (index == COUNT - 1U)
            expected = VOXEL_GENERATOR_STONE_BLOCK;
        FT_ASSERT_EQ(expected, block_id);
        index++;
    }
    return (1);
}

// VXB-P22
FT_TEST(test_voxel_place_tree_template_null_blocks_is_invalid_operation)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template tree = {ft_nullptr, 1U};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P23
FT_TEST(test_voxel_place_tree_template_empty_template_is_no_op)
{
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    chunk.clear_dirty();
    const voxel_tree_template_block block = {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK};
    const voxel_tree_template tree = {&block, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_place_tree_template(chunk, 1, 2, 3, tree));
    FT_ASSERT_EQ(0U, chunk.get_revision());
    FT_ASSERT_EQ(0U, chunk.get_player_override_count());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_dirty());
    FT_ASSERT_EQ(FT_FALSE, chunk.is_generation_protected());
    uint32_t block_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.read_block(1, 2, 3, &block_id));
    FT_ASSERT_EQ(VOXEL_GENERATOR_AIR_BLOCK, block_id);
    return (1);
}

// VXB-P24
FT_TEST(test_voxel_can_place_tree_template_null_blocks_returns_false)
{
    game_voxel_chunk chunk;
    const voxel_tree_template tree = {ft_nullptr, 1U};
    FT_ASSERT_EQ(FT_FALSE, voxel_can_place_tree_template(chunk, 1, 2, 3, tree));
    return (1);
}

#endif
