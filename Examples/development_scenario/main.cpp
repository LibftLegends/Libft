#include "../../Modules/Development/Scenario/scenario.hpp"
#include "../../Modules/Physics/Character/character.hpp"
#include <charconv>
#include <cinttypes>
#include <cstdio>
#include <cstring>

struct wall_game
{
    ft_physics_body player;
    const geometry_aabb3 *wall;
    ft_size_t wall_count;
    double speed;
    ft_physics_vector displacement;
};

static int32_t setup(void *context, const char *scene, const ft_simulation_config &) noexcept
{
    if (std::strcmp(scene, "collision_test") != 0)
        return (FT_ERR_NOT_FOUND);
    wall_game &game = *static_cast<wall_game *>(context);

    // Keep gameplay units in centimeters. The inspector reports meters.
    game.player = {{}, {50.0, 100.0, 50.0}};
    game.displacement = {};
    return (FT_ERR_SUCCESS);
}

static int32_t move_player(void *context, const ft_simulation_tick &tick) noexcept
{
    wall_game &game = *static_cast<wall_game *>(context);

    game.displacement = {};
    if (tick.actions.held & 1U)
        game.displacement.z = game.speed;
    return (FT_ERR_SUCCESS);
}

static int32_t resolve_motion(void *context, const ft_simulation_tick &) noexcept
{
    wall_game &game = *static_cast<wall_game *>(context);
    ft_character_motion motion = {};
    const int32_t status = physics_move_character(game.player, game.displacement,
        game.wall, game.wall_count, motion);

    if (status == FT_ERR_SUCCESS)
        game.player.center = motion.center;
    return (status);
}

static int32_t query_player(const void *context, const ft_inspection_query &query,
    ft_inspection_value &value) noexcept
{
    if (std::strcmp(query.entity, "player") != 0 || std::strcmp(query.property, "position.z") != 0)
        return (FT_ERR_NOT_FOUND);
    value.kind = FT_INSPECTION_REAL;
    value.real_value = static_cast<const wall_game *>(context)->player.center.z / 100.0;
    return (FT_ERR_SUCCESS);
}

static ft_inspection_value position(double meters) noexcept
{
    ft_inspection_value value = {};

    value.kind = FT_INSPECTION_REAL;
    value.real_value = meters;
    return (value);
}

static int32_t run(wall_game &state, uint64_t seed, ft_bool json, const char *fault)
{
    const ft_scenario_action actions[] = {{0U, 0U, FT_TRUE}, {120U, 0U, FT_FALSE}};
    const ft_scenario_check checks[] = {
        {19U, {"player", "position.z"}, position(1.0), position(1.0)},
        {120U, {"player", "position.z"}, position(4.49), position(4.5)}};
    const ft_scenario fixture = {FT_SCENARIO_VERSION, "player_cannot_walk_through_wall",
        "collision_test", {60U, seed, 1U}, 121U, actions, 2U, checks, 2U};
    ft_scenario_game game = {};
    ft_scenario_result result = {};

    game.context = &state;
    game.setup = setup;
    game.callbacks.update = move_player;
    game.callbacks.physics = resolve_motion;
    game.source = {query_player, &state};
    game.supported_actions = 1U;
    const int32_t status = development_run_scenario(fixture, game, result);

    if (status == FT_ERR_SUCCESS)
    {
        if (json)
            std::printf("{\"schema_version\":1,\"code\":\"OK\",\"seed\":%" PRIu64
                ",\"ticks\":%" PRIu64 ",\"checks\":%" PRIu64 "}\n",
                seed, result.completed_ticks, result.passed_checks);
        else
            std::printf("%s passed at seed %" PRIu64 " (%" PRIu64 " checks)\n",
                fixture.name, seed, result.passed_checks);
        return (0);
    }
    if (result.failed_check == nullptr || result.actual.kind != FT_INSPECTION_REAL)
    {
        if (json)
            std::printf("{\"schema_version\":1,\"code\":\"RUN_ERROR\",\"status\":%" PRId32 "}\n", status);
        else
            std::printf("Simulation error %" PRId32 "\n", status);
        return (1);
    }
    const ft_scenario_check &check = *result.failed_check;
    const char *format = "Tick %" PRIu64 " %s.%s expected [%.2f, %.2f], got %.2f\n"
        "Replay with ./build/bin/libft scenario run %s --seed %" PRIu64 "%s\n";

    if (json)
        format = "{\"schema_version\":1,\"code\":\"SCENARIO_RANGE_FAILED\",\"tick\":%" PRIu64
            ",\"entity\":\"%s\",\"property\":\"%s\",\"expected\":{\"minimum\":%.2f,\"maximum\":%.2f},"
            "\"actual\":%.2f,\"reproduce\":\"./build/bin/libft scenario run %s --seed %" PRIu64 "%s\"}\n";
    std::printf(format, check.tick, check.query.entity, check.query.property,
        check.minimum.real_value, check.maximum.real_value, result.actual.real_value,
        fixture.name, seed, fault);
    return (1);
}

int main(int count, char **arguments)
{
    geometry_aabb3 wall;
    wall_game state = {{}, &wall, 1U, 5.0, {}};
    ft_bool json = FT_FALSE;
    ft_bool seeded = FT_FALSE;
    uint64_t seed = 42U;
    const char *fault = "";
    int32_t index = 1;

    if (wall.minimum.initialize(-500.0, -200.0, 500.0) != FT_ERR_SUCCESS
        || wall.maximum.initialize(500.0, 200.0, 510.0) != FT_ERR_SUCCESS)
        return (1);
    while (index < count)
    {
        if (std::strcmp(arguments[index], "--json") == 0)
            json = FT_TRUE;
        ++index;
    }
    index = 4;
    if (count >= 4 && std::strcmp(arguments[1], "scenario") == 0
        && std::strcmp(arguments[2], "run") == 0
        && std::strcmp(arguments[3], "player_cannot_walk_through_wall") == 0)
    {
        while (index < count)
        {
            const char *option = arguments[index++];

            if (!seeded && std::strcmp(option, "--seed") == 0 && index < count)
            {
                const char *number = arguments[index++];
                const char *end = number + std::strlen(number);
                const auto parsed = std::from_chars(number, end, seed);

                if (parsed.ec != std::errc{} || parsed.ptr != end)
                    break ;
                seeded = FT_TRUE;
            }
            else if (!fault[0] && std::strcmp(option, "--no-wall") == 0)
            {
                state.wall_count = 0U;
                fault = " --no-wall";
            }
            else if (!fault[0] && std::strcmp(option, "--no-motion") == 0)
            {
                state.speed = 0.0;
                fault = " --no-motion";
            }
            else if (std::strcmp(option, "--json") != 0)
                break ;
            if (index == count)
                return (run(state, seed, json, fault));
        }
        if (count == 4)
            return (run(state, seed, json, fault));
    }
    if (json)
        std::puts("{\"schema_version\":1,\"code\":\"USAGE\"}");
    else
        std::puts("Usage: libft scenario run player_cannot_walk_through_wall [--seed N] [--json] [--no-wall|--no-motion]");
    return (2);
}
