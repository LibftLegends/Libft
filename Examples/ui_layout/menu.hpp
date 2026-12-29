#ifndef EXAMPLE_UI_LAYOUT_MENU_HPP
# define EXAMPLE_UI_LAYOUT_MENU_HPP

#include "../../Modules/UI/Layout/layout.hpp"

constexpr ft_render_size LABEL_CANVAS = {160, 90};

int32_t draw_buttons(ft_renderer &renderer, ft_ui_item (&buttons)[2], ft_size_t selected = 2U) noexcept;

#endif
