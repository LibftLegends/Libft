#include "game.hpp"
#include <charconv>
#include <cinttypes>
#include <cstdio>
#include <cstring>

static uint64_t steer(const lantern_game &game, uint64_t scene)
{
    if (scene == MENU_SCENE)
        return (1ULL << ACCEPT);
    uint64_t actions = 0U;

    if (game.player.x < game.target.x)
        actions |= 1ULL << RIGHT;
    if (game.player.x > game.target.x)
        actions |= 1ULL << LEFT;
    if (game.player.y < game.target.y)
        actions |= 1ULL << DOWN;
    if (game.player.y > game.target.y)
        actions |= 1ULL << UP;
    return (actions);
}

static int32_t run(uint64_t seed, uint64_t ticks, ft_bool json)
{
    ft_renderer renderer;
    lantern_game game = {};
    ft_scene_manager scenes;
    ft_input input;
    ft_simulation simulation;

    game.renderer = &renderer;
    if (renderer.initialize({LABEL_CANVAS, LABEL_CANVAS, LABEL_CANVAS}) != FT_ERR_SUCCESS
        || lantern_start(game, scenes, input, simulation, seed) != FT_ERR_SUCCESS)
        return (1);
    uint64_t index = 0U;

    while (index < ticks)
    {
        if (lantern_sample(input, steer(game, scenes.active_id())) != FT_ERR_SUCCESS
            || input.submit(simulation) != FT_ERR_SUCCESS || simulation.step() != FT_ERR_SUCCESS
            || scenes.present() != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    if (json)
        std::printf("{\"schema_version\":1,\"code\":\"OK\",\"seed\":%" PRIu64
            ",\"ticks\":%" PRIu64 ",\"wins\":%" PRIu32 ",\"scene\":%" PRIu64
            ",\"player\":[%" PRId32 ",%" PRId32 "]}\n", seed, simulation.completed_ticks(),
            game.wins, scenes.active_id(), game.player.x, game.player.y);
    else
        std::printf("Lanterns completed %" PRIu64 " ticks with %" PRIu32 " wins\n",
            simulation.completed_ticks(), game.wins);
    return (0);
}

static ft_bool number(const char *text, uint64_t &value)
{
    const char *end = text + std::strlen(text);
    const auto parsed = std::from_chars(text, end, value);

    return (parsed.ec == std::errc{} && parsed.ptr == end);
}

int main(int count, char **arguments)
{
    uint64_t seed = 42U;
    uint64_t ticks = 10000U;
    ft_bool json = FT_FALSE;
    ft_bool valid = count >= 3 && std::strcmp(arguments[1], "run") == 0
        && std::strcmp(arguments[2], "--headless") == 0;
    int32_t index = 1;

    while (index < count)
    {
        if (std::strcmp(arguments[index], "--json") == 0)
            json = FT_TRUE;
        ++index;
    }
    index = 3;
    while (valid && index < count)
    {
        const char *option = arguments[index++];

        if (std::strcmp(option, "--seed") == 0 && index < count)
            valid = number(arguments[index++], seed);
        else if (std::strcmp(option, "--ticks") == 0 && index < count)
            valid = number(arguments[index++], ticks) && ticks > 0U;
        else if (std::strcmp(option, "--json") != 0)
            valid = FT_FALSE;
    }
    if (valid)
    {
        const int32_t status = run(seed, ticks, json);

        if (status != 0 && json)
            std::puts("{\"schema_version\":1,\"code\":\"RUN_ERROR\"}");
        return (status);
    }
    if (json)
        std::puts("{\"schema_version\":1,\"code\":\"USAGE\"}");
    else
        std::puts("Usage: lanterns run --headless [--ticks N] [--seed N] [--json]");
    return (2);
}
