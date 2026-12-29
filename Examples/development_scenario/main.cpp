#include "../../Modules/Development/Scenario/scenario_file.hpp"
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

struct options
{
    const char *path = nullptr;
    const char *fault = "";
    uint64_t seed = 42U;
    ft_bool seeded = FT_FALSE;
    ft_bool json = FT_FALSE;
};

static ft_bool parse_options(int count, char **arguments, options &settings) noexcept
{
    if (count < 4 || std::strcmp(arguments[1], "scenario") != 0
        || std::strcmp(arguments[2], "run") != 0)
        return (FT_FALSE);
    int32_t index = 4;

    if (std::strcmp(arguments[3], "--file") == 0)
    {
        if (index == count || !arguments[index][0] || std::strncmp(arguments[index], "--", 2U) == 0)
            return (FT_FALSE);
        settings.path = arguments[index++];
    }
    else if (std::strcmp(arguments[3], "player_cannot_walk_through_wall") != 0)
        return (FT_FALSE);
    while (index < count)
    {
        const char *option = arguments[index++];

        if (!settings.seeded && std::strcmp(option, "--seed") == 0 && index < count)
        {
            const char *text = arguments[index++];
            const char *end = text + std::strlen(text);
            const auto parsed = std::from_chars(text, end, settings.seed);

            if (parsed.ec != std::errc{} || parsed.ptr != end)
                return (FT_FALSE);
            settings.seeded = FT_TRUE;
        }
        else if (!settings.fault[0] && std::strcmp(option, "--no-wall") == 0)
            settings.fault = " --no-wall";
        else if (!settings.fault[0] && std::strcmp(option, "--no-motion") == 0)
            settings.fault = " --no-motion";
        else if (std::strcmp(option, "--json") != 0)
            return (FT_FALSE);
    }
    return (FT_TRUE);
}

static int32_t load_file(const char *path, ft_scenario_storage &storage,
    ft_scenario &scenario, uint32_t &line) noexcept
{
    const ft_scenario_binding actions[] = {{"move_forward", 0U}};
    const ft_scenario_property properties[] = {{{"player", "position.z"}, FT_INSPECTION_REAL}};
    const ft_scenario_schema schema = {"collision_test", 60U, 1U, actions, 1U, properties, 1U};
    FILE *stream = std::fopen(path, "rb");

    if (!stream)
        return (FT_ERR_FILE_OPEN_FAILED);
    char text[FT_SCENARIO_FILE_BYTES + 1U];
    const ft_size_t length = std::fread(text, 1U, sizeof(text), stream);
    const int32_t failed = std::ferror(stream);

    if (std::fclose(stream) != 0 || failed)
        return (FT_ERR_IO);
    return (development_parse_scenario(text, length, schema, storage, scenario, line));
}

// File names appear both as JSON text and inside a shell-quoted replay command.
static void print_path(const char *path, ft_bool json, ft_bool shell) noexcept
{
    if (shell)
        std::putchar('\'');
    while (*path)
    {
        const uint32_t character = static_cast<unsigned char>(*path++);

        if (shell && character == '\'')
        {
            if (json)
                std::fputs("'\\\\''", stdout);
            else
                std::fputs("'\\''", stdout);
        }
        else if (json && character < 32U)
            std::printf("\\u%04" PRIx32, character);
        else
        {
            if (json && (character == '\\' || character == '"'))
                std::putchar('\\');
            std::putchar(static_cast<int32_t>(character));
        }
    }
    if (shell)
        std::putchar('\'');
    return ;
}

static void location(const char *path, uint32_t line, ft_bool json) noexcept
{
    if (!path)
        return ;
    if (json)
        std::fputs("\"file\":\"", stdout);
    print_path(path, json, FT_FALSE);
    if (json)
        std::printf("\",\"line\":%" PRIu32 ",", line);
    else
        std::printf(":%" PRIu32 " ", line);
    return ;
}

static void reproduce(const options &settings, const ft_scenario &fixture) noexcept
{
    if (settings.json)
        std::fputs("\"reproduce\":\"", stdout);
    else
        std::fputs("Replay with ", stdout);
    std::fputs("./build/bin/libft scenario run ", stdout);
    if (settings.path)
    {
        std::fputs("--file ", stdout);
        print_path(settings.path, settings.json, FT_TRUE);
    }
    else
        std::fputs(fixture.name, stdout);
    std::printf(" --seed %" PRIu64 "%s", fixture.config.seed, settings.fault);
    if (settings.json)
        std::fputs("\"}", stdout);
    std::putchar('\n');
    return ;
}

