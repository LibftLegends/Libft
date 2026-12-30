#include "spatial_partition.hpp"
#include <algorithm>
#include <cmath>

static ft_bool finite_vector(ft_physics_vector value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

static int32_t bounds(const ft_physics_body &body, ft_physics_vector &low,
    ft_physics_vector &high) noexcept
{
    const ft_physics_vector center = body.center;
    const ft_physics_vector extent = body.half_extent;

    if (!finite_vector(center) || !finite_vector(extent)
        || extent.x <= 0.0 || extent.y <= 0.0 || extent.z <= 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    low = {center.x - extent.x, center.y - extent.y, center.z - extent.z};
    high = {center.x + extent.x, center.y + extent.y, center.z + extent.z};
    if (!finite_vector(low) || !finite_vector(high)
        || low.x >= high.x || low.y >= high.y || low.z >= high.z)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

static double component(ft_physics_vector point, uint32_t axis) noexcept
{
    if (axis == 0U)
        return (point.x);
    if (axis == 1U)
        return (point.y);
    return (point.z);
}

// Each range stores its subtree bounds at the median. No child pointers
// or extra internal nodes are needed.
static void build_range(ft_spatial_node *nodes, ft_size_t size, uint32_t axis) noexcept
{
    if (size <= 1U)
        return ;
    const ft_size_t middle = size / 2U;
    std::nth_element(nodes, nodes + middle, nodes + size,
        [axis](const ft_spatial_node &left, const ft_spatial_node &right)
        {
            const double first = component(left.body.center, axis);
            const double second = component(right.body.center, axis);
            return (first < second || (first <= second && left.index < right.index));
        });
    ft_spatial_node &root = nodes[middle];
    ft_size_t index = 0U;
    while (index < size)
    {
        const ft_spatial_node &node = nodes[index++];
        root.lower = {std::min(root.lower.x, node.lower.x), std::min(root.lower.y, node.lower.y),
            std::min(root.lower.z, node.lower.z)};
        root.upper = {std::max(root.upper.x, node.upper.x), std::max(root.upper.y, node.upper.y),
            std::max(root.upper.z, node.upper.z)};
    }
    build_range(nodes, middle, (axis + 1U) % 3U);
    build_range(nodes + middle + 1U, size - middle - 1U, (axis + 1U) % 3U);
    return ;
}

int32_t physics_partition_build(const ft_physics_body *bodies, ft_size_t count,
    ft_spatial_node *storage, ft_size_t capacity, ft_spatial_partition &output) noexcept
{
    if (count && (!bodies || !storage))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_spatial_node))
        return (FT_ERR_OUT_OF_RANGE);
    if (capacity < count)
        return (FT_ERR_FULL);
    ft_size_t index = 0U;
    while (index < count)
    {
        ft_physics_vector low;
        ft_physics_vector high;
        const int32_t status = bounds(bodies[index++], low, high);
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    index = 0U;
    while (index < count)
    {
        storage[index].body = bodies[index];
        storage[index].index = index;
        (void)bounds(bodies[index], storage[index].lower, storage[index].upper);
        ++index;
    }
    build_range(storage, count, 0U);
    output = {storage, count};
    return (FT_ERR_SUCCESS);
}

struct spatial_filter
{
    ft_physics_vector lower;
    ft_physics_vector upper;
    double radius;
};

static ft_bool matches(const spatial_filter &filter, ft_physics_vector low,
    ft_physics_vector high) noexcept
{
    const ft_physics_vector point = filter.lower;
    if (filter.radius < 0.0)
        return (point.x <= high.x && filter.upper.x >= low.x
            && point.y <= high.y && filter.upper.y >= low.y
            && point.z <= high.z && filter.upper.z >= low.z);
    return (std::hypot(point.x - std::clamp(point.x, low.x, high.x),
        point.y - std::clamp(point.y, low.y, high.y),
        point.z - std::clamp(point.z, low.z, high.z)) <= filter.radius);
}

template <typename Visitor>
static void visit(const ft_spatial_node *nodes, ft_size_t size, const spatial_filter &filter,
    const Visitor &accept) noexcept
{
    if (!size)
        return ;
    const ft_size_t middle = size / 2U;
    const ft_spatial_node &node = nodes[middle];

    if (!matches(filter, node.lower, node.upper))
        return ;
    ft_physics_vector low;
    ft_physics_vector high;
    if (bounds(node.body, low, high) == FT_ERR_SUCCESS && matches(filter, low, high))
        accept(node.index);
    visit(nodes, middle, filter, accept);
    visit(nodes + middle + 1U, size - middle - 1U, filter, accept);
    return ;
}

static int32_t query(const ft_spatial_partition &partition, const spatial_filter &filter,
    ft_size_t *indices, ft_size_t capacity, ft_size_t &count) noexcept
{
    if ((!partition.nodes && partition.count) || (!indices && capacity))
        return (FT_ERR_INVALID_ARGUMENT);
    if (partition.count > PTRDIFF_MAX / sizeof(ft_spatial_node))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t found = 0U;
    visit(partition.nodes, partition.count, filter, [&](ft_size_t)
    {
        ++found;
        return ;
    });
    count = found;
    if (found > capacity)
        return (FT_ERR_FULL);
    if (found)
    {
        ft_size_t position = 0U;
        visit(partition.nodes, partition.count, filter, [&](ft_size_t index)
        {
            indices[position++] = index;
            return ;
        });
        std::sort(indices, indices + found);
    }
    return (FT_ERR_SUCCESS);
}

int32_t physics_partition_query(const ft_spatial_partition &partition,
    const ft_physics_body &area, ft_size_t *indices, ft_size_t capacity, ft_size_t &count) noexcept
{
    spatial_filter filter = {{}, {}, -1.0};
    const int32_t status = bounds(area, filter.lower, filter.upper);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (query(partition, filter, indices, capacity, count));
}

int32_t physics_partition_near(const ft_spatial_partition &partition,
    ft_physics_vector point, double radius, ft_size_t *indices, ft_size_t capacity,
    ft_size_t &count) noexcept
{
    if (!finite_vector(point) || !std::isfinite(radius) || radius < 0.0)
        return (FT_ERR_INVALID_ARGUMENT);
    return (query(partition, {point, {}, radius}, indices, capacity, count));
}

static ft_size_t collect_pairs(const ft_spatial_partition &partition, ft_spatial_pair *pairs) noexcept
{
    ft_size_t position = 0U;
    ft_size_t found = 0U;
    while (position < partition.count)
    {
        const ft_spatial_node &node = partition.nodes[position++];
        spatial_filter filter = {{}, {}, -1.0};
        (void)bounds(node.body, filter.lower, filter.upper);
        visit(partition.nodes, partition.count, filter, [&](ft_size_t index)
        {
            if (index > node.index && found < SIZE_MAX)
            {
                if (pairs)
                    pairs[found] = {node.index, index};
                ++found;
            }
            return ;
        });
    }
    return (found);
}

int32_t physics_partition_pairs(const ft_spatial_partition &partition,
    ft_spatial_pair *pairs, ft_size_t capacity, ft_size_t &count) noexcept
{
    if ((!partition.nodes && partition.count) || (!pairs && capacity))
        return (FT_ERR_INVALID_ARGUMENT);
    if (partition.count > PTRDIFF_MAX / sizeof(ft_spatial_node))
        return (FT_ERR_OUT_OF_RANGE);
    const ft_size_t found = collect_pairs(partition, nullptr);
    if (found > PTRDIFF_MAX / sizeof(ft_spatial_pair))
        return (FT_ERR_OUT_OF_RANGE);
    count = found;
    if (found > capacity)
        return (FT_ERR_FULL);
    if (found)
    {
        (void)collect_pairs(partition, pairs);
        std::sort(pairs, pairs + found, [](const ft_spatial_pair &left, const ft_spatial_pair &right)
        {
            return (left.first < right.first || (left.first == right.first && left.second < right.second));
        });
    }
    return (FT_ERR_SUCCESS);
}
