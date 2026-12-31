# Input/Keyboard

`input_keyboard_sample` receives the currently held physical key codes, a
modifier bit mask and up to FT_INPUT_BINDINGS entries of `ft_keyboard_chord`.
Each chord emits its code if its key is down, all required bits are set and
no forbidden bit is set. The host chooses the key and modifier numbering.
Repeated keys are harmless. Overlapping chords can activate several actions.

For example, after initializing input and checking each bind result, bind
keyboard instance 0 codes 10 and 11 to separate actions. With modifier bit
1 meaning Shift, these chords select one action for each mode.

```cpp
const ft_keyboard_chord chords[] = {{32U, 0U, 1U, 10U}, {32U, 1U, 0U, 11U}};
const uint32_t keys[] = {32U};
return (input_keyboard_sample(input, 0U, keys, 1U, 1U, chords, 2U));
```

A sample replaces the whole keyboard instance. Empty keys or chords release
its codes. Null arrays require zero length. Contradictory modifier masks
return FT_ERR_INVALID_ARGUMENT, oversized arrays return FT_ERR_OUT_OF_RANGE.
Validation completes before updating input. The [parent guide](../README.md)
covers ownership and focus. Build with `make Input/Keyboard` and run
`make test-Input-Keyboard`.
