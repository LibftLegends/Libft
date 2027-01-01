#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Utility/utility.hpp"

FT_TEST(test_ai_utility_incumbent)
{
    ft_ai_option options[2] = {{{1,0,0,0},0,1},{{0,0,2,0},1,1}};
    ft_ai_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_prioritize({10,0,5,0}, options, 2, SIZE_MAX, 0, choice));
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(11, choice.score);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_prioritize({10,0,5,0}, options, 2, 0, 1, choice));
    FT_ASSERT_EQ(0U, choice.index);
    options[0].available = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_prioritize({10,0,5,0}, options, 2, 0, 100, choice));
    FT_ASSERT_EQ(1U, choice.index);
    return (1);
}

FT_TEST(test_ai_utility_overflow)
{
    ft_ai_option option{{INT32_MAX,0,0,0},0,1};
    ft_ai_choice choice{7,9};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_prioritize({2,0,0,0}, &option, 1, SIZE_MAX, 0, choice));
    FT_ASSERT_EQ(9, choice.score);
    option.available = 0;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_prioritize({}, &option, 1, SIZE_MAX, 0, choice));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_prioritize({}, nullptr, 1, SIZE_MAX, 0, choice));
    FT_ASSERT_EQ(7U, choice.index);
    return (1);
}
