#include "../../Modules/Graphics/Shadow/shadow.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    double depths[9] = {};
    int32_t test = 0;
    while (test < 13824)
    {
        const int32_t mask = test / 27;
        const int32_t center = test / 3 % 9;
        const int32_t radius = test % 3;
        int32_t cell = 0;
        int32_t lit = 0;
        int32_t total = 0;
        while (cell < 9)
        {
            depths[cell] = (mask >> cell) & 1;
            if (std::abs(cell / 3 - center / 3) <= radius && std::abs(cell % 3 - center % 3) <= radius)
            {
                ++total;
                if (!(mask & (1 << cell)))
                    ++lit;
            }
            ++cell;
        }
        const ft_camera_sample sample = {center % 3 + 0.5, center / 3 + 0.5, 2};
        double visibility = -1;
        if (shadow_visibility({depths, 9U}, {3, 3}, sample, 0,
            static_cast<uint32_t>(radius), visibility) != FT_ERR_SUCCESS
            || !(std::abs(visibility * total - lit) < 1e-10))
            return (1);
        ++test;
    }
    std::printf("13824 shadow comparisons verified\n");
    return (0);
}
