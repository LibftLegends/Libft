#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

FT_TEST(test_engine_transform_cycles_preserve_existing_edges)
{
    ft_transform_tree tree;
    ft_transform_handle root = {};
    ft_transform_handle child = {};
    ft_transform_handle leaf = {};
    ft_transform_handle output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(3U, leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(leaf, child));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_parent(child, child));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_parent(child, leaf));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_parent(root, leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(root, output));
    FT_ASSERT_EQ(0U, output.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(leaf, output));
    FT_ASSERT_EQ(child.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_detach_reparent_and_remove)
{
    ft_transform_tree tree;
    ft_transform_handle root = {};
    ft_transform_handle child = {};
    ft_transform_handle leaf = {};
    ft_transform_handle output = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(3U, leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(leaf, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, {4.0, 5.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(0U, output.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(4U, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(0U, output.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(leaf, output));
    FT_ASSERT_EQ(child.generation, output.generation);
    ft_transform_world world = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(leaf, world));
    FT_ASSERT_DOUBLE_EQ(4.0, world.position_x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(leaf, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(leaf, world));
    FT_ASSERT_DOUBLE_EQ(0.0, world.position_x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(0U, output.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(leaf, output));
    FT_ASSERT_EQ(0U, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_deep_iterative_hierarchy)
{
    ft_transform_tree tree;
    ft_transform_handle first = {};
    ft_transform_handle last = {};
    ft_transform_world world = {};
    uint64_t index = 1U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2048U));
    while (index <= 2048U)
    {
        ft_transform_handle next = {};

        FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(index, next));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(next, {1.0, -2.0}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(next, last));
        if (index == 1U)
            first = next;
        last = next;
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_parent(first, last));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(last, world));
    FT_ASSERT_DOUBLE_EQ(2048.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(-4096.0, world.position_y);
    return (1);
}
