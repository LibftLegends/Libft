#include "present.hpp"

int32_t present_frame(void *context, const ft_render_frame &frame) noexcept
{
    ft_render_window &window = *static_cast<ft_render_window *>(context);
    const ft_render_size size = frame.layout.surface.framebuffer;
    const ft_size_t area = static_cast<ft_size_t>(size.width) * static_cast<ft_size_t>(size.height);

    return (window.present_pixels({frame.pixels, area, size.width, size.height}));
}
