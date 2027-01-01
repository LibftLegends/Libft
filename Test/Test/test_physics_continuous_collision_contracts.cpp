#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/ContinuousCollision/continuous_collision.hpp"

FT_TEST(test_physics_continuous_collision_additional_boundaries)
{
    ft_collision_tile tile{{0,5,1,1},FT_TILE_SOLID};
    ft_sweep_hit hit{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sweep_tiles({0,0,1,1},0,10,&tile,1,hit));
    FT_ASSERT_EQ(-1, hit.normal_y);
    FT_ASSERT_EQ(0, hit.normal_x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sweep_tiles({2,0,1,1},0,10,&tile,1,hit));
    FT_ASSERT_EQ(SIZE_MAX, hit.index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sweep_tiles({0,5,1,1},0,10,&tile,1,hit));
    FT_ASSERT_EQ(0U, hit.index);
    FT_ASSERT_EQ(0, hit.normal_y);
    tile.box.width = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sweep_tiles({0,5,1,1},0,10,&tile,1,hit));
    return (1);
}

FT_TEST(test_physics_continuous_collision_fast)
{
    ft_collision_tile tiles[2] = {{{90,0,1,1},FT_TILE_SOLID},{{50,0,1,1},FT_TILE_PLATFORM,-20,0}};
    ft_sweep_hit hit{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sweep_tiles({0,0,2,1},100,0,tiles,2,hit));
    FT_ASSERT_EQ(1U, hit.index);
    FT_ASSERT_EQ(1, (hit.fraction > 0.399 && hit.fraction < 0.401));
    FT_ASSERT_EQ(-1, hit.normal_x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sweep_tiles({0,0,2,1},100,0,nullptr,0,hit));
    FT_ASSERT_EQ(SIZE_MAX, hit.index);
    return (1);
}

FT_TEST(test_physics_continuous_collision_away)
{
    ft_collision_tile tile{{1,0,1,1},FT_TILE_SOLID};
    ft_sweep_hit hit{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sweep_tiles({0,0,1,1},-1,0,&tile,1,hit));
    FT_ASSERT_EQ(SIZE_MAX, hit.index);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sweep_tiles({0,0,1,1},1,0,&tile,1,hit));
    FT_ASSERT_EQ(0U, hit.index);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sweep_tiles({},1,0,&tile,1,hit));
    FT_ASSERT_EQ(0U, hit.index);
    return (1);
}
