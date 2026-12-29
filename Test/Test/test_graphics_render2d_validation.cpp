#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"

static constexpr uint32_t PIXELS[] = {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX};
static constexpr ft_sprite_view IMAGE = {PIXELS, 4U, {2, 2}, 2U};
static constexpr ft_render_rect TILE = {0, 0, 2, 2};

FT_TEST(test_graphics_render2d_invalid_views_leave_frame_intact)
{
    ft_renderer renderer;
    ft_render_frame frame = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(42U));
    const ft_sprite_view invalid[] = {{nullptr, 4U, {2, 2}, 2U},
        {PIXELS, 4U, {0, 2}, 2U}, {PIXELS, 4U, {2, -1}, 2U}, {PIXELS, 4U, {2, 2}, 1U}};
    const ft_sprite_view truncated[] = {{PIXELS, 3U, {2, 2}, 2U},
        {PIXELS, 1U, {2, 1}, 2U}, {PIXELS, 4U, {2, 2}, UINT64_MAX},
        {PIXELS, UINT64_MAX, {2, 2}, 2U}};
    ft_size_t index = 0U;

    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_sprite(renderer, invalid[index], TILE, TILE));
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render2d_sprite(renderer, truncated[index], TILE, TILE));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    index = 0U;
    while (index < 12U)
        FT_ASSERT_EQ(42U, frame.pixels[index++]);
    return (1);
}

FT_TEST(test_graphics_render2d_rectangle_bounds_and_empty_draws)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    const ft_render_rect outside[] = {{-1, 0, 1, 1}, {0, -1, 1, 1},
        {1, 0, 2, 1}, {0, 1, 1, 2}, {INT32_MAX, 0, INT32_MAX, 1}, {0, 0, 1, INT32_MAX}};
    ft_size_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U));
    while (index < 6U)
    {
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, render2d_sprite(renderer, IMAGE, outside[index], TILE));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_sprite(renderer, IMAGE, {0, 0, 0, 1}, TILE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_sprite(renderer, IMAGE, {0, 0, 1, -1}, TILE));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_sprite(renderer, IMAGE, TILE, {0, 0, -1, 1}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, render2d_sprite(renderer, IMAGE, TILE, {0, 0, 1, -1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, IMAGE, TILE, {0, 0, 0, 2}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, IMAGE, TILE, {0, 0, 2, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, IMAGE, TILE, {INT32_MIN, 0, INT32_MAX, 2}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, IMAGE, TILE, {3, 2, INT32_MAX, INT32_MAX}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(7U, frame.pixels[0]);
    FT_ASSERT_EQ(UINT32_MAX, frame.pixels[11]);
    return (1);
}
