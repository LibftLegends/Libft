#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/Game/game_world.hpp"

static int32_t check_world_acquisition(ft_size_t call, ft_size_t expected_size)
{
    test_cma_failure_controller controller;
    game_world owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t result = owner.initialize();
    const int32_t error = owner.get_error();
    const ft_size_t denied = controller.denied_size;
    const ft_size_t live = controller.allocation_slots;
    if (result == FT_ERR_SUCCESS)
        (void)owner.destroy();
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(expected_size, denied);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, owner._event_scheduler.use_count());
    FT_ASSERT_EQ(1, owner._world_registry.use_count());
    FT_ASSERT_EQ(1, owner._replay_session.use_count());
    FT_ASSERT_EQ(1, owner._economy_table.use_count());
    FT_ASSERT_EQ(1, owner._crafting.use_count());
    FT_ASSERT_EQ(1, owner._dialogue_table.use_count());
    FT_ASSERT_EQ(1, owner._world_region.use_count());
    FT_ASSERT_EQ(1, owner._quest.use_count());
    FT_ASSERT_EQ(1, owner._vendor_profile.use_count());
    FT_ASSERT_EQ(1, owner._upgrade.use_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// GAME-CORE-W27
FT_TEST(test_game_world_acquisition_event_scheduler_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(1U, sizeof(game_event_scheduler)));
    return (1);
}

// GWO-10
FT_TEST(test_game_world_acquisition_event_scheduler_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(2U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-01
FT_TEST(test_game_world_acquisition_world_registry_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(3U, sizeof(game_world_registry)));
    return (1);
}

// GWO-11
FT_TEST(test_game_world_acquisition_world_registry_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(4U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-02
FT_TEST(test_game_world_acquisition_replay_session_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(5U, sizeof(game_world_replay_session)));
    return (1);
}

// GWO-12
FT_TEST(test_game_world_acquisition_replay_session_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(6U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-03
FT_TEST(test_game_world_acquisition_economy_table_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(7U, sizeof(game_economy_table)));
    return (1);
}

// GWO-13
FT_TEST(test_game_world_acquisition_economy_table_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(8U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-04
FT_TEST(test_game_world_acquisition_crafting_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(9U, sizeof(game_crafting)));
    return (1);
}

// GWO-14
FT_TEST(test_game_world_acquisition_crafting_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(10U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-05
FT_TEST(test_game_world_acquisition_dialogue_table_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(11U, sizeof(game_dialogue_table)));
    return (1);
}

// GWO-15
FT_TEST(test_game_world_acquisition_dialogue_table_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(12U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-06
FT_TEST(test_game_world_acquisition_world_region_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(13U, sizeof(game_world_region)));
    return (1);
}

// GWO-16
FT_TEST(test_game_world_acquisition_world_region_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(14U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-07
FT_TEST(test_game_world_acquisition_quest_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(15U, sizeof(game_quest)));
    return (1);
}

// GWO-17
FT_TEST(test_game_world_acquisition_quest_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(16U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-08
FT_TEST(test_game_world_acquisition_vendor_profile_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(17U, sizeof(game_vendor_profile)));
    return (1);
}

// GWO-18
FT_TEST(test_game_world_acquisition_vendor_profile_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(18U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-09
FT_TEST(test_game_world_acquisition_upgrade_object)
{
    FT_ASSERT_EQ(1, check_world_acquisition(19U, sizeof(game_upgrade)));
    return (1);
}

// GWO-19
FT_TEST(test_game_world_acquisition_upgrade_control)
{
    FT_ASSERT_EQ(1, check_world_acquisition(20U, sizeof(std::atomic<ft_size_t>)));
    return (1);
}

// GWO-20
FT_TEST(test_game_world_acquisition_prices_map)
{
    FT_ASSERT_EQ(1, check_world_acquisition(21U,
        10U * sizeof(Pair<int32_t, game_price_definition>)));
    return (1);
}

// GWO-21
FT_TEST(test_game_world_acquisition_recipes_map)
{
    FT_ASSERT_EQ(1, check_world_acquisition(25U,
        10U * sizeof(Pair<int32_t, ft_vector<game_crafting_ingredient>>)));
    return (1);
}

// GWO-22
FT_TEST(test_game_world_acquisition_lines_map)
{
    FT_ASSERT_EQ(1, check_world_acquisition(29U,
        10U * sizeof(Pair<int32_t, ft_sharedptr<game_dialogue_line>>)));
    return (1);
}

// GWO-23
FT_TEST(test_game_world_acquisition_regions_map)
{
    FT_ASSERT_EQ(1, check_world_acquisition(32U,
        10U * sizeof(Pair<int32_t, game_region_definition>)));
    return (1);
}

// GWO-24
FT_TEST(test_game_world_acquisition_world_regions_map)
{
    FT_ASSERT_EQ(1, check_world_acquisition(33U,
        10U * sizeof(Pair<int32_t, game_world_region>)));
    return (1);
}

// GWO-27
FT_TEST(test_game_world_acquisition_preserves_sibling_diagnostic)
{
    game_world owner;
    ft_sharedptr<game_event> empty;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    owner.schedule_event(empty);
    FT_ASSERT_EQ(FT_ERR_GAME_GENERAL_ERROR, owner.get_error());
    game_world sibling;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, sibling._initialised_state);
    FT_ASSERT_EQ(FT_ERR_GAME_GENERAL_ERROR, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}
