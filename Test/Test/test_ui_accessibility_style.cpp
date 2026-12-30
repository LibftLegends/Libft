#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Accessibility/accessibility.hpp"

FT_TEST(test_ui_accessibility_scale)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    base.scale = 3;
    settings.text_scale = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(12, output.scale);
    FT_ASSERT_EQ(3, base.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_contrast)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    settings.high_contrast = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(0xFFFFFFFFU, output.ink);
    FT_ASSERT_EQ(0xFF000000U, output.normal);
    FT_ASSERT_EQ(0xFFFFFF00U, output.focus);
    FT_ASSERT_EQ(2, output.border);
    return (1);
}

FT_TEST(test_ui_accessibility_preserve)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    base.normal = 42U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(42U, output.normal);
    return (1);
}

FT_TEST(test_ui_accessibility_alias)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    settings.high_contrast = FT_TRUE;
    settings.text_scale = 2;
    base.border = 4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_theme(settings, base, base));
    FT_ASSERT_EQ(4, base.border);
    FT_ASSERT_EQ(2, base.scale);
    FT_ASSERT_EQ(0xFF444444U, base.disabled);
    return (1);
}

FT_TEST(test_ui_accessibility_limit)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    settings.text_scale = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(INT32_MAX, output.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_negative)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    settings.text_scale = -1;
    output.scale = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(5, output.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_zero)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    settings.text_scale = 0;
    output.scale = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(5, output.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_padding)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    base.padding.width = -1;
    output.scale = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(5, output.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_height)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    base.padding.height = -1;
    output.scale = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(5, output.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_border)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    base.border = -1;
    output.scale = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(5, output.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_invalid)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    base.scale = 0;
    output.scale = 5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(5, output.scale);
    return (1);
}

FT_TEST(test_ui_accessibility_overflow)
{
    ft_ui_accessibility settings;
    ft_ui_theme base;
    ft_ui_theme output;
    base.scale = INT32_MAX;
    settings.text_scale = 2;
    output.scale = 5;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ui_accessible_theme(settings, base, output));
    FT_ASSERT_EQ(5, output.scale);
    return (1);
}
