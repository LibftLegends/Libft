#include "accessibility.hpp"

int32_t ui_accessible_theme(const ft_ui_accessibility &settings,
    const ft_ui_theme &base, ft_ui_theme &output) noexcept
{
    if (settings.text_scale < 1 || base.scale < 1 || base.border < 0
        || base.padding.width < 0 || base.padding.height < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (base.scale > INT32_MAX / settings.text_scale)
        return (FT_ERR_OUT_OF_RANGE);
    output = base;
    output.scale *= settings.text_scale;
    if (settings.high_contrast)
    {
        output.normal = 0xFF000000U;
        output.hover = 0xFF003366U;
        output.pressed = 0xFF500050U;
        output.disabled = 0xFF444444U;
        output.outline = 0xFFFFFFFFU;
        output.focus = 0xFFFFFF00U;
        output.ink = 0xFFFFFFFFU;
        if (output.border < 2)
            output.border = 2;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ui_accessible_actions(const ft_ui_accessibility &settings,
    uint64_t pressed, uint64_t &actions) noexcept
{
    if (!settings.previous || !settings.next || !settings.accept || !settings.back
        || (settings.previous & (settings.next | settings.accept | settings.back))
        || (settings.next & (settings.accept | settings.back))
        || (settings.accept & settings.back))
        return (FT_ERR_INVALID_ARGUMENT);
    actions = 0U;
    if (pressed & settings.previous)
        actions |= FT_UI_PREVIOUS;
    if (pressed & settings.next)
        actions |= FT_UI_NEXT;
    if (pressed & settings.accept)
        actions |= FT_UI_ACCEPT;
    if (pressed & settings.back)
        actions |= FT_UI_BACK;
    return (FT_ERR_SUCCESS);
}
