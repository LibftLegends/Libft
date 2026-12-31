#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Checkpoint/checkpoint.hpp"

FT_TEST(test_game_checkpoint_respawn)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_restore(saved, session, player, health, progress));
    FT_ASSERT_EQ(1U, session.location.room);
    FT_ASSERT_EQ(2U, session.location.spawn);
    FT_ASSERT_DOUBLE_EQ(10.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(10.0, player.body.y);
    FT_ASSERT_DOUBLE_EQ(4.0, player.body.width);
    FT_ASSERT_DOUBLE_EQ(0.0, player.vx);
    FT_ASSERT_DOUBLE_EQ(0.0, player.vy);
    FT_ASSERT_EQ(0U, player.grace);
    FT_ASSERT_EQ(0U, player.buffer);
    FT_ASSERT(!player.climbing && !player.grounded);
    FT_ASSERT_EQ(7U, health);
    FT_ASSERT_EQ(UINT64_MAX, progress);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, checkpoint_save(session, 1U, 0U, 0U, saved));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, checkpoint_save(session, 99U, 1U, 0U, saved));
    FT_ASSERT_EQ(7U, saved.health);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_restore(saved, session, player, health, progress));
    return (1);
}

FT_TEST(test_game_checkpoint_stale)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    ++saved.revision;
    FT_ASSERT(checkpoint_restore(saved, session, player, health, progress) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_DOUBLE_EQ(1.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(2.0, player.vx);
    FT_ASSERT_EQ(0U, health);
    FT_ASSERT_EQ(42U, progress);
    return (1);
}

FT_TEST(test_game_checkpoint_wrong_level)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    ++saved.level;
    FT_ASSERT(checkpoint_restore(saved, session, player, health, progress) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_DOUBLE_EQ(1.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(2.0, player.vx);
    FT_ASSERT_EQ(0U, health);
    FT_ASSERT_EQ(42U, progress);
    return (1);
}

FT_TEST(test_game_checkpoint_missing_room)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    saved.room = 9U;
    FT_ASSERT(checkpoint_restore(saved, session, player, health, progress) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_DOUBLE_EQ(1.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(2.0, player.vx);
    FT_ASSERT_EQ(0U, health);
    FT_ASSERT_EQ(42U, progress);
    return (1);
}

FT_TEST(test_game_checkpoint_missing_spawn)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    saved.spawn = 9U;
    FT_ASSERT(checkpoint_restore(saved, session, player, health, progress) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_DOUBLE_EQ(1.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(2.0, player.vx);
    FT_ASSERT_EQ(0U, health);
    FT_ASSERT_EQ(42U, progress);
    return (1);
}

FT_TEST(test_game_checkpoint_health)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    saved.health = 0U;
    FT_ASSERT(checkpoint_restore(saved, session, player, health, progress) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_DOUBLE_EQ(1.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(2.0, player.vx);
    FT_ASSERT_EQ(0U, health);
    FT_ASSERT_EQ(42U, progress);
    return (1);
}

FT_TEST(test_game_checkpoint_width)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    player.body.width = 7;
    FT_ASSERT(checkpoint_restore(saved, session, player, health, progress) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_DOUBLE_EQ(1.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(2.0, player.vx);
    FT_ASSERT_EQ(0U, health);
    FT_ASSERT_EQ(42U, progress);
    return (1);
}

FT_TEST(test_game_checkpoint_negative)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    ft_checkpoint saved = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, checkpoint_save(session, 2U, 7U, UINT64_MAX, saved));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    ft_platformer player = {{1, 2, 4, 4}, 2, 3, 4U, 5U, FT_TRUE, FT_TRUE};
    uint32_t health = 0U;
    uint64_t progress = 42U;
    player.body.height = -1;
    FT_ASSERT(checkpoint_restore(saved, session, player, health, progress) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_DOUBLE_EQ(1.0, player.body.x);
    FT_ASSERT_DOUBLE_EQ(2.0, player.vx);
    FT_ASSERT_EQ(0U, health);
    FT_ASSERT_EQ(42U, progress);
    return (1);
}
