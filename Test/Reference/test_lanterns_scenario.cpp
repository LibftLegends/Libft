// Compare the six-tick file fixture with real mouse hits and keyboard input.
#include "../../Examples/lanterns/game.hpp"
#include "../../Modules/Development/Scenario/scenario_file.hpp"
#include <cstdio>
#include <cstring>

namespace
{
constexpr ft_scenario_binding ACTIONS[] = {
    {"play", CLICK_PLAY}, {"exit", CLICK_EXIT}, {"right", RIGHT}, {"back", BACK}
};
constexpr ft_scenario_property PROPERTIES[] = {
    {{"game", "scene"}, FT_INSPECTION_UNSIGNED},
    {{"game", "held"}, FT_INSPECTION_UNSIGNED},
    {{"game", "pressed"}, FT_INSPECTION_UNSIGNED},
    {{"game", "released"}, FT_INSPECTION_UNSIGNED},
    {{"game", "player.x"}, FT_INSPECTION_SIGNED},
    {{"game", "exiting"}, FT_INSPECTION_BOOLEAN}
};
constexpr ft_scenario_schema SCHEMA = {"menu", 60U, 1U, ACTIONS, 4U, PROPERTIES, 6U};

struct player
{
    ft_renderer renderer;
    lantern_game game{};
    ft_scene_manager scenes;
};

struct comparison
{
    player fixture;
    player live;
    ft_input controls;
    ft_simulation clock;
    ft_simulation_actions actions{};
    ft_bool drop_taps{};
};

static int32_t setup(void *context, const char *, const ft_simulation_config &config) noexcept
{
    auto &run = *static_cast<comparison *>(context);
    const ft_render_surface surface = {LABEL_CANVAS, LABEL_CANVAS, LABEL_CANVAS};

    run.fixture.game.renderer = &run.fixture.renderer;
    run.live.game.renderer = &run.live.renderer;
    if (run.fixture.renderer.initialize(surface) != FT_ERR_SUCCESS
        || run.live.renderer.initialize(surface) != FT_ERR_SUCCESS
        || lantern_open_menu(run.fixture.game, run.fixture.scenes) != FT_ERR_SUCCESS
        || lantern_start(run.live.game, run.live.scenes, run.controls, run.clock,
            config.seed) != FT_ERR_SUCCESS
        || run.live.scenes.present() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_STATE);
    return (FT_ERR_SUCCESS);
}

static ft_bool inject(comparison &run, uint64_t index) noexcept
{
    if (index == 0U)
        return (lantern_click(run.live.game, run.controls, {80, 34}) == FT_ERR_SUCCESS);
    if (index == 1U || index == 2U)
        return (lantern_sample(run.controls, 1ULL << RIGHT) == FT_ERR_SUCCESS);
    if (index == 3U)
        return (lantern_sample(run.controls, 1ULL << BACK) == FT_ERR_SUCCESS
            && lantern_sample(run.controls, 0U) == FT_ERR_SUCCESS);
    if (index == 5U)
        return (lantern_click(run.live.game, run.controls, {80, 56}) == FT_ERR_SUCCESS);
    return (index == 4U);
}

static int32_t update(void *context, const ft_simulation_tick &tick) noexcept
{
    auto &run = *static_cast<comparison *>(context);

    if (!inject(run, tick.index))
        return (FT_ERR_INVALID_STATE);
    const auto pending = run.controls.pending();

    if (pending.held != tick.actions.held || pending.pressed != tick.actions.pressed
        || pending.released != tick.actions.released
        || run.controls.submit(run.clock) != FT_ERR_SUCCESS
        || run.clock.advance(1U, 1U) != FT_ERR_SUCCESS
        || run.clock.completed_ticks() != tick.index
        || run.clock.step() != FT_ERR_SUCCESS
        || run.live.scenes.present() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_STATE);
    ft_simulation_tick delivered = tick;

    if (run.drop_taps)
        delivered.actions.pressed &= delivered.actions.held;
    run.actions = delivered.actions;
    return (run.fixture.scenes.update(delivered));
}

static int32_t commit(void *context, const ft_simulation_tick &) noexcept
{
    auto &run = *static_cast<comparison *>(context);
    ft_render_frame first = {};
    ft_render_frame second = {};

    if (run.fixture.scenes.commit() != FT_ERR_SUCCESS
        || run.fixture.scenes.present() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_STATE);
    // During fault injection let the fixture diagnose the first differing field.
    if (run.drop_taps)
        return (FT_ERR_SUCCESS);
    if (run.fixture.scenes.active_id() != run.live.scenes.active_id()
        || run.fixture.game.exiting != run.live.game.exiting
        || run.fixture.renderer.capture(first) != FT_ERR_SUCCESS
        || run.live.renderer.capture(second) != FT_ERR_SUCCESS
        || std::memcmp(first.pixels, second.pixels,
            LABEL_CANVAS.width * LABEL_CANVAS.height * sizeof(uint32_t)) != 0)
        return (FT_ERR_INVALID_STATE);
    return (FT_ERR_SUCCESS);
}

static int32_t read_value(const void *context, const ft_inspection_query &query,
    ft_inspection_value &value) noexcept
{
    const auto &run = *static_cast<const comparison *>(context);

    value = {};
    value.kind = FT_INSPECTION_UNSIGNED;
    if (std::strcmp(query.property, "scene") == 0)
        value.unsigned_value = run.fixture.scenes.active_id();
    else if (std::strcmp(query.property, "held") == 0)
        value.unsigned_value = run.actions.held;
    else if (std::strcmp(query.property, "pressed") == 0)
        value.unsigned_value = run.actions.pressed;
    else if (std::strcmp(query.property, "released") == 0)
        value.unsigned_value = run.actions.released;
    else if (std::strcmp(query.property, "player.x") == 0)
    {
        value.kind = FT_INSPECTION_SIGNED;
        value.signed_value = run.fixture.game.player.x;
    }
    else if (std::strcmp(query.property, "exiting") == 0)
    {
        value.kind = FT_INSPECTION_BOOLEAN;
        value.boolean_value = run.fixture.game.exiting;
    }
    else
        return (FT_ERR_NOT_FOUND);
    return (FT_ERR_SUCCESS);
}

static ft_bool verify(const ft_scenario &scenario, ft_bool drop) noexcept
{
    comparison run;
    ft_scenario_game game = {};
    ft_scenario_result result = {};

    run.drop_taps = drop;
    game.context = &run;
    game.setup = setup;
    game.callbacks.update = update;
    game.callbacks.commit = commit;
    game.source = {read_value, &run};
    game.supported_actions = (1ULL << ACTION_COUNT) - 1U;
    const int32_t status = development_run_scenario(scenario, game, result);

    if (drop)
        return (status == FT_ERR_INVALID_STATE && result.completed_ticks == 1U
            && result.failed_check == scenario.checks && result.passed_checks == 0U
            && result.actual.kind == FT_INSPECTION_UNSIGNED
            && result.actual.unsigned_value == MENU_SCENE
            && run.live.scenes.active_id() == FIELD_SCENE);
    return (status == FT_ERR_SUCCESS && result.completed_ticks == 6U
        && result.passed_checks == 16U && result.failed_check == nullptr
        && run.live.game.exiting && run.fixture.game.exiting);
}
}

int main(int count, char **arguments)
{
    if (count != 2)
        return (2);
    FILE *file = std::fopen(arguments[1], "rb");

    if (!file)
        return (2);
    char bytes[FT_SCENARIO_FILE_BYTES + 1U];
    const ft_size_t size = std::fread(bytes, 1U, sizeof(bytes), file);
    const ft_bool failed = std::ferror(file) != 0;
    ft_scenario scenario = {};
    ft_scenario_storage storage = {};
    uint32_t line = 0U;

    if (std::fclose(file) != 0 || failed
        || development_parse_scenario(bytes, size, SCHEMA, storage, scenario, line) != FT_ERR_SUCCESS
        || scenario.ticks != 6U || scenario.check_count != 16U)
        return (2);
    if (!verify(scenario, FT_FALSE) || !verify(scenario, FT_TRUE) || !verify(scenario, FT_FALSE))
        return (1);
    std::puts("Six frames matched. Dropped tap detected at tick 0. Retry matched.");
    return (0);
}
