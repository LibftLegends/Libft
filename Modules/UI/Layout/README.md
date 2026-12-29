# UI/Layout

[layout.hpp](layout.hpp) fits a centered row or column of equal-size
controls inside a canvas rectangle. The calculation needs no window,
renderer instance, fonts or allocations. Supply measured sizes from
[UI/Font](../Font/README.md) or your own content.

## Placement

1. Set each `ft_ui_item.measured` to the content width and height in
   canvas units. Leave `bounds` and `content_origin` for the result.
2. Choose an `ft_ui_stack` with a direction, horizontal and vertical
   padding per side, minimum control size and gap between neighbors.
   All dimensions and gaps must be nonnegative.
3. Call `ui_layout_stack(region, style, items, count)`. The widest and
   tallest padded content and the minimum size determine the common
   control size. `FT_UI_ROW` orders controls from left to right and
   `FT_UI_COLUMN` from top to bottom. `FT_UI_AUTO` chooses a row when
   it fits the width and a column otherwise.
4. Fill each item's `bounds` and draw its content at `content_origin`.
   Extra odd pixels go to the right or bottom. Recompute the arrangement
   when the available canvas area, style or measurements change.

The caller supplies the array and synchronizes access. Null is valid at
count zero. On error all previous positions remain intact. Invalid input
or a zero-size control returns `FT_ERR_INVALID_ARGUMENT`. Unrepresentable
coordinates, overflow and insufficient space return `FT_ERR_OUT_OF_RANGE`.
The caller can retry with a different scale or style.

## Hit testing

`ui_layout_contains(bounds, point)` accepts canvas coordinates. Top and left
edges belong to the rectangle. Bottom and right edges are excluded.

`ui_layout_hit(renderer, window_point, items, count, index)` uses the
renderer’s current `window_to_canvas` mapping. Call after resizing the
renderer and updating placement. A hit writes the first matching array
index. An in-canvas miss returns `FT_ERR_NOT_FOUND`. Window and viewport
misses return `FT_ERR_OUT_OF_RANGE` and a suspended surface returns
`FT_ERR_INVALID_STATE`. Errors leave the index unchanged.

## Linux checks

The [menu](../../../Examples/ui_layout/main.cpp) combines Layout and Font.
It tests both button centers and the gap through 720p, 1080p, 4K, a
high-DPI 16:10 window and a return to the original size. The separate
[software reference](../../../Test/Reference/test_ui_layout_menu.cpp)
checks every pixel against fixed rectangles and letter masks with zero
tolerance. On the first mismatch it writes `menu-actual.ppm` and
`menu-diff.ppm` in the working directory. Red marks mismatched pixels.
These headless checks do not change the desktop display mode.

```sh
make -j1 UI/Layout UI/Font
g++ -std=c++17 Examples/ui_layout/main.cpp Examples/ui_layout/menu.cpp build/features/UI/Layout.a build/features/UI/Font.a -pthread -o build/buttons
./build/buttons
g++ -std=c++17 Test/Reference/test_ui_layout_menu.cpp Examples/ui_layout/menu.cpp build/features/UI/Layout.a build/features/UI/Font.a -pthread -o build/button-reference
./build/button-reference
make -j1 test-UI-Layout
```
