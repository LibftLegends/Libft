#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"
#include "../../Modules/Game/game_voxel_region.hpp"

static ft_bool accept_voxel_block(uint32_t) noexcept
{
    return (FT_TRUE);
}

static ft_bool accept_voxel_column(int32_t, uint32_t, const void *) noexcept
{
    return (FT_TRUE);
}

// GVB-01
FT_TEST(test_game_voxel_chunk_apply_block_edit_owner_fresh)
{
    game_voxel_chunk owner;
    const game_block_edit_op edit = {1, 23, 3, 42U, 1U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_block_edit(1, 23, 3, edit);
        return ;
    }));
    return (1);
}

// GVB-02
FT_TEST(test_game_voxel_chunk_apply_block_edit_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_block_edit_op edit = {1, 23, 3, 42U, 1U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_block_edit(1, 23, 3, edit);
        return ;
    }));
    return (1);
}

// GVB-03
FT_TEST(test_game_voxel_chunk_apply_authoritative_block_change_owner_fresh)
{
    game_voxel_chunk owner;
    const game_block_change_request request = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 3U, 0, 0, 0U, 0U, 42U, 1U, 23U, 3U};
    game_block_delta delta = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_authoritative_block_change(request, &delta);
        return ;
    }));
    FT_ASSERT_EQ(0U, delta.revision);
    return (1);
}

// GVB-04
FT_TEST(test_game_voxel_chunk_apply_authoritative_block_change_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_block_change_request request = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 3U, 0, 0, 0U, 0U, 42U, 1U, 23U, 3U};
    game_block_delta delta = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_authoritative_block_change(request, &delta);
        return ;
    }));
    FT_ASSERT_EQ(0U, delta.revision);
    return (1);
}

// GVB-05
FT_TEST(test_game_voxel_chunk_apply_authoritative_block_delta_owner_fresh)
{
    game_voxel_chunk owner;
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 3U, 0, 0, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_authoritative_block_delta(delta);
        return ;
    }));
    return (1);
}

// GVB-06
FT_TEST(test_game_voxel_chunk_apply_authoritative_block_delta_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 3U, 0, 0, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_authoritative_block_delta(delta);
        return ;
    }));
    return (1);
}

// GVB-07
FT_TEST(test_game_voxel_chunk_write_generated_block_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_block(1, 23, 3, 42U);
        return ;
    }));
    return (1);
}

// GVB-08
FT_TEST(test_game_voxel_chunk_write_generated_block_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_block(1, 23, 3, 42U);
        return ;
    }));
    return (1);
}

// GVB-09
FT_TEST(test_game_voxel_chunk_apply_player_blocks_if_owner_fresh)
{
    game_voxel_chunk owner;
    const game_voxel_generated_block block = {1, 23, 3, 42U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_player_blocks_if(&block, 1U, accept_voxel_block);
        return ;
    }));
    return (1);
}

// GVB-10
FT_TEST(test_game_voxel_chunk_apply_player_blocks_if_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_voxel_generated_block block = {1, 23, 3, 42U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.apply_player_blocks_if(&block, 1U, accept_voxel_block);
        return ;
    }));
    return (1);
}

// GVB-11
FT_TEST(test_game_voxel_chunk_write_generated_blocks_if_owner_fresh)
{
    game_voxel_chunk owner;
    const game_voxel_generated_block block = {1, 23, 3, 42U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_blocks_if(&block, 1U, accept_voxel_block);
        return ;
    }));
    return (1);
}

// GVB-12
FT_TEST(test_game_voxel_chunk_write_generated_blocks_if_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_voxel_generated_block block = {1, 23, 3, 42U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_blocks_if(&block, 1U, accept_voxel_block);
        return ;
    }));
    return (1);
}

// GVB-13
FT_TEST(test_game_voxel_chunk_write_generated_column_basic_overload_owner_fresh)
{
    game_voxel_chunk owner;
    const game_voxel_generated_column_block block = {23, 42U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_column(1, 3, &block, 1U);
        return ;
    }));
    return (1);
}

