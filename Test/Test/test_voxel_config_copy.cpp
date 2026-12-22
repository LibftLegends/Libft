#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_voxel_config_copy_rebases_only_owned_template_references)
{
    voxel_generation_config source;
    voxel_generation_config destination;
    const voxel_tree_template &external = voxel_small_cactus_tree_template();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_default_generation_config(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_feature_count(3U));
    uint32_t final_slot = 0U;
    while (source.tree_template_count < VOXEL_MAX_TREE_TEMPLATES)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_generation_config_add_tree_template(
            source, external, &final_slot));
    FT_ASSERT_EQ(VOXEL_MAX_TREE_TEMPLATES - 1U, final_slot);
    source.biomes[0].tree_template = &source.tree_templates[final_slot];
    source.biomes[1].tree_template = &external;
    source.biomes[2].tree_template = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.features[0].set_template(&source.tree_templates[final_slot]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.features[1].set_template(&external));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.features[2].set_template(ft_nullptr));
    const uint32_t signature = voxel_generation_config_signature(source);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(&destination.tree_templates[final_slot], destination.biomes[0].tree_template);
    FT_ASSERT_EQ(&destination.tree_templates[final_slot], destination.features[0].template_data);
    FT_ASSERT_EQ(&destination.tree_template_blocks[final_slot][0],
        destination.tree_templates[final_slot].blocks);
    FT_ASSERT_EQ(&external, destination.biomes[1].tree_template);
    FT_ASSERT_EQ(&external, destination.features[1].template_data);
    FT_ASSERT_EQ(ft_nullptr, destination.biomes[2].tree_template);
    FT_ASSERT_EQ(ft_nullptr, destination.features[2].template_data);
    FT_ASSERT_EQ(signature, voxel_generation_config_signature(destination));
    return (1);
}
