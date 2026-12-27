#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_item.hpp"
#include "test_game_allocation_fixture.hpp"

// GILA-01
FT_TEST(test_game_item_operand_get_max_stack_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_max_stack();
        return ;
    }));
    return (1);
}

// GILA-02
FT_TEST(test_game_item_operand_set_max_stack_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_max_stack(1);
        return ;
    }));
    return (1);
}

// GILA-03
FT_TEST(test_game_item_operand_get_stack_size_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_stack_size();
        return ;
    }));
    return (1);
}

// GILA-04
FT_TEST(test_game_item_operand_set_stack_size_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_stack_size(1);
        return ;
    }));
    return (1);
}

// GILA-05
FT_TEST(test_game_item_operand_add_to_stack_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_to_stack(1);
        return ;
    }));
    return (1);
}

// GILA-06
FT_TEST(test_game_item_operand_sub_from_stack_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_from_stack(1);
        return ;
    }));
    return (1);
}

// GILA-07
FT_TEST(test_game_item_operand_get_item_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_item_id();
        return ;
    }));
    return (1);
}

// GILA-08
FT_TEST(test_game_item_operand_set_item_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_item_id(1);
        return ;
    }));
    return (1);
}

// GILA-09
FT_TEST(test_game_item_operand_get_instance_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_instance_id();
        return ;
    }));
    return (1);
}

// GILA-10
FT_TEST(test_game_item_operand_set_instance_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_instance_id(1);
        return ;
    }));
    return (1);
}

// GILA-11
FT_TEST(test_game_item_operand_get_width_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_width();
        return ;
    }));
    return (1);
}

// GILA-12
FT_TEST(test_game_item_operand_set_width_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_width(1);
        return ;
    }));
    return (1);
}

// GILA-13
FT_TEST(test_game_item_operand_get_height_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_height();
        return ;
    }));
    return (1);
}

// GILA-14
FT_TEST(test_game_item_operand_set_height_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_height(1);
        return ;
    }));
    return (1);
}

// GILA-15
FT_TEST(test_game_item_operand_get_rarity_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rarity();
        return ;
    }));
    return (1);
}

// GILA-16
FT_TEST(test_game_item_operand_set_rarity_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rarity(1);
        return ;
    }));
    return (1);
}

// GILA-17
FT_TEST(test_game_item_operand_enable_thread_safety_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GILA-18
FT_TEST(test_game_item_modifier_operand_get_id_destroyed)
{
    game_item_modifier owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_id();
        return ;
    }));
    return (1);
}

// GILA-19
FT_TEST(test_game_item_modifier_operand_set_id_destroyed)
{
    game_item_modifier owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_id(1);
        return ;
    }));
    return (1);
}

// GILA-20
FT_TEST(test_game_item_modifier_operand_get_value_destroyed)
{
    game_item_modifier owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_value();
        return ;
    }));
    return (1);
}

// GILA-21
FT_TEST(test_game_item_modifier_operand_set_value_destroyed)
{
    game_item_modifier owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_value(1);
        return ;
    }));
    return (1);
}

// GILA-22
FT_TEST(test_game_item_modifier_operand_enable_thread_safety_destroyed)
{
    game_item_modifier owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GILA-23
FT_TEST(test_game_item_operand_get_modifier1_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier1(argument);
        return ;
    }));
    return (1);
}

// GILA-24
FT_TEST(test_game_item_operand_set_modifier1_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1(argument);
        return ;
    }));
    return (1);
}

// GILA-25
FT_TEST(test_game_item_operand_get_modifier1_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier1_id();
        return ;
    }));
    return (1);
}

// GILA-26
FT_TEST(test_game_item_operand_set_modifier1_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1_id(1);
        return ;
    }));
    return (1);
}

// GILA-27
FT_TEST(test_game_item_operand_get_modifier1_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier1_value();
        return ;
    }));
    return (1);
}

