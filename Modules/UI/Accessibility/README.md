# UI/Accessibility

[accessibility.hpp](accessibility.hpp) adapts input and presentation independently.
The default settings preserve the theme and standard menu bits.

- Apply `ui_accessible_theme(settings, base, output)` to the original theme
  each time preferences change. The positive integer multiplier applies to glyphs.
  Measure labels again before layout. High contrast uses white ink, dark fills,
  a yellow focus outline and at least two border pixels. Scale overflow leaves
  the output untouched.
- Set each action to a nonzero mask of accepted input bits. For example,
  `settings.accept |= 1ULL << 20U;` adds an alternate confirm control.
  `ui_accessible_actions` ignores unrelated bits and rejects overlapping
  bindings before changing the result. Feed the resulting bits to
  [Menu](../Menu/README.md).

The [package test](../../../Test/Reference/test_beacon_vault_menu.cpp) drives
a remapped controller action and a keyboard action together, then checks
a scaled high-contrast glyph in a captured frame.

Build with `make UI/Accessibility` and run `make test-UI-Accessibility`.
