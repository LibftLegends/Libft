#include "../../Modules/Input/Mouse/mouse.hpp"

static int32_t check_grid(ft_input &input, ft_renderer &renderer, int32_t scale)
{
    const int32_t width = scale * 12;
    const int32_t height = scale * 8;
    const int32_t border = scale * 2;
    int32_t y = -1;

    if (renderer.resize({{8, 8}, {width, height}, {2 * width, 2 * height}}) != FT_ERR_SUCCESS)
        return (1);
    while (y <= height)
    {
        int32_t x = -1;
        while (x <= width)
        {
            ft_mouse_sample sample = {{x, y}, UINT32_MAX, INT32_MIN, INT32_MAX};
            ft_mouse_pointer pointer = {};
            if (input_mouse_canvas(input, 0U, sample, renderer, pointer) != FT_ERR_SUCCESS)
                return (2);
            if (x >= border && x < width - border && y >= 0 && y < height)
            {
                if (!pointer.inside || pointer.canvas.x != (x - border) / scale
                    || pointer.canvas.y != y / scale || input.pending().held != 0x9ffffffffULL)
                    return (3);
            }
            else if (pointer.inside || pointer.canvas.x || pointer.canvas.y || input.pending().held)
                return (4);
            ++x;
        }
        ++y;
    }
    return (0);
}

int main()
{
    ft_renderer renderer;
    ft_input input;
    uint32_t code = 0U;

    if (input.initialize() != FT_ERR_SUCCESS
        || renderer.initialize({{8, 8}, {}, {}}) != FT_ERR_SUCCESS)
        return (1);
    while (code < 36U)
    {
        if (input.bind({FT_INPUT_MOUSE, 0U, code}, code) != FT_ERR_SUCCESS)
            return (2);
        ++code;
    }
    int32_t scale = 1;
    while (scale <= 8)
    {
        const int32_t status = check_grid(input, renderer, scale);
        if (status != 0)
            return (status + 2);
        ++scale;
    }
    return (0);
}
