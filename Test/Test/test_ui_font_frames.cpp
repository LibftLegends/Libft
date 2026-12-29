#include "test_ui_font_helpers.hpp"

static void draw_label(ft_renderer &renderer)
{
    (void)ui_font_draw(renderer, TEST_FONT, "A", 1U, 1, {});
    return ;
}

static void draw_after_destroy(ft_renderer &renderer)
{
    if (renderer.initialize(FONT_SURFACE) != FT_ERR_SUCCESS
        || renderer.destroy() != FT_ERR_SUCCESS)
        return ;
    draw_label(renderer);
    return ;
}

FT_TEST(test_ui_font_draw_rejects_fresh_and_destroyed_renderer)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(draw_label));
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_renderer>(draw_after_destroy));
    return (1);
}

static int32_t present_label(void *context, const ft_render_frame &frame) noexcept
{
    ft_renderer &renderer = *static_cast<ft_renderer *>(context);

    if (ui_font_draw(renderer, TEST_FONT, "A", 1U, 1, {}) != FT_ERR_INVALID_STATE
        || frame.pixels[0] != FONT_GREEN)
        return (FT_ERR_INVALID_STATE);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_ui_font_draw_rejects_reentry_and_suspended_frames)
{
    ft_renderer renderer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{6, 5}, {}, {}}, present_label, &renderer));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, ui_font_draw(renderer, TEST_FONT, "A", 1U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize(FONT_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_font_draw(renderer, TEST_FONT, "\xC3\xA9", 2U, 1, {}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, ui_font_draw(renderer, TEST_FONT, "A", 1U, 1, {}));
    return (1);
}
