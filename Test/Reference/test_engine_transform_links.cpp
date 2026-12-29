#include "../../Modules/Engine/Transform/transform.hpp"
#include <cstdio>
#include <cinttypes>

static constexpr uint32_t COUNT = 97U;

struct reference_node
{
    ft_transform_handle handle;
    uint32_t parent;
    ft_bool alive;
};

// Index zero is the empty parent. Track links by ID without slot indices.
static ft_bool verify_nodes(const ft_transform_tree &tree, const reference_node *nodes)
{
    uint32_t index = 1U;

    while (index <= COUNT)
    {
        const reference_node &node = nodes[index];
        ft_transform_handle found = {};
        ft_transform_handle parent = {};
        const int32_t status = tree.find(index, found);
        const int32_t linked = tree.get_parent(node.handle, parent);

        if (node.alive)
        {
            const ft_transform_handle expected = nodes[node.parent].handle;

            if (status != FT_ERR_SUCCESS || found.index != node.handle.index
                || found.generation != node.handle.generation || linked != FT_ERR_SUCCESS
                || parent.index != expected.index || parent.generation != expected.generation)
                return (FT_FALSE);
        }
        else if (status != FT_ERR_NOT_FOUND || linked != FT_ERR_NOT_FOUND)
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static ft_bool modify_node(ft_transform_tree &tree, reference_node *nodes, uint32_t value)
{
    const uint32_t index = 1U + value % COUNT;
    reference_node &node = nodes[index];

    if (!node.alive)
    {
        const ft_transform_handle stale = node.handle;
        ft_transform_handle parent = {};

        if (tree.create(index, node.handle) != FT_ERR_SUCCESS
            || tree.get_parent(stale, parent) != FT_ERR_NOT_FOUND)
            return (FT_FALSE);
        node.alive = FT_TRUE;
        node.parent = 0U;
        return (FT_TRUE);
    }
    if (value >> 30U == 0U)
    {
        if (tree.remove(node.handle) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        node.alive = FT_FALSE;
        uint32_t child = 1U;

        while (child <= COUNT)
        {
            if (nodes[child].parent == index)
                nodes[child].parent = 0U;
            ++child;
        }
        return (FT_TRUE);
    }
    uint32_t parent = 1U + (value >> 12U) % COUNT;

    if (!nodes[parent].alive)
        parent = 0U;
    uint32_t ancestor = parent;

    while (ancestor != 0U && ancestor != index)
        ancestor = nodes[ancestor].parent;
    const int32_t status = tree.set_parent(node.handle, nodes[parent].handle);

    if (ancestor == index)
        return (status == FT_ERR_INVALID_ARGUMENT);
    if (status != FT_ERR_SUCCESS)
        return (FT_FALSE);
    node.parent = parent;
    return (FT_TRUE);
}

int main()
{
    ft_transform_tree tree;
    reference_node nodes[COUNT + 1U] = {};
    uint32_t state = 42U;
    uint32_t step = 0U;

    if (tree.initialize(COUNT) != FT_ERR_SUCCESS)
        return (1);
    while (step < 100000U)
    {
        state = state * 1664525U + 1013904223U;
        if (step % 431U == 0U)
        {
            ft_transform_tree temporary;

            if (temporary.move(tree) != FT_ERR_SUCCESS || tree.move(temporary) != FT_ERR_SUCCESS)
                return (1);
        }
        if (!modify_node(tree, nodes, state) || !verify_nodes(tree, nodes))
        {
            std::fprintf(stderr, "Transform link mismatch at step %" PRIu32 "\n", step);
            return (1);
        }
        ++step;
    }
    return (tree.destroy());
}
