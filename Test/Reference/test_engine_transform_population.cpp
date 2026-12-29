#include "../../Modules/Engine/Transform/transform.hpp"
#include <chrono>
#include <cstdio>
#include <cinttypes>
#include <cmath>

static constexpr uint32_t COUNT = 10000U;

static int64_t elapsed(std::chrono::steady_clock::time_point start)
{
    return (std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - start).count());
}

static int32_t measure()
{
    static ft_transform_handle handles[COUNT];
    ft_transform_tree tree;
    uint32_t index = 0U;

    if (tree.initialize(COUNT) != FT_ERR_SUCCESS)
        return (1);
    auto start = std::chrono::steady_clock::now();

    while (index < COUNT)
    {
        ft_transform_local local;

        local.position_x = static_cast<double>(index);
        local.position_z = 1.0;
        local.radians_y = 0.125;
        if (tree.create(index + 1U, handles[index]) != FT_ERR_SUCCESS
            || tree.set_local(handles[index], local) != FT_ERR_SUCCESS)
            return (1);
        if (index % 10U != 0U
            && tree.set_parent(handles[index], handles[index - 1U]) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const int64_t creation = elapsed(start);

    start = std::chrono::steady_clock::now();
    while (index > 0U)
    {
        ft_transform_handle found = {};

        --index;
        if (tree.find(index + 1U, found) != FT_ERR_SUCCESS
            || found.index != handles[index].index || found.generation != handles[index].generation)
            return (1);
    }
    const int64_t lookup = elapsed(start);
    double sum = 0.0;

    start = std::chrono::steady_clock::now();
    while (index < COUNT)
    {
        ft_transform_world world = {};

        if (tree.get_world(handles[index++], world) != FT_ERR_SUCCESS)
            return (1);
        sum += world.position_z;
    }
    const int64_t world_time = elapsed(start);

    if (!std::isfinite(sum))
        return (1);
    start = std::chrono::steady_clock::now();
    index = 0U;
    while (index < COUNT)
    {
        if (tree.remove(handles[index++]) != FT_ERR_SUCCESS)
            return (1);
    }
    const int64_t removal = elapsed(start);

    if (tree.destroy() != FT_ERR_SUCCESS)
        return (1);
    std::printf("%" PRId64 ",%" PRId64 ",%" PRId64 ",%" PRId64 ",%.12g\n",
        creation, lookup, world_time, removal, sum);
    return (0);
}

int main()
{
    uint32_t iteration = 0U;

    std::puts("create_us,find_us,world_us,remove_us,depth_sum");
    while (iteration++ < 7U)
    {
        if (measure() != 0)
            return (1);
    }
    return (0);
}
