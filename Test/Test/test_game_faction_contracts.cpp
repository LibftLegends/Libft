#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Faction/faction.hpp"

FT_TEST(test_game_faction_direction)
{
    ft_faction_link links[2] = {{1,2,-3},{2,1,1}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_standing(links, 2, 1, 2, 2, 0));
    FT_ASSERT_EQ(1, links[1].standing);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_standing(links, 2, 2, 1, -3, 1));
    FT_ASSERT_EQ(-4, links[0].standing);
    FT_ASSERT_EQ(-2, links[1].standing);
    return (1);
}

FT_TEST(test_game_faction_atomic)
{
    ft_faction_link links[2] = {{1,2,0},{2,1,INT32_MAX}};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, game_standing(links, 1, 1, 2, 1, 1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, game_standing(links, 2, 1, 2, 1, 1));
    FT_ASSERT_EQ(0, links[0].standing);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_standing(links, 2, 1, 1, 1, 1));
    return (1);
}
