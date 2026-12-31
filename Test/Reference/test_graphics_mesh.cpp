#include "../../Modules/Graphics/Mesh/mesh.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    const ft_render_position points[] = {{1, -3, 5}, {2, 4, -1}, {-2, 2, 0}, {3, 5, 9}};
    const ft_transform_world world = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    const double matrix[3][4] = {{1, 2, 7, 3}, {4, 5, 8, 6}, {9, 10, 11, 12}};
    uint32_t indices[6] = {};
    ft_render_triangle output[2] = {};
    uint32_t test = 0U;

    while (test < 4096U)
    {
        uint32_t index = 0U;
        while (index < 6U)
        {
            indices[index] = (test >> (2U * index)) & 3U;
            ++index;
        }
        if (mesh_expand({points, 4U, indices, 6U}, world, test, output, 2U) != FT_ERR_SUCCESS)
            return (1);
        index = 0U;
        while (index < 6U)
        {
            const ft_render_position point = points[indices[index]];
            const double input[] = {point.x, point.y, point.z, 1};
            const ft_render_position actual = output[index / 3U].vertices[index % 3U];
            const double values[] = {actual.x, actual.y, actual.z};
            uint32_t row = 0U;
            while (row < 3U)
            {
                double sum = 0;
                uint32_t column = 0U;
                while (column < 4U)
                {
                    sum += matrix[row][column] * input[column];
                    ++column;
                }
                if (!(std::abs(values[row] - sum) < 1e-10) || output[index / 3U].color != test)
                    return (1);
                ++row;
            }
            ++index;
        }
        ++test;
    }
    std::printf("4096 mesh index lists verified\n");
    return (0);
}
