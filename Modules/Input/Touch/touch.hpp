#ifndef FT_INPUT_TOUCH_HPP
# define FT_INPUT_TOUCH_HPP

#include "../../Engine/Input/input.hpp"
#include "../../Graphics/Renderer/renderer.hpp"

constexpr uint32_t FT_TOUCH_CONTACTS = 32U;

struct ft_touch_contact
{
    uint64_t id;
    ft_render_point window;
};

struct ft_touch_region
{
    ft_render_rect canvas;
    uint32_t code;
};

int32_t input_touch_sample(ft_input &input, uint32_t instance,
    const ft_renderer &renderer, const ft_touch_contact *contacts,
    ft_size_t count, const ft_touch_region *regions, ft_size_t region_count) noexcept;

#endif
