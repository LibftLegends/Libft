#include "../../Examples/lanterns/game.hpp"
#include <cinttypes>
#include <cstdio>

static int32_t step(ft_input &input, ft_simulation &simulation, uint64_t held, uint32_t count)
{
    while (count != 0U)
    {
        if (lantern_sample(input, held) != FT_ERR_SUCCESS || input.submit(simulation) != FT_ERR_SUCCESS
            || simulation.step() != FT_ERR_SUCCESS)
            return (1);
        --count;
    }
    return (0);
}

static int32_t check_menu(ft_renderer &renderer, ft_scene_manager &scenes,
    ft_input &input, ft_simulation &simulation)
{
    ft_render_frame frame = {};
    const ft_render_surface sizes[] = {
        {LABEL_CANVAS, {1280, 720}, {1280, 720}},
        {LABEL_CANVAS, {1920, 1080}, {1920, 1080}},
        {LABEL_CANVAS, {3840, 2160}, {3840, 2160}},
        {LABEL_CANVAS, {1280, 800}, {2560, 1600}},
        {LABEL_CANVAS, LABEL_CANVAS, LABEL_CANVAS}
    };
    ft_size_t index = 0U;

    while (index < sizeof(sizes) / sizeof(sizes[0]))
    {
        if (renderer.resize(sizes[index]) != FT_ERR_SUCCESS || scenes.present() != FT_ERR_SUCCESS
            || renderer.capture(frame) != FT_ERR_SUCCESS)
            return (1);
        const ft_render_rect viewport = frame.layout.viewport;
        const int32_t scale = viewport.width / LABEL_CANVAS.width;
        const int32_t stride = sizes[index].framebuffer.width;
        const int32_t horizontal = viewport.x + 58 * scale;
        const int32_t top = viewport.y + 34 * scale;
        const int32_t bottom = viewport.y + 56 * scale;

        if (frame.pixels[top * stride + horizontal] != 0xFF182039U
            || frame.pixels[bottom * stride + horizontal] != 0xFFFFDC7CU)
            return (2);
        if (step(input, simulation, 1ULL << DOWN, 1U) || scenes.present() != FT_ERR_SUCCESS
            || renderer.capture(frame) != FT_ERR_SUCCESS
            || frame.pixels[top * stride + horizontal] != 0xFF69E3B2U
            || frame.pixels[bottom * stride + horizontal] != 0xFF182039U)
            return (3);
        if (step(input, simulation, 1ULL << UP, 1U))
            return (4);
        ++index;
    }
    return (0);
}

static int32_t check_pointer(ft_render_surface surface)
{
    ft_renderer renderer;
    lantern_game game = {};
    ft_scene_manager scenes;
    ft_input input;
    ft_simulation simulation;

    game.renderer = &renderer;
    if (renderer.initialize(surface) != FT_ERR_SUCCESS
        || lantern_start(game, scenes, input, simulation, 1U) != FT_ERR_SUCCESS
        || step(input, simulation, 1ULL << DOWN, 1U)
        || scenes.present() != FT_ERR_SUCCESS)
        return (21);
    const int32_t center = surface.window.width / 2;
    const int32_t middle = surface.window.height / 2;
    const int32_t scale = surface.window.width / 160;
    const int32_t top = middle - 19 * scale;
    const int32_t bottom = middle + 19 * scale;
    const ft_render_point outside[] = {{center, 0}, {-1, middle}, {center, middle},
        {56 * scale - 1, top}, {104 * scale, top}, {center, top - 1},
        {center, middle - 3 * scale}, {center, middle + 3 * scale - 1},
        {center, bottom}, {center, surface.window.height}};

    ft_size_t index = 0U;

    while (index < sizeof(outside) / sizeof(outside[0]))
    {
        if (lantern_click(game, input, outside[index]) != FT_ERR_SUCCESS
            || input.pending().pressed != 0U || input.pending().released != 0U)
            return (22);
        ++index;
    }
    const ft_render_point positions[] = {{center, middle - 11 * scale},
        {56 * scale, top}, {104 * scale - 1, middle - 3 * scale - 1}};

    index = 0U;
    while (index < sizeof(positions) / sizeof(positions[0]))
    {
        if (step(input, simulation, 0U, 1U)
            || lantern_click(game, input, positions[index]) != FT_ERR_SUCCESS
            || input.pending().held != 0U || input.pending().pressed != (1ULL << CLICK_PLAY)
            || input.pending().released != (1ULL << CLICK_PLAY)
            || input.submit(simulation) != FT_ERR_SUCCESS
            || simulation.advance(1U, 1U) != FT_ERR_SUCCESS
            || scenes.active_id() != MENU_SCENE || game.exiting)
            return (23);
        if (step(input, simulation, 0U, 1U) || scenes.active_id() != FIELD_SCENE
            || game.exit_selected || game.exiting || step(input, simulation, 1ULL << BACK, 1U)
            || scenes.active_id() != MENU_SCENE || scenes.present() != FT_ERR_SUCCESS)
            return (24);
        ++index;
    }
    if (lantern_click(game, input, {center, middle + 11 * scale}) != FT_ERR_SUCCESS
        || input.pending().pressed != (1ULL << CLICK_EXIT) || game.exiting
        || step(input, simulation, 0U, 1U) || !game.exiting)
        return (25);
    return (0);
}

