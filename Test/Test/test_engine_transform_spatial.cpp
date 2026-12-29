#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include <limits>

static constexpr double QUARTER_TURN = 1.5707963267948966;

FT_TEST(test_engine_transform_spatial_defaults_and_reset)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(15U, handle));
    local.position_z = 7.0;
    local.radians_x = 0.25;
    local.radians_y = -0.5;
    local.scale_z = -2.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(7.0, world.position_z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, {3.0, 4.0, QUARTER_TURN}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(0.0, world.xz);
    FT_ASSERT_DOUBLE_EQ(0.0, world.yz);
    FT_ASSERT_DOUBLE_EQ(0.0, world.zx);
    FT_ASSERT_DOUBLE_EQ(0.0, world.zy);
    FT_ASSERT_DOUBLE_EQ(1.0, world.zz);
    FT_ASSERT_DOUBLE_EQ(0.0, world.position_z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(15U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
    FT_ASSERT_DOUBLE_EQ(0.0, local.position_z);
    FT_ASSERT_DOUBLE_EQ(0.0, local.radians_x);
    FT_ASSERT_DOUBLE_EQ(0.0, local.radians_y);
    FT_ASSERT_DOUBLE_EQ(1.0, local.scale_z);
    return (1);
}

FT_TEST(test_engine_transform_spatial_axis_order_and_scale)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    local.radians_x = QUARTER_TURN;
    local.radians_y = QUARTER_TURN;
    local.scale_x = 2.0;
    local.scale_y = 3.0;
    local.scale_z = -4.0;
    local.position_z = -8.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    // X maps to -Z, Y to X, and reflected Z to Y.
    FT_ASSERT_DOUBLE_EQ(0.0, world.xx);
    FT_ASSERT_DOUBLE_EQ(3.0, world.xy);
    FT_ASSERT_DOUBLE_EQ(0.0, world.xz);
    FT_ASSERT_DOUBLE_EQ(0.0, world.yx);
    FT_ASSERT_DOUBLE_EQ(0.0, world.yy);
    FT_ASSERT_DOUBLE_EQ(4.0, world.yz);
    FT_ASSERT_DOUBLE_EQ(-2.0, world.zx);
    FT_ASSERT_DOUBLE_EQ(0.0, world.zy);
    FT_ASSERT_DOUBLE_EQ(0.0, world.zz);
    FT_ASSERT_DOUBLE_EQ(-8.0, world.position_z);
    local.radians = QUARTER_TURN;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(handle, world));
    FT_ASSERT_DOUBLE_EQ(3.0, world.yy);
    FT_ASSERT_DOUBLE_EQ(-4.0, world.xz);
    FT_ASSERT_DOUBLE_EQ(-2.0, world.zx);
    return (1);
}

FT_TEST(test_engine_transform_spatial_mixed_chain_move_and_detach)
{
    ft_transform_tree tree;
    ft_transform_tree destination;
    ft_transform_handle root = {};
    ft_transform_handle pivot = {};
    ft_transform_handle child = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, pivot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(3U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(pivot, root));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, pivot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(root, {5.0, 7.0, QUARTER_TURN, 2.0, 3.0}));
    local.radians_x = QUARTER_TURN;
    local.position_z = 1.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(pivot, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, {3.0, 4.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(5.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(13.0, world.position_y);
    FT_ASSERT_DOUBLE_EQ(5.0, world.position_z);
    FT_ASSERT_DOUBLE_EQ(3.0, world.xz);
    FT_ASSERT_DOUBLE_EQ(2.0, world.yx);
    FT_ASSERT_DOUBLE_EQ(1.0, world.zy);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.remove(pivot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(3.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(4.0, world.position_y);
    FT_ASSERT_DOUBLE_EQ(0.0, world.position_z);
    FT_ASSERT_DOUBLE_EQ(1.0, world.zz);
    return (1);
}

FT_TEST(test_engine_transform_spatial_nonfinite_preserves_local)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_transform_local initial = {2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0};
    const double invalid[] = {std::numeric_limits<double>::quiet_NaN(),
        std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity()};
    double ft_transform_local::*fields[] = {&ft_transform_local::position_z,
        &ft_transform_local::radians_x, &ft_transform_local::radians_y, &ft_transform_local::scale_z};
    uint32_t field = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(handle, initial));
    while (field < 4U)
    {
        uint32_t index = 0U;

        while (index < 3U)
        {
            ft_transform_local local = initial;

            local.*fields[field] = invalid[index++];
            FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_local(handle, local));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_local(handle, local));
            FT_ASSERT_DOUBLE_EQ(initial.position_z, local.position_z);
            FT_ASSERT_DOUBLE_EQ(initial.radians_x, local.radians_x);
            FT_ASSERT_DOUBLE_EQ(initial.radians_y, local.radians_y);
            FT_ASSERT_DOUBLE_EQ(initial.scale_z, local.scale_z);
        }
        ++field;
    }
    return (1);
}

FT_TEST(test_engine_transform_spatial_depth_overflow_and_collapse)
{
    ft_transform_tree tree;
    ft_transform_handle parent = {};
    ft_transform_handle child = {};
    ft_transform_local local;
    ft_transform_world world = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, parent));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, parent));
    local.scale_z = std::numeric_limits<double>::max();
    local.position_z = 7.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(parent, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(parent, world));
    local = {};
    local.position_z = 2.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, local));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(7.0, world.position_z);
    FT_ASSERT_DOUBLE_EQ(std::numeric_limits<double>::max(), world.zz);
    local.position_z = 0.0;
    local.radians_y = QUARTER_TURN;
    local.scale_x = 2.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, local));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(7.0, world.position_z);
    local = {};
    local.scale_z = 0.0;
    local.position_z = 4.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(parent, local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(4.0, world.position_z);
    FT_ASSERT_DOUBLE_EQ(0.0, world.zx);
    FT_ASSERT_DOUBLE_EQ(0.0, world.zy);
    FT_ASSERT_DOUBLE_EQ(0.0, world.zz);
    return (1);
}