// GILA-28
FT_TEST(test_game_item_operand_set_modifier1_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1_value(1);
        return ;
    }));
    return (1);
}

// GILA-29
FT_TEST(test_game_item_operand_set_modifier1_input_fresh)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier1_id(19);
    owner.set_modifier1_value(-7);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier1_id());
    FT_ASSERT_EQ(-7, owner.get_modifier1_value());
    return (1);
}

// GILA-30
FT_TEST(test_game_item_operand_set_modifier1_input_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier1_id(19);
    owner.set_modifier1_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier1(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier1_id());
    FT_ASSERT_EQ(-7, owner.get_modifier1_value());
    return (1);
}

// GILA-31
FT_TEST(test_game_item_operand_get_modifier1_output_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier1_id(19);
    owner.set_modifier1_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_modifier1(argument));
    FT_ASSERT_EQ(19, argument.get_id());
    FT_ASSERT_EQ(-7, argument.get_value());
    argument.set_id(37);
    FT_ASSERT_EQ(19, owner.get_modifier1_id());
    FT_ASSERT_EQ(-7, owner.get_modifier1_value());
    return (1);
}

// GILA-32
FT_TEST(test_game_item_operand_get_modifier2_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2(argument);
        return ;
    }));
    return (1);
}

// GILA-33
FT_TEST(test_game_item_operand_set_modifier2_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(argument);
        return ;
    }));
    return (1);
}

// GILA-34
FT_TEST(test_game_item_operand_get_modifier2_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2_id();
        return ;
    }));
    return (1);
}

// GILA-35
FT_TEST(test_game_item_operand_set_modifier2_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2_id(1);
        return ;
    }));
    return (1);
}

// GILA-36
FT_TEST(test_game_item_operand_get_modifier2_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier2_value();
        return ;
    }));
    return (1);
}

// GILA-37
FT_TEST(test_game_item_operand_set_modifier2_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2_value(1);
        return ;
    }));
    return (1);
}

// GILA-38
FT_TEST(test_game_item_operand_set_modifier2_input_fresh)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier2_id(19);
    owner.set_modifier2_value(-7);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier2_id());
    FT_ASSERT_EQ(-7, owner.get_modifier2_value());
    return (1);
}

// GILA-39
FT_TEST(test_game_item_operand_set_modifier2_input_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier2_id(19);
    owner.set_modifier2_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier2(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier2_id());
    FT_ASSERT_EQ(-7, owner.get_modifier2_value());
    return (1);
}

// GILA-40
FT_TEST(test_game_item_operand_get_modifier2_output_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier2_id(19);
    owner.set_modifier2_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_modifier2(argument));
    FT_ASSERT_EQ(19, argument.get_id());
    FT_ASSERT_EQ(-7, argument.get_value());
    argument.set_id(37);
    FT_ASSERT_EQ(19, owner.get_modifier2_id());
    FT_ASSERT_EQ(-7, owner.get_modifier2_value());
    return (1);
}

// GILA-41
FT_TEST(test_game_item_operand_get_modifier3_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3(argument);
        return ;
    }));
    return (1);
}

// GILA-42
FT_TEST(test_game_item_operand_set_modifier3_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(argument);
        return ;
    }));
    return (1);
}

// GILA-43
FT_TEST(test_game_item_operand_get_modifier3_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3_id();
        return ;
    }));
    return (1);
}

// GILA-44
FT_TEST(test_game_item_operand_set_modifier3_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3_id(1);
        return ;
    }));
    return (1);
}

// GILA-45
FT_TEST(test_game_item_operand_get_modifier3_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier3_value();
        return ;
    }));
    return (1);
}

// GILA-46
FT_TEST(test_game_item_operand_set_modifier3_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3_value(1);
        return ;
    }));
    return (1);
}

// GILA-47
FT_TEST(test_game_item_operand_set_modifier3_input_fresh)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier3_id(19);
    owner.set_modifier3_value(-7);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier3_id());
    FT_ASSERT_EQ(-7, owner.get_modifier3_value());
    return (1);
}

