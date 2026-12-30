#pragma once

#include "view.hpp"
#include "../../Modules/UI/Accessibility/accessibility.hpp"

inline ft_bool vault_confirm(vault &room, vault_menu &menu, const char *path) noexcept
{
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

inline int32_t vault_navigate(vault &room, vault_menu &menu, const char *path,
    const ft_ui_accessibility &settings, uint64_t pressed, ft_bool &quit) noexcept
{
    uint64_t actions = 0U;
    int32_t status = ui_accessible_actions(settings, pressed, actions);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_ui_button options[5] = {};
    ft_ui_menu_result result;

    status = ui_menu_update(options, 5U, menu.selection, actions, result);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (result.cancelled)
        menu.open = FT_FALSE;
    quit = result.activated != FT_UI_NO_FOCUS && vault_confirm(room, menu, path);
    return (FT_ERR_SUCCESS);
}
