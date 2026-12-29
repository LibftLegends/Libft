#include "../../Examples/engine_input/dumb_menu.hpp"
#include "../../Modules/Backends/DUMB/dumb_controls_internal.hpp"
#include <cstdio>

static uint32_t g_buttons = 0U;

static ft_bool button_down(ft_dumb_control control)
{
    if (control == FT_DUMB_CONTROL_CONFIRM)
        return ((g_buttons & 1U) != 0U);
    if (control == FT_DUMB_CONTROL_MOUSE_PRIMARY)
        return ((g_buttons & 2U) != 0U);
    return (FT_FALSE);
}

static ft_dumb_mouse_delta stationary_mouse()
{
    return (ft_dumb_mouse_delta{0, 0});
}

static int32_t update(void *context, const ft_simulation_tick &tick) noexcept
{
    *static_cast<ft_simulation_actions *>(context) = tick.actions;
    return (FT_ERR_SUCCESS);
}

static int32_t check_transition(uint32_t before, uint32_t after)
{
    ft_input input;
    ft_simulation clock;
    ft_simulation_actions actions = {};
    ft_simulation_callbacks callbacks = {};

    callbacks.update = update;
    if (input.initialize() != FT_ERR_SUCCESS
        || clock.initialize({60U, 0U, 1U}, callbacks, &actions) != FT_ERR_SUCCESS
        || input.bind(MENU_ENTER, 0U) != FT_ERR_SUCCESS
        || input.bind(MENU_CLICK, 0U) != FT_ERR_SUCCESS)
        return (1);
    g_buttons = before;
    ft_dumb_controls_poll();
    if (sample_menu(input) != FT_ERR_SUCCESS || input.submit(clock) != FT_ERR_SUCCESS
        || clock.step() != FT_ERR_SUCCESS)
        return (2);
    g_buttons = after;
    ft_dumb_controls_poll();
    if (sample_menu(input) != FT_ERR_SUCCESS || input.submit(clock) != FT_ERR_SUCCESS
        || clock.step() != FT_ERR_SUCCESS)
        return (3);
    if (actions.held != (after != 0U)
        || actions.pressed != (before == 0U && after != 0U)
        || actions.released != (before != 0U && after == 0U))
        return (4);
    return (0);
}

int main()
{
    uint32_t index = 0U;
    int32_t status = 0;

    ft_dumb_controls_set_test_platform_control_is_down(button_down);
    ft_dumb_controls_set_test_platform_mouse_delta(stationary_mouse);
    while (index < 16U)
    {
        status = check_transition(index / 4U, index % 4U);
        if (status != 0)
        {
            std::fprintf(stderr, "Menu transition %u failed at check %d\n", index, status);
            break ;
        }
        ++index;
    }
    ft_dumb_controls_clear_test_platform_hooks();
    return (status);
}
