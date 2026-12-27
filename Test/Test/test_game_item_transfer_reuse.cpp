#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_item.hpp"
#include "../../Modules/Template/move.hpp"

enum item_transfer_method
{
    ITEM_COPY_INIT,
    ITEM_MOVE_INIT,
    ITEM_MOVE
};

static void seed_transfer(game_item &item)
{
    item.set_item_id(72);
    item.set_instance_id(123456789012345ULL);
    item.set_modifier1_value(11);
    item.set_modifier2_value(22);
    item.set_modifier3_value(33);
    item.set_modifier4_value(44);
    return ;
}

static void seed_transfer(game_item_modifier &modifier)
{
    modifier.set_id(73);
    modifier.set_value(-6);
    return ;
}

static int32_t verify_transfer(const game_item &item)
{
    FT_ASSERT_EQ(72, item.get_item_id());
    FT_ASSERT_EQ(123456789012345ULL, item.get_instance_id());
    FT_ASSERT_EQ(11, item.get_modifier1_value());
    FT_ASSERT_EQ(22, item.get_modifier2_value());
    FT_ASSERT_EQ(33, item.get_modifier3_value());
    FT_ASSERT_EQ(44, item.get_modifier4_value());
    return (1);
}

static int32_t verify_transfer(const game_item_modifier &modifier)
{
    FT_ASSERT_EQ(73, modifier.get_id());
    FT_ASSERT_EQ(-6, modifier.get_value());
    return (1);
}

template <typename Owner>
static int32_t check_item_transfer(item_transfer_method operation,
    ft_bool source_live, ft_bool destination_live, ft_bool synchronized)
{
    Owner source;
    Owner destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    seed_transfer(source);
    if (synchronized)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.enable_thread_safety());
    }
    if (!source_live)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    if (!destination_live)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    if (operation == ITEM_COPY_INIT)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    else if (operation == ITEM_MOVE_INIT)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    else
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    if (source_live)
        FT_ASSERT_EQ(1, verify_transfer(destination));
    else
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT_EQ(FT_FALSE, destination.is_thread_safe());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
        seed_transfer(destination);
        FT_ASSERT_EQ(1, verify_transfer(destination));
    }
    if (operation == ITEM_COPY_INIT && source_live)
    {
        FT_ASSERT_EQ(1, verify_transfer(source));
        FT_ASSERT_EQ(synchronized, source.is_thread_safe());
    }
    else
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_FALSE, source.is_thread_safe());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
        seed_transfer(source);
        FT_ASSERT_EQ(1, verify_transfer(source));
    }
    return (1);
}

FT_TEST(test_game_item_transfer_copy_init_live_to_live_mutex)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_TRUE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_copy_init_live_to_live_plain)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_TRUE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_copy_init_live_to_retired_mutex)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_TRUE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_copy_init_live_to_retired_plain)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_TRUE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_copy_init_retired_to_live_mutex)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_FALSE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_copy_init_retired_to_live_plain)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_FALSE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_copy_init_retired_to_retired_mutex)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_FALSE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_copy_init_retired_to_retired_plain)
{
    return (check_item_transfer<game_item>(ITEM_COPY_INIT,
        FT_FALSE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_init_live_to_live_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_TRUE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_init_live_to_live_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_TRUE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_init_live_to_retired_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_TRUE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_init_live_to_retired_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_TRUE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_init_retired_to_live_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_FALSE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_init_retired_to_live_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_FALSE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_init_retired_to_retired_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_FALSE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_init_retired_to_retired_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE_INIT,
        FT_FALSE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_live_to_live_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_TRUE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_live_to_live_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_TRUE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_live_to_retired_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_TRUE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_live_to_retired_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_TRUE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_retired_to_live_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_FALSE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_retired_to_live_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_FALSE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_transfer_move_retired_to_retired_mutex)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_FALSE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_transfer_move_retired_to_retired_plain)
{
    return (check_item_transfer<game_item>(ITEM_MOVE,
        FT_FALSE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_live_to_live_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_TRUE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_live_to_live_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_TRUE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_live_to_retired_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_TRUE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_live_to_retired_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_TRUE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_retired_to_live_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_FALSE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_retired_to_live_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_FALSE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_retired_to_retired_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_FALSE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_copy_init_retired_to_retired_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_COPY_INIT,
        FT_FALSE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_live_to_live_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_TRUE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_live_to_live_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_TRUE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_live_to_retired_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_TRUE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_live_to_retired_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_TRUE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_retired_to_live_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_FALSE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_retired_to_live_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_FALSE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_retired_to_retired_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_FALSE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_init_retired_to_retired_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE_INIT,
        FT_FALSE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_live_to_live_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_TRUE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_live_to_live_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_TRUE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_live_to_retired_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_TRUE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_live_to_retired_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_TRUE, FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_retired_to_live_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_FALSE, FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_retired_to_live_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_FALSE, FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_item_modifier_transfer_move_retired_to_retired_mutex)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_FALSE, FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_item_modifier_transfer_move_retired_to_retired_plain)
{
    return (check_item_transfer<game_item_modifier>(ITEM_MOVE,
        FT_FALSE, FT_FALSE, FT_FALSE));
}
