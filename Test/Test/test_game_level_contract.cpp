#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Level/level.hpp"

FT_TEST(test_game_level_transition)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    FT_ASSERT(level_current(session) == rooms);
    FT_ASSERT_EQ(3, session.location.position.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 5U));
    FT_ASSERT(level_current(session) == rooms + 1);
    FT_ASSERT_EQ(10, session.location.position.x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, level_transition(session, 5U));
    FT_ASSERT_EQ(2U, session.location.room);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_transition(session, 6U));
    FT_ASSERT_EQ(1U, session.location.room);
    session = {};
    FT_ASSERT(level_current(session) == nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, level_transition(session, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 2U, 1U, session));
    return (1);
}

FT_TEST(test_game_level_entry)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, level_enter(session, 2U, 99U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, level_enter(session, 3U, 1U));
    FT_ASSERT_EQ(1U, session.location.room);
    FT_ASSERT_EQ(1U, session.location.spawn);
    return (1);
}

FT_TEST(test_game_level_offscreen)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    uint32_t cells[] = {0, 1, 2};
    ft_tile_definition tile = {{0, 0, 1, 1}};
    ft_tile_layer layer = {cells, 3U, {3, 1}};
    ft_tilemap map = {{1, 1}, &tile, 1U, &layer, 1U};
    rooms[1].map = &map;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, level_load(level, 1U, 1U, session));
    FT_ASSERT(level_current(session) == nullptr);
    cells[2] = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, level_load(level, 1U, 1U, session));
    return (1);
}

FT_TEST(test_game_level_room_duplicate)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    rooms[1].id = 1U;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_room_zero)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    rooms[1].id = 0U;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_bounds)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    rooms[1].bounds.x = INT32_MAX;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_point)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    points[1].position.x = 16;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_spawn_duplicate)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    points[1].id = 1U;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_exit_duplicate)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    doors[1].id = 5U;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_broken)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    doors[0].room = 3U;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_bad_destination)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    doors[0].spawn = 0U;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_missing_points)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    rooms[1].spawns = nullptr;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_missing_doors)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    rooms[1].exits = nullptr;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_missing_rooms)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    level.rooms = nullptr;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_bad_count)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    level.count = SIZE_MAX;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}

FT_TEST(test_game_level_revision)
{
    ft_level_spawn points[] = {{1U, {3, 4}}, {2U, {10, 10}}};
    ft_level_exit doors[] = {{5U, 2U, 2U}, {6U, 1U, 1U}};
    ft_level_room rooms[] = {{1U, {0, 0, 16, 16}, points, 2U, doors, 2U},
        {2U, {0, 0, 16, 16}, points, 2U, doors + 1, 1U}};
    ft_level level = {9U, 1U, rooms, 2U};
    ft_level_session session = {};
    level.revision = 0U;
    session.location.room = 42U;
    FT_ASSERT(level_load(level, 1U, 1U, session) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(42U, session.location.room);
    return (1);
}