// GILA-48
FT_TEST(test_game_item_operand_set_modifier3_input_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier3_id(19);
    owner.set_modifier3_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier3(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier3_id());
    FT_ASSERT_EQ(-7, owner.get_modifier3_value());
    return (1);
}

// GILA-49
FT_TEST(test_game_item_operand_get_modifier3_output_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier3_id(19);
    owner.set_modifier3_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_modifier3(argument));
    FT_ASSERT_EQ(19, argument.get_id());
    FT_ASSERT_EQ(-7, argument.get_value());
    argument.set_id(37);
    FT_ASSERT_EQ(19, owner.get_modifier3_id());
    FT_ASSERT_EQ(-7, owner.get_modifier3_value());
    return (1);
}

// GILA-50
FT_TEST(test_game_item_operand_get_modifier4_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4(argument);
        return ;
    }));
    return (1);
}

// GILA-51
FT_TEST(test_game_item_operand_set_modifier4_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(argument);
        return ;
    }));
    return (1);
}

// GILA-52
FT_TEST(test_game_item_operand_get_modifier4_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4_id();
        return ;
    }));
    return (1);
}

// GILA-53
FT_TEST(test_game_item_operand_set_modifier4_id_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4_id(1);
        return ;
    }));
    return (1);
}

// GILA-54
FT_TEST(test_game_item_operand_get_modifier4_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_modifier4_value();
        return ;
    }));
    return (1);
}

// GILA-55
FT_TEST(test_game_item_operand_set_modifier4_value_destroyed)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4_value(1);
        return ;
    }));
    return (1);
}

// GILA-56
FT_TEST(test_game_item_operand_set_modifier4_input_fresh)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier4_id(19);
    owner.set_modifier4_value(-7);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier4_id());
    FT_ASSERT_EQ(-7, owner.get_modifier4_value());
    return (1);
}

// GILA-57
FT_TEST(test_game_item_operand_set_modifier4_input_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier4_id(19);
    owner.set_modifier4_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_modifier4(argument);
        return ;
    }));
    FT_ASSERT_EQ(19, owner.get_modifier4_id());
    FT_ASSERT_EQ(-7, owner.get_modifier4_value());
    return (1);
}

// GILA-58
FT_TEST(test_game_item_operand_get_modifier4_output_destroyed)
{
    game_item owner;
    game_item_modifier argument;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_modifier4_id(19);
    owner.set_modifier4_value(-7);
    FT_ASSERT_EQ(1, test_guard_destroy(argument));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_modifier4(argument));
    FT_ASSERT_EQ(19, argument.get_id());
    FT_ASSERT_EQ(-7, argument.get_value());
    argument.set_id(37);
    FT_ASSERT_EQ(19, owner.get_modifier4_id());
    FT_ASSERT_EQ(-7, owner.get_modifier4_value());
    return (1);
}

// GILA-59
FT_TEST(test_game_item_operand_get_instance_id_fresh)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_instance_id();
        return ;
    }));
    return (1);
}

// GILA-60
FT_TEST(test_game_item_operand_set_instance_id_fresh)
{
    game_item owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_instance_id(1);
        return ;
    }));
    return (1);
}

#ifdef LIBFT_TEST_BUILD
// GILA-61
FT_TEST(test_game_item_operand_mutex_wrapper_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_item>(FT_FALSE));
    return (1);
}

// GILA-62
FT_TEST(test_game_item_operand_mutex_native_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_item>(FT_TRUE));
    return (1);
}

// GILA-63
FT_TEST(test_game_item_modifier_operand_mutex_wrapper_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_item_modifier>(FT_FALSE));
    return (1);
}

// GILA-64
FT_TEST(test_game_item_modifier_operand_mutex_native_retry)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_item_modifier>(FT_TRUE));
    return (1);
}
#endif
