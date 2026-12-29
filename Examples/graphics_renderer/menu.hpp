#ifndef EXAMPLE_RENDERER_MENU_HPP
# define EXAMPLE_RENDERER_MENU_HPP

#include "../../Modules/Graphics/Renderer/renderer.hpp"

constexpr ft_render_size MENU_CANVAS = {320, 180};
constexpr ft_render_rect MENU_BUTTON = {100, 79, 120, 22};
constexpr uint32_t MENU_ACCENT = 0xFF69E3B2U;

int32_t draw_menu(ft_renderer &renderer) noexcept;
ft_bool hit_menu(ft_renderer &renderer, ft_render_point window_point) noexcept;

#endif
