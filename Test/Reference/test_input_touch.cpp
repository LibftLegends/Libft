#include "../../Modules/Input/Touch/touch.hpp"

static uint64_t expected(ft_render_point point)
{
    if (point.x < 2 || point.x >= 10 || point.y < 0 || point.y >= 8)
        return (0U);
    uint64_t bits = 0U;

    if (point.x < 6)
        bits |= 1U;
    if (point.y >= 4)
        bits |= 2U;
    if (point.x >= 4 && point.x < 8 && point.y >= 2 && point.y < 6)
        bits |= 4U;
    return (bits);
}

int main()
{
    ft_renderer renderer;
    ft_input input;
    ft_touch_contact contacts[2] = {{8U, {}}, {19U, {}}};
    const ft_touch_region regions[] = {
        {{0, 0, 2, 4}, 0U}, {{0, 2, 4, 2}, 1U}, {{1, 1, 2, 2}, 2U}};
    uint32_t code = 0U;

    if (renderer.initialize({{4, 4}, {12, 8}, {24, 16}}) != FT_ERR_SUCCESS
        || input.initialize() != FT_ERR_SUCCESS)
        return (1);
    while (code < 3U)
    {
        if (input.bind({FT_INPUT_TOUCH, 1U, code}, code) != FT_ERR_SUCCESS)
            return (2);
        ++code;
    }
    int32_t first = 0;
    while (first < 140)
    {
        contacts[0].window = {first % 14 - 1, first / 14 - 1};
        int32_t second = 0;
        while (second < 140)
        {
            contacts[1].window = {second % 14 - 1, second / 14 - 1};
            const uint64_t bits = expected(contacts[0].window) | expected(contacts[1].window);
            if (input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 3U) != FT_ERR_SUCCESS
                || input.pending().held != bits)
                return (3);
            ++second;
        }
        ++first;
    }
    return (0);
}
