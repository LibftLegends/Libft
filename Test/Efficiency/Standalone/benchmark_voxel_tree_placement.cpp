#include "../../../Modules/Voxel/voxel_api.hpp"
#include "../../../Modules/Game/game_voxel_chunk.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

static double measure_probe(game_voxel_chunk &chunk, int32_t origin_x, int32_t origin_y,
    int32_t origin_z, const voxel_tree_template &tree, ft_bool expected)
{
    constexpr uint32_t PROBES = 16384U;
    uint32_t matching = 0U;
    uint32_t index = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (index < PROBES)
    {
        if (voxel_can_place_tree_template(chunk, origin_x, origin_y, origin_z, tree) == expected)
            ++matching;
        ++index;
    }
    const auto end = std::chrono::steady_clock::now();
    if (matching != PROBES)
        return (-1.0);
    return (std::chrono::duration<double, std::nano>(end - start).count() / PROBES);
}

static int32_t measure_placement(const char *fixture, const voxel_tree_template &tree,
    ft_bool generated)
{
    constexpr uint32_t PLACEMENTS = 1024U;
    constexpr uint32_t EDGE_CHECKS = 131072U;
    constexpr int32_t ORIGIN_X = 8;
    constexpr int32_t ORIGIN_Y = 32;
    constexpr int32_t ORIGIN_Z = 8;
    game_voxel_chunk chunk;
    if (chunk.initialize() != FT_ERR_SUCCESS)
        return (1);
    game_voxel_generated_block generated_blocks[VOXEL_MAX_TREE_TEMPLATE_BLOCKS];
    if (tree.block_count == 0U || tree.block_count > VOXEL_MAX_TREE_TEMPLATE_BLOCKS)
        return (1);
    for (uint32_t block_index = 0U; block_index < tree.block_count; ++block_index)
    {
        const voxel_tree_template_block &block = tree.blocks[block_index];
        generated_blocks[block_index] = {ORIGIN_X + block.offset_x, ORIGIN_Y + block.offset_y,
            ORIGIN_Z + block.offset_z, block.block_id};
    }
    uint32_t index = 0U;
    uint32_t edge_rejections = 0U;
    const auto edge_start = std::chrono::steady_clock::now();
    while (index < EDGE_CHECKS)
    {
        if (voxel_can_place_tree_template(chunk, GAME_VOXEL_CHUNK_WIDTH - 1,
                ORIGIN_Y, ORIGIN_Z, tree) == FT_FALSE)
            ++edge_rejections;
        ++index;
    }
    const auto edge_end = std::chrono::steady_clock::now();
    if (edge_rejections != EDGE_CHECKS)
        return (1);
    const double probe_time = measure_probe(chunk, ORIGIN_X, ORIGIN_Y, ORIGIN_Z, tree, FT_TRUE);
    game_voxel_chunk occupied_chunk;
    const game_voxel_generated_block &first_block = generated_blocks[0];
    if (occupied_chunk.initialize() != FT_ERR_SUCCESS
        || occupied_chunk.write_generated_block(first_block.local_x, first_block.local_y,
            first_block.local_z, VOXEL_GENERATOR_STONE_BLOCK) != FT_ERR_SUCCESS)
        return (1);
    const double occupied_time = measure_probe(occupied_chunk, ORIGIN_X, ORIGIN_Y, ORIGIN_Z, tree, FT_FALSE);
    if (probe_time < 0.0 || occupied_time < 0.0)
        return (1);
    uint64_t checksum = 0U;
    double placement_time = 0.0;
    index = 0U;
    while (index < PLACEMENTS)
    {
        const auto start = std::chrono::steady_clock::now();
        int32_t result;
        if (generated)
            result = chunk.write_generated_blocks_if(generated_blocks, tree.block_count,
                voxel_block_is_replaceable);
        else
            result = voxel_place_tree_template(chunk, ORIGIN_X, ORIGIN_Y, ORIGIN_Z, tree);
        const auto end = std::chrono::steady_clock::now();
        if (result != FT_ERR_SUCCESS)
            return (1);
        placement_time += std::chrono::duration<double, std::nano>(end - start).count();
        uint32_t block_index = 0U;
        while (block_index < tree.block_count)
        {
            const voxel_tree_template_block &block = tree.blocks[block_index++];
            uint32_t block_id = 0U;
            if (chunk.read_block(ORIGIN_X + block.offset_x, ORIGIN_Y + block.offset_y,
                    ORIGIN_Z + block.offset_z, &block_id) != FT_ERR_SUCCESS)
                return (1);
            checksum = checksum * 31U + block_id;
        }
        const uint32_t expected_edits = generated ? 0U : tree.block_count;
        if (chunk.get_revision() != expected_edits || chunk.get_player_override_count() != expected_edits)
            return (1);
        if (chunk.destroy() != FT_ERR_SUCCESS || chunk.initialize() != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const double edge_time = std::chrono::duration<double, std::nano>(edge_end - edge_start).count();
    std::printf("%s placement=%.3f edge=%.3f probe=%.3f occupied=%.3f checksum=%" PRIu64 "\n", fixture,
        placement_time / PLACEMENTS, edge_time / EDGE_CHECKS, probe_time, occupied_time, checksum);
    return (0);
}

int main(int argument_count, char **arguments)
{
    const ft_bool generated = argument_count == 2 && ft_strcmp(arguments[1], "--generated") == 0;
    if (argument_count != 1 && !generated)
        return (1);
    if (measure_placement("small-oak", voxel_small_oak_tree_template(), generated) != 0)
        return (1);
    return (measure_placement("large-pine", voxel_large_pine_tree_template(0U), generated));
}
