#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Sprite/sprite.hpp"
#include <limits>

FT_TEST(test_graphics_sprite_plain)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(1, pivot.x);
    FT_ASSERT_EQ(1, pivot.y);
    FT_ASSERT_EQ(4U, image.count);
    FT_ASSERT_EQ(1234U, out[0] * 1000U + out[1] * 100U + out[2] * 10U + out[3]);
    return (1);
}

FT_TEST(test_graphics_sprite_x)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.flip_x = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(1, pivot.x);
    FT_ASSERT_EQ(1, pivot.y);
    FT_ASSERT_EQ(4U, image.count);
    FT_ASSERT_EQ(2143U, out[0] * 1000U + out[1] * 100U + out[2] * 10U + out[3]);
    return (1);
}

FT_TEST(test_graphics_sprite_y)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.flip_y = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(1, pivot.x);
    FT_ASSERT_EQ(1, pivot.y);
    FT_ASSERT_EQ(4U, image.count);
    FT_ASSERT_EQ(3412U, out[0] * 1000U + out[1] * 100U + out[2] * 10U + out[3]);
    return (1);
}

FT_TEST(test_graphics_sprite_both)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.flip_x = FT_TRUE;
    pose.flip_y = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(1, pivot.x);
    FT_ASSERT_EQ(1, pivot.y);
    FT_ASSERT_EQ(4U, image.count);
    FT_ASSERT_EQ(4321U, out[0] * 1000U + out[1] * 100U + out[2] * 10U + out[3]);
    return (1);
}

FT_TEST(test_graphics_sprite_quarter)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.radians = 1.5707963267948966;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(1, pivot.x);
    FT_ASSERT_EQ(1, pivot.y);
    FT_ASSERT_EQ(4U, image.count);
    FT_ASSERT_EQ(3142U, out[0] * 1000U + out[1] * 100U + out[2] * 10U + out[3]);
    return (1);
}

FT_TEST(test_graphics_sprite_reverse)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.radians = -1.5707963267948966;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(1, pivot.x);
    FT_ASSERT_EQ(1, pivot.y);
    FT_ASSERT_EQ(4U, image.count);
    FT_ASSERT_EQ(2413U, out[0] * 1000U + out[1] * 100U + out[2] * 10U + out[3]);
    return (1);
}

FT_TEST(test_graphics_sprite_pivot)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.pivot = {0, 0};
    pose.radians = 1.5707963267948966;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(2, pivot.x);
    FT_ASSERT_EQ(0, pivot.y);
    return (1);
}

FT_TEST(test_graphics_sprite_diagonal)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.radians = 0.7853981633974483;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_bake(atlas, pose, out, 16U, image, pivot));
    FT_ASSERT_EQ(16U, image.count);
    FT_ASSERT_EQ(0U, out[0]);
    FT_ASSERT_EQ(0U, out[15]);
    return (1);
}

FT_TEST(test_graphics_sprite_stable)
{
    ft_sprite_draw draws[] = {{{{1, 0, 1, 1}, {}}, 2}, {{{2, 0, 1, 1}, {}}, -1},
        {{{3, 0, 1, 1}, {}}, 2}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_order(draws, 3U));
    FT_ASSERT_EQ(2, draws[0].sprite.source.x);
    FT_ASSERT_EQ(1, draws[1].sprite.source.x);
    FT_ASSERT_EQ(3, draws[2].sprite.source.x);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sprite_order(nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sprite_order(nullptr, 0U));
    return (1);
}

FT_TEST(test_graphics_sprite_short)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};

    FT_ASSERT(sprite_bake(atlas, pose, out, 3U, image, pivot) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9, pivot.x);
    FT_ASSERT_EQ(0U, image.count);
    FT_ASSERT_EQ(99U, out[0]);
    return (1);
}

FT_TEST(test_graphics_sprite_bad_atlas)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    atlas.stride = 1U;
    FT_ASSERT(sprite_bake(atlas, pose, out, 16U, image, pivot) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9, pivot.x);
    FT_ASSERT_EQ(0U, image.count);
    FT_ASSERT_EQ(99U, out[0]);
    return (1);
}

FT_TEST(test_graphics_sprite_bad_pivot)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.pivot.x = -1;
    FT_ASSERT(sprite_bake(atlas, pose, out, 16U, image, pivot) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9, pivot.x);
    FT_ASSERT_EQ(0U, image.count);
    FT_ASSERT_EQ(99U, out[0]);
    return (1);
}

FT_TEST(test_graphics_sprite_bad_source)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.source.y = 1;
    FT_ASSERT(sprite_bake(atlas, pose, out, 16U, image, pivot) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9, pivot.x);
    FT_ASSERT_EQ(0U, image.count);
    FT_ASSERT_EQ(99U, out[0]);
    return (1);
}

FT_TEST(test_graphics_sprite_nonfinite)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    pose.radians = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT(sprite_bake(atlas, pose, out, 16U, image, pivot) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9, pivot.x);
    FT_ASSERT_EQ(0U, image.count);
    FT_ASSERT_EQ(99U, out[0]);
    return (1);
}

FT_TEST(test_graphics_sprite_alias)
{
    uint32_t cells[] = {1, 2, 0, 3, 4};
    ft_sprite_view atlas = {cells, 5U, {2, 2}, 3U};
    ft_sprite_pose pose = {{0, 0, 2, 2}, {1, 1}};
    ft_sprite_view image = {};
    ft_render_point pivot = {9, 9};
    uint32_t out[16] = {99};
    atlas.pixels = out;
    FT_ASSERT(sprite_bake(atlas, pose, out, 16U, image, pivot) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(9, pivot.x);
    FT_ASSERT_EQ(0U, image.count);
    FT_ASSERT_EQ(99U, out[0]);
    return (1);
}
