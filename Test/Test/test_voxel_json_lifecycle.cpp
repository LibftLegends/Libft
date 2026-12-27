#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_generation.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

// VXP-L41
FT_TEST(test_voxel_json_biome_definition_fresh_save)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_41.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L42
FT_TEST(test_voxel_json_biome_definition_destroyed_serialize)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L43
FT_TEST(test_voxel_json_biome_definition_destroyed_save)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_43.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L44
FT_TEST(test_voxel_json_biome_definition_restore_output)
{
    voxel_biome_definition owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize_json(output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT(ft_strstr(output.c_str(), "voxel_biome_definition") != ft_nullptr);
    FT_ASSERT(ft_strstr(output.c_str(), "\"surface_height\"") != ft_nullptr);
    return (1);
}

// VXP-L45
FT_TEST(test_voxel_json_feature_rule_fresh_serialize)
{
    voxel_feature_rule owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L46
FT_TEST(test_voxel_json_feature_rule_fresh_save)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_46.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L47
FT_TEST(test_voxel_json_feature_rule_destroyed_serialize)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L48
FT_TEST(test_voxel_json_feature_rule_destroyed_save)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_48.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L49
FT_TEST(test_voxel_json_feature_rule_restore_output)
{
    voxel_feature_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize_json(output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT(ft_strstr(output.c_str(), "voxel_feature_rule") != ft_nullptr);
    FT_ASSERT(ft_strstr(output.c_str(), "\"biome_index\"") != ft_nullptr);
    return (1);
}

// VXP-L50
FT_TEST(test_voxel_json_ore_rule_fresh_serialize)
{
    voxel_ore_rule owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L51
FT_TEST(test_voxel_json_ore_rule_fresh_save)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_51.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L52
FT_TEST(test_voxel_json_ore_rule_destroyed_serialize)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L53
FT_TEST(test_voxel_json_ore_rule_destroyed_save)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_53.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L54
FT_TEST(test_voxel_json_ore_rule_restore_output)
{
    voxel_ore_rule owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize_json(output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT(ft_strstr(output.c_str(), "voxel_ore_rule") != ft_nullptr);
    FT_ASSERT(ft_strstr(output.c_str(), "\"block_id\"") != ft_nullptr);
    return (1);
}

// VXP-L55
FT_TEST(test_voxel_json_underground_structure_config_fresh_serialize)
{
    voxel_underground_structure_config owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L56
FT_TEST(test_voxel_json_underground_structure_config_fresh_save)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_56.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L57
FT_TEST(test_voxel_json_underground_structure_config_destroyed_serialize)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L58
FT_TEST(test_voxel_json_underground_structure_config_destroyed_save)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_58.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L59
FT_TEST(test_voxel_json_underground_structure_config_restore_output)
{
    voxel_underground_structure_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize_json(output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT(ft_strstr(output.c_str(), "voxel_underground_structures") != ft_nullptr);
    FT_ASSERT(ft_strstr(output.c_str(), "\"enable_ravines\"") != ft_nullptr);
    return (1);
}

// VXP-L60
FT_TEST(test_voxel_json_fluid_config_fresh_serialize)
{
    voxel_fluid_config owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L61
FT_TEST(test_voxel_json_fluid_config_fresh_save)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_61.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L62
FT_TEST(test_voxel_json_fluid_config_destroyed_serialize)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L63
FT_TEST(test_voxel_json_fluid_config_destroyed_save)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_63.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L64
FT_TEST(test_voxel_json_fluid_config_restore_output)
{
    voxel_fluid_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize_json(output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT(ft_strstr(output.c_str(), "voxel_fluids") != ft_nullptr);
    FT_ASSERT(ft_strstr(output.c_str(), "\"enable_rivers\"") != ft_nullptr);
    return (1);
}

// VXP-L65
FT_TEST(test_voxel_json_layer_config_fresh_serialize)
{
    voxel_layer_config owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L66
FT_TEST(test_voxel_json_layer_config_fresh_save)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_66.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L67
FT_TEST(test_voxel_json_layer_config_destroyed_serialize)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L68
FT_TEST(test_voxel_json_layer_config_destroyed_save)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_68.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L69
FT_TEST(test_voxel_json_layer_config_restore_output)
{
    voxel_layer_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize_json(output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT(ft_strstr(output.c_str(), "voxel_layers") != ft_nullptr);
    FT_ASSERT(ft_strstr(output.c_str(), "\"enable_beaches\"") != ft_nullptr);
    return (1);
}

// VXP-L70
FT_TEST(test_voxel_json_generation_config_fresh_serialize)
{
    voxel_generation_config owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L71
FT_TEST(test_voxel_json_generation_config_fresh_save)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_71.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L72
FT_TEST(test_voxel_json_generation_config_destroyed_serialize)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.serialize_json(output);
        return ;
    }));
    FT_ASSERT_EQ(0, ft_strcmp("sentinel", output.c_str()));
    return (1);
}

// VXP-L73
FT_TEST(test_voxel_json_generation_config_destroyed_save)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.save_json_file("voxel_guard_73.json", VOXEL_JSON_FILE_CREATE_ONLY);
        return ;
    }));
    return (1);
}

// VXP-L74
FT_TEST(test_voxel_json_generation_config_restore_output)
{
    voxel_generation_config owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize_json(output));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT(ft_strstr(output.c_str(), "voxel_generation_config") != ft_nullptr);
    FT_ASSERT(ft_strstr(output.c_str(), "\"sea_level\"") != ft_nullptr);
    return (1);
}

#endif
