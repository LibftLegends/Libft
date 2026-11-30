#include "../../Modules/Game/game_voxel_chunk.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../test_internal.hpp"
#include <algorithm>
#include <atomic>
#include <iterator>

struct s_game_chunk_concurrency_state
{
    game_voxel_chunk *chunk;
    std::atomic<int> *ready;
    std::atomic<int> *go;
    std::atomic<int> *failures;
};

struct s_game_chunk_snapshot_state
{
    game_voxel_chunk *chunk;
    std::atomic<int> *ready;
    std::atomic<int> *go;
    std::atomic<int> *failures;
};

static void game_chunk_wait_for_start(
    s_game_chunk_concurrency_state *state)
{
    state->ready->fetch_add(1);
    while (state->go->load() == 0)
        pt_thread_yield();
    return ;
}

static void *game_chunk_reader(void *argument)
{
    s_game_chunk_concurrency_state *state;
    uint32_t block_id;
    int32_t index;

    state = static_cast<s_game_chunk_concurrency_state *>(argument);
    game_chunk_wait_for_start(state);
    index = 0;
    while (index < 2000)
    {
        if (state->chunk->read_block(0, 0, 0, &block_id) != FT_ERR_SUCCESS)
            state->failures->fetch_add(1);
        index += 1;
    }
    return (ft_nullptr);
}

static void *game_chunk_writer(void *argument)
{
    s_game_chunk_concurrency_state *state;
    int32_t index;

    state = static_cast<s_game_chunk_concurrency_state *>(argument);
    game_chunk_wait_for_start(state);
    index = 0;
    while (index < 1000)
    {
        if (state->chunk->write_block(0, 0, 0,
                static_cast<uint32_t>(index & 1) + 1U) != FT_ERR_SUCCESS)
            state->failures->fetch_add(1);
        index += 1;
    }
    return (ft_nullptr);
}

static void *game_chunk_snapshot_reader(void *argument)
{
    s_game_chunk_snapshot_state *state;
    game_voxel_chunk snapshot;
    ft_byte_buffer encoded;
    uint32_t block_id;
    uint64_t revision;
    int32_t index;

    state = static_cast<s_game_chunk_snapshot_state *>(argument);
    state->ready->fetch_add(1);
    while (state->go->load() == 0)
        pt_thread_yield();
    if (snapshot.initialize() != FT_ERR_SUCCESS
        || encoded.initialize() != FT_ERR_SUCCESS)
    {
        state->failures->fetch_add(1);
        return (ft_nullptr);
    }
    index = 0;
    while (index < 250)
    {
        if (state->chunk->serialize(encoded) != FT_ERR_SUCCESS
            || encoded.reset_read_position() != FT_ERR_SUCCESS
            || snapshot.deserialize(encoded) != FT_ERR_SUCCESS
            || snapshot.read_block(0, 0, 0, &block_id) != FT_ERR_SUCCESS)
            state->failures->fetch_add(1);
        else
        {
            revision = snapshot.get_revision();
            uint32_t expected = GAME_VOXEL_AIR_BLOCK;
            if (revision != 0U)
                expected = static_cast<uint32_t>((revision - 1U) & 1U) + 1U;
            if (block_id != expected)
                state->failures->fetch_add(1);
        }
        index += 1;
    }
    (void)encoded.destroy();
    (void)snapshot.destroy();
    return (ft_nullptr);
}

