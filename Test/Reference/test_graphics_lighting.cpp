#include "../../Modules/Graphics/Lighting/lighting.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    const ft_directional_light light = {{0, 0, 1}};
    int32_t sample = 0;
    while (sample < 33 * 33 * 33)
    {
        const double x = sample % 33 - 16;
        const double y = sample / 33 % 33 - 16;
        const double z = sample / 1089 - 16;
        const long double length = std::sqrt(static_cast<long double>(x * x + y * y + z * z));
        uint32_t color = 0x12131415U;
        const int32_t status = lighting_diffuse(0x55ffffffU, {x, y, z}, 0U, &light, 1U, color);
        if (length <= 0.0L)
        {
            if (status != FT_ERR_INVALID_ARGUMENT || color != 0x12131415U)
                return (1);
        }
        else
        {
            const uint32_t gray = static_cast<uint32_t>(std::round(255.0L * std::fmax(0.0L, z / length)));
            if (status != FT_ERR_SUCCESS || color != (0x55000000U | gray * 0x010101U))
            {
                std::printf("Mismatch at normal %d\n", sample);
                return (1);
            }
        }
        ++sample;
    }
    std::printf("35937 normals verified\n");
    return (0);
}
