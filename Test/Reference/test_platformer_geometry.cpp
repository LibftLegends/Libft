#include "../../Modules/Graphics/Tilemap/tilemap.hpp"
#include "../../Modules/Game/Projectile/projectile.hpp"
#include <cmath>
#include <cstdio>

static int32_t check_visible()
{
    const uint32_t cells[12] = {1, 0, 2, 1, 0, 1, 0, 2, 2, 1, 1, 0};
    const ft_tile_layer layer = {cells, 12U, {4, 3}, {-12, -9}};
    const ft_tile_definition tiles[] = {{{0, 0, 6, 5}}, {{0, 5, 6, 5}, 3U, 2U}};
    const ft_tilemap map = {{6, 5}, tiles, 2U, &layer, 1U};
    int32_t camera_y = -24;
    while (camera_y <= 24)
    {
        int32_t camera_x = -32;
        while (camera_x <= 32)
        {
            ft_sprite_instance output[12] = {};
            ft_size_t used = 0U;
            const uint32_t tick = static_cast<uint32_t>(camera_x + 32);
            if (tilemap_build(map, {camera_x, camera_y, 11, 7}, tick, output, 12U, used))
                return (1);
            ft_size_t expected = 0U;
            int32_t cell = 0;
            while (cell < 12)
            {
                const int32_t left = -12 + (cell % 4) * 6;
                const int32_t top = -9 + (cell / 4) * 5;
                if (cells[cell] && left < camera_x + 11 && left + 6 > camera_x && top < camera_y + 7 && top + 5 > camera_y)
                {
                    if (expected >= used)
                        return (2);
                    const ft_sprite_instance &draw = output[expected++];
                    int32_t source_x = 0;
                    if (cells[cell] == 2U)
                        source_x = static_cast<int32_t>(tick / 2U % 3U) * 6;
                    if (draw.destination.x != left - camera_x || draw.destination.y != top - camera_y
                        || draw.destination.width != 6 || draw.destination.height != 5
                        || draw.source.y != static_cast<int32_t>(cells[cell] - 1U) * 5
                        || draw.source.x != source_x)
                        return (3);
                }
                ++cell;
            }
            if (used != expected)
                return (4);
            ++camera_x;
        }
        ++camera_y;
    }
    std::puts("3185 camera positions matched exhaustive map traversal");
    return (0);
}

// Test the open interval between contact events by sampling each half unit.
// All start and target edges are integers and only one axis moves.
static int32_t check_shot(int32_t start, int32_t velocity, ft_bool vertical)
{
    const ft_box2d targets[] = {{7, 7, 1, 1}, {-5, -5, 1, 1}, {2, 2, 2, 2}};
    ft_box2d boxes[3] = {};
    ft_projectile shot = {{0, 0, 1, 1}, 0, 0, 0, 2U};
    ft_size_t index = 0U;
    while (index < 3U)
    {
        boxes[index] = targets[index];
        if (vertical)
            boxes[index].x = 0;
        else
            boxes[index].y = 0;
        ++index;
    }
    if (vertical)
    {
        shot.body.y = start;
        shot.vy = velocity;
    }
    else
    {
        shot.body.x = start;
        shot.vx = velocity;
    }
    ft_size_t expected = SIZE_MAX;
    double contact = start + velocity;
    int32_t direction = 1;
    if (velocity < 0)
        direction = -1;
    int32_t step = 0;
    while (step <= std::abs(velocity) && expected == SIZE_MAX)
    {
        double probe = start + step * direction;
        if (velocity)
            probe += 0.5 * direction;
        index = 0U;
        while (index < 3U)
        {
            const double wall = targets[index].x;
            if (probe < wall + targets[index].width && probe + 1.0 > wall)
            {
                expected = index;
                contact = start + step * direction;
                break ;
            }
            ++index;
        }
        ++step;
    }
    ft_projectile_impact impact = {};
    if (projectile_step(shot, boxes, 3U, impact))
        return (5);
    double actual = shot.body.x;
    if (vertical)
        actual = shot.body.y;
    if (impact.target != expected || std::abs(actual - contact) > 1e-8
        || ((expected == SIZE_MAX) != (shot.ticks == 1U)))
    {
        std::printf("Mismatch start %d speed %d axis %u expected %.2f got %.2f\n",
            start, velocity, static_cast<uint32_t>(vertical), contact, actual);
        return (6);
    }
    return (0);
}

int main()
{
    const int32_t status = check_visible();
    if (status)
        return (status);
    int32_t start = -16;
    while (start <= 16)
    {
        int32_t speed = -64;
        while (speed <= 64)
        {
            if (check_shot(start, speed, FT_FALSE) || check_shot(start, speed, FT_TRUE))
                return (7);
            ++speed;
        }
        ++start;
    }
    std::puts("8514 axis-aligned shot paths matched independent contact samples");
    return (0);
}
