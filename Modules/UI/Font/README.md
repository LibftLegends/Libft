# UI/Font

[font.hpp](font.hpp) provides proportional bitmap text with integer scaling.
The [PLAY label](../../../Examples/ui_font/main.cpp) builds an atlas in code,
measures a string and draws it at the center of the canvas.

## Font data

- `ft_bitmap_glyph` maps a Unicode scalar value to a positive source rectangle
  in an atlas. Sort the table by ascending code point with no duplicates.
  Glyphs may have different widths. They share one height. Transparent
  texels can provide padding or a blank glyph for space.
- `ft_bitmap_font` borrows a [sprite view](../../Graphics/Render2D/README.md),
  the glyph table and its count. Set nonnegative horizontal spacing and
  line gap in unscaled canvas units. Keep the table, text and pixels stable
  for the duration of a call. No data is retained or allocated.

## Measure and draw

`ui_font_measure(font, text, length, scale, output)` reads exactly `length`
UTF-8 bytes. It needs atlas dimensions and glyphs, so headless layout can
omit pixel storage. It returns an `ft_render_size` in canvas units and
leaves the output unchanged on error.

- An empty string measures zero by zero. A null pointer is allowed at zero
  length. Line feed starts a new line. Blank lines, including a final empty
  line, have the same height as other lines. The width is the widest line.
- Spacing applies only between adjacent glyphs. The positive integer scale
  multiplies glyph dimensions and both gaps. Each scalar selects one glyph.
  Shaping, wrapping and bidirectional ordering are outside this API.

`ui_font_draw(renderer, font, text, length, scale, origin)` uses the top-left
canvas point of the first line. Call between `begin` and `finish` on the
renderer thread. The function checks the frame, atlas and entire label
before painting. [Render2D](../../Graphics/Render2D/README.md) supplies
clipping and alpha blending. An open frame and readable atlas are required
even for blank text. A rejected draw preserves the pending frame.

Invalid metrics, unordered tables, invalid scalars and malformed UTF-8
return `FT_ERR_INVALID_ARGUMENT`. Missing glyphs return `FT_ERR_NOT_FOUND`.
Truncated sequences, out-of-bounds glyphs, unrepresentable extents and
overflow of the last occupied coordinate return `FT_ERR_OUT_OF_RANGE`.
Frame and pixel storage failures propagate the Render2D status.

## Linux checks

```sh
make -j1 UI/Font
g++ -std=c++17 Examples/ui_font/main.cpp build/features/UI/Font.a -pthread -o build/label
./build/label
g++ -std=c++17 Test/Reference/test_ui_font_pixels.cpp build/features/UI/Font.a -pthread -o build/font-reference
./build/font-reference
make -j1 test-UI-Font
```

The [pixel reference](../../../Test/Reference/test_ui_font_pixels.cpp)
compares a multiline label with a hand-written grid at four scales for
1,024 framebuffer sizes, including clipped labels and letterboxing.

`ui_font_draw_mask` uses each atlas pixel's alpha as a mask for the supplied
ARGB ink. The [theme renderer](../Theme/README.md) uses it to recolor labels
without duplicating the atlas. Measurements match `ui_font_draw`.
