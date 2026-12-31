#include "mouse.hpp"

int32_t input_mouse_sample(ft_input &input, uint32_t instance,
    const ft_mouse_sample &sample) noexcept
{
    uint32_t codes[34];
    ft_size_t count = 0U;
    uint32_t bit = 0U;

    while (bit < 32U)
    {
        if (sample.buttons & (1U << bit))
            codes[count++] = bit;
        ++bit;
    }
    if (sample.wheel_x < 0)
        codes[count++] = FT_MOUSE_LEFT_SCROLL;
    if (sample.wheel_x > 0)
        codes[count++] = FT_MOUSE_RIGHT_SCROLL;
    if (sample.wheel_y < 0)
        codes[count++] = FT_MOUSE_DOWN_SCROLL;
    if (sample.wheel_y > 0)
        codes[count++] = FT_MOUSE_UP_SCROLL;
    return (input.sample(FT_INPUT_MOUSE, instance, codes, count));
}

int32_t input_mouse_canvas(ft_input &input, uint32_t instance,
    const ft_mouse_sample &sample, const ft_renderer &renderer,
    ft_mouse_pointer &pointer) noexcept
{
    ft_mouse_pointer result = {};
    const int32_t status = renderer.window_to_canvas(sample.position, result.canvas);

    if (status == FT_ERR_OUT_OF_RANGE)
    {
        pointer = {};
        return (input.disconnect(FT_INPUT_MOUSE, instance));
    }
    if (status != FT_ERR_SUCCESS)
        return (status);
    result.inside = FT_TRUE;
    pointer = result;
    return (input_mouse_sample(input, instance, sample));
}
