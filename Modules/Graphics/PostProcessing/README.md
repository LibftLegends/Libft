# Graphics/PostProcessing

[post_process_color](post_processing.hpp) adjusts a writable AARRGGBB
image in place. The caller owns the pixels. Copy read-only renderer
captures into writable memory first. Count and stride are in pixels.
Alpha and row padding stay unchanged.

```cpp
ft_color_matrix grayscale = {{{0.25, 0.5, 0.25, 0},
    {0.25, 0.5, 0.25, 0}, {0.25, 0.5, 0.25, 0}}};
if (post_process_color(pixels, count, size, stride, grayscale) != FT_ERR_SUCCESS)
    return (1);
```

Rows produce red, green and blue respectively. The first three entries
multiply the original RGB bytes and the last adds an offset in byte units.
Channels clamp to 0 through 255 and round half up. An empty initializer
gives the identity matrix. Coefficients must be finite and at most
the largest double divided by 1024 in magnitude to keep intermediate sums
finite for every input byte. Validation finishes before any writes.

Run `make Graphics/PostProcessing` and `make test-Graphics-PostProcessing`.
