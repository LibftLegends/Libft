#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

FT_TEST(test_engine_transform_zero_handle)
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

    const ft_transform_handle invalid = {};
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_malformed_handle)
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

    const ft_transform_handle invalid = {1U, 0U};
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(child, invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_past_end_handle)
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

    const ft_transform_handle invalid = {3U, root.generation};
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(child, invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_max_index_handle)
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

    const ft_transform_handle invalid = {UINT64_MAX, root.generation};
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(child, invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_wrong_slot_handle)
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

    const ft_transform_handle invalid = {child.index, root.generation};
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(child, invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_foreign_handle)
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
    ft_transform_tree foreign;
    ft_transform_handle foreign_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, foreign.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, foreign.create(1U, foreign_handle));
    const ft_transform_handle invalid = foreign_handle;
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(child, invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_removed_handle)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(leaf));
    const ft_transform_handle invalid = leaf;
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(child, invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_reused_handle)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(3U, output));
    FT_ASSERT_EQ(leaf.index, output.index);
    FT_ASSERT_NEQ(leaf.generation, output.generation);
    const ft_transform_handle invalid = leaf;
    ft_transform_local local = {8.0, 9.0};
    ft_transform_world world = {4.0, 3.0, 2.0, 1.0, 9.0, 8.0};
    output = root;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(invalid));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_local(invalid, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_local(invalid, local));
    FT_ASSERT_DOUBLE_EQ(8.0, local.position_x);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_world(invalid, world));
    FT_ASSERT_DOUBLE_EQ(8.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.get_parent(invalid, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(invalid, root));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.set_parent(child, invalid));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    return (1);
}

FT_TEST(test_engine_transform_stable_ids_and_capacity)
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
    output = root;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.create(0U, output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.find(0U, output));
    FT_ASSERT_EQ(FT_ERR_FULL, tree.create(UINT64_MAX, output));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, tree.create(3U, output));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.find(4U, output));
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(root));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, tree.create(3U, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(UINT64_MAX, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.find(UINT64_MAX, root));
    FT_ASSERT_EQ(root.index, output.index);
    FT_ASSERT_EQ(root.generation, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.find(1U, output));
    return (1);
}
