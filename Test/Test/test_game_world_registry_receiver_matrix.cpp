#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_world_registry.hpp"

// GSP-001
FT_TEST(test_game_world_registry_receiver_matrix_register_region_fresh)
{
    game_world_registry owner;
    game_region_definition value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_region(value);
        return ;
    }));
    return (1);
}

// GSP-002
FT_TEST(test_game_world_registry_receiver_matrix_register_region_destroyed)
{
    game_world_registry owner;
    game_region_definition value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_region(value);
        return ;
    }));
    return (1);
}

// GSP-003
FT_TEST(test_game_world_registry_receiver_matrix_register_world_fresh)
{
    game_world_registry owner;
    game_world_region value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_world(value);
        return ;
    }));
    return (1);
}

// GSP-004
FT_TEST(test_game_world_registry_receiver_matrix_register_world_destroyed)
{
    game_world_registry owner;
    game_world_region value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.register_world(value);
        return ;
    }));
    return (1);
}

// GSP-005
FT_TEST(test_game_world_registry_receiver_matrix_fetch_region_fresh)
{
    game_world_registry owner;
    game_region_definition value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_region(1, value);
        return ;
    }));
    return (1);
}

// GSP-006
FT_TEST(test_game_world_registry_receiver_matrix_fetch_region_destroyed)
{
    game_world_registry owner;
    game_region_definition value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_region(1, value);
        return ;
    }));
    return (1);
}

// GSP-007
FT_TEST(test_game_world_registry_receiver_matrix_fetch_world_fresh)
{
    game_world_registry owner;
    game_world_region value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_world(1, value);
        return ;
    }));
    return (1);
}

// GSP-008
FT_TEST(test_game_world_registry_receiver_matrix_fetch_world_destroyed)
{
    game_world_registry owner;
    game_world_region value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.fetch_world(1, value);
        return ;
    }));
    return (1);
}

// GSP-009
FT_TEST(test_game_world_registry_receiver_matrix_get_regions_fresh)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_regions();
        return ;
    }));
    return (1);
}

// GSP-010
FT_TEST(test_game_world_registry_receiver_matrix_get_regions_destroyed)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_regions();
        return ;
    }));
    return (1);
}

// GSP-011
FT_TEST(test_game_world_registry_receiver_matrix_get_regions_const_fresh)
{
    game_world_registry owner;

    const game_world_registry &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_regions();
        return ;
    }));
    return (1);
}

// GSP-012
FT_TEST(test_game_world_registry_receiver_matrix_get_regions_const_destroyed)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_world_registry &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_regions();
        return ;
    }));
    return (1);
}

// GSP-013
FT_TEST(test_game_world_registry_receiver_matrix_set_regions_fresh)
{
    game_world_registry owner;
    ft_map<int32_t, game_region_definition> value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_regions(value);
        return ;
    }));
    return (1);
}

// GSP-014
FT_TEST(test_game_world_registry_receiver_matrix_set_regions_destroyed)
{
    game_world_registry owner;
    ft_map<int32_t, game_region_definition> value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_regions(value);
        return ;
    }));
    return (1);
}

// GSP-015
FT_TEST(test_game_world_registry_receiver_matrix_get_world_regions_fresh)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_world_regions();
        return ;
    }));
    return (1);
}

// GSP-016
FT_TEST(test_game_world_registry_receiver_matrix_get_world_regions_destroyed)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_world_regions();
        return ;
    }));
    return (1);
}

// GSP-017
FT_TEST(test_game_world_registry_receiver_matrix_get_world_regions_const_fresh)
{
    game_world_registry owner;

    const game_world_registry &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_world_regions();
        return ;
    }));
    return (1);
}

// GSP-018
FT_TEST(test_game_world_registry_receiver_matrix_get_world_regions_const_destroyed)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_world_registry &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_world_regions();
        return ;
    }));
    return (1);
}

// GSP-019
FT_TEST(test_game_world_registry_receiver_matrix_set_world_regions_fresh)
{
    game_world_registry owner;
    ft_map<int32_t, game_world_region> value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world_regions(value);
        return ;
    }));
    return (1);
}

// GSP-020
FT_TEST(test_game_world_registry_receiver_matrix_set_world_regions_destroyed)
{
    game_world_registry owner;
    ft_map<int32_t, game_world_region> value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world_regions(value);
        return ;
    }));
    return (1);
}

// GSP-021
FT_TEST(test_game_world_region_receiver_matrix_enable_thread_safety_fresh)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-022
FT_TEST(test_game_world_region_receiver_matrix_enable_thread_safety_destroyed)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-023
FT_TEST(test_game_world_region_receiver_matrix_lock_fresh)
{
    game_world_region owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-024
FT_TEST(test_game_world_region_receiver_matrix_lock_destroyed)
{
    game_world_region owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-025
FT_TEST(test_game_world_region_receiver_matrix_unlock_fresh)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-026
FT_TEST(test_game_world_region_receiver_matrix_unlock_destroyed)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-027
FT_TEST(test_game_world_region_receiver_matrix_get_world_id_fresh)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_world_id();
        return ;
    }));
    return (1);
}

// GSP-028
FT_TEST(test_game_world_region_receiver_matrix_get_world_id_destroyed)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_world_id();
        return ;
    }));
    return (1);
}

// GSP-029
FT_TEST(test_game_world_region_receiver_matrix_set_world_id_fresh)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world_id(1);
        return ;
    }));
    return (1);
}

