#include "../../Modules/Graphics/Material/material.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    uint32_t pixel = 0U;
    const ft_sprite_view image = {&pixel, 1U, {1, 1}, 1U};
    ft_material material = {0xffffffffU, &image, {}, FT_MATERIAL_BLEND};
    uint32_t left = 0U;

    while (left < 256U)
    {
        pixel = left * 0x01010101U;
        uint32_t right = 0U;
        while (right < 256U)
        {
            material.tint = right * 0x01010101U;
            const uint32_t value = static_cast<uint32_t>(std::round(left * right / 255.0));
            ft_material_sample result = {};
            if (material_sample(material, 0, 0, result) != FT_ERR_SUCCESS
                || result.color != value * 0x01010101U || result.discard != (value == 0U))
                return (1);
            ++right;
        }
        ++left;
    }
    material.mode = FT_MATERIAL_MASK;
    material.tint = 0xffffffffU;
    uint32_t test = 0U;
    while (test < 65536U)
    {
        pixel = (test / 256U) << 24U;
        material.cutoff = static_cast<uint8_t>(test % 256U);
        ft_material_sample result = {};
        if (material_sample(material, 0, 0, result) != FT_ERR_SUCCESS
            || result.discard != (test / 256U < test % 256U))
            return (1);
        ++test;
    }
    std::printf("131072 material samples verified\n");
    return (0);
}
