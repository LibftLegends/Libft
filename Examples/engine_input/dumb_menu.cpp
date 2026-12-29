#include "dumb_menu.hpp"

// Sample after the game's single ft_dumb_controls_poll() for this frame.
int32_t sample_menu(ft_input &input) noexcept
{
    const ft_bool enter = ft_dumb_control_is_down(FT_DUMB_CONTROL_CONFIRM);
    const ft_bool click = ft_dumb_control_is_down(FT_DUMB_CONTROL_MOUSE_PRIMARY);
    int32_t status;

    // Apply the held source first when a poll hands off between devices.
    if (click && !enter)
    {
        status = input.feed({MENU_CLICK, click});
        if (status != FT_ERR_SUCCESS)
            return (status);
        return (input.feed({MENU_ENTER, enter}));
    }
    status = input.feed({MENU_ENTER, enter});
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (input.feed({MENU_CLICK, click}));
}
