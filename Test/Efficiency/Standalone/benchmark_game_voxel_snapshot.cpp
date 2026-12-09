#include "../../../Modules/Game/game_voxel_chunk.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <vector>

static int32_t measure_snapshots(ft_bool dense)
{
    constexpr uint32_t iterations = 256U;
    game_voxel_chunk chunk;
    if (chunk.initialize() != FT_ERR_SUCCESS)
        return (1);
    if (dense == FT_TRUE)
    {
        int32_t y = 0;
        while (y < GAME_VOXEL_CHUNK_HEIGHT)
        {
            if (chunk.write_generated_block(0, y, 0, 1U) != FT_ERR_SUCCESS)
                return (1);
            ++y;
        }
    }
    constexpr uint32_t plane = GAME_VOXEL_CHUNK_HEIGHT * GAME_VOXEL_CHUNK_WIDTH;
    std::vector<uint32_t> blocks(plane * GAME_VOXEL_CHUNK_DEPTH);
    std::vector<uint32_t> x_border(plane);
    std::vector<uint32_t> z_border(plane);
    uint64_t checksum = 0U;
    uint32_t index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < iterations)
    {
        if (chunk.copy_blocks(blocks.data(), plane * GAME_VOXEL_CHUNK_DEPTH) != FT_ERR_SUCCESS
            || chunk.copy_x_border(x_border.data(), plane, 0U) != FT_ERR_SUCCESS
            || chunk.copy_z_border(z_border.data(), plane, 0U) != FT_ERR_SUCCESS)
            return (1);
        checksum += blocks[index * GAME_VOXEL_CHUNK_WIDTH]
            + x_border[index * GAME_VOXEL_CHUNK_DEPTH] + z_border[index * GAME_VOXEL_CHUNK_WIDTH];
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("materialized=%u %.2f us/snapshot set checksum=%" PRIu64 "\n",
        static_cast<uint32_t>(dense), elapsed / iterations, checksum);
    return (0);
}

static int32_t populate_terrain(game_voxel_chunk &chunk, ft_bool upper_layer_only)
{
    int32_t local_z = 0;
    while (local_z < GAME_VOXEL_CHUNK_DEPTH)
    {
        int32_t local_x = 0;
        while (local_x < GAME_VOXEL_CHUNK_WIDTH)
        {
            const int32_t surface = 52 + ((local_x * 3 + local_z * 5) % 17);
            game_voxel_generated_column_block column[76];
            uint32_t blocks_written = 0U;
            int32_t local_y = 0;
            if (upper_layer_only)
                local_y = 224 + (surface % 2);
            const int32_t last_y = local_y + surface;
            while (local_y < GAME_VOXEL_CHUNK_HEIGHT && local_y < last_y)
            {
                uint32_t block_id = 2U;
                if (local_y + 1 == last_y)
                    block_id = 4U;
                else if (local_y + 4 >= last_y)
                    block_id = 3U;
                // Leave a few shallow gaps near the surface.
                if (local_y + 15 < last_y || (local_x + local_y + local_z) % 7 != 0)
                    column[blocks_written++] = {local_y, block_id};
                ++local_y;
            }
            if (chunk.write_generated_column(local_x, local_z, column, blocks_written) != FT_ERR_SUCCESS)
                return (1);
            ++local_x;
        }
        ++local_z;
    }
    return (0);
}

