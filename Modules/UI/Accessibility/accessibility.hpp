#ifndef FT_UI_ACCESSIBILITY_HPP
# define FT_UI_ACCESSIBILITY_HPP

#include "../Theme/theme.hpp"
#include "../Menu/menu.hpp"

struct ft_ui_accessibility
{
    int32_t text_scale = 1;
    ft_bool high_contrast = FT_FALSE;
    uint64_t previous = FT_UI_PREVIOUS;
    uint64_t next = FT_UI_NEXT;
    uint64_t accept = FT_UI_ACCEPT;
    uint64_t back = FT_UI_BACK;
};

int32_t ui_accessible_theme(const ft_ui_accessibility &settings,
    const ft_ui_theme &base, ft_ui_theme &output) noexcept;
int32_t ui_accessible_actions(const ft_ui_accessibility &settings,
    uint64_t pressed, uint64_t &actions) noexcept;

#endif
