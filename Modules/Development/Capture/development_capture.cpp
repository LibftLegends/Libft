#include "capture.hpp"
#include <cstring>

int32_t development_capture(const ft_renderer &renderer, uint32_t *pixels,
    ft_size_t capacity, ft_render_frame &output) noexcept
{
    ft_render_frame frame = {};
    const int32_t status = renderer.capture(frame);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!pixels)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_render_size size = frame.layout.surface.framebuffer;
    const ft_size_t count = static_cast<ft_size_t>(size.width) * static_cast<ft_size_t>(size.height);
    if (capacity < count || capacity > PTRDIFF_MAX / sizeof(uint32_t))
        return (FT_ERR_OUT_OF_RANGE);
    std::memcpy(pixels, frame.pixels, count * sizeof(uint32_t));
    frame.pixels = pixels;
    output = frame;
    return (FT_ERR_SUCCESS);
}
