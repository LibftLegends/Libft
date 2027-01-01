#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Ability/ability.hpp"

FT_TEST(test_game_ability_landing)
{
    ft_ability skill{2,4,0,3,2,1,0};
    uint32_t points = 3;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, game_unlock(skill, 6, points));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_unlock(skill, 2, points));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, game_unlock(skill, 2, points));
    FT_ASSERT_EQ(1U, points);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_activate(skill, 4));
    FT_ASSERT_EQ(FT_ERR_EMPTY, game_activate(skill, 7));
    skill.charges = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, game_activate(skill, 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_activate(skill, 7));
    return (1);
}

FT_TEST(test_game_ability_invalid)
{
    ft_ability skill{1,1,0,3,0,1,0};
    uint32_t points = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_unlock(skill, 1, points));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, game_activate(skill, 0));
    skill.unlocked = 1;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, game_activate(skill, UINT64_MAX));
    FT_ASSERT_EQ(1U, skill.charges);
    return (1);
}
