#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Theme/theme.hpp"

FT_TEST(test_ui_theme_resolve_normal)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    state = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(theme.normal, paint.background);
    FT_ASSERT_EQ(theme.outline, paint.outline);
    FT_ASSERT_EQ(3, paint.content.x);
    FT_ASSERT_EQ(2, paint.content.y);
    FT_ASSERT_EQ(14, paint.content.width);
    FT_ASSERT_EQ(6, paint.content.height);
    return (1);
}

FT_TEST(test_ui_theme_resolve_hover)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    state = {1, 1, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(theme.hover, paint.background);
    FT_ASSERT_EQ(theme.outline, paint.outline);
    FT_ASSERT_EQ(3, paint.content.x);
    FT_ASSERT_EQ(2, paint.content.y);
    FT_ASSERT_EQ(14, paint.content.width);
    FT_ASSERT_EQ(6, paint.content.height);
    return (1);
}

FT_TEST(test_ui_theme_resolve_pressed)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    state = {1, 1, 1, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(theme.pressed, paint.background);
    FT_ASSERT_EQ(theme.focus, paint.outline);
    FT_ASSERT_EQ(3, paint.content.x);
    FT_ASSERT_EQ(2, paint.content.y);
    FT_ASSERT_EQ(14, paint.content.width);
    FT_ASSERT_EQ(6, paint.content.height);
    return (1);
}

FT_TEST(test_ui_theme_resolve_drag_out)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    state = {1, 0, 1, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(theme.normal, paint.background);
    FT_ASSERT_EQ(theme.focus, paint.outline);
    FT_ASSERT_EQ(3, paint.content.x);
    FT_ASSERT_EQ(2, paint.content.y);
    FT_ASSERT_EQ(14, paint.content.width);
    FT_ASSERT_EQ(6, paint.content.height);
    return (1);
}

FT_TEST(test_ui_theme_resolve_disabled)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    state = {0, 1, 1, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(theme.disabled, paint.background);
    FT_ASSERT_EQ(theme.outline, paint.outline);
    FT_ASSERT_EQ(3, paint.content.x);
    FT_ASSERT_EQ(2, paint.content.y);
    FT_ASSERT_EQ(14, paint.content.width);
    FT_ASSERT_EQ(6, paint.content.height);
    return (1);
}

FT_TEST(test_ui_theme_resolve_bad_border)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    theme.border = -1;
    paint.background = 23U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(23U, paint.background);
    return (1);
}

FT_TEST(test_ui_theme_resolve_bad_scale)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    theme.scale = 0;
    paint.background = 23U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(23U, paint.background);
    return (1);
}

FT_TEST(test_ui_theme_resolve_negative_padding)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    theme.padding.width = -1;
    paint.background = 23U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(23U, paint.background);
    return (1);
}

FT_TEST(test_ui_theme_resolve_empty_content)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    theme.padding.width = 9;
    paint.background = 23U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(23U, paint.background);
    return (1);
}

FT_TEST(test_ui_theme_resolve_overflow)
{
    ft_ui_theme theme;
    ft_ui_paint paint = {};
    ft_ui_button state;

    theme.border = INT32_MAX;
    paint.background = 23U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_theme_resolve(theme, state, {0, 0, 20, 10}, paint));
    FT_ASSERT_EQ(23U, paint.background);
    return (1);
}
