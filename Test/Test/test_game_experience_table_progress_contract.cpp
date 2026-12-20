#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_experience_table.hpp"

static int32_t populate_progress(game_experience_table &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const int32_t levels[] = {0, 10, 30};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_levels(levels, 3));
    return (1);
}

static int32_t check_progress(game_experience_table &owner)
{
    FT_ASSERT_EQ(3, owner.get_count());
    FT_ASSERT_EQ(10, owner.get_value(1));
    FT_ASSERT_EQ(30, owner.get_value(2));
    FT_ASSERT_EQ(0, owner._invalid_pairs);
    return (1);
}

// GAME-PRE-126
FT_TEST(test_game_experience_table_progress_contract_set_levels_fresh)
{
    game_experience_table owner;
    const int32_t levels[] = {0, 10};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_levels(levels, 2);
        return ;
    }));
    return (1);
}

// GAME-PRE-127
FT_TEST(test_game_experience_table_progress_contract_generate_levels_total_fresh)
{
    game_experience_table owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.generate_levels_total(3, 10, 1.5);
        return ;
    }));
    return (1);
}

// GAME-PRE-128
FT_TEST(test_game_experience_table_progress_contract_generate_levels_scaled_fresh)
{
    game_experience_table owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.generate_levels_scaled(3, 10, 1.5);
        return ;
    }));
    return (1);
}

// GAME-PRE-129
FT_TEST(test_game_experience_table_progress_contract_move_d_to_u)
{
    game_experience_table owner;
    game_experience_table source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._levels == ft_nullptr);
    return (1);
}

// GAME-PRE-130
FT_TEST(test_game_experience_table_progress_contract_move_d_to_d)
{
    game_experience_table owner;
    game_experience_table source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._levels == ft_nullptr);
    return (1);
}

// GAME-PRE-131
FT_TEST(test_game_experience_table_progress_contract_move_d_to_i)
{
    game_experience_table owner;
    game_experience_table source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._levels == ft_nullptr);
    return (1);
}

// GAME-PRE-132
FT_TEST(test_game_experience_table_progress_contract_move_i_to_u)
{
    game_experience_table owner;
    game_experience_table source;

    FT_ASSERT_EQ(1, populate_progress(source));
    const int32_t *levels = source._levels;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(owner._levels == levels);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._levels == ft_nullptr);
    return (1);
}

// GAME-PRE-133
FT_TEST(test_game_experience_table_progress_contract_move_i_to_d)
{
    game_experience_table owner;
    game_experience_table source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, populate_progress(source));
    const int32_t *levels = source._levels;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(owner._levels == levels);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._levels == ft_nullptr);
    return (1);
}

// GAME-PRE-134
FT_TEST(test_game_experience_table_progress_contract_move_u_to_i)
{
    game_experience_table owner;
    game_experience_table source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-135
FT_TEST(test_game_experience_table_progress_contract_move_self)
{
    game_experience_table owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    const int32_t *levels = owner._levels;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_progress(owner));
    FT_ASSERT(owner._levels == levels);
    return (1);
}
