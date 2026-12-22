#include "../../../Modules/Voxel/voxel_api.hpp"
#include <chrono>
#include <cstdio>
#include <cinttypes>

static int32_t measure(const voxel_generation_config &config, const char *fixture)
{
    constexpr uint32_t PASSES = 16384U;
    uint32_t accepted = 0U;
    uint32_t pass = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (pass < PASSES)
    {
        accepted += voxel_generation_config_is_valid(config);
        ++pass;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("%s ns=%.3f accepted=%" PRIu32 "\n", fixture, elapsed / PASSES, accepted);
    if (accepted != PASSES)
        return (1);
    return (0);
}

int main()
{
    voxel_generation_config config;
    if (voxel_default_generation_config(config) != FT_ERR_SUCCESS
        || measure(config, "default") != 0)
        return (1);
    voxel_tree_template_block blocks[VOXEL_MAX_TREE_TEMPLATE_BLOCKS]{};
    uint32_t block_index = 0U;
    while (block_index < VOXEL_MAX_TREE_TEMPLATE_BLOCKS)
    {
        blocks[block_index].block_id = config.biomes[0].surface_block_id;
        ++block_index;
    }
    const voxel_tree_template external = {blocks, VOXEL_MAX_TREE_TEMPLATE_BLOCKS};
    uint32_t slot = 0U;
    if (voxel_generation_config_add_tree_template(config, external, &slot) != FT_ERR_SUCCESS
        || config.set_feature_count(VOXEL_MAX_FEATURE_RULES) != FT_ERR_SUCCESS)
        return (2);
    uint32_t index = 0U;
    while (index < config.feature_count)
    {
        config.features[index].template_data = &config.tree_templates[slot];
        ++index;
    }
    config.biomes[0].tree_template = &config.tree_templates[slot];
    if (measure(config, "shared-owned") != 0)
        return (3);
    const uint32_t valid_id = config.tree_template_blocks[slot][0].block_id;
    config.tree_template_blocks[slot][0].block_id = UINT32_MAX;
    if (voxel_generation_config_is_valid(config) != FT_FALSE)
        return (4);
    config.tree_template_blocks[slot][0].block_id = valid_id;
    index = 0U;
    while (index < config.feature_count)
    {
        config.features[index].template_data = &external;
        ++index;
    }
    config.biomes[0].tree_template = &external;
    if (measure(config, "shared-external") != 0)
        return (5);
    blocks[0].block_id = UINT32_MAX;
    if (voxel_generation_config_is_valid(config) != FT_FALSE)
        return (6);
    blocks[0].block_id = valid_id;
    const uint32_t inactive_slot = slot + 1U;
    config.tree_templates[inactive_slot] = {blocks, VOXEL_MAX_TREE_TEMPLATE_BLOCKS};
    config.features[0].template_data = &config.tree_templates[inactive_slot];
    blocks[0].block_id = UINT32_MAX;
    if (voxel_generation_config_is_valid(config) != FT_FALSE)
        return (7);
    return (0);
}
