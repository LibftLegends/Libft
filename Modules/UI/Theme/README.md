# UI/Theme

[theme.hpp](theme.hpp) combines ARGB colors, integer glyph scale, border
thickness and padding. Start with `ft_ui_theme theme;` and override individual
fields. `ui_theme_resolve` returns the content rectangle and colors without a
renderer. Disabled state takes precedence over hover and capture. A focused
control uses the focus outline.

Call `ui_theme_draw` inside an open renderer frame. It measures the UTF-8 label
before painting the outline, background and centered text. The bitmap atlas
supplies alpha and the theme supplies ink. A label that cannot fit returns
`FT_ERR_OUT_OF_RANGE`. Recompute bounds after changing text scale.
See the [pixel checks](../../../Test/Test/test_ui_theme_pixels.cpp).

Build with `make UI/Theme` and run `make test-UI-Theme`.