// GVB-14
FT_TEST(test_game_voxel_chunk_write_generated_column_basic_overload_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_voxel_generated_column_block block = {23, 42U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_column(1, 3, &block, 1U);
        return ;
    }));
    return (1);
}

// GVB-15
FT_TEST(test_game_voxel_chunk_write_generated_column_checked_overload_owner_fresh)
{
    game_voxel_chunk owner;
    const game_voxel_generated_column_block block = {23, 42U};
    const game_voxel_generated_column_check check = {
        20, 25, accept_voxel_column, ft_nullptr};
    ft_bool applied = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_column(1, 3, &block, 1U, &check, &applied);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, applied);
    return (1);
}

// GVB-16
FT_TEST(test_game_voxel_chunk_write_generated_column_checked_overload_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_voxel_generated_column_block block = {23, 42U};
    const game_voxel_generated_column_check check = {
        20, 25, accept_voxel_column, ft_nullptr};
    ft_bool applied = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_column(1, 3, &block, 1U, &check, &applied);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, applied);
    return (1);
}

// GVB-17
FT_TEST(test_game_voxel_chunk_clear_generated_blocks_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear_generated_blocks();
        return ;
    }));
    return (1);
}

// GVB-18
FT_TEST(test_game_voxel_chunk_clear_generated_blocks_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear_generated_blocks();
        return ;
    }));
    return (1);
}

// GVB-19
FT_TEST(test_game_voxel_chunk_set_generation_metadata_owner_fresh)
{
    game_voxel_chunk owner;
    const game_voxel_generation_metadata metadata = {75U, 0, 0, 8U, 1U, 2U, FT_TRUE};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_generation_metadata(metadata);
        return ;
    }));
    return (1);
}

// GVB-20
FT_TEST(test_game_voxel_chunk_set_generation_metadata_owner_destroyed)
{
    game_voxel_chunk owner;
    const game_voxel_generation_metadata metadata = {75U, 0, 0, 8U, 1U, 2U, FT_TRUE};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_generation_metadata(metadata);
        return ;
    }));
    return (1);
}

// GVB-21
FT_TEST(test_game_voxel_chunk_get_generation_metadata_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_generation_metadata();
        return ;
    }));
    return (1);
}

// GVB-22
FT_TEST(test_game_voxel_chunk_get_generation_metadata_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_generation_metadata();
        return ;
    }));
    return (1);
}

// GVB-23
FT_TEST(test_game_voxel_chunk_get_biome_id_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_biome_id();
        return ;
    }));
    return (1);
}

// GVB-24
FT_TEST(test_game_voxel_chunk_get_biome_id_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_biome_id();
        return ;
    }));
    return (1);
}

// GVB-25
FT_TEST(test_game_voxel_chunk_set_biome_id_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_biome_id(17U);
        return ;
    }));
    return (1);
}

// GVB-26
FT_TEST(test_game_voxel_chunk_set_biome_id_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_biome_id(17U);
        return ;
    }));
    return (1);
}

// GVB-27
FT_TEST(test_game_voxel_chunk_is_block_player_modified_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_block_player_modified(1, 23, 3);
        return ;
    }));
    return (1);
}

// GVB-28
FT_TEST(test_game_voxel_chunk_is_block_player_modified_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_block_player_modified(1, 23, 3);
        return ;
    }));
    return (1);
}

// GVB-29
FT_TEST(test_game_voxel_chunk_get_generated_block_owner_fresh)
{
    game_voxel_chunk owner;
    uint32_t output = 71U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_generated_block(1, 23, 3, &output);
        return ;
    }));
    FT_ASSERT_EQ(71U, output);
    return (1);
}

// GVB-30
FT_TEST(test_game_voxel_chunk_get_generated_block_owner_destroyed)
{
    game_voxel_chunk owner;
    uint32_t output = 71U;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_generated_block(1, 23, 3, &output);
        return ;
    }));
    FT_ASSERT_EQ(71U, output);
    return (1);
}

// GVB-31
FT_TEST(test_game_voxel_chunk_find_highest_column_block_owner_fresh)
{
    game_voxel_chunk owner;
    int32_t height = -9;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.find_highest_column_block(1, 3, accept_voxel_block, &height);
        return ;
    }));
    FT_ASSERT_EQ(-9, height);
    return (1);
}

