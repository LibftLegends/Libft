#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_item.hpp"

// GILF-01
FT_TEST(test_game_item_transfer_contract_copy_destroyed_source)
{
    game_item owner;
    game_item source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_item_id(7);
    source.set_instance_id(8U);
    source.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-02
FT_TEST(test_game_item_transfer_contract_move_init_destroyed_source)
{
    game_item owner;
    game_item source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_item_id(7);
    source.set_instance_id(8U);
    source.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_item &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-03
FT_TEST(test_game_item_transfer_contract_move_destroyed_source)
{
    game_item owner;
    game_item source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_item_id(7);
    source.set_instance_id(8U);
    source.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-04
FT_TEST(test_game_item_transfer_contract_copy_replace_live)
{
    game_item owner;
    game_item source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_item_id(7);
    source.set_instance_id(8U);
    source.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_item_id(22);
    owner.set_instance_id(23U);
    owner.set_modifier1_value(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(7, owner.get_item_id());
    FT_ASSERT_EQ(8U, owner.get_instance_id());
    FT_ASSERT_EQ(9, owner.get_modifier1_value());
    FT_ASSERT_EQ(7, source.get_item_id());
    FT_ASSERT_EQ(8U, source.get_instance_id());
    FT_ASSERT_EQ(9, source.get_modifier1_value());
    return (1);
}

// GILF-05
FT_TEST(test_game_item_transfer_contract_move_init_replace_live)
{
    game_item owner;
    game_item source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_item_id(7);
    source.set_instance_id(8U);
    source.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_item_id(22);
    owner.set_instance_id(23U);
    owner.set_modifier1_value(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_item &&>(source)));
    FT_ASSERT_EQ(7, owner.get_item_id());
    FT_ASSERT_EQ(8U, owner.get_instance_id());
    FT_ASSERT_EQ(9, owner.get_modifier1_value());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-06
FT_TEST(test_game_item_transfer_contract_move_replace_live)
{
    game_item owner;
    game_item source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_item_id(7);
    source.set_instance_id(8U);
    source.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_item_id(22);
    owner.set_instance_id(23U);
    owner.set_modifier1_value(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(7, owner.get_item_id());
    FT_ASSERT_EQ(8U, owner.get_instance_id());
    FT_ASSERT_EQ(9, owner.get_modifier1_value());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-07
FT_TEST(test_game_item_transfer_contract_copy_self)
{
    game_item owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_item_id(7);
    owner.set_instance_id(8U);
    owner.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(7, owner.get_item_id());
    FT_ASSERT_EQ(8U, owner.get_instance_id());
    FT_ASSERT_EQ(9, owner.get_modifier1_value());
    return (1);
}

// GILF-08
FT_TEST(test_game_item_transfer_contract_move_init_self)
{
    game_item owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_item_id(7);
    owner.set_instance_id(8U);
    owner.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_item &&>(owner)));
    FT_ASSERT_EQ(7, owner.get_item_id());
    FT_ASSERT_EQ(8U, owner.get_instance_id());
    FT_ASSERT_EQ(9, owner.get_modifier1_value());
    return (1);
}

// GILF-09
FT_TEST(test_game_item_transfer_contract_move_self)
{
    game_item owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_item_id(7);
    owner.set_instance_id(8U);
    owner.set_modifier1_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(7, owner.get_item_id());
    FT_ASSERT_EQ(8U, owner.get_instance_id());
    FT_ASSERT_EQ(9, owner.get_modifier1_value());
    return (1);
}

// GILF-10
FT_TEST(test_game_item_modifier_transfer_contract_copy_destroyed_source)
{
    game_item_modifier owner;
    game_item_modifier source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_id(7);
    source.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-11
FT_TEST(test_game_item_modifier_transfer_contract_move_init_destroyed_source)
{
    game_item_modifier owner;
    game_item_modifier source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_id(7);
    source.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_item_modifier &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-12
FT_TEST(test_game_item_modifier_transfer_contract_move_destroyed_source)
{
    game_item_modifier owner;
    game_item_modifier source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_id(7);
    source.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-13
FT_TEST(test_game_item_modifier_transfer_contract_copy_replace_live)
{
    game_item_modifier owner;
    game_item_modifier source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_id(7);
    source.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_id(22);
    owner.set_value(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(7, owner.get_id());
    FT_ASSERT_EQ(9, owner.get_value());
    FT_ASSERT_EQ(7, source.get_id());
    FT_ASSERT_EQ(9, source.get_value());
    return (1);
}

// GILF-14
FT_TEST(test_game_item_modifier_transfer_contract_move_init_replace_live)
{
    game_item_modifier owner;
    game_item_modifier source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_id(7);
    source.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_id(22);
    owner.set_value(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_item_modifier &&>(source)));
    FT_ASSERT_EQ(7, owner.get_id());
    FT_ASSERT_EQ(9, owner.get_value());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-15
FT_TEST(test_game_item_modifier_transfer_contract_move_replace_live)
{
    game_item_modifier owner;
    game_item_modifier source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_id(7);
    source.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_id(22);
    owner.set_value(24);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(7, owner.get_id());
    FT_ASSERT_EQ(9, owner.get_value());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GILF-16
FT_TEST(test_game_item_modifier_transfer_contract_copy_self)
{
    game_item_modifier owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_id(7);
    owner.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(7, owner.get_id());
    FT_ASSERT_EQ(9, owner.get_value());
    return (1);
}

// GILF-17
FT_TEST(test_game_item_modifier_transfer_contract_move_init_self)
{
    game_item_modifier owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_id(7);
    owner.set_value(9);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_item_modifier &&>(owner)));
    FT_ASSERT_EQ(7, owner.get_id());
    FT_ASSERT_EQ(9, owner.get_value());
    return (1);
}
