#ifndef FT_INPUT_MOUSE_HPP
# define FT_INPUT_MOUSE_HPP

#include "../../Engine/Input/input.hpp"
#include "../../Graphics/Renderer/renderer.hpp"

constexpr uint32_t FT_MOUSE_LEFT_SCROLL = 32U;
constexpr uint32_t FT_MOUSE_RIGHT_SCROLL = 33U;
constexpr uint32_t FT_MOUSE_DOWN_SCROLL = 34U;
constexpr uint32_t FT_MOUSE_UP_SCROLL = 35U;

struct ft_mouse_sample
{
    ft_render_point position;
    uint32_t buttons;
    int32_t wheel_x;
    int32_t wheel_y;
};

struct ft_mouse_pointer
{
    ft_render_point canvas;
    ft_bool inside;
};

int32_t input_mouse_sample(ft_input &input, uint32_t instance,
    const ft_mouse_sample &sample) noexcept;
int32_t input_mouse_canvas(ft_input &input, uint32_t instance,
    const ft_mouse_sample &sample, const ft_renderer &renderer,
    ft_mouse_pointer &pointer) noexcept;

#endif