static int32_t run(wall_game &state, const options &settings)
{
    const ft_scenario_action actions[] = {{0U, 0U, FT_TRUE}, {120U, 0U, FT_FALSE}};
    const ft_scenario_check checks[] = {
        {19U, {"player", "position.z"}, position(1.0), position(1.0)},
        {120U, {"player", "position.z"}, position(4.49), position(4.5)}};
    ft_scenario fixture = {FT_SCENARIO_VERSION, "player_cannot_walk_through_wall",
        "collision_test", {60U, settings.seed, 1U}, 121U, actions, 2U, checks, 2U};
    ft_scenario_storage storage;
    const ft_bool json = settings.json;

    if (settings.path)
    {
        uint32_t line = 0U;
        const int32_t error = load_file(settings.path, storage, fixture, line);

        if (error != FT_ERR_SUCCESS)
        {
            if (json)
                std::fputs("{\"schema_version\":1,\"code\":\"SCENARIO_LOAD_FAILED\",", stdout);
            location(settings.path, line, json);
            if (json)
                std::printf("\"error\":%" PRId32 "}\n", error);
            else
                std::printf("Scenario load failed (%" PRId32 ")\n", error);
            return (1);
        }
        if (settings.seeded)
            fixture.config.seed = settings.seed;
    }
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
                fixture.config.seed, result.completed_ticks, result.passed_checks);
        else
            std::printf("%s passed at seed %" PRIu64 " (%" PRIu64 " checks)\n",
                fixture.name, fixture.config.seed, result.passed_checks);
        return (0);
    }
    if (!result.failed_check || result.actual.kind != FT_INSPECTION_REAL)
    {
        if (json)
            std::printf("{\"schema_version\":1,\"code\":\"RUN_ERROR\",\"error\":%" PRId32 "}\n", status);
        else
            std::printf("Simulation error %" PRId32 "\n", status);
        return (1);
    }
    const ft_scenario_check &check = *result.failed_check;

    if (json)
        std::fputs("{\"schema_version\":1,\"code\":\"SCENARIO_RANGE_FAILED\",", stdout);
    if (settings.path)
        location(settings.path, storage.check_lines[result.passed_checks], json);
    if (json)
        std::printf("\"tick\":%" PRIu64 ",\"entity\":\"%s\",\"property\":\"%s\","
            "\"expected\":{\"minimum\":%.17g,\"maximum\":%.17g},\"actual\":%.17g,",
            check.tick, check.query.entity, check.query.property,
            check.minimum.real_value, check.maximum.real_value, result.actual.real_value);
    else
        std::printf("Tick %" PRIu64 " %s.%s expected [%.17g, %.17g], got %.17g\n",
            check.tick, check.query.entity, check.query.property,
            check.minimum.real_value, check.maximum.real_value, result.actual.real_value);
    reproduce(settings, fixture);
    return (1);
}

static int32_t execute(int count, char **arguments)
{
    options settings;
    int32_t index = 1;

    while (index < count)
    {
        if (std::strcmp(arguments[index], "--json") == 0)
            settings.json = FT_TRUE;
        ++index;
    }
    if (!parse_options(count, arguments, settings))
    {
        if (settings.json)
            std::puts("{\"schema_version\":1,\"code\":\"USAGE\"}");
        else
            std::puts("Usage: libft scenario run (player_cannot_walk_through_wall | --file PATH)"
                " [--seed N] [--json] [--no-wall|--no-motion]");
        return (2);
    }
    geometry_aabb3 wall;
    wall_game state = {{}, &wall, 1U, 5.0, {}};

    if (wall.minimum.initialize(-500.0, -200.0, 500.0) != FT_ERR_SUCCESS
        || wall.maximum.initialize(500.0, 200.0, 510.0) != FT_ERR_SUCCESS)
        return (1);
    if (std::strcmp(settings.fault, " --no-wall") == 0)
        state.wall_count = 0U;
    else if (std::strcmp(settings.fault, " --no-motion") == 0)
        state.speed = 0.0;
    return (run(state, settings));
}

int main(int count, char **arguments)
{
    const int32_t status = execute(count, arguments);

    if (std::fflush(stdout) != 0 || std::ferror(stdout))
        return (1);
    return (status);
}
