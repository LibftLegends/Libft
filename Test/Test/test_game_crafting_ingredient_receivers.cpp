#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_crafting.hpp"
#include "../../Modules/Template/move.hpp"

// Crafting checklist 41
FT_TEST(test_game_crafting_ingredient_get_item_id_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_item_id();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 42
FT_TEST(test_game_crafting_ingredient_get_item_id_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_item_id();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 43
FT_TEST(test_game_crafting_ingredient_set_item_id_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_item_id(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 44
FT_TEST(test_game_crafting_ingredient_set_item_id_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_item_id(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 45
FT_TEST(test_game_crafting_ingredient_get_count_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 46
FT_TEST(test_game_crafting_ingredient_get_count_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 47
FT_TEST(test_game_crafting_ingredient_set_count_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_count(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 48
FT_TEST(test_game_crafting_ingredient_set_count_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_count(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 49
FT_TEST(test_game_crafting_ingredient_get_rarity_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rarity();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 50
FT_TEST(test_game_crafting_ingredient_get_rarity_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rarity();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 51
FT_TEST(test_game_crafting_ingredient_set_rarity_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rarity(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 52
FT_TEST(test_game_crafting_ingredient_set_rarity_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rarity(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 53
FT_TEST(test_game_crafting_ingredient_get_tag_id_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_tag_id();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 54
FT_TEST(test_game_crafting_ingredient_get_tag_id_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_tag_id();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 55
FT_TEST(test_game_crafting_ingredient_get_alternative_count_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_alternative_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 56
FT_TEST(test_game_crafting_ingredient_get_alternative_count_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_alternative_count();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 57
FT_TEST(test_game_crafting_ingredient_get_alternative_item_id_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_alternative_item_id(0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 58
FT_TEST(test_game_crafting_ingredient_get_alternative_item_id_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_alternative_item_id(0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 59
FT_TEST(test_game_crafting_ingredient_matches_item_id_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.matches_item_id(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 60
FT_TEST(test_game_crafting_ingredient_matches_item_id_destroyed_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.matches_item_id(3);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 61
FT_TEST(test_game_crafting_ingredient_enable_thread_safety_uninitialised_safe_result)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 62
FT_TEST(test_game_crafting_ingredient_enable_thread_safety_destroyed_safe_result)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 63
FT_TEST(test_game_crafting_ingredient_disable_thread_safety_uninitialised_safe_result)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 64
FT_TEST(test_game_crafting_ingredient_disable_thread_safety_destroyed_safe_result)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 65
FT_TEST(test_game_crafting_ingredient_is_thread_safe_uninitialised_safe_result)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 66
FT_TEST(test_game_crafting_ingredient_is_thread_safe_destroyed_safe_result)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 67
FT_TEST(test_game_crafting_ingredient_get_error_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 68
FT_TEST(test_game_crafting_ingredient_get_error_destroyed_valid_diagnostic)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// Crafting checklist 69
FT_TEST(test_game_crafting_ingredient_get_error_str_uninitialised_aborts)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// Crafting checklist 70
FT_TEST(test_game_crafting_ingredient_get_error_str_destroyed_valid_diagnostic)
{
    game_crafting_ingredient owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11, 1, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
