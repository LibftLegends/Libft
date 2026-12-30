# UI/Widget

[widget.hpp](widget.hpp) defines caller-owned control state. Default initialization
enables each button. Keep the value between frames and assign `{}` to reset it.
These records own no resources.

- Pass a positive layout rectangle and one event to `ui_button_update`. A press
  inside captures the pointer. Release inside activates once. Release outside,
  cancellation, blur and disable all end capture. Blur and disable also clear
  focus and hover. Keyboard activation requires focus and no capture.
- `ui_checkbox_update` toggles on activation. Its output reports a change.
- `ui_slider_update` maps the first and last pixels to the inclusive endpoints.
  Use at least two pixels and a strictly increasing range. Captured motion
  clamps outside the bounds. `ui_slider_step` applies a signed delta with focus.
- Send focus or pointer events to `field.button` before `ui_text_edit`. The
  NUL-terminated buffer holds 255 UTF-8 bytes. Length and cursor are byte
  offsets. Left, right, backspace and delete work on Unicode scalar values.
  Insert rejects C0 controls, DEL, surrogates and out-of-range values.
  A full field returns `FT_ERR_FULL` without splitting a character.

Use [Theme](../Theme/README.md) to paint the shared button state. The game
supplies labels, check marks, slider tracks and caret placement.

Build with `make UI/Widget` and run `make test-UI-Widget`.
