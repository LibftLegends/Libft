#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Consequences/consequences.hpp"

FT_TEST(test_game_consequences_additional_boundaries)
{
    ft_outcome result{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_apply_choice(result,0,nullptr,0));
    return (1);
}

FT_TEST(test_game_consequences_chain)
{
    ft_consequence rules[2] = {{4,1,2,2,1,5},{4,2,4,4,0,3}};
    ft_outcome result{1,0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_apply_choice(result, 4, rules, 2));
    FT_ASSERT_EQ(6U, result.flags);
    FT_ASSERT_EQ(8, result.reputation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, game_apply_choice(result, 4, rules, 2));
    FT_ASSERT_EQ(8, result.reputation);
    return (1);
}

FT_TEST(test_game_consequences_rollback)
{
    ft_consequence rules[2] = {{4,0,0,1,0,1},{4,1,0,2,0,INT32_MAX}};
    ft_outcome result{};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, game_apply_choice(result, 4, rules, 2));
    FT_ASSERT_EQ(0U, result.flags);
    FT_ASSERT_EQ(0, result.reputation);
    rules[1].remove = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_apply_choice(result, 4, rules, 2));
    FT_ASSERT_EQ(0U, result.flags);
    return (1);
}
