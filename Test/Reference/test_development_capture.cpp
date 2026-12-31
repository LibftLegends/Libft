#include "../../Modules/Development/Capture/capture.hpp"
#include <cstdio>

int main()
{
    uint32_t pixels[1024] = {};
    ft_renderer renderer;
    if (renderer.initialize({{4, 3}, {4, 3}, {4, 3}}) != FT_ERR_SUCCESS)
        return (1);
    int32_t frame = 0;
    while (frame < 256)
    {
        const ft_render_size size = {16 + frame % 16, 16 + frame / 16};
        if (renderer.resize({{4, 3}, size, size}) != FT_ERR_SUCCESS
            || renderer.begin(0xff112233U, 0xff887766U) != FT_ERR_SUCCESS
            || renderer.finish() != FT_ERR_SUCCESS)
            return (1);
        ft_render_frame copy = {};
        if (development_capture(renderer, pixels, 1024U, copy) != FT_ERR_SUCCESS
            || copy.pixels != pixels || copy.layout.surface.framebuffer.width != size.width
            || copy.layout.surface.framebuffer.height != size.height)
            return (1);
        const ft_render_rect box = copy.layout.viewport;
        int32_t cell = 0;
        while (cell < size.width * size.height)
        {
            const int32_t x = cell % size.width;
            const int32_t y = cell / size.width;
            uint32_t expected = 0xff887766U;
            if (x >= box.x && x < box.x + box.width && y >= box.y && y < box.y + box.height)
                expected = 0xff112233U;
            if (pixels[cell++] != expected)
                return (1);
        }
        ++frame;
    }
    std::printf("256 frame captures verified\n");
    return (0);
}
