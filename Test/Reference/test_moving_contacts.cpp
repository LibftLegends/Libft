#include "../../Modules/Physics/ContinuousCollision/continuous_collision.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>

int main()
{
    auto start = std::chrono::steady_clock::now();
    int32_t speed = -500;
    while (speed <= 500)
    {
        int32_t wall = 1;
        while (wall <= 100)
        {
            ft_sweep_hit hit{};
            ft_collision_tile tile{{static_cast<double>(wall),0,1,1}, FT_TILE_PLATFORM, 12, 0};
            if (sweep_tiles({0,0,1,1}, speed, 0, &tile, 1, hit))
                return (1);
            if (speed > 12 && speed - 12 >= wall - 1)
            {
                if (hit.index || hit.normal_x != -1
                    || std::abs(speed * hit.fraction + 1 - (wall + 12 * hit.fraction)) > 1e-8)
                    return (2);
            }
            else if (hit.index != SIZE_MAX)
                return (3);
            wall++;
        }
        speed++;
    }
    std::printf("100100 moving contacts in %.3f ms\n",
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    return (0);
}
