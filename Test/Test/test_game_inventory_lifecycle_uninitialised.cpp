#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_inventory.hpp"

FT_TEST(test_game_inventory_get_items_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_items();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_get_capacity_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_capacity();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_resize_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.resize(12U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_get_used_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_used();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_set_used_slots_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_used_slots(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_is_full_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_full();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_get_weight_limit_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_weight_limit();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_set_weight_limit_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_weight_limit(18);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_get_current_weight_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_current_weight();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_set_current_weight_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_current_weight(6);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}
