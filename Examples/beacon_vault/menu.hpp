#pragma once

#include "view.hpp"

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