// GVB-32
FT_TEST(test_game_voxel_chunk_find_highest_column_block_owner_destroyed)
{
    game_voxel_chunk owner;
    int32_t height = -9;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.find_highest_column_block(1, 3, accept_voxel_block, &height);
        return ;
    }));
    FT_ASSERT_EQ(-9, height);
    return (1);
}

// GVB-33
FT_TEST(test_game_voxel_chunk_copy_blocks_owner_fresh)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_blocks(blocks, count);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-34
FT_TEST(test_game_voxel_chunk_copy_blocks_owner_destroyed)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_blocks(blocks, count);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-35
FT_TEST(test_game_voxel_chunk_copy_region_owner_fresh)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = 2U * 3U * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_region(blocks, count, 1U, 2U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-36
FT_TEST(test_game_voxel_chunk_copy_region_owner_destroyed)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = 2U * 3U * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_region(blocks, count, 1U, 2U, 2U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-37
FT_TEST(test_game_voxel_chunk_copy_x_border_owner_fresh)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = GAME_VOXEL_CHUNK_DEPTH * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_x_border(blocks, count, 1U);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-38
FT_TEST(test_game_voxel_chunk_copy_x_border_owner_destroyed)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = GAME_VOXEL_CHUNK_DEPTH * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_x_border(blocks, count, 1U);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-39
FT_TEST(test_game_voxel_chunk_copy_z_border_owner_fresh)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_z_border(blocks, count, 3U);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-40
FT_TEST(test_game_voxel_chunk_copy_z_border_owner_destroyed)
{
    game_voxel_chunk owner;
    constexpr uint32_t count = GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_HEIGHT;
    uint32_t blocks[count] = {71U};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_z_border(blocks, count, 3U);
        return ;
    }));
    FT_ASSERT_EQ(71U, blocks[0]);
    return (1);
}

// GVB-41
FT_TEST(test_game_voxel_chunk_get_player_override_count_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_player_override_count();
        return ;
    }));
    return (1);
}

// GVB-42
FT_TEST(test_game_voxel_chunk_get_player_override_count_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_player_override_count();
        return ;
    }));
    return (1);
}

// GVB-43
FT_TEST(test_game_voxel_chunk_get_player_override_owner_fresh)
{
    game_voxel_chunk owner;
    game_voxel_chunk control;
    const game_block_edit_op edit = {1, 23, 3, 42U, 1U};
    game_voxel_block_override output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, control.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, control.apply_block_edit(1, 23, 3, edit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, control.get_player_override(0U, &output));
    output.current_block_id = 71U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_player_override(0U, &output);
        return ;
    }));
    FT_ASSERT_EQ(71U, output.current_block_id);
    return (1);
}

// GVB-44
FT_TEST(test_game_voxel_chunk_get_player_override_owner_destroyed)
{
    game_voxel_chunk owner;
    game_voxel_chunk control;
    const game_block_edit_op edit = {1, 23, 3, 42U, 1U};
    game_voxel_block_override output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, control.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, control.apply_block_edit(1, 23, 3, edit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, control.get_player_override(0U, &output));
    output.current_block_id = 71U;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_player_override(0U, &output);
        return ;
    }));
    FT_ASSERT_EQ(71U, output.current_block_id);
    return (1);
}

// GVB-45
FT_TEST(test_game_voxel_chunk_get_revision_owner_fresh)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_revision();
        return ;
    }));
    return (1);
}

// GVB-46
FT_TEST(test_game_voxel_chunk_get_revision_owner_destroyed)
{
    game_voxel_chunk owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_revision();
        return ;
    }));
    return (1);
}

// GVB-55
FT_TEST(test_game_voxel_region_write_generated_block_owner_fresh)
{
    game_voxel_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_block(1, 23, 3, 42U);
        return ;
    }));
    return (1);
}

// GVB-56
FT_TEST(test_game_voxel_region_write_generated_block_owner_destroyed)
{
    game_voxel_region owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.write_generated_block(1, 23, 3, 42U);
        return ;
    }));
    return (1);
}
