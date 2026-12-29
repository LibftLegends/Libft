#include "../../Examples/sprite_crowd/crowd.hpp"
#include <cinttypes>
#include <cstdio>

static constexpr int32_t WIDTH = CROWD_CANVAS.width;
static constexpr int32_t HEIGHT = CROWD_CANVAS.height;
static uint32_t reference[HEIGHT][WIDTH];

static uint32_t translucent_edge(uint32_t color, uint32_t backdrop)
{
    uint32_t channel = 0U;
    uint32_t result = 0xFF000000U;

    while (channel < 24U)
    {
        const double foreground = static_cast<double>((color >> channel) & 255U);
        const double background = static_cast<double>((backdrop >> channel) & 255U);
        const double value = background + (foreground - background) * (128.0 / 255.0);

        result |= static_cast<uint32_t>(value + 0.5) << channel;
        channel += 8U;
    }
    return (result);
}

// Draw analytic discs directly from gameplay data, without reading the
// generated atlas, draw list, renderer layout or sampling helpers.
static int32_t paint_reference(const population &world, int32_t extent)
{
    int32_t row = 0;

    while (row < HEIGHT)
    {
        int32_t column = 0;

        while (column < WIDTH)
            reference[row][column++] = 0xFF182039U;
        ++row;
    }
    uint32_t index = 0U;
    const double radius = static_cast<double>(extent) / 2.0;

    while (index < world.count)
    {
        const actor_stats &actor = world.actors[index++];
        uint32_t color = 0xFF69E3B2U;

        if (actor.health < 40U || actor.cooldown > 20U)
            color = 0xFFFF815CU;
        if (actor.position_x < 0 || actor.position_y < 0
            || actor.position_x >= WIDTH || actor.position_y >= HEIGHT)
            return (1);
        row = 0;
        while (row < extent && row < HEIGHT - actor.position_y)
        {
            const double vertical = static_cast<double>(row) + 0.5 - radius;
            int32_t column = 0;

            while (column < extent && column < WIDTH - actor.position_x)
            {
                const double horizontal = static_cast<double>(column) + 0.5 - radius;
                const double squared = horizontal * horizontal + vertical * vertical;
                uint32_t &pixel = reference[actor.position_y + row][actor.position_x + column];

                if (squared <= (radius - 1.0) * (radius - 1.0))
                    pixel = color;
                else if (squared <= radius * radius)
                    pixel = translucent_edge(color, pixel);
                ++column;
            }
            ++row;
        }
    }
    return (0);
}

static int32_t compare_frame(const ft_render_frame &frame, ft_render_size size)
{
    const int32_t width = size.height * WIDTH / HEIGHT;
    const int32_t left = (size.width - width) / 2;
    int32_t row = 0;

    while (row < size.height)
    {
        int32_t column = 0;

        while (column < size.width)
        {
            uint32_t expected = 0U;
            const uint32_t actual = frame.pixels[row * size.width + column];

            if (column >= left && column < left + width)
                expected = reference[row * HEIGHT / size.height][(column - left) * WIDTH / width];
            if (expected != actual)
            {
                std::fprintf(stderr, "%" PRId32 "x%" PRId32 " at %" PRId32 ",%" PRId32
                    " expected %08" PRIx32 " got %08" PRIx32 "\n",
                    size.width, size.height, column, row, expected, actual);
                return (1);
            }
            ++column;
        }
        ++row;
    }
    return (0);
}

int main()
{
    static population world;
    static crowd_view view;
    ft_renderer renderer;
    const ft_render_size sizes[] = {{1280, 720}, {1366, 768}, {1920, 1080},
        {2560, 1440}, {3840, 2160}, {1920, 1080}};

    if (population_prepare(world, CROWD_LIMIT) != FT_ERR_SUCCESS
        || renderer.initialize({CROWD_CANVAS, {}, {}}) != FT_ERR_SUCCESS
        || crowd_prepare(view, 0) != FT_ERR_INVALID_ARGUMENT
        || crowd_prepare(view, 24) != FT_ERR_INVALID_ARGUMENT
        || crowd_prepare(view, 256) != FT_ERR_INVALID_ARGUMENT
        || crowd_prepare(view, INT32_MIN) != FT_ERR_INVALID_ARGUMENT)
        return (1);
    int32_t extent = 8;

    while (extent <= 128)
    {
        if (crowd_prepare(view, extent) != FT_ERR_SUCCESS)
            return (1);
        ft_size_t index = 0U;

        while (index < sizeof(sizes) / sizeof(sizes[0]))
        {
            const ft_render_size size = sizes[index++];
            ft_render_frame frame = {};

            if (population_update(&world, {}) != FT_ERR_SUCCESS
                || paint_reference(world, extent) != 0
                || renderer.resize({CROWD_CANVAS, size, size}) != FT_ERR_SUCCESS
                || crowd_draw(world, view, renderer) != FT_ERR_SUCCESS
                || renderer.capture(frame) != FT_ERR_SUCCESS || compare_frame(frame, size) != 0)
                return (1);
        }
        extent *= 2;
    }
    return (0);
}
