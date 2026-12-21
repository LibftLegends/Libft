#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_recipe_book.hpp"

static int32_t prepare_book(game_recipe_book &owner)
{
    ft_vector<uint32_t> ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.push_back(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.push_back(8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ids));
    return (1);
}

// Crafting checklist 78
FT_TEST(test_game_recipe_book_craft_contract_unlock_recipe_with_result_fresh)
{
    game_recipe_book owner;
    game_recipe_unlock_result out{FT_TRUE, FT_TRUE};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock_recipe_with_result(7U, 55U, &out);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, out.event_newly_recorded);
    FT_ASSERT_EQ(FT_TRUE, out.recipe_newly_known);
    return (1);
}

// Crafting checklist 79
FT_TEST(test_game_recipe_book_craft_contract_unlock_recipe_with_result_destroyed)
{
    game_recipe_book owner;
    game_recipe_unlock_result out{FT_TRUE, FT_TRUE};

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock_recipe_with_result(7U, 55U, &out);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, out.event_newly_recorded);
    FT_ASSERT_EQ(FT_TRUE, out.recipe_newly_known);
    return (1);
}

// Crafting checklist 80
FT_TEST(test_game_recipe_book_craft_contract_unlock_recipe_fresh)
{
    game_recipe_book owner;
    ft_bool out = FT_TRUE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock_recipe(7U, 55U, &out);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, out);
    return (1);
}

// Crafting checklist 81
FT_TEST(test_game_recipe_book_craft_contract_unlock_recipe_destroyed)
{
    game_recipe_book owner;
    ft_bool out = FT_TRUE;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock_recipe(7U, 55U, &out);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, out);
    return (1);
}

// Crafting checklist 82
FT_TEST(test_game_recipe_book_craft_contract_is_recipe_known_fresh)
{
    game_recipe_book owner;
    ft_bool out = FT_TRUE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_recipe_known(7U, &out);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, out);
    return (1);
}

// Crafting checklist 83
FT_TEST(test_game_recipe_book_craft_contract_is_recipe_known_destroyed)
{
    game_recipe_book owner;
    ft_bool out = FT_TRUE;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_recipe_known(7U, &out);
        return ;
    }));
    FT_ASSERT_EQ(FT_TRUE, out);
    return (1);
}

// Crafting checklist 84
FT_TEST(test_game_recipe_book_craft_contract_get_revision_fresh)
{
    game_recipe_book owner;
    uint64_t out = 55U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_revision(&out);
        return ;
    }));
    FT_ASSERT_EQ(55U, out);
    return (1);
}

// Crafting checklist 85
FT_TEST(test_game_recipe_book_craft_contract_get_revision_destroyed)
{
    game_recipe_book owner;
    uint64_t out = 55U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_revision(&out);
        return ;
    }));
    FT_ASSERT_EQ(55U, out);
    return (1);
}

// Crafting checklist 86
FT_TEST(test_game_recipe_book_craft_contract_quarantined_unlock_count_fresh)
{
    game_recipe_book owner;
    uint32_t out = 55U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.quarantined_unlock_count(&out);
        return ;
    }));
    FT_ASSERT_EQ(55U, out);
    return (1);
}

// Crafting checklist 87
FT_TEST(test_game_recipe_book_craft_contract_quarantined_unlock_count_destroyed)
{
    game_recipe_book owner;
    uint32_t out = 55U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.quarantined_unlock_count(&out);
        return ;
    }));
    FT_ASSERT_EQ(55U, out);
    return (1);
}

// Crafting checklist 88
FT_TEST(test_game_recipe_book_craft_contract_export_book_fresh)
{
    game_recipe_book owner;
    ft_byte_buffer out;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.export_book(out);
        return ;
    }));
    FT_ASSERT_EQ(0U, out.size());
    return (1);
}

// Crafting checklist 89
FT_TEST(test_game_recipe_book_craft_contract_export_book_destroyed)
{
    game_recipe_book owner;
    ft_byte_buffer out;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.export_book(out);
        return ;
    }));
    FT_ASSERT_EQ(0U, out.size());
    return (1);
}

// Crafting checklist 90
FT_TEST(test_game_recipe_book_craft_contract_import_book_fresh)
{
    game_recipe_book owner;
    ft_byte_buffer out;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.import_book(out);
        return ;
    }));
    FT_ASSERT_EQ(0U, out.size());
    return (1);
}

// Crafting checklist 91
FT_TEST(test_game_recipe_book_craft_contract_import_book_destroyed)
{
    game_recipe_book owner;
    ft_byte_buffer out;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.import_book(out);
        return ;
    }));
    FT_ASSERT_EQ(0U, out.size());
    return (1);
}

// Crafting checklist 92
FT_TEST(test_game_recipe_book_craft_contract_destroy_fresh)
{
    game_recipe_book owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// Crafting checklist 93
FT_TEST(test_game_recipe_book_craft_contract_destroy_destroyed)
{
    game_recipe_book owner;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// Crafting checklist 155
FT_TEST(test_game_recipe_book_craft_contract_null_unlock_result)
{
    game_recipe_book owner;
    ft_bool known = FT_FALSE;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock_recipe(7U, 55U, &known));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.unlock_recipe_with_result(8U, 56U, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(1U, owner._unlock_events.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(8U, &known));
    FT_ASSERT_EQ(FT_FALSE, known);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// Crafting checklist 156
FT_TEST(test_game_recipe_book_craft_contract_null_unlocked)
{
    game_recipe_book owner;
    ft_bool known = FT_FALSE;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock_recipe(7U, 55U, &known));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.unlock_recipe(8U, 56U, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(1U, owner._unlock_events.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(8U, &known));
    FT_ASSERT_EQ(FT_FALSE, known);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// Crafting checklist 157
FT_TEST(test_game_recipe_book_craft_contract_null_known)
{
    game_recipe_book owner;
    ft_bool known = FT_FALSE;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock_recipe(7U, 55U, &known));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.is_recipe_known(8U, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(1U, owner._unlock_events.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(8U, &known));
    FT_ASSERT_EQ(FT_FALSE, known);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// Crafting checklist 158
FT_TEST(test_game_recipe_book_craft_contract_null_revision)
{
    game_recipe_book owner;
    ft_bool known = FT_FALSE;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock_recipe(7U, 55U, &known));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.get_revision(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(1U, owner._unlock_events.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(8U, &known));
    FT_ASSERT_EQ(FT_FALSE, known);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// Crafting checklist 159
FT_TEST(test_game_recipe_book_craft_contract_null_count)
{
    game_recipe_book owner;
    ft_bool known = FT_FALSE;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock_recipe(7U, 55U, &known));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        owner.quarantined_unlock_count(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(1U, owner._unlock_events.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(8U, &known));
    FT_ASSERT_EQ(FT_FALSE, known);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}

// Crafting checklist 160
FT_TEST(test_game_recipe_book_craft_contract_null_initial_events)
{
    game_recipe_book owner;
    ft_vector<uint32_t> ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ids.push_back(7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(ids, ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ids));
    return (1);
}

// Crafting checklist 161
FT_TEST(test_game_recipe_book_craft_contract_conflicting_event)
{
    game_recipe_book owner;
    ft_bool known = FT_FALSE;
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(1, prepare_book(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unlock_recipe(7U, 55U, &known));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE,
        owner.unlock_recipe(8U, 55U, &known));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(1U, owner._unlock_events.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(8U, &known));
    FT_ASSERT_EQ(FT_FALSE, known);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_recipe_known(7U, &known));
    FT_ASSERT_EQ(FT_TRUE, known);
    return (1);
}
