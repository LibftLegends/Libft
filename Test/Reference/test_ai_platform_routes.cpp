#include "../../Modules/AI/Navigation2D/navigation2d.hpp"
#include <chrono>
#include <cstdio>

int main()
{
    auto start = std::chrono::steady_clock::now();
    uint32_t seed = 41;
    uint32_t iteration = 0;
    while (iteration < 1000)
    {
        ft_platform_link links[24]{};
        uint32_t distance[8][8]{};
        uint32_t source = 0;
        while (source < 8)
        {
            uint32_t target = 0;
            while (target < 8)
            {
                if (source != target)
                    distance[source][target] = 100000;
                target++;
            }
            source++;
        }
        uint32_t mask = iteration % 16;
        uint32_t index = 0;
        while (index < 24)
        {
            seed = seed * 1664525U + 1013904223U;
            uint32_t from = (seed >> 8) % 8;
            uint32_t to = (seed >> 16) % 8;
            uint32_t cost = seed % 50 + 1;
            uint32_t action = 1U << (seed >> 30);
            links[index++] = {from, to, action, cost};
            if ((action & mask) && distance[from][to] > cost)
                distance[from][to] = cost;
        }
        uint32_t via = 0;
        while (via < 8)
        {
            source = 0;
            while (source < 8)
            {
                uint32_t target = 0;
                while (target < 8)
                {
                    uint32_t cost = distance[source][via] + distance[via][target];
                    if (cost < distance[source][target])
                        distance[source][target] = cost;
                    target++;
                }
                source++;
            }
            via++;
        }
        source = 0;
        while (source < 8)
        {
            uint32_t target = 0;
            while (target < 8)
            {
                ft_route_cost scratch[8]{}, route{};
                int32_t status = ai_platform_route(links, 24, scratch, 8, source, target, mask, route);
                if (distance[source][target] == 100000)
                {
                    if (status != FT_ERR_NOT_FOUND)
                        return (1);
                }
                else if (status || route.ticks != distance[source][target])
                    return (2);
                else if (source != target)
                {
                    if (route.first >= 24)
                        return (3);
                    const ft_platform_link &link = links[route.first];
                    if (link.from != source || !(link.action & mask)
                        || link.ticks + distance[link.to][target] != route.ticks)
                        return (4);
                }
                target++;
            }
            source++;
        }
        iteration++;
    }
    std::printf("64000 routes and reference checks in %.3f ms\n",
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    return (0);
}