FT_TEST(test_game_voxel_chunk_serializes_concurrent_readers_and_writes)
{
    game_voxel_chunk chunk;
    std::atomic<int> ready(0);
    std::atomic<int> go(0);
    std::atomic<int> failures(0);
    s_game_chunk_concurrency_state state = {&chunk, &ready, &go, &failures};
    pthread_t readers[2];
    pthread_t writer;
    uint64_t revision;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(0, pt_thread_create(&readers[0], ft_nullptr,
        game_chunk_reader, &state));
    FT_ASSERT_EQ(0, pt_thread_create(&readers[1], ft_nullptr,
        game_chunk_reader, &state));
    FT_ASSERT_EQ(0, pt_thread_create(&writer, ft_nullptr,
        game_chunk_writer, &state));
    while (ready.load() != 3)
        pt_thread_yield();
    go.store(1);
    FT_ASSERT_EQ(0, pt_thread_join(readers[0], ft_nullptr));
    FT_ASSERT_EQ(0, pt_thread_join(readers[1], ft_nullptr));
    FT_ASSERT_EQ(0, pt_thread_join(writer, ft_nullptr));
    FT_ASSERT_EQ(0, failures.load());
    revision = chunk.get_revision();
    FT_ASSERT_EQ(static_cast<uint64_t>(1000U), revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    return (1);
}

FT_TEST(test_game_voxel_chunk_move_uses_ordered_write_locks)
{
    game_voxel_chunk source;
    game_voxel_chunk destination;
    uint32_t block_id;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_block(1, 2, 3, 77U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.write_block(1, 2, 3, 88U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.read_block(1, 2, 3,
        &block_id));
    FT_ASSERT_EQ(77U, block_id);
    FT_ASSERT_EQ(static_cast<uint64_t>(1U), destination.get_revision());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_game_voxel_chunk_bulk_copy_uses_one_read_snapshot)
{
    game_voxel_chunk chunk;
    uint32_t blocks[GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH
        * GAME_VOXEL_CHUNK_HEIGHT];
    uint32_t x_border[GAME_VOXEL_CHUNK_HEIGHT * GAME_VOXEL_CHUNK_DEPTH];
    uint32_t z_border[GAME_VOXEL_CHUNK_HEIGHT * GAME_VOXEL_CHUNK_WIDTH];
    uint32_t region[2U * 3U * GAME_VOXEL_CHUNK_HEIGHT];
    uint32_t first_index;
    uint32_t second_index;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(2, 17, 3, 41U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(3, 17, 3, 42U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(15, 255, 15, 99U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, chunk.copy_blocks(blocks, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_blocks(blocks,
        GAME_VOXEL_CHUNK_WIDTH * GAME_VOXEL_CHUNK_DEPTH
            * GAME_VOXEL_CHUNK_HEIGHT));
    first_index = (3U * GAME_VOXEL_CHUNK_HEIGHT + 17U)
        * GAME_VOXEL_CHUNK_WIDTH + 2U;
    second_index = (15U * GAME_VOXEL_CHUNK_HEIGHT + 255U)
        * GAME_VOXEL_CHUNK_WIDTH + 15U;
    FT_ASSERT_EQ(41U, blocks[first_index]);
    FT_ASSERT_EQ(42U, blocks[first_index + 1U]);
    FT_ASSERT_EQ(99U, blocks[second_index]);
    FT_ASSERT_EQ(GAME_VOXEL_AIR_BLOCK, blocks[0U]);
    FT_ASSERT_EQ(GAME_VOXEL_AIR_BLOCK, blocks[first_index - 1U]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_region(region,
        2U * 3U * GAME_VOXEL_CHUNK_HEIGHT, 1U, 2U, 2U, 3U));
    FT_ASSERT_EQ(41U, region[(1U * GAME_VOXEL_CHUNK_HEIGHT + 17U) * 2U
        + 1U]);
    FT_ASSERT_EQ(GAME_VOXEL_AIR_BLOCK, region[0U]);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, chunk.copy_region(region,
        2U * 3U * GAME_VOXEL_CHUNK_HEIGHT, 15U, 2U, 2U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_x_border(x_border,
        GAME_VOXEL_CHUNK_HEIGHT * GAME_VOXEL_CHUNK_DEPTH, 2U));
    FT_ASSERT_EQ(41U, x_border[17U * GAME_VOXEL_CHUNK_DEPTH + 3U]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_z_border(z_border,
        GAME_VOXEL_CHUNK_HEIGHT * GAME_VOXEL_CHUNK_WIDTH, 3U));
    FT_ASSERT_EQ(41U, z_border[17U * GAME_VOXEL_CHUNK_WIDTH + 2U]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    return (1);
}

FT_TEST(test_game_voxel_chunk_uniform_snapshots_use_the_section_block_id)
{
    constexpr uint32_t BLOCK_ID = 0x1234ABCDU;
    constexpr uint32_t PLANE_SIZE = GAME_VOXEL_CHUNK_HEIGHT * GAME_VOXEL_CHUNK_WIDTH;
    uint32_t blocks[PLANE_SIZE * GAME_VOXEL_CHUNK_DEPTH];
    uint32_t border[PLANE_SIZE];
    game_voxel_generated_column_block column[GAME_VOXEL_CHUNK_HEIGHT];
    game_voxel_chunk chunk;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    int32_t local_y = 0;
    while (local_y < GAME_VOXEL_CHUNK_HEIGHT)
    {
        column[local_y] = {local_y, BLOCK_ID};
        ++local_y;
    }
    int32_t local_z = 0;
    while (local_z < GAME_VOXEL_CHUNK_DEPTH)
    {
        int32_t local_x = 0;
        while (local_x < GAME_VOXEL_CHUNK_WIDTH)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_generated_column(local_x, local_z,
                column, GAME_VOXEL_CHUNK_HEIGHT));
            ++local_x;
        }
        ++local_z;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_blocks(blocks, PLANE_SIZE * GAME_VOXEL_CHUNK_DEPTH));
    FT_ASSERT_EQ(PLANE_SIZE * GAME_VOXEL_CHUNK_DEPTH,
        std::count(std::begin(blocks), std::end(blocks), BLOCK_ID));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_x_border(border, PLANE_SIZE, 2U));
    FT_ASSERT_EQ(PLANE_SIZE, std::count(std::begin(border), std::end(border), BLOCK_ID));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_z_border(border, PLANE_SIZE, 5U));
    FT_ASSERT_EQ(PLANE_SIZE, std::count(std::begin(border), std::end(border), BLOCK_ID));
    const auto matches_block = [](uint32_t block_id) noexcept -> ft_bool
    {
        return (block_id == BLOCK_ID);
    };
    int32_t height = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.find_highest_column_block(2, 5, matches_block, &height));
    FT_ASSERT_EQ(GAME_VOXEL_CHUNK_HEIGHT - 1, height);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(2, GAME_VOXEL_CHUNK_HEIGHT - 1,
        5, GAME_VOXEL_AIR_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.find_highest_column_block(2, 5, matches_block, &height));
    FT_ASSERT_EQ(GAME_VOXEL_CHUNK_HEIGHT - 2, height);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_block(2, GAME_VOXEL_CHUNK_HEIGHT - 1, 5, BLOCK_ID));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.clear_generated_blocks());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.copy_blocks(blocks, PLANE_SIZE * GAME_VOXEL_CHUNK_DEPTH));
    FT_ASSERT_EQ(PLANE_SIZE * GAME_VOXEL_CHUNK_DEPTH,
        std::count(std::begin(blocks), std::end(blocks), GAME_VOXEL_AIR_BLOCK));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.find_highest_column_block(2, 5, matches_block, &height));
    FT_ASSERT_EQ(-1, height);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_generated_block(2, 17, 5, BLOCK_ID));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.write_generated_block(5, 255, 2, BLOCK_ID));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.find_highest_column_block(2, 5, matches_block, &height));
    FT_ASSERT_EQ(17, height);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, chunk.find_highest_column_block(2, -1, matches_block, &height));
    FT_ASSERT_EQ(17, height);
    return (1);
}

