#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"
#include <limits>

FT_TEST(test_engine_transform_identity_after_reuse)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {5.0, -6.0, 0.6, 2.0, 3.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
    FT_ASSERT_DOUBLE_EQ(0.0, local.radians);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(1.0, world.xx);
    FT_ASSERT_DOUBLE_EQ(0.0, world.xy);
    FT_ASSERT_DOUBLE_EQ(0.0, world.yx);
    FT_ASSERT_DOUBLE_EQ(1.0, world.yy);
    FT_ASSERT_DOUBLE_EQ(0.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(0.0, world.position_y);
    return (1);
}

FT_TEST(test_engine_transform_position_x_nonfinite_preserves_local)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {1.0, 2.0, 3.0, 4.0, 5.0}));
    local.position_x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.position_x = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.position_x = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
    FT_ASSERT_DOUBLE_EQ(1.0, local.position_x);
    FT_ASSERT_DOUBLE_EQ(2.0, local.position_y);
    FT_ASSERT_DOUBLE_EQ(3.0, local.radians);
    FT_ASSERT_DOUBLE_EQ(4.0, local.scale_x);
    FT_ASSERT_DOUBLE_EQ(5.0, local.scale_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(1.0, world.position_x);
    return (1);
}

FT_TEST(test_engine_transform_position_y_nonfinite_preserves_local)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {1.0, 2.0, 3.0, 4.0, 5.0}));
    local.position_y = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.position_y = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.position_y = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
    FT_ASSERT_DOUBLE_EQ(1.0, local.position_x);
    FT_ASSERT_DOUBLE_EQ(2.0, local.position_y);
    FT_ASSERT_DOUBLE_EQ(3.0, local.radians);
    FT_ASSERT_DOUBLE_EQ(4.0, local.scale_x);
    FT_ASSERT_DOUBLE_EQ(5.0, local.scale_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(1.0, world.position_x);
    return (1);
}

FT_TEST(test_engine_transform_radians_nonfinite_preserves_local)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {1.0, 2.0, 3.0, 4.0, 5.0}));
    local.radians = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.radians = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.radians = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
    FT_ASSERT_DOUBLE_EQ(1.0, local.position_x);
    FT_ASSERT_DOUBLE_EQ(2.0, local.position_y);
    FT_ASSERT_DOUBLE_EQ(3.0, local.radians);
    FT_ASSERT_DOUBLE_EQ(4.0, local.scale_x);
    FT_ASSERT_DOUBLE_EQ(5.0, local.scale_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(1.0, world.position_x);
    return (1);
}

FT_TEST(test_engine_transform_scale_x_nonfinite_preserves_local)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {1.0, 2.0, 3.0, 4.0, 5.0}));
    local.scale_x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.scale_x = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.scale_x = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
    FT_ASSERT_DOUBLE_EQ(1.0, local.position_x);
    FT_ASSERT_DOUBLE_EQ(2.0, local.position_y);
    FT_ASSERT_DOUBLE_EQ(3.0, local.radians);
    FT_ASSERT_DOUBLE_EQ(4.0, local.scale_x);
    FT_ASSERT_DOUBLE_EQ(5.0, local.scale_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(1.0, world.position_x);
    return (1);
}

FT_TEST(test_engine_transform_scale_y_nonfinite_preserves_local)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {1.0, 2.0, 3.0, 4.0, 5.0}));
    local.scale_y = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.scale_y = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    local.scale_y = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
    FT_ASSERT_DOUBLE_EQ(1.0, local.position_x);
    FT_ASSERT_DOUBLE_EQ(2.0, local.position_y);
    FT_ASSERT_DOUBLE_EQ(3.0, local.radians);
    FT_ASSERT_DOUBLE_EQ(4.0, local.scale_x);
    FT_ASSERT_DOUBLE_EQ(5.0, local.scale_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(1.0, world.position_x);
    return (1);
}

FT_TEST(test_engine_transform_rotation_nonuniform_scale_and_reflection)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    ft_transform_handle child = {};
    const double quarter_turn = 1.5707963267948966;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {10.0, 20.0, quarter_turn, 2.0, 3.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, {4.0, -2.0, quarter_turn, -2.0, 0.5}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(16.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(28.0, world.position_y);
    FT_ASSERT_DOUBLE_EQ(6.0, world.xx);
    FT_ASSERT_DOUBLE_EQ(0.0, world.xy);
    FT_ASSERT_DOUBLE_EQ(0.0, world.yx);
    FT_ASSERT_DOUBLE_EQ(-1.0, world.yy);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {3.0, 4.0, 0.0, 0.0, 0.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(3.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(4.0, world.position_y);
    FT_ASSERT_DOUBLE_EQ(0.0, world.xx);
    FT_ASSERT_DOUBLE_EQ(0.0, world.yy);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(child, local));
    FT_ASSERT_DOUBLE_EQ(-2.0, local.scale_x);
    return (1);
}

FT_TEST(test_engine_transform_overflow_preserves_output_and_recovers)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    ft_transform_handle child = {};
    const double largest = std::numeric_limits<double>::max();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {0.0, 1.0, 0.0, largest, 1.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(largest, world.xx);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, {2.0, 0.0}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(largest, world.xx);
    FT_ASSERT_DOUBLE_EQ(1.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, {0.0, 0.0, 0.0, 2.0, 1.0}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, tree.get_world(child, world));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(child, local));
    FT_ASSERT_DOUBLE_EQ(2.0, local.scale_x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(2.0, world.xx);
    return (1);
}
