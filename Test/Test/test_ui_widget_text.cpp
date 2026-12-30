#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Widget/widget.hpp"

FT_TEST(test_ui_widget_text_insert)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 'a'));
    FT_ASSERT_EQ(1U, field.length);
    FT_ASSERT_EQ(1U, field.cursor);
    FT_ASSERT_EQ('a', field.text[0]);
    FT_ASSERT_EQ(0, field.text[1]);
    return (1);
}

FT_TEST(test_ui_widget_text_utf8)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 0x1F680U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 0x20ACU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 0xE9U));
    FT_ASSERT_EQ(9U, field.length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_LEFT));
    FT_ASSERT_EQ(7U, field.cursor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_LEFT));
    FT_ASSERT_EQ(4U, field.cursor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_LEFT));
    FT_ASSERT_EQ(0U, field.cursor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_RIGHT));
    FT_ASSERT_EQ(4U, field.cursor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_END));
    FT_ASSERT_EQ(9U, field.cursor);
    return (1);
}

FT_TEST(test_ui_widget_text_middle)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 'x'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_HOME));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 0x20ACU));
    FT_ASSERT_EQ('x', field.text[3]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_BACKSPACE));
    FT_ASSERT_EQ(0U, field.cursor);
    FT_ASSERT_EQ(1U, field.length);
    FT_ASSERT_EQ('x', field.text[0]);
    return (1);
}

FT_TEST(test_ui_widget_text_delete_scalar)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 0x1F680U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 'a'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_HOME));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_DELETE));
    FT_ASSERT_EQ(1U, field.length);
    FT_ASSERT_EQ('a', field.text[0]);
    FT_ASSERT_EQ(0, field.text[1]);
    return (1);
}

FT_TEST(test_ui_widget_text_edges)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_LEFT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_BACKSPACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_RIGHT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_DELETE));
    FT_ASSERT_EQ(0U, field.cursor);
    FT_ASSERT_EQ(0U, field.length);
    return (1);
}

FT_TEST(test_ui_widget_text_capacity)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    while (field.length < 251U)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 'x'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 0x10FFFFU));
    FT_ASSERT_EQ(FT_ERR_FULL, ui_text_edit(field, FT_UI_INSERT, 'a'));
    FT_ASSERT_EQ(255U, field.length);
    FT_ASSERT_EQ(0, field.text[255]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_BACKSPACE));
    FT_ASSERT_EQ(251U, field.cursor);
    return (1);
}

FT_TEST(test_ui_widget_text_invalid_boundary)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 0x20ACU));
    field.cursor = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_DELETE));
    FT_ASSERT_EQ(3U, field.length);
    return (1);
}

FT_TEST(test_ui_widget_text_invalid_length)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    field.length = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_LEFT));
    return (1);
}

FT_TEST(test_ui_widget_text_unfocused)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    field.button.focused = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 'x'));
    FT_ASSERT_EQ(0U, field.length);
    return (1);
}

FT_TEST(test_ui_widget_text_disabled)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    field.button.enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_text_edit(field, FT_UI_INSERT, 'x'));
    FT_ASSERT_EQ(0U, field.length);
    return (1);
}

FT_TEST(test_ui_widget_text_nul)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_INSERT, 0U));
    FT_ASSERT_EQ(0U, field.cursor);
    return (1);
}

FT_TEST(test_ui_widget_text_tab)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_INSERT, 9U));
    FT_ASSERT_EQ(0U, field.cursor);
    return (1);
}

FT_TEST(test_ui_widget_text_newline)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_INSERT, 10U));
    FT_ASSERT_EQ(0U, field.cursor);
    return (1);
}

FT_TEST(test_ui_widget_text_surrogate)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_INSERT, 0xD800U));
    FT_ASSERT_EQ(0U, field.cursor);
    return (1);
}

FT_TEST(test_ui_widget_text_large)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_INSERT, 0x110000U));
    FT_ASSERT_EQ(0U, field.cursor);
    return (1);
}

FT_TEST(test_ui_widget_text_control)
{
    ft_ui_text_field field;

    field.button.focused = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_text_edit(field, FT_UI_INSERT, 127U));
    FT_ASSERT_EQ(0U, field.cursor);
    return (1);
}
