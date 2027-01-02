#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Animation2D/animation2d.hpp"

FT_TEST(test_graphics_animation2d_additional_boundaries)
{
    ft_size_t parents[2]{SIZE_MAX,0};
    ft_bone_pose pose[2]{{1.7e308,0,0},{1.7e308,0,0}},scratch[2]{},output[2]{};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, blend_skeleton(parents,pose,pose,2,1.0,scratch,output));
    FT_ASSERT_EQ(1, (output[0].x < 1));
    return (1);
}

FT_TEST(test_graphics_animation2d_partial_scratch_overlap)
{
    ft_size_t parents[2]{SIZE_MAX, 1};
    ft_bone_pose source[2]{{2, 0, 0}, {3, 0, 0}};
    ft_bone_pose storage[4]{{7, 0, 0}, {8, 0, 0}, {9, 0, 0}, {}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blend_skeleton(parents, source, source,
        2, 0.5, storage + 1, storage));
    FT_ASSERT_DOUBLE_EQ(8.0, storage[1].x);
    parents[1] = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blend_skeleton(parents, source, source,
        2, 0.5, storage, storage + 1));
    FT_ASSERT_DOUBLE_EQ(7.0, storage[0].x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blend_skeleton(parents, source, source,
        2, 0.5, storage, storage + 2));
    FT_ASSERT_DOUBLE_EQ(5.0, storage[3].x);
    return (1);
}

FT_TEST(test_graphics_animation2d_partial_input_overlap)
{
    ft_size_t parents[2]{SIZE_MAX, 0};
    ft_bone_pose source[3]{{2, 0, 0}, {3, 0, 0}, {4, 0, 0}};
    ft_bone_pose target[2]{{6, 0, 0}, {1, 0, 0}};
    ft_bone_pose output[2]{{7, 0, 0}, {}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blend_skeleton(parents, source, target,
        2, 0.5, source + 1, output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blend_skeleton(parents, target, source + 1,
        2, 0.5, source, output));
    FT_ASSERT_DOUBLE_EQ(3.0, source[1].x);
    FT_ASSERT_DOUBLE_EQ(7.0, output[0].x);
    ft_bone_pose scratch[2]{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blend_skeleton(parents, source, target,
        SIZE_MAX / sizeof(ft_bone_pose) + 1, 0.5, scratch, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blend_skeleton(parents, source, target,
        2, 0.5, scratch, source));
    FT_ASSERT_DOUBLE_EQ(4.0, source[0].x);
    FT_ASSERT_DOUBLE_EQ(6.0, source[1].x);
    return (1);
}

FT_TEST(test_graphics_animation2d_chain)
{
    ft_size_t parents[2]{SIZE_MAX,0};
    ft_bone_pose from[2]{{0,0,0},{2,0,0}}, to[2]{{4,0,3.141592653589793},{2,0,0}};
    ft_bone_pose scratch[2]{}, output[2]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blend_skeleton(parents, from, to, 2, 0.5, scratch, output));
    FT_ASSERT_EQ(1, (output[1].x > 1.999 && output[1].x < 2.001));
    FT_ASSERT_EQ(1, (output[1].y > 1.999 && output[1].y < 2.001));
    to[0].radians = 6.2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blend_skeleton(parents, from, to, 2, 0.5, scratch, output));
    FT_ASSERT_EQ(1, (output[0].radians < 0.0 && output[0].radians > -0.05));
    return (1);
}

FT_TEST(test_graphics_animation2d_cycle)
{
    ft_size_t parents[2]{SIZE_MAX,1};
    ft_bone_pose pose[2]{}, scratch[2]{}, output[2]{{7,0,0},{}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blend_skeleton(parents,pose,pose,2,1.0,scratch,output));
    FT_ASSERT_EQ(1, (output[0].x > 6.9));
    parents[1] = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, blend_skeleton(parents,pose,pose,2,-1.0,scratch,output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, blend_skeleton(parents,pose,pose,2,1.0,scratch,output));
    return (1);
}
