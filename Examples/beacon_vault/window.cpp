#include "view.hpp"
#include "../graphics_renderer/window/present.hpp"
#include "../../Modules/Backends/DUMB/controls.hpp"
#include <algorithm>
#include <chrono>
#include <thread>

static ft_bool select_option(vault &room, vault_menu &menu, const char *path) noexcept
{
    if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_UP))
        menu.selection = (menu.selection + 4U) % 5U;
    if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_DOWN))
        menu.selection = (menu.selection + 1U) % 5U;
    if (!ft_dumb_control_was_pressed(FT_DUMB_CONTROL_CONFIRM))
        return (FT_FALSE);
    if (menu.selection == 4U)
        return (FT_TRUE);
    if (menu.selection == 0U)
        menu.open = FT_FALSE;
    else if (menu.selection == 1U)
    {
        menu.message = "SAVE FAILED";
        if (vault_save(room, path) == FT_ERR_SUCCESS)
            menu.message = "SAVED";
    }
    else if (menu.selection == 2U)
    {
        menu.message = "LOAD FAILED";
        if (vault_load(room, path) == FT_ERR_SUCCESS)
            menu.open = FT_FALSE;
    }
    else
    {
        menu.message = "RESTART FAILED";
        if (vault_restore(room, 0, 350, 0U) == FT_ERR_SUCCESS)
            menu.open = FT_FALSE;
    }
    return (FT_FALSE);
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
        if (ft_dumb_control_was_pressed(FT_DUMB_CONTROL_BACK))
        {
            if (menu.open)
                menu.open = FT_FALSE;
            else
                menu = {};
        }
        else if (menu.open)
        {
            if (select_option(room, menu, path))
                break ;
        }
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
