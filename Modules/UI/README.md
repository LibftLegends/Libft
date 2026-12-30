# UI

[Layout](Layout/README.md) centers measured controls in rows or columns
and checks pointer hits. Use `make -j1 UI/Layout` and `make -j1 test-UI-Layout`.
The [menu](../../Examples/ui_layout/main.cpp) uses both features.

[Font](Font/README.md) measures UTF-8 labels and draws them from a bitmap
atlas. See the [centered label](../../Examples/ui_font/main.cpp) for a
complete example. The caller supplies the atlas and owns the frame.

Use `make -j1 UI/Font` for the standalone archive with its dependencies,
`make -j1 UI` for the parent archive and `make -j1 test-UI` for the UI tests.

[Widget](Widget/README.md) tracks button state, checkboxes, sliders and
UTF-8 editing. [Menu](Menu/README.md) moves focus across enabled buttons
and handles pointer capture. [Theme](Theme/README.md) paints controls with
scaled bitmap labels. [Accessibility](Accessibility/README.md) adjusts
contrast, text scale and action bindings. Build the complete set with
`make UI/Accessibility`. See [Beacon Vault](../../Examples/beacon_vault/menu.hpp)
for an example of dispatching menu actions.
