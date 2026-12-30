#ifndef FT_UI_MENU_HPP
# define FT_UI_MENU_HPP

#include "../Widget/widget.hpp"

constexpr uint32_t FT_UI_NO_FOCUS = UINT32_MAX;
constexpr uint64_t FT_UI_PREVIOUS = 1U;
constexpr uint64_t FT_UI_NEXT = 2U;
constexpr uint64_t FT_UI_ACCEPT = 4U;
constexpr uint64_t FT_UI_BACK = 8U;

struct ft_ui_menu_result
{
    uint32_t activated = FT_UI_NO_FOCUS;
    ft_bool cancelled = FT_FALSE;
};

int32_t ui_menu_update(ft_ui_button *items, uint32_t count, uint32_t &focus,
    uint64_t pressed, ft_ui_menu_result &result) noexcept;
int32_t ui_menu_pointer(ft_ui_button *items, const ft_ui_item *layout,
    uint32_t count, uint32_t &focus, ft_ui_event event, ft_ui_menu_result &result) noexcept;

#endif
