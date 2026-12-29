#include "../../Modules/Graphics/Render2D/render2d.hpp"

// A three-cell play arrow and pause icon share one atlas.
static constexpr uint32_t INK = 0xFFFFCC66U;
static constexpr uint32_t ICONS[] = {
    INK, 0U, 0U,    INK, 0U, INK,
    INK, INK, 0U,   INK, 0U, INK,
    INK, INK, INK,  INK, 0U, INK,
    INK, INK, 0U,   INK, 0U, INK,
    INK, 0U, 0U,    INK, 0U, INK
};

static int32_t draw_button(ft_renderer &renderer, ft_bool paused)
{
    const ft_sprite_view atlas = {ICONS, 30U, {6, 5}, 6U};
    ft_render_rect icon = {3, 0, 3, 5};
    int32_t status = renderer.begin(0xFF121829U);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (paused)
        icon.x = 0;
    status = render2d_sprite(renderer, atlas, icon, {5, 1, 6, 10});
    if (status != FT_ERR_SUCCESS)
    {
        (void)renderer.cancel();
        return (status);
    }
    return (renderer.finish());
}

int main()
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    if (renderer.initialize({{16, 12}, {160, 120}, {320, 240}}) != FT_ERR_SUCCESS)
        return (1);
    if (draw_button(renderer, FT_TRUE) != FT_ERR_SUCCESS
        || renderer.capture(frame) != FT_ERR_SUCCESS || frame.pixels[120 * 320 + 160] != INK)
        return (1);
    if (draw_button(renderer, FT_FALSE) != FT_ERR_SUCCESS
        || renderer.capture(frame) != FT_ERR_SUCCESS || frame.pixels[120 * 320 + 160] != 0xFF121829U)
        return (1);
    return (0);
}
