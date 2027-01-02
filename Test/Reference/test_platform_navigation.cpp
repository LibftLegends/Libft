#include "../../Modules/AI/Navigation2D/navigation2d.hpp"
#include "../../Modules/Physics/PlatformNavigation/platform_navigation.hpp"
#include "../../Modules/Physics/Platformer/platformer.hpp"
#include <cstdio>

static uint32_t travel_ticks(uint32_t action)
{
    if (action == FT_WALK)
        return (1);
    if (action == FT_DROP)
        return (2);
    if (action == FT_JUMP)
        return (4);
    return (7);
}

static int32_t check_clearance(ft_bool ceiling)
{
    const ft_box2d surfaces[2] = {{0, 0, 4, 1}, {0, -2, 4, 1}};
    const ft_box2d ladder{0, -2, 2, 2};
    const ft_collision_tile tiles[] = {{surfaces[0], FT_TILE_ONE_WAY},
        {surfaces[1], FT_TILE_ONE_WAY}, {ladder, FT_TILE_LADDER},
        {{0, -4.5, 4, 1}, FT_TILE_SOLID}};
    const ft_platformer player{{0, -1, 1, 1}};
    const ft_platformer_settings settings{1, 1, 1, 2, 5, 0.5};
    const ft_platformer_input jump[5] = {{0, 0, 1, 0}};
    const ft_platformer_input climb[5] = {{0, -1, 0, 0}, {0, -1, 0, 0},
        {0, -1, 0, 0}, {0, -1, 0, 0}, {}};
    ft_platform_connection edges[5]{};
    ft_size_t count = 0;
    if (platform_connection_options(surfaces, 2, &ladder, 1, {0, 1, 2, 2, 2},
            edges, 5, count) || count != 5)
        return (6);
    ft_platform_link links[2]{};
    ft_size_t used = 0;
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_platform_connection &edge = edges[index++];
        if (edge.from != 0)
            continue ;
        const ft_platformer_input *plan = jump;
        if (edge.action == FT_CLIMB)
            plan = climb;
        ft_platformer_landing landing{};
        const int32_t status = platformer_probe_transfer(player, settings, plan, 5,
            tiles, 3U + ceiling, edge.from, edge.to, landing);
        if (status == FT_ERR_NOT_FOUND)
            continue ;
        if (status || used == 2 || !landing.player.grounded)
            return (7);
        links[used++] = {edge.from, edge.to, edge.action, landing.ticks};
    }
    ft_route_cost scratch[2]{};
    ft_route_cost route{};
    if (ai_platform_route(links, used, scratch, 2, 0, 1, FT_JUMP | FT_CLIMB, route)
        || route.first >= used)
        return (8);
    if (ceiling)
    {
        if (used != 1 || links[route.first].action != FT_CLIMB || route.ticks != 5
            || ai_platform_route(links, used, scratch, 2, 0, 1, FT_JUMP, route) != FT_ERR_NOT_FOUND)
            return (9);
    }
    else if (used != 2 || links[route.first].action != FT_JUMP || route.ticks != 4)
        return (10);
    return (0);
}

int main()
{
    // Only the upper platform reaches the ledge. The lower one is too short.
    const ft_box2d surfaces[] = {{0, 4, 10, 1}, {0, 0, 11, 1}, {12, 0, 3, 1}};
    const ft_box2d ladder{4, 0, 1, 4};
    const ft_platform_limits limits{1, 1, 4, 4, 4};
    ft_platform_connection edges[9]{};
    ft_platform_link links[9]{};
    ft_size_t count = 0;
    if (platform_connection_options(surfaces, 3, &ladder, 1, limits, edges, 9, count)
        || count != 9)
        return (1);
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_platform_connection &edge = edges[index];
        links[index] = {edge.from, edge.to, edge.action, travel_ticks(edge.action)};
        ++index;
    }
    ft_route_cost scratch[3]{};
    uint32_t mask = 0;
    while (mask < 16)
    {
        uint32_t across = 0;
        uint32_t up = 0;
        uint32_t down = 0;
        if (mask & FT_CLIMB)
            up = down = FT_CLIMB;
        if (mask & FT_JUMP)
            across = up = down = FT_JUMP;
        if (mask & FT_WALK)
            across = FT_WALK;
        if (mask & FT_DROP)
            down = FT_DROP;
        ft_route_cost route{};
        int32_t status = ai_platform_route(links, count, scratch, 3, 0, 2, mask, route);
        if (!up || !across)
        {
            if (status != FT_ERR_NOT_FOUND)
                return (2);
        }
        else if (status || route.first >= count || links[route.first].action != up
            || route.ticks != travel_ticks(up) + travel_ticks(across))
            return (3);
        status = ai_platform_route(links, count, scratch, 3, 2, 0, mask, route);
        if (!across || !down)
        {
            if (status != FT_ERR_NOT_FOUND)
                return (4);
        }
        else if (status || route.first >= count || links[route.first].action != across
            || route.ticks != travel_ticks(across) + travel_ticks(down))
            return (5);
        ++mask;
    }
    int32_t status = check_clearance(FT_FALSE);
    if (!status)
        status = check_clearance(FT_TRUE);
    if (status)
        return (status);
    std::puts("Controller confirmed jump in open air and ladder under a low ceiling");
    std::puts("32 platform routes verified across all 16 ability masks");
    return (0);
}
