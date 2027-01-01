#include "occlusion.hpp"

static double side_of_line(double x1, double y1, double x2, double y2,
    double x, double y) noexcept
{
    return ((x2 - x1) * (y - y1) - (y2 - y1) * (x - x1));
}

static ft_bool opposite_sides(double first, double second) noexcept
{
    return ((first < 0 && second > 0) || (first > 0 && second < 0));
}

int32_t audio_occlusion(int32_t x, int32_t y, int32_t listener_x, int32_t listener_y,
    const ft_sound_wall *walls, ft_size_t count, uint32_t &gain) noexcept
{
    if (!walls && count)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t result = 1000;
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_sound_wall &wall = walls[index++];
        if (wall.transmission > 1000 || (wall.x1 == wall.x2 && wall.y1 == wall.y2))
            return (FT_ERR_INVALID_ARGUMENT);
        if (opposite_sides(side_of_line(x,y,listener_x,listener_y,wall.x1,wall.y1),
                side_of_line(x,y,listener_x,listener_y,wall.x2,wall.y2))
            && opposite_sides(side_of_line(wall.x1,wall.y1,wall.x2,wall.y2,x,y),
                side_of_line(wall.x1,wall.y1,wall.x2,wall.y2,listener_x,listener_y)))
            result = (result * wall.transmission + 500) / 1000;
    }
    gain = result;
    return (FT_ERR_SUCCESS);
}
