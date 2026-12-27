#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_world_registry.hpp"
#include "../../Modules/Game/game_world_replay.hpp"

// GSP-119
FT_TEST(test_game_spatial_operand_replay_error_after_destroy)
{
    game_world_replay_session replay;

    FT_ASSERT_EQ(1, test_guard_destroy(replay));
    const int32_t status = replay.get_error();
    FT_ASSERT_STR_EQ(ft_strerror(status), replay.get_error_str());
    FT_ASSERT_EQ(status, replay.get_error());
    return (1);
}

// GSP-120
FT_TEST(test_game_spatial_operand_register_region_fresh)
{
    game_world_registry owner;
    game_region_definition argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_region(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_regions().size());
    return (1);
}

// GSP-121
FT_TEST(test_game_spatial_operand_register_region_destroyed)
{
    game_world_registry owner;
    game_region_definition argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_region(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_regions().size());
    return (1);
}

// GSP-122
FT_TEST(test_game_spatial_operand_register_world_fresh)
{
    game_world_registry owner;
    game_world_region argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_world(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_world_regions().size());
    return (1);
}

// GSP-123
FT_TEST(test_game_spatial_operand_register_world_destroyed)
{
    game_world_registry owner;
    game_world_region argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_world(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_world_regions().size());
    return (1);
}

// GSP-124
FT_TEST(test_game_spatial_operand_set_regions_fresh)
{
    game_world_registry owner;
    ft_map<int32_t, game_region_definition> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_regions(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_regions().size());
    return (1);
}

// GSP-125
FT_TEST(test_game_spatial_operand_set_regions_destroyed)
{
    game_world_registry owner;
    ft_map<int32_t, game_region_definition> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_regions(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_regions().size());
    return (1);
}

// GSP-126
FT_TEST(test_game_spatial_operand_set_world_regions_fresh)
{
    game_world_registry owner;
    ft_map<int32_t, game_world_region> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world_regions(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_world_regions().size());
    return (1);
}

// GSP-127
FT_TEST(test_game_spatial_operand_set_world_regions_destroyed)
{
    game_world_registry owner;
    ft_map<int32_t, game_world_region> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world_regions(argument);
        return ;
    }));
    FT_ASSERT_EQ(0U, owner.get_world_regions().size());
    return (1);
}

// GSP-128
FT_TEST(test_game_spatial_operand_initialize_ids_fresh)
{
    game_world_region owner;
    ft_vector<int32_t> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_world_id(11);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_region_ids().push_back(12));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(99, argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_world_id());
    FT_ASSERT_EQ(1U, owner.get_region_ids().size());
    FT_ASSERT_EQ(12, owner.get_region_ids()[0]);
    return (1);
}

// GSP-129
FT_TEST(test_game_spatial_operand_initialize_ids_destroyed)
{
    game_world_region owner;
    ft_vector<int32_t> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_world_id(11);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_region_ids().push_back(12));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(99, argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_world_id());
    FT_ASSERT_EQ(1U, owner.get_region_ids().size());
    FT_ASSERT_EQ(12, owner.get_region_ids()[0]);
    return (1);
}

// GSP-130
FT_TEST(test_game_spatial_operand_set_region_ids_fresh)
{
    game_world_region owner;
    ft_vector<int32_t> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_world_id(11);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_region_ids().push_back(12));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_region_ids(argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_world_id());
    FT_ASSERT_EQ(1U, owner.get_region_ids().size());
    FT_ASSERT_EQ(12, owner.get_region_ids()[0]);
    return (1);
}

// GSP-131
FT_TEST(test_game_spatial_operand_set_region_ids_destroyed)
{
    game_world_region owner;
    ft_vector<int32_t> argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_world_id(11);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_region_ids().push_back(12));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_region_ids(argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_world_id());
    FT_ASSERT_EQ(1U, owner.get_region_ids().size());
    FT_ASSERT_EQ(12, owner.get_region_ids()[0]);
    return (1);
}

// GSP-132
FT_TEST(test_game_spatial_operand_initialize_name_fresh)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(99, argument, valid, 5);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-133
FT_TEST(test_game_spatial_operand_initialize_name_destroyed)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(99, argument, valid, 5);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-134
FT_TEST(test_game_spatial_operand_initialize_description_fresh)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(99, valid, argument, 5);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-135
FT_TEST(test_game_spatial_operand_initialize_description_destroyed)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(99, valid, argument, 5);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-136
FT_TEST(test_game_spatial_operand_set_name_fresh)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_name(argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-137
FT_TEST(test_game_spatial_operand_set_name_destroyed)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_name(argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-138
FT_TEST(test_game_spatial_operand_set_description_fresh)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_description(argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-139
FT_TEST(test_game_spatial_operand_set_description_destroyed)
{
    game_region_definition owner;
    ft_string argument;
    ft_string valid;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, valid.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, valid, valid, 3));
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_description(argument);
        return ;
    }));
    FT_ASSERT_EQ(11, owner.get_region_id());
    FT_ASSERT_STR_EQ("prior", owner.get_name().c_str());
    FT_ASSERT_STR_EQ("prior", owner.get_description().c_str());
    return (1);
}

// GSP-154
FT_TEST(test_game_spatial_operand_fetch_region_into_destroyed)
{
    game_world_registry registry;
    game_region_definition source;
    game_region_definition output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_region_id(17);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.register_region(source));
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.fetch_region(17, output));
    FT_ASSERT_EQ(17, output.get_region_id());
    output.set_region_id(23);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.fetch_region(17, source));
    FT_ASSERT_EQ(17, source.get_region_id());
    return (1);
}

// GSP-155
FT_TEST(test_game_spatial_operand_fetch_world_into_destroyed)
{
    game_world_registry registry;
    game_world_region source;
    game_world_region output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_world_id(17);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.register_world(source));
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.fetch_world(17, output));
    FT_ASSERT_EQ(17, output.get_world_id());
    output.set_world_id(23);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.fetch_world(17, source));
    FT_ASSERT_EQ(17, source.get_world_id());
    return (1);
}
