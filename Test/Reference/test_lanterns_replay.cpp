// A second binding for the same file codec, using the real Lanterns scene callbacks.
#include "../../Examples/lanterns/game.hpp"
#include "../../Modules/Development/Replay/replay.hpp"

namespace
{
struct session
{
    lantern_game game{};
    ft_scene_manager scenes;
    ft_input input;
    ft_simulation clock;
};

constexpr ft_replay_field FIELDS[] = {
    {"game", "scene", FIELD_SCENE, 0U},
    {"player", "x", 152U, 0U},
    {"player", "y", 82U, 0U},
    {"target", "x", 152U, 0U},
    {"target", "y", 82U, 0U},
    {"player", "collected", 3U, 0U},
    {"player", "wins", UINT32_MAX, 0U},
    {"game", "exiting", 1U, 0U},
    {"menu", "exit_selected", 1U, 0U}
};

static int32_t capture(const void *context, uint64_t *words) noexcept
{
    const session &run = *static_cast<const session *>(context);
    const lantern_game &game = run.game;

    words[0] = run.scenes.active_id();
    words[1] = static_cast<uint64_t>(game.player.x);
    words[2] = static_cast<uint64_t>(game.player.y);
    words[3] = static_cast<uint64_t>(game.target.x);
    words[4] = static_cast<uint64_t>(game.target.y);
    words[5] = game.collected;
    words[6] = game.wins;
    words[7] = game.exiting;
    words[8] = game.exit_selected;
    return (FT_ERR_SUCCESS);
}

static int32_t restore(void *context, const uint64_t *words) noexcept
{
    session &run = *static_cast<session *>(context);
    lantern_game &game = run.game;

    if (words[0] != MENU_SCENE && words[0] != FIELD_SCENE)
        return (FT_ERR_INVALID_ARGUMENT);
    if (run.scenes.active_id() != words[0])
    {
        int32_t status = run.scenes.request(words[0]);

        if (status == FT_ERR_SUCCESS)
            status = run.scenes.commit();
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    game.player = {static_cast<int32_t>(words[1]), static_cast<int32_t>(words[2])};
    game.target = {static_cast<int32_t>(words[3]), static_cast<int32_t>(words[4])};
    game.collected = static_cast<uint32_t>(words[5]);
    game.wins = static_cast<uint32_t>(words[6]);
    game.exiting = static_cast<ft_bool>(words[7]);
    game.exit_selected = static_cast<ft_bool>(words[8]);
    return (FT_ERR_SUCCESS);
}

static ft_replay_game binding(session &run) noexcept
{
    return (ft_replay_game{2U, 1U, (1ULL << ACTION_COUNT) - 1U,
        FIELDS, sizeof(FIELDS) / sizeof(FIELDS[0]), 0U, &run, capture, restore});
}

static ft_bool record(FILE *file) noexcept
{
    session run;
    const ft_replay_game game = binding(run);
    const uint64_t play = 1ULL << CLICK_PLAY;
    const uint64_t right = 1ULL << RIGHT;
    const uint64_t back = 1ULL << BACK;
    const uint64_t exit_action = 1ULL << CLICK_EXIT;

    if (lantern_start(run.game, run.scenes, run.input, run.clock, 42U) != FT_ERR_SUCCESS
        || run.clock.submit({0U, play, play}) != FT_ERR_SUCCESS
        || run.clock.step() != FT_ERR_SUCCESS || run.scenes.active_id() != FIELD_SCENE
        || development_replay_begin(file, run.clock, game) != FT_ERR_SUCCESS
        || development_replay_step(file, run.clock, game, {right, right, 0U}) != FT_ERR_SUCCESS
        || run.game.player.x != 81
        || development_replay_step(file, run.clock, game, {0U, back, right}) != FT_ERR_SUCCESS
        || run.scenes.active_id() != MENU_SCENE
        || development_replay_step(file, run.clock, game, {0U, exit_action, exit_action})
            != FT_ERR_SUCCESS || !run.game.exiting)
        return (FT_FALSE);
    return (development_replay_finish(file, run.clock, game) == FT_ERR_SUCCESS);
}

static ft_bool verify(FILE *file) noexcept
{
    session run;
    ft_replay_difference difference = {};

    return (lantern_start(run.game, run.scenes, run.input, run.clock, 42U) == FT_ERR_SUCCESS
        && development_replay_verify(file, run.clock, binding(run), difference) == FT_ERR_SUCCESS
        && run.clock.completed_ticks() == 4U && run.game.player.x == 81
        && run.game.exiting && run.game.exit_selected && run.scenes.active_id() == MENU_SCENE);
}
}

int main()
{
    FILE *file = std::tmpfile();

    if (!file)
        return (2);
    const ft_bool written = record(file);

    std::rewind(file);
    const ft_bool matched = written && verify(file);

    if (std::fclose(file) != 0 || !matched)
        return (1);
    return (0);
}
