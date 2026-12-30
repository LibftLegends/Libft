#include "menu.hpp"
#include "../graphics_renderer/window/present.hpp"
#include "../../Modules/Backends/DUMB/controls.hpp"
#include <algorithm>
#include <chrono>
#include <thread>

static uint64_t menu_actions() noexcept
{
    uint64_t pressed = 0U;

    if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_UP))
        pressed |= FT_UI_PREVIOUS;
    if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_DOWN))
        pressed |= FT_UI_NEXT;
    if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_CONFIRM))
        pressed |= FT_UI_ACCEPT;
    if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_BACK))
        pressed |= FT_UI_BACK;
    return (pressed);
}

static uint64_t movement() noexcept
{
    uint64_t held = 0U;

    if (ft_dumb_control_is_down(FT_DUMB_CONTROL_UP))
        held |= NORTH;
    if (ft_dumb_control_is_down(FT_DUMB_CONTROL_DOWN))
        held |= SOUTH;
    if (ft_dumb_control_is_down(FT_DUMB_CONTROL_LEFT))
        held |= WEST;
    if (ft_dumb_control_is_down(FT_DUMB_CONTROL_RIGHT))
        held |= EAST;
    return (held);
}

int main(int argument_count, char **arguments)
{
    vault room;
    vault_menu menu;
    ft_render_window window;
    ft_renderer renderer;
    const char *path = "beacon-vault.sav";
    const ft_render_window_desc description = {960, 540, "Beacon Vault", FT_RENDER_WINDOW_FLAG_RESIZABLE};

    if (argument_count == 2)
        path = arguments[1];
    if (argument_count > 2 || vault_initialize(room) != FT_ERR_SUCCESS
        || window.initialize() != FT_ERR_SUCCESS || window.initialize(description) != FT_ERR_SUCCESS
        || renderer.initialize({CANVAS, {}, {}}, present_frame, &window) != FT_ERR_SUCCESS)
        return (1);
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    auto previous = std::chrono::steady_clock::now();

    while (FT_TRUE)
    {
        const auto now = std::chrono::steady_clock::now();
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(now - previous);
        previous = now;
        if (window.poll_events() != FT_ERR_SUCCESS)
            return (1);
        ft_dumb_controls_poll();
        if (window.should_close())
            break ;
        if (menu.open)
        {
            ft_bool quit = FT_FALSE;

            if (vault_navigate(room, menu, path, {}, menu_actions(), quit) != FT_ERR_SUCCESS)
                return (1);
            if (quit)
                break ;
        }
        else if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_BACK))
            menu = {};
        else if (room.clock.submit({movement(), 0, 0}) != FT_ERR_SUCCESS
            || room.clock.advance(static_cast<uint64_t>(std::min(elapsed,
                    std::chrono::nanoseconds(100000000)).count()), 6U) != FT_ERR_SUCCESS)
            return (1);
        const ft_render_framebuffer &buffer = window.framebuffer();
        const ft_render_size size = {buffer.width, buffer.height};

        if (size.width > 0 && size.height > 0
            && (renderer.resize({CANVAS, size, size}) != FT_ERR_SUCCESS
                || vault_draw(room, renderer, menu) != FT_ERR_SUCCESS))
            return (1);
        std::this_thread::sleep_until(now + std::chrono::nanoseconds(16666667));
    }
    return (0);
}
