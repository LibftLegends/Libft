#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_inventory.hpp"

FT_TEST(test_game_inventory_get_items_const_uninitialised_aborts)
{
    game_inventory owner;
    const game_inventory &view = owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_items();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_add_item_uninitialised_aborts)
{
    game_inventory owner;
    ft_sharedptr<game_item> item;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    item->set_item_id(73);
    item->set_max_stack(5);
    item->set_stack_size(1);
    item->set_width(1);
    item->set_height(1);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_item(item);
        return ;
    }));
    FT_ASSERT_EQ(73, item->get_item_id());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_remove_item_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item(0);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_count_item_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.count_item(73);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_has_item_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.has_item(73);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_count_rarity_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.count_rarity(2);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_has_rarity_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.has_rarity(2);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_get_error_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_get_error_str_uninitialised_aborts)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}
