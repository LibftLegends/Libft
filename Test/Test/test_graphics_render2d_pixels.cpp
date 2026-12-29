#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"

FT_TEST(test_graphics_render2d_padded_atlas_clips_without_rescaling)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    const uint32_t pixels[] = {0U, 0U, 0U, 0U, 0U, 0xFF000001U, 0xFF000002U,
        0U, 0U, 0xFF000003U, 0xFF000004U};
    const ft_sprite_view atlas = {pixels, 11U, {3, 3}, 4U};
    const uint32_t expected[] = {1U, 1U, 2U, 2U, 3U, 3U, 4U, 4U, 3U, 3U, 4U, 4U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, atlas, {1, 1, 2, 2}, {-1, -1, 5, 4}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_size_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(0xFF000000U | expected[index], frame.pixels[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_render2d_straight_alpha_and_draw_order)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    const uint32_t pixels[] = {0x00FFFFFFU, 0x80FF0000U, 0xFF00FF00U};
    const ft_sprite_view atlas = {pixels, 3U, {3, 1}, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xFF0000FFU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 1, 4, 1}, 0x800000FFU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, 2, 4, 1}, 0x00123456U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, atlas, {0, 0, 3, 1}, {0, 0, 3, 3}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({2, 2, 1, 1}, 17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(0xFF0000FFU, frame.pixels[0]);
    FT_ASSERT_EQ(0xFF80007FU, frame.pixels[1]);
    FT_ASSERT_EQ(0xFF00FF00U, frame.pixels[2]);
    FT_ASSERT_EQ(0xC0AA0055U, frame.pixels[5]);
    FT_ASSERT_EQ(0x00123456U, frame.pixels[8]);
    FT_ASSERT_EQ(0x80FF0000U, frame.pixels[9]);
    FT_ASSERT_EQ(17U, frame.pixels[10]);
    return (1);
}

// Red over blue isolates the two source-over weights. Use floating point
// to check the integer implementation, including exact half-way rounding.
static uint32_t rounded_byte(double value)
{
    return (static_cast<uint32_t>(value + 0.5 + 1e-10));
}

FT_TEST(test_graphics_render2d_all_alpha_pairs)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    uint32_t ramp[256];
    const ft_sprite_view image = {ramp, 256U, {256, 1}, 256U};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{256, 256}, {256, 256}, {256, 256}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    while (index < 256U)
    {
        ramp[index] = (index << 24U) | 0x00FF0000U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({0, static_cast<int32_t>(index), 256, 1},
            (index << 24U) | 255U));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, image, {0, 0, 256, 1}, {0, 0, 256, 256}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    index = 0U;
    while (index < 65536U)
    {
        const double foreground = static_cast<double>(index % 256U) / 255.0;
        const double background = static_cast<double>(index / 256U) / 255.0;
        const double opacity = foreground + background * (1.0 - foreground);
        uint32_t expected = 255U;

        if (opacity > 0.0)
        {
            expected = (rounded_byte(opacity * 255.0) << 24U)
                | (rounded_byte(255.0 * foreground / opacity) << 16U)
                | rounded_byte(255.0 * background * (1.0 - foreground) / opacity);
        }
        FT_ASSERT_EQ(expected, frame.pixels[index]);
        ++index;
    }
    return (1);
}

FT_TEST(test_graphics_render2d_scaled_spans_preserve_changing_backgrounds)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    const uint32_t colors[] = {0U, 0x80FF0000U, 0xFF00FF00U};
    const ft_sprite_view sprite = {colors, 3U, {3, 1}, 3U};
    int32_t width = 11;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{11, 1}, {11, 1}, {11, 1}}));
    while (width <= 39)
    {
        const ft_render_size size = {width, 1};

        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({size, size, size}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xFF0000FFU));
        int32_t column = 0;

        while (column < width)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({column, 0, 1, 1}, 0x800000FFU));
            column += 3;
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, sprite, {0, 0, 3, 1},
            {0, 0, width, 1}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
        column = 0;
        while (column < width)
        {
            uint32_t expected = 0xFF0000FFU;

            if (column % 3 == 0)
                expected = 0x800000FFU;
            if (column * 3 >= 2 * width)
                expected = 0xFF00FF00U;
            else if (column * 3 >= width)
            {
                expected = 0xFF80007FU;
                if (column % 3 == 0)
                    expected = 0xC0AA0055U;
            }
            FT_ASSERT_EQ(expected, frame.pixels[column]);
            ++column;
        }
        ++width;
    }
    return (1);
}

FT_TEST(test_graphics_render2d_wide_spans_clip_extreme_logical_coordinates)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    const uint32_t colors[] = {0xFF000001U, 0xFF000002U, 0xFF000003U};
    const ft_sprite_view sprite = {colors, 3U, {3, 1}, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 1}, {65, 16}, {65, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(7U, 9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, sprite, {0, 0, 3, 1},
        {2 - INT32_MAX, 0, INT32_MAX, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, sprite, {0, 0, 3, 1},
        {2, 0, INT32_MAX, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    ft_size_t index = 0U;

    while (index < 65U * 16U)
    {
        uint32_t expected = colors[2];

        if (index % 65U >= 32U)
            expected = colors[0];
        if (index % 65U == 64U)
            expected = 9U;
        FT_ASSERT_EQ(expected, frame.pixels[index]);
        ++index;
    }
    return (1);
}
