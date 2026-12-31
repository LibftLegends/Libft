#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Projectile/projectile.hpp"
#include <limits>

FT_TEST(test_game_projectile_fast)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_EQ(1U, hit.target);
    FT_ASSERT_DOUBLE_EQ(0.25, hit.fraction);
    FT_ASSERT_DOUBLE_EQ(25.0, shot.body.x);
    FT_ASSERT_EQ(-1, hit.normal_x);
    FT_ASSERT_EQ(0U, shot.ticks);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, projectile_step(shot, targets, 2U, hit));
    return (1);
}

FT_TEST(test_game_projectile_trajectory)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    shot.vx = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_EQ(SIZE_MAX, hit.target);
    FT_ASSERT_DOUBLE_EQ(2.0, shot.vy);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_DOUBLE_EQ(2.0, shot.body.y);
    FT_ASSERT_EQ(0U, shot.ticks);
    return (1);
}

FT_TEST(test_game_projectile_corner)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    shot.vy = 100;
    targets[0].y = 80;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_EQ(-1, hit.normal_x);
    FT_ASSERT_EQ(-1, hit.normal_y);
    return (1);
}

FT_TEST(test_game_projectile_left)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    shot.body.x = 100;
    shot.vx = -100;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_DOUBLE_EQ(81.0, shot.body.x);
    FT_ASSERT_EQ(1, hit.normal_x);
    return (1);
}

FT_TEST(test_game_projectile_tie)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    targets[1] = targets[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_EQ(0U, hit.target);
    return (1);
}

FT_TEST(test_game_projectile_start)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    targets[1] = shot.body;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_DOUBLE_EQ(0.0, hit.fraction);
    return (1);
}

FT_TEST(test_game_projectile_edge)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    shot.body.y = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, projectile_step(shot, targets, 2U, hit));
    FT_ASSERT_EQ(SIZE_MAX, hit.target);
    return (1);
}

FT_TEST(test_game_projectile_nan)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    shot.gravity = std::numeric_limits<double>::quiet_NaN();
    hit.target = 9U;
    FT_ASSERT(projectile_step(shot, targets, 2U, hit) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9U, hit.target);
    FT_ASSERT_EQ(2U, shot.ticks);
    return (1);
}

FT_TEST(test_game_projectile_invalid)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    targets[1].height = -1;
    hit.target = 9U;
    FT_ASSERT(projectile_step(shot, targets, 2U, hit) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9U, hit.target);
    FT_ASSERT_EQ(2U, shot.ticks);
    return (1);
}

FT_TEST(test_game_projectile_range)
{
    ft_projectile shot = {{0, 0, 1, 1}, 100, 0, 2, 2U};
    ft_box2d targets[] = {{80, 0, 1, 1}, {26, 0, 1, 1}};
    ft_projectile_impact hit = {};
    shot.body.x = 1e9;
    hit.target = 9U;
    FT_ASSERT(projectile_step(shot, targets, 2U, hit) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9U, hit.target);
    FT_ASSERT_EQ(2U, shot.ticks);
    return (1);
}
