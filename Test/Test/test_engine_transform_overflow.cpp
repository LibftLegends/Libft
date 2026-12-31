#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include <cfloat>

static int32_t check_overflow(const ft_transform_local &parent_local,
    const ft_transform_local &local)
{
    ft_transform_tree tree;
    ft_transform_handle parent = {};
    ft_transform_handle child = {};
    ft_transform_world world = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0,
        7.0, 8.0, 9.0, 10.0, 11.0, 12.0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, parent));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(2U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, parent));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(parent, parent_local));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(child, local));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(1.0, world.xx);
    FT_ASSERT_DOUBLE_EQ(2.0, world.xy);
    FT_ASSERT_DOUBLE_EQ(3.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(4.0, world.yx);
    FT_ASSERT_DOUBLE_EQ(5.0, world.yy);
    FT_ASSERT_DOUBLE_EQ(6.0, world.position_y);
    FT_ASSERT_DOUBLE_EQ(7.0, world.xz);
    FT_ASSERT_DOUBLE_EQ(8.0, world.yz);
    FT_ASSERT_DOUBLE_EQ(9.0, world.zx);
    FT_ASSERT_DOUBLE_EQ(10.0, world.zy);
    FT_ASSERT_DOUBLE_EQ(11.0, world.zz);
    FT_ASSERT_DOUBLE_EQ(12.0, world.position_z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_local(parent, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(local.position_x, world.position_x);
    FT_ASSERT_DOUBLE_EQ(local.position_y, world.position_y);
    FT_ASSERT_DOUBLE_EQ(local.position_z, world.position_z);
    return (1);
}

FT_TEST(test_engine_transform_world_overflow_xx)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_x = DBL_MAX;
    local.scale_x = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_xy)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_x = DBL_MAX;
    local.radians = 1.5707963267948966;
    local.scale_y = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_xz)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_x = DBL_MAX;
    local.radians_y = 1.5707963267948966;
    local.scale_z = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_position_x)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_x = DBL_MAX;
    local.position_x = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_yx)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_y = DBL_MAX;
    local.radians = 1.5707963267948966;
    local.scale_x = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_yy)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_y = DBL_MAX;
    local.scale_y = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_yz)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_y = DBL_MAX;
    local.radians_x = 1.5707963267948966;
    local.scale_z = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_position_y)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_y = DBL_MAX;
    local.position_y = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_zx)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_z = DBL_MAX;
    local.radians_y = 1.5707963267948966;
    local.scale_x = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_zy)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_z = DBL_MAX;
    local.radians_x = 1.5707963267948966;
    local.scale_y = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_zz)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_z = DBL_MAX;
    local.scale_z = 2.0;
    return (check_overflow(parent_local, local));
}

FT_TEST(test_engine_transform_world_overflow_position_z)
{
    ft_transform_local parent_local = {};
    ft_transform_local local = {};
    parent_local.scale_z = DBL_MAX;
    local.position_z = 2.0;
    return (check_overflow(parent_local, local));
}
