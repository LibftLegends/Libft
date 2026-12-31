#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Combat2D/combat2d.hpp"
#include <limits>

FT_TEST(test_game_combat2d_immunity)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(2U, actor.health);
    FT_ASSERT_EQ(3U, hit.damage);
    FT_ASSERT_DOUBLE_EQ(-2.0, actor.vx);
    FT_ASSERT_DOUBLE_EQ(1.0, actor.vy);
    combat2d_tick(actor);
    ++attack.id;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(0U, hit.damage);
    combat2d_tick(actor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(2U, hit.damage);
    FT_ASSERT(hit.defeated);
    FT_ASSERT_EQ(0U, actor.health);
    return (1);
}

FT_TEST(test_game_combat2d_repeat)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    attack.immunity = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(0U, hit.damage);
    FT_ASSERT_EQ(2U, actor.health);
    return (1);
}

FT_TEST(test_game_combat2d_touch)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    actor.hurtbox.x = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(0U, hit.damage);
    FT_ASSERT_EQ(5U, actor.health);
    return (1);
}

FT_TEST(test_game_combat2d_dead)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    actor.health = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(0U, hit.damage);
    FT_ASSERT(!hit.defeated);
    return (1);
}

FT_TEST(test_game_combat2d_id)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    attack.id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(99U, hit.damage);
    FT_ASSERT_EQ(5U, actor.health);
    return (1);
}

FT_TEST(test_game_combat2d_damage)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    attack.damage = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(99U, hit.damage);
    FT_ASSERT_EQ(5U, actor.health);
    return (1);
}

FT_TEST(test_game_combat2d_hitbox)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    attack.hitbox.width = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(99U, hit.damage);
    FT_ASSERT_EQ(5U, actor.health);
    return (1);
}

FT_TEST(test_game_combat2d_hurtbox)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    actor.hurtbox.height = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(99U, hit.damage);
    FT_ASSERT_EQ(5U, actor.health);
    return (1);
}

FT_TEST(test_game_combat2d_force)
{
    ft_fighter actor = {{1, 0, 3, 3}, 5U};
    ft_strike attack = {{0, 0, 2, 2}, 12U, 3U, 2U, -2, 1};
    ft_hit_result hit = {99U, FT_FALSE};
    attack.knockback_x = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, combat2d_hit(actor, attack, hit));
    FT_ASSERT_EQ(99U, hit.damage);
    FT_ASSERT_EQ(5U, actor.health);
    return (1);
}