static int32_t play()
{
    ft_renderer renderer;
    lantern_game game = {};
    ft_scene_manager scenes;
    ft_input input;
    ft_simulation simulation;
    ft_render_frame frame = {};

    game.renderer = &renderer;
    if (renderer.initialize({LABEL_CANVAS, {}, {}}) != FT_ERR_SUCCESS
        || lantern_start(game, scenes, input, simulation, 0U) != FT_ERR_SUCCESS
        || scenes.active_id() != MENU_SCENE)
        return (1);
    const int32_t menu = check_menu(renderer, scenes, input, simulation);

    if (menu != 0)
        return (10 + menu);
    if (step(input, simulation, 1ULL << ACCEPT, 2U) || scenes.active_id() != FIELD_SCENE
        || scenes.present() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS
        || frame.pixels[45 * 160 + 80] != 0xFFFFFFFFU
        || frame.pixels[23 * 160 + 130] != 0xFFFFFFFFU)
        return (2);
    if (step(input, simulation, (1ULL << LEFT) | (1ULL << RIGHT), 2U) || game.player.x != 80
        || step(input, simulation, (1ULL << LEFT) | (1ULL << DOWN), 100U)
        || game.player.x != 8 || game.player.y != 82 || game.collected != 0U)
        return (3);
    if (step(input, simulation, 1ULL << BACK, 2U) || game.exiting || scenes.active_id() != MENU_SCENE
        || step(input, simulation, 1ULL << ACCEPT, 1U) || game.player.x != 80 || game.player.y != 45)
        return (4);
    if (step(input, simulation, 1ULL << RIGHT, 50U)
        || step(input, simulation, 1ULL << UP, 17U) || game.collected != 0U
        || step(input, simulation, 1ULL << UP, 1U) || game.collected != 1U
        || scenes.present() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS
        || frame.pixels[160 + 72] != 0xFFFFDC7CU || frame.pixels[160 + 78] != 0xFF465878U)
        return (5);
    if (step(input, simulation, 1ULL << LEFT, 100U)
        || step(input, simulation, 1ULL << DOWN, 40U) || game.collected != 2U
        || step(input, simulation, 1ULL << UP, 40U) || game.wins != 1U
        || scenes.active_id() != MENU_SCENE || game.exiting)
        return (6);
    if (step(input, simulation, 1ULL << DOWN, 1U)
        || step(input, simulation, 1ULL << ACCEPT, 1U) || !game.exiting)
        return (7);
    return (0);
}

int main()
{
    int32_t status = play();
    const ft_render_surface surfaces[] = {
        {LABEL_CANVAS, {1280, 720}, {1280, 720}},
        {LABEL_CANVAS, {1920, 1080}, {1920, 1080}},
        {LABEL_CANVAS, {3840, 2160}, {3840, 2160}},
        {LABEL_CANVAS, {1280, 800}, {2560, 1600}}
    };
    ft_size_t index = 0U;

    while (status == 0 && index < sizeof(surfaces) / sizeof(surfaces[0]))
    {
        status = check_pointer(surfaces[index]);
        ++index;
    }

    if (status != 0)
        std::fprintf(stderr, "Lanterns check %" PRId32 " failed\n", status);
    return (status);
}
