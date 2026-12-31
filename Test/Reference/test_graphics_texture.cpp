#include "../../Modules/Graphics/Texture/texture.hpp"
#include <cstdio>

static int32_t address(int32_t value, uint32_t mode)
{
    if (mode == FT_TEXTURE_REPEAT)
        return ((value % 8 + 8) % 8);
    if (value < 0)
        return (0);
    if (value > 7)
        return (7);
    return (value);
}

// An eighth-UV lattice gives four units per pixel. Average sixteen
// nearest samples around the center using integer premultiplied sums.
static uint32_t reference(const uint32_t *pixels, ft_texture_sampler mode, int32_t u, int32_t v)
{
    uint32_t alpha = 0U;
    uint32_t sums[3] = {};
    int32_t sample = 0;
    while (sample < 16)
    {
        int32_t x = u;
        int32_t y = v;
        if (mode.filter == FT_TEXTURE_LINEAR)
        {
            x += sample % 4 - 2;
            y += sample / 4 - 2;
        }
        const uint32_t color = pixels[address(y, mode.address) / 4 * 3 + address(x, mode.address) / 4];
        if (mode.filter == FT_TEXTURE_NEAREST)
            return (color);
        alpha += color >> 24U;
        uint32_t channel = 0U;
        while (channel < 3U)
        {
            sums[channel] += (color >> 24U) * ((color >> (channel * 8U)) & 255U);
            ++channel;
        }
        ++sample;
    }
    if (alpha < 8U)
        return (0U);
    uint32_t result = ((alpha + 8U) / 16U) << 24U;
    uint32_t channel = 0U;
    while (channel < 3U)
    {
        result |= ((sums[channel] + alpha / 2U) / alpha) << (channel * 8U);
        ++channel;
    }
    return (result);
}

int main()
{
    const uint32_t pixels[] = {0x00112233U, 0x7f1122ffU, 0xdeadbeefU, 0xff01ef04U, 0x017700abU};
    const ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    uint32_t index = 0U;
    while (index < 4U * 65U * 65U)
    {
        const ft_texture_sampler mode = {index % 2U, index / 2U % 2U};
        const int32_t u = static_cast<int32_t>(index / 4U % 65U) - 32;
        const int32_t v = static_cast<int32_t>(index / 260U) - 32;
        uint32_t pixel = 0U;
        if (texture_sample(image, mode, u / 8.0, v / 8.0, pixel) != FT_ERR_SUCCESS
            || pixel != reference(pixels, mode, u, v))
        {
            std::printf("Mismatch at sample %u\n", index);
            return (1);
        }
        ++index;
    }
    std::printf("%u texture samples verified\n", index);
    return (0);
}
