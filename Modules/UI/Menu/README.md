# UI/Menu

[menu.hpp](menu.hpp) works with a stable array of buttons and a caller-owned
focus index. Start with `FT_UI_NO_FOCUS` for automatic selection. Empty and
fully disabled menus retain that sentinel. Directional input wraps and skips
disabled items. Back cancels before any movement or activation. Opposite
directions cancel each other. Movement and accept together select the new row.

Bind keyboard or controller buttons in [Engine/Input](../../Engine/Input/README.md)
to action indices 0 through 3 for previous, next, accept and back. Pass
`input.pending().pressed` once per input sample to `ui_menu_update`. The
[Beacon Vault adapter](../../../Examples/beacon_vault/menu.hpp) translates
the result into game actions. Use [Accessibility](../Accessibility/README.md)
to map different bits.

For pointer input pass parallel layout and state arrays to `ui_menu_pointer`.
The first enabled hit wins. Capture keeps motion and release with the pressed
button even when the pointer leaves it. Keyboard navigation cancels capture.

Build with `make UI/Menu` and run `make test-UI-Menu`.
