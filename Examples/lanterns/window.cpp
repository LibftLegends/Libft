#include "game.hpp"
#include "../../Modules/Backends/DUMB/controls.hpp"
#include "../graphics_renderer/window/present.hpp"
#include <chrono>
#include <thread>

static uint64_t controls()
{
    const ft_dumb_control bindings[CLICK_PLAY] = {FT_DUMB_CONTROL_UP, FT_DUMB_CONTROL_DOWN,
        FT_DUMB_CONTROL_LEFT, FT_DUMB_CONTROL_RIGHT, FT_DUMB_CONTROL_CONFIRM, FT_DUMB_CONTROL_BACK};
    uint64_t held = 0U;
    uint32_t index = 0U;

    while (index < CLICK_PLAY)
    {
        if (ft_dumb_control_is_down(bindings[index]))
            held |= 1ULL << index;
        ++index;
    }
    return (held);
}

int main()
{
    ft_render_window window;
    ft_renderer renderer;
    lantern_game game = {};
    ft_scene_manager scenes;
    ft_input input;
    ft_simulation simulation;
    ft_bool fullscreen = FT_FALSE;
    const ft_render_window_desc description = {1280, 720, "Lanterns", FT_RENDER_WINDOW_FLAG_RESIZABLE};

    game.renderer = &renderer;
    if (window.initialize() != FT_ERR_SUCCESS || window.initialize(description) != FT_ERR_SUCCESS
        || renderer.initialize({LABEL_CANVAS, {}, {}}, present_frame, &window) != FT_ERR_SUCCESS
        || lantern_start(game, scenes, input, simulation, 42U) != FT_ERR_SUCCESS)
        return (1);
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    auto previous = std::chrono::steady_clock::now();

    while (!game.exiting)
    {
        ft_render_click click = {};

        if (window.poll_events(click) != FT_ERR_SUCCESS)
            return (1);
        if (window.should_close())
            break ;
        ft_dumb_controls_poll();
        if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_JUMP))
        {
            fullscreen = !fullscreen;
            if (window.set_fullscreen(fullscreen) != FT_ERR_SUCCESS)
                return (1);
        }
        const auto now = std::chrono::steady_clock::now();
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(now - previous);
        const ft_render_framebuffer &buffer = window.framebuffer();
        const ft_render_size size = {buffer.width, buffer.height};

        previous = now;
        if (size.width <= 0 || size.height <= 0)
        {
            input.release_all();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }
        if (renderer.resize({LABEL_CANVAS, size, size}) != FT_ERR_SUCCESS)
            return (1);
        if (click.pressed && scenes.active_id() == MENU_SCENE
            && lantern_click(game, input, {click.x, click.y}) != FT_ERR_SUCCESS)
            return (1);
        if (lantern_sample(input, controls()) != FT_ERR_SUCCESS
            || input.submit(simulation) != FT_ERR_SUCCESS
            || simulation.advance(static_cast<uint64_t>(elapsed.count()), 5U) != FT_ERR_SUCCESS
            || scenes.present() != FT_ERR_SUCCESS)
            return (1);
        std::this_thread::sleep_until(now + std::chrono::nanoseconds(FT_SIMULATION_SECOND / 60U));
    }
    return (0);
}
