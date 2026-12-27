#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_inventory.hpp"
#include "../../Modules/Template/move.hpp"

static int32_t seed_transition_inventory(game_inventory &owner, int32_t identifier)
{
    ft_sharedptr<game_item> stack;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack->initialize());
    stack->set_item_id(identifier);
    stack->set_max_stack(5);
    stack->set_stack_size(3);
    stack->set_width(1);
    stack->set_height(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_item(stack));
    return (1);
}

FT_TEST(test_game_inventory_transition_configure_active_into_active)
{
    game_inventory destination;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        destination.initialize(4U, 20);
        return ;
    }));
    FT_ASSERT_EQ(3, destination.count_item(33));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    return (1);
}

FT_TEST(test_game_inventory_transition_copy_fresh_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        destination.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(3, destination.count_item(33));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    return (1);
}

FT_TEST(test_game_inventory_transition_copy_active_into_fresh)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(source, 71));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    FT_ASSERT_EQ(80, destination.get_weight_limit());
    FT_ASSERT_EQ(3, destination.count_item(71));
    FT_ASSERT_EQ(0, destination.count_item(33));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.clear_items());
    FT_ASSERT_EQ(3, source.count_item(71));
    return (1);
}

FT_TEST(test_game_inventory_transition_copy_active_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, seed_transition_inventory(source, 71));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    FT_ASSERT_EQ(80, destination.get_weight_limit());
    FT_ASSERT_EQ(3, destination.count_item(71));
    FT_ASSERT_EQ(0, destination.count_item(33));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.clear_items());
    FT_ASSERT_EQ(3, source.count_item(71));
    return (1);
}

FT_TEST(test_game_inventory_transition_copy_destroyed_into_fresh)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_copy_destroyed_into_destroyed)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_copy_destroyed_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_copy_self_into_active)
{
    game_inventory destination;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(3, destination.count_item(33));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_fresh_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        destination.initialize(ft_move(source));
        return ;
    }));
    FT_ASSERT_EQ(3, destination.count_item(33));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_active_into_fresh)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(source, 71));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    FT_ASSERT_EQ(80, destination.get_weight_limit());
    FT_ASSERT_EQ(3, destination.count_item(71));
    FT_ASSERT_EQ(0, destination.count_item(33));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0, source.count_item(71));
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_active_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, seed_transition_inventory(source, 71));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    FT_ASSERT_EQ(80, destination.get_weight_limit());
    FT_ASSERT_EQ(3, destination.count_item(71));
    FT_ASSERT_EQ(0, destination.count_item(33));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0, source.count_item(71));
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_active_into_destroyed)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(1, seed_transition_inventory(source, 71));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    FT_ASSERT_EQ(80, destination.get_weight_limit());
    FT_ASSERT_EQ(3, destination.count_item(71));
    FT_ASSERT_EQ(0, destination.count_item(33));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0, source.count_item(71));
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_destroyed_into_fresh)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_destroyed_into_destroyed)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_destroyed_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_rvalue_self_into_active)
{
    game_inventory destination;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(destination)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(3, destination.count_item(33));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    return (1);
}

FT_TEST(test_game_inventory_transition_move_fresh_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        destination.move(source);
        return ;
    }));
    FT_ASSERT_EQ(3, destination.count_item(33));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    return (1);
}

FT_TEST(test_game_inventory_transition_move_active_into_fresh)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(source, 71));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    FT_ASSERT_EQ(80, destination.get_weight_limit());
    FT_ASSERT_EQ(3, destination.count_item(71));
    FT_ASSERT_EQ(0, destination.count_item(33));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0, source.count_item(71));
    return (1);
}

FT_TEST(test_game_inventory_transition_move_destroyed_into_fresh)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_move_destroyed_into_destroyed)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, test_guard_destroy(destination));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_move_destroyed_into_active)
{
    game_inventory destination;
    game_inventory source;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0, destination.count_item(33));
    return (1);
}

FT_TEST(test_game_inventory_transition_move_self_into_active)
{
    game_inventory destination;

    FT_ASSERT_EQ(1, seed_transition_inventory(destination, 33));
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(3, destination.count_item(33));
    FT_ASSERT_EQ(12U, destination.get_capacity());
    return (1);
}