// GSP-030
FT_TEST(test_game_world_region_receiver_matrix_set_world_id_destroyed)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_world_id(1);
        return ;
    }));
    return (1);
}

// GSP-031
FT_TEST(test_game_world_region_receiver_matrix_get_region_ids_fresh)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_region_ids();
        return ;
    }));
    return (1);
}

// GSP-032
FT_TEST(test_game_world_region_receiver_matrix_get_region_ids_destroyed)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_region_ids();
        return ;
    }));
    return (1);
}

// GSP-033
FT_TEST(test_game_world_region_receiver_matrix_get_region_ids_const_fresh)
{
    game_world_region owner;

    const game_world_region &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_region_ids();
        return ;
    }));
    return (1);
}

// GSP-034
FT_TEST(test_game_world_region_receiver_matrix_get_region_ids_const_destroyed)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_world_region &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_region_ids();
        return ;
    }));
    return (1);
}

// GSP-035
FT_TEST(test_game_world_region_receiver_matrix_set_region_ids_fresh)
{
    game_world_region owner;
    ft_vector<int32_t> value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_region_ids(value);
        return ;
    }));
    return (1);
}

// GSP-036
FT_TEST(test_game_world_region_receiver_matrix_set_region_ids_destroyed)
{
    game_world_region owner;
    ft_vector<int32_t> value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_region_ids(value);
        return ;
    }));
    return (1);
}

// GSP-037
FT_TEST(test_game_region_definition_receiver_matrix_enable_thread_safety_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-038
FT_TEST(test_game_region_definition_receiver_matrix_enable_thread_safety_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GSP-039
FT_TEST(test_game_region_definition_receiver_matrix_lock_fresh)
{
    game_region_definition owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-040
FT_TEST(test_game_region_definition_receiver_matrix_lock_destroyed)
{
    game_region_definition owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GSP-041
FT_TEST(test_game_region_definition_receiver_matrix_unlock_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-042
FT_TEST(test_game_region_definition_receiver_matrix_unlock_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GSP-043
FT_TEST(test_game_region_definition_receiver_matrix_get_region_id_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_region_id();
        return ;
    }));
    return (1);
}

// GSP-044
FT_TEST(test_game_region_definition_receiver_matrix_get_region_id_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_region_id();
        return ;
    }));
    return (1);
}

// GSP-045
FT_TEST(test_game_region_definition_receiver_matrix_set_region_id_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_region_id(1);
        return ;
    }));
    return (1);
}

// GSP-046
FT_TEST(test_game_region_definition_receiver_matrix_set_region_id_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_region_id(1);
        return ;
    }));
    return (1);
}

// GSP-047
FT_TEST(test_game_region_definition_receiver_matrix_get_name_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_name();
        return ;
    }));
    return (1);
}

// GSP-048
FT_TEST(test_game_region_definition_receiver_matrix_get_name_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_name();
        return ;
    }));
    return (1);
}

// GSP-049
FT_TEST(test_game_region_definition_receiver_matrix_set_name_fresh)
{
    game_region_definition owner;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_name(value);
        return ;
    }));
    return (1);
}

// GSP-050
FT_TEST(test_game_region_definition_receiver_matrix_set_name_destroyed)
{
    game_region_definition owner;
    ft_string value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_name(value);
        return ;
    }));
    return (1);
}

// GSP-051
FT_TEST(test_game_region_definition_receiver_matrix_get_description_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_description();
        return ;
    }));
    return (1);
}

// GSP-052
FT_TEST(test_game_region_definition_receiver_matrix_get_description_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_description();
        return ;
    }));
    return (1);
}

// GSP-053
FT_TEST(test_game_region_definition_receiver_matrix_set_description_fresh)
{
    game_region_definition owner;
    ft_string value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_description(value);
        return ;
    }));
    return (1);
}

// GSP-054
FT_TEST(test_game_region_definition_receiver_matrix_set_description_destroyed)
{
    game_region_definition owner;
    ft_string value;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_description(value);
        return ;
    }));
    return (1);
}

// GSP-055
FT_TEST(test_game_region_definition_receiver_matrix_get_recommended_level_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_recommended_level();
        return ;
    }));
    return (1);
}

// GSP-056
FT_TEST(test_game_region_definition_receiver_matrix_get_recommended_level_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_recommended_level();
        return ;
    }));
    return (1);
}

// GSP-057
FT_TEST(test_game_region_definition_receiver_matrix_set_recommended_level_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_recommended_level(1);
        return ;
    }));
    return (1);
}

// GSP-058
FT_TEST(test_game_region_definition_receiver_matrix_set_recommended_level_destroyed)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_recommended_level(1);
        return ;
    }));
    return (1);
}

// GSP-107
FT_TEST(test_game_world_registry_receiver_matrix_get_error_fresh)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GSP-108
FT_TEST(test_game_world_registry_receiver_matrix_get_error_str_fresh)
{
    game_world_registry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GSP-109
FT_TEST(test_game_world_region_receiver_matrix_get_error_fresh)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GSP-110
FT_TEST(test_game_world_region_receiver_matrix_get_error_str_fresh)
{
    game_world_region owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GSP-111
FT_TEST(test_game_region_definition_receiver_matrix_get_error_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GSP-112
FT_TEST(test_game_region_definition_receiver_matrix_get_error_str_fresh)
{
    game_region_definition owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}
