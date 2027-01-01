#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Discovery/discovery.hpp"

FT_TEST(test_game_discovery_boundaries)
{
    uint64_t words[2]{};
    ft_exploration map{words,2,33,3};
    ft_bool first = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_discover(map, 30, 1, first));
    FT_ASSERT_EQ(1, first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_discover(map, 30, 1, first));
    FT_ASSERT_EQ(0, first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_discover(map, 31, 1, first));
    FT_ASSERT_EQ(UINT64_C(1) << 63, words[0]);
    FT_ASSERT_EQ(1U, words[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_known(map, 0, 0, first));
    FT_ASSERT_EQ(0, first);
    return (1);
}

FT_TEST(test_game_discovery_short_map)
{
    uint64_t word = 0;
    ft_bool first = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_discover({&word,1,65,1}, 0, 0, first));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, game_discover({&word,1,64,1}, 64, 0, first));
    FT_ASSERT_EQ(0U, word);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, game_known({&word,1,64,1}, 0, 1, first));
    return (1);
}