static int32_t measure_chunk_copies(const game_voxel_chunk &chunk, const char *fixture)
{
    constexpr uint32_t PASSES = 1024U;
    constexpr uint32_t PLANE_SIZE = GAME_VOXEL_CHUNK_HEIGHT * GAME_VOXEL_CHUNK_WIDTH;
    constexpr uint32_t REGION_WIDTH = 11U;
    constexpr uint32_t REGION_DEPTH = 9U;
    constexpr uint32_t FULL_SIZE = PLANE_SIZE * GAME_VOXEL_CHUNK_DEPTH;
    constexpr uint32_t REGION_SIZE = REGION_WIDTH * REGION_DEPTH * GAME_VOXEL_CHUNK_HEIGHT;
    std::vector<uint32_t> full(FULL_SIZE);
    std::vector<uint32_t> x_border(PLANE_SIZE);
    std::vector<uint32_t> z_border(PLANE_SIZE);
    std::vector<uint32_t> clipped(REGION_SIZE);
    const auto measure = [](auto copy) -> double
    {
        uint32_t pass = 0U;
        const auto start = std::chrono::steady_clock::now();
        while (pass < PASSES)
        {
            if (copy() != FT_ERR_SUCCESS)
                return (-1.0);
            ++pass;
        }
        return (std::chrono::duration<double, std::micro>(
            std::chrono::steady_clock::now() - start).count() / PASSES);
    };
    const double full_us = measure([&] { return (chunk.copy_blocks(full.data(), FULL_SIZE)); });
    const double x_us = measure([&] { return (chunk.copy_x_border(x_border.data(), PLANE_SIZE, 5U)); });
    const double z_us = measure([&] { return (chunk.copy_z_border(z_border.data(), PLANE_SIZE, 8U)); });
    const double region_us = measure([&] {
        return (chunk.copy_region(clipped.data(), REGION_SIZE, 2U, 3U, REGION_WIDTH, REGION_DEPTH));
    });
    if (full_us < 0.0 || x_us < 0.0 || z_us < 0.0 || region_us < 0.0)
        return (1);
    uint64_t checksum = 0U;
    const std::vector<uint32_t> *const snapshots[] = {&full, &x_border, &z_border, &clipped};
    uint32_t snapshot = 0U;
    while (snapshot < 4U)
    {
        const auto &blocks = *snapshots[snapshot++];
        ft_size_t index = 0U;
        while (index < blocks.size())
            checksum = checksum * 31U + blocks[index++];
    }
    std::printf("%s full=%.3f x=%.3f z=%.3f clipped=%.3f checksum=%" PRIu64 "\n",
        fixture, full_us, x_us, z_us, region_us, checksum);
    return (0);
}

static int32_t edit_terrain(game_voxel_chunk &chunk, int32_t first_y)
{
    int32_t local_z = 0;
    while (local_z < GAME_VOXEL_CHUNK_DEPTH)
    {
        int32_t local_x = 0;
        while (local_x < GAME_VOXEL_CHUNK_WIDTH)
        {
            const int32_t depth = (local_x + local_z) % 4;
            if (chunk.write_block(local_x, first_y + depth, local_z, 0U) != FT_ERR_SUCCESS
                || chunk.write_block(local_x, first_y + 16 + depth, local_z, 7U) != FT_ERR_SUCCESS)
                return (1);
            ++local_x;
        }
        ++local_z;
    }
    return (0);
}

static int32_t measure_terrain_snapshots(ft_bool upper_layer_only, ft_bool edited,
    const char *fixture)
{
    game_voxel_chunk chunk;
    if (chunk.initialize() != FT_ERR_SUCCESS || populate_terrain(chunk, upper_layer_only) != 0)
        return (1);
    if (edited)
    {
        int32_t edit_start_y = 58;
        if (upper_layer_only)
            edit_start_y = 232;
        if (edit_terrain(chunk, edit_start_y) != 0)
            return (1);
    }
    return (measure_chunk_copies(chunk, fixture));
}

static int32_t measure_sparse_snapshots(int32_t local_y, const char *fixture)
{
    game_voxel_chunk chunk;
    if (chunk.initialize() != FT_ERR_SUCCESS
        || chunk.write_generated_block(5, local_y, 8, 2U) != FT_ERR_SUCCESS
        || chunk.write_generated_block(6, local_y, 8, 3U) != FT_ERR_SUCCESS)
        return (1);
    return (measure_chunk_copies(chunk, fixture));
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--terrain") == 0)
    {
        if (measure_terrain_snapshots(FT_FALSE, FT_FALSE, "upper=0") != 0)
            return (1);
        return (measure_terrain_snapshots(FT_TRUE, FT_FALSE, "upper=1"));
    }
    if (argument_count == 2 && ft_strcmp(arguments[1], "--edited") == 0)
    {
        if (measure_terrain_snapshots(FT_FALSE, FT_TRUE, "edited=lower") != 0)
            return (1);
        return (measure_terrain_snapshots(FT_TRUE, FT_TRUE, "edited=upper"));
    }
    if (argument_count == 2 && ft_strcmp(arguments[1], "--sparse") == 0)
    {
        if (measure_sparse_snapshots(3, "section=first") != 0
            || measure_sparse_snapshots(131, "section=middle") != 0)
            return (1);
        return (measure_sparse_snapshots(243, "section=last"));
    }
    if (argument_count != 1)
        return (1);
    if (measure_snapshots(FT_FALSE) != 0)
        return (1);
    return (measure_snapshots(FT_TRUE));
}