FT_TEST(test_game_voxel_chunk_snapshots_are_detached_and_consistent)
{
    game_voxel_chunk chunk;
    std::atomic<int> ready(0);
    std::atomic<int> go(0);
    std::atomic<int> failures(0);
    s_game_chunk_concurrency_state writer_state = {&chunk, &ready, &go,
        &failures};
    s_game_chunk_snapshot_state reader_state = {&chunk, &ready, &go,
        &failures};
    pthread_t writer;
    pthread_t readers[2];

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(0, pt_thread_create(&writer, ft_nullptr,
        game_chunk_writer, &writer_state));
    FT_ASSERT_EQ(0, pt_thread_create(&readers[0], ft_nullptr,
        game_chunk_snapshot_reader, &reader_state));
    FT_ASSERT_EQ(0, pt_thread_create(&readers[1], ft_nullptr,
        game_chunk_snapshot_reader, &reader_state));
    while (ready.load() != 3)
        pt_thread_yield();
    go.store(1);
    FT_ASSERT_EQ(0, pt_thread_join(writer, ft_nullptr));
    FT_ASSERT_EQ(0, pt_thread_join(readers[0], ft_nullptr));
    FT_ASSERT_EQ(0, pt_thread_join(readers[1], ft_nullptr));
    FT_ASSERT_EQ(0, failures.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.destroy());
    return (1);
}
