#include "../../Examples/ui_layout/menu.hpp"
#include <cstdio>

static constexpr char PLAY[] =
    "##. #.. .#. #.#"
    "#.# #.. #.# #.#"
    "##. #.. ### .#."
    "#.. #.. #.# .#."
    "#.. ### #.# .#.";

static constexpr char EXIT_LABEL[] =
    "### #.# ### ###"
    "#.. #.# .#. .#."
    "##. .#. .#. .#."
    "#.. #.# .#. .#."
    "### #.# ### .#.";

static uint32_t expected_pixel(int32_t column, int32_t row, int32_t scale, int32_t border)
{
    if (row < border || row >= border + 90 * scale)
        return (0xFF080B18U);
    const int32_t horizontal = column / scale;
    const int32_t vertical = (row - border) / scale;
    const char *label = PLAY;
    uint32_t color = 0xFF69E3B2U;
    int32_t top = 26;

    if (vertical >= 48)
    {
        top = 48;
        label = EXIT_LABEL;
        color = 0xFFFFDC7CU;
    }
    if (horizontal < 56 || horizontal >= 104 || vertical < top || vertical >= top + 16)
        return (0xFF182039U);
    if (horizontal >= 72 && horizontal < 87 && vertical >= top + 5 && vertical < top + 10
        && label[(vertical - top - 5) * 15 + horizontal - 72] == '#')
        return (0xFF182039U);
    return (color);
}

static int32_t write_image(const char *path, const ft_render_frame &frame,
    int32_t scale, int32_t border, ft_bool difference)
{
    FILE *file = std::fopen(path, "wb");

    if (file == nullptr)
        return (1);
    const ft_render_size size = frame.layout.surface.framebuffer;
    std::fprintf(file, "P6\n%d %d\n255\n", size.width, size.height);
    int32_t index = 0;

    while (index < size.width * size.height)
    {
        uint32_t color = frame.pixels[index];

        if (difference)
        {
            const uint32_t expected = expected_pixel(index % size.width, index / size.width,
                scale, border);
            color = 0U;
            if (frame.pixels[index] != expected)
                color = 0xFF0000U;
        }
        const uint8_t bytes[] = {static_cast<uint8_t>(color >> 16U),
            static_cast<uint8_t>(color >> 8U), static_cast<uint8_t>(color)};

        if (std::fwrite(bytes, 1U, sizeof(bytes), file) != sizeof(bytes))
        {
            (void)std::fclose(file);
            return (1);
        }
        ++index;
    }
    return (std::fclose(file));
}

static int32_t check_menu(ft_renderer &renderer, ft_render_surface surface)
{
    ft_ui_item buttons[2] = {};
    ft_render_frame frame = {};

    if (renderer.resize(surface) != FT_ERR_SUCCESS
        || draw_buttons(renderer, buttons) != FT_ERR_SUCCESS
        || renderer.capture(frame) != FT_ERR_SUCCESS)
        return (1);
    const ft_render_size size = surface.framebuffer;
    const int32_t scale = size.width / 160;
    const int32_t border = (size.height - scale * 90) / 2;
    int32_t index = 0;

    while (index < size.width * size.height)
    {
        const int32_t column = index % size.width;
        const int32_t row = index / size.width;

        if (frame.pixels[index] != expected_pixel(column, row, scale, border))
        {
            std::fprintf(stderr, "Menu %dx%d differs at (%d,%d)\n", size.width, size.height, column, row);
            if (write_image("menu-actual.ppm", frame, scale, border, FT_FALSE) != 0
                || write_image("menu-diff.ppm", frame, scale, border, FT_TRUE) != 0)
                std::fprintf(stderr, "Could not write menu comparison images\n");
            return (1);
        }
        ++index;
    }
    return (0);
}

int main()
{
    const ft_render_surface surfaces[] = {
        {LABEL_CANVAS, {1280, 720}, {1280, 720}},
        {LABEL_CANVAS, {1920, 1080}, {1920, 1080}},
        {LABEL_CANVAS, {3840, 2160}, {3840, 2160}},
        {LABEL_CANVAS, {1280, 800}, {2560, 1600}},
        {LABEL_CANVAS, {1280, 720}, {1280, 720}}
    };
    ft_renderer renderer;

    if (renderer.initialize(surfaces[0]) != FT_ERR_SUCCESS)
        return (1);
    ft_size_t index = 0U;

    while (index < sizeof(surfaces) / sizeof(surfaces[0]))
    {
        if (check_menu(renderer, surfaces[index]) != 0)
            return (1);
        ++index;
    }
    return (0);
}
