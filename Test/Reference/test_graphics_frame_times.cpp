#include "../../Examples/ui_layout/menu.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>

static int32_t draw_workload(ft_renderer &renderer, const ft_sprite_view &sprite,
    uint32_t workload) noexcept
{
    ft_ui_item buttons[2] = {};

    if (workload == 1U)
        return (draw_buttons(renderer, buttons));
    int32_t status = renderer.begin(0xFF182039U);
    uint32_t count = 0U;

    if (workload == 2U || workload == 3U)
        count = 1U;
    if (workload == 4U)
        count = 120U;
    uint32_t index = 0U;

    while (status == FT_ERR_SUCCESS && index < count)
    {
        ft_render_rect destination = {0, 0, 160, 90};

        if (count > 1U)
            destination = {static_cast<int32_t>(index % 15U) * 11 - 1,
                static_cast<int32_t>(index / 15U) * 12 - 2, 8, 8};
        status = render2d_sprite(renderer, sprite, {0, 0, 8, 8}, destination);
        ++index;
    }
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (renderer.finish());
}

static int32_t profile(ft_render_size size, uint32_t workload, uint32_t frames)
{
    ft_renderer renderer;
    uint32_t pixels[64] = {};
    const ft_sprite_view sprite = {pixels, 64U, {8, 8}, 8U};
    uint32_t index = 0U;

    while (index < 64U)
    {
        pixels[index] = 0xFF000000U | (index * 0x030507U);
        if (workload >= 3U)
            pixels[index] = (pixels[index] & 0x00FFFFFFU) | ((index % 3U) * 127U << 24U);
        ++index;
    }
    if (renderer.initialize({LABEL_CANVAS, size, size}) != FT_ERR_SUCCESS)
        return (1);
    index = 0U;
    while (index < frames + 3U)
    {
        const auto start = std::chrono::steady_clock::now();
        const int32_t status = draw_workload(renderer, sprite, workload);
        const auto end = std::chrono::steady_clock::now();
        const int64_t elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        if (status != FT_ERR_SUCCESS)
            return (1);
        if (index >= 3U)
            std::printf("%" PRId32 ",%" PRId32 ",%" PRIu32 ",%" PRIu32 ",%" PRId64 "\n",
                size.width, size.height, workload, index - 3U, elapsed);
        ++index;
    }
    ft_render_frame frame = {};

    if (renderer.capture(frame) != FT_ERR_SUCCESS)
        return (1);
    uint64_t checksum = 0U;
    const ft_size_t area = static_cast<ft_size_t>(size.width) * static_cast<ft_size_t>(size.height);

    index = 0U;
    while (index < area)
    {
        checksum = checksum * 31U + frame.pixels[index];
        ++index;
    }
    std::fprintf(stderr, "%" PRId32 ",%" PRId32 ",%" PRIu32 ",%" PRIu64 "\n",
        size.width, size.height, workload, checksum);
    return (0);
}

int main()
{
    const ft_render_size sizes[] = {{160, 90}, {1280, 720}, {1366, 768}, {1920, 1080}, {3840, 2160}};
    const uint32_t counts[] = {200U, 30U, 30U, 20U, 8U};
    ft_size_t index = 0U;

    std::puts("width,height,workload,frame,nanoseconds");
    while (index < sizeof(sizes) / sizeof(sizes[0]))
    {
        uint32_t workload = 0U;

        while (workload < 5U)
        {
            if (profile(sizes[index], workload, counts[index]) != 0)
                return (1);
            ++workload;
        }
        ++index;
    }
    return (0);
}
