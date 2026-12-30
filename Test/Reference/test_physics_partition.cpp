#include "../../Modules/Physics/SpatialPartition/spatial_partition.hpp"
#include <cmath>
#include <cstdio>

static double coordinate(uint32_t &seed) noexcept
{
    seed = seed * 1664525U + 1013904223U;
    return (static_cast<double>((seed >> 12U) % 41U) - 20.0);
}

static ft_bool overlaps(ft_physics_body first, ft_physics_body second) noexcept
{
    return (std::abs(first.center.x - second.center.x) <= first.half_extent.x + second.half_extent.x
        && std::abs(first.center.y - second.center.y) <= first.half_extent.y + second.half_extent.y
        && std::abs(first.center.z - second.center.z) <= first.half_extent.z + second.half_extent.z);
}

static double gap(double distance, double extent) noexcept
{
    if (std::abs(distance) <= extent)
        return (0.0);
    const double excess = std::abs(distance) - extent;
    return (excess * excess);
}

int main()
{
    ft_physics_body boxes[97];
    ft_spatial_node nodes[97];
    ft_spatial_pair pairs[4656];
    ft_spatial_partition tree;
    uint32_t seed = 121U;
    uint32_t round = 0U;

    while (round++ < 128U)
    {
        ft_size_t index = 0U;
        while (index < 97U)
        {
            boxes[index] = {{coordinate(seed), coordinate(seed), coordinate(seed)},
                {1.0 + static_cast<double>(index % 4U), 2.0, 3.0}};
            ++index;
        }
        ft_size_t count = 0U;
        if (physics_partition_build(boxes, 97U, nodes, 97U, tree) != FT_ERR_SUCCESS
            || physics_partition_pairs(tree, pairs, 4656U, count) != FT_ERR_SUCCESS)
            return (1);
        ft_size_t pair = 0U;
        index = 0U;
        while (index < 97U)
        {
            ft_size_t hits[97];
            ft_size_t nearby[97];
            ft_size_t total = 0U;
            ft_size_t neighbors = 0U;
            const ft_physics_body &area = boxes[index];
            if (physics_partition_query(tree, area, hits, 97U, total) != FT_ERR_SUCCESS
                || physics_partition_near(tree, area.center, 7.25, nearby, 97U, neighbors) != FT_ERR_SUCCESS)
                return (2);
            ft_size_t other = 0U;
            ft_size_t match = 0U;
            ft_size_t close = 0U;
            while (other < 97U)
            {
                const ft_physics_body &box = boxes[other];
                if (overlaps(area, box))
                {
                    if (match >= total || hits[match++] != other)
                        return (3);
                    if (other > index && (pair >= count || pairs[pair].first != index
                            || pairs[pair++].second != other))
                        return (4);
                }
                const double squared = gap(area.center.x - box.center.x, box.half_extent.x)
                    + gap(area.center.y - box.center.y, box.half_extent.y)
                    + gap(area.center.z - box.center.z, box.half_extent.z);
                if (squared <= 7.25 * 7.25 && (close >= neighbors || nearby[close++] != other))
                    return (5);
                ++other;
            }
            if (match != total || close != neighbors)
                return (6);
            ++index;
        }
        if (pair != count)
            return (7);
    }
    std::puts("128 rebuilt partitions, 12416 box queries and 12416 radius queries passed.");
    return (0);
}
