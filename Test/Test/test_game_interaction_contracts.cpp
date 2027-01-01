#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Interaction/interaction.hpp"

FT_TEST(test_game_interaction_additional_boundaries)
{
    ft_size_t result = 9;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_interaction(nullptr,1,0,result));
    FT_ASSERT_EQ(9U, result);
    return (1);
}

FT_TEST(test_game_interaction_selection)
{
    ft_interaction options[3] = {{8,1,2,3,7,7},{7,0,0,3,8,8},{9,2,0,4,0,1}};
    ft_size_t index = 9;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_interaction(options, 3, 1, index));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_interaction(options, 3, 3, index));
    FT_ASSERT_EQ(2U, index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_interaction(options, 3, 0, index));
    FT_ASSERT_EQ(1U, index);
    return (1);
}

FT_TEST(test_game_interaction_invalid)
{
    ft_interaction option{1,1,1,0,2,1};
    ft_size_t index = 7;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_interaction(&option, 1, 0, index));
    option.required = 0;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, game_interaction(&option, 1, 0, index));
    FT_ASSERT_EQ(7U, index);
    return (1);
}
