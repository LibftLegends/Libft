#include "../../Modules/Voxel/Streaming/streaming.hpp"
#include <cstdio>
#include <cstdlib>

struct resident_grid
{
    ft_bool cells[13][13];
};

static int32_t apply(void *context, int64_t x, int64_t z, ft_bool load) noexcept
{
    resident_grid &grid = *static_cast<resident_grid *>(context);

    if (x < -6 || x > 6 || z < -6 || z > 6 || grid.cells[x + 6][z + 6] == load)
        return (FT_ERR_INVALID_ARGUMENT);
    grid.cells[x + 6][z + 6] = load;
    return (FT_ERR_SUCCESS);
}

int main()
{
    uint32_t test = 0U;

    while (test < 2916U)
    {
        const ft_chunk_window source = {0, 0, test % 3U};
        const ft_chunk_window target = {static_cast<int32_t>(test / 9U % 9U) - 4,
            static_cast<int32_t>(test / 81U % 9U) - 4, test / 3U % 3U};
        const ft_size_t budget = test / 729U + 1U;
        resident_grid grid = {};
        const int32_t radius = static_cast<int32_t>(source.radius);
        int32_t x = -radius;
        while (x <= radius)
        {
            int32_t z = -radius;
            while (z <= radius)
                grid.cells[x + 6][z++ + 6] = FT_TRUE;
            ++x;
        }
        ft_size_t cursor = 0U;
        ft_bool complete = FT_FALSE;
        while (!complete)
        {
            const ft_size_t previous = cursor;
            if (voxel_stream_step(&source, &target, budget, apply, &grid, cursor, complete)
                != FT_ERR_SUCCESS || cursor <= previous || cursor - previous > budget || cursor > 50U)
                return (1);
        }
        x = -6;
        while (x <= 6)
        {
            int32_t z = -6;
            while (z <= 6)
            {
                const ft_bool expected = std::abs(target.x - x) <= target.radius
                    && std::abs(target.z - z) <= target.radius;
                if (grid.cells[x + 6][z + 6] != expected)
                    return (1);
                ++z;
            }
            ++x;
        }
        ++test;
    }
    std::printf("2916 window moves verified\n");
    return (0);
}
